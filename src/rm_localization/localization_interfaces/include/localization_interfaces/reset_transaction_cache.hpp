/**
 * @file reset_transaction_cache.hpp
 * @brief 实现按请求者与事务号去重的幂等重置事务缓存。
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <map>
#include <mutex>
#include <random>
#include <string>

#include "localization_interfaces/srv/reset_frontend.hpp"

namespace localization_interfaces {

/// 缓存前端重置事务：同一事务号只执行一次，重复请求返回同一结果。
class ResetTransactionCache {
public:
    /// 表示 begin() 返回后调用方应执行重置，还是直接返回已填好的响应。
    enum class BeginResult {
        /// 新事务，调用方需要执行重置并调用 finish()。
        Execute,
        /// 事务已登记，response 已填入结果或进行中状态，调用方直接返回。
        Replay,
    };

    /// 当前前端进程的唯一非零标识。
    std::uint64_t frontendInstanceId() const { return instance_id_; }

    /// 登记事务；返回 Replay 时 response 已填好，可直接返回给请求者。
    BeginResult begin(const srv::ResetFrontend::Request& request,
                      srv::ResetFrontend::Response* response) {
        std::lock_guard<std::mutex> lock(mutex_);
        const auto found = transactions_.find(request.transaction_id);
        if (found != transactions_.end()) {
            if (found->second.requester != request.requester_instance_id)
                *response = make(request, srv::ResetFrontend::Response::REJECTED,
                                 "transaction_id already used by another requester");
            else if (found->second.completed)
                *response = found->second.response;
            else
                *response = make(request, srv::ResetFrontend::Response::INDETERMINATE,
                                 "transaction is still in progress");
            return BeginResult::Replay;
        }
        transactions_.emplace(request.transaction_id,
                              Entry{request.requester_instance_id, false,
                                    make(request, 0, "transaction is still in progress")});
        evict();
        return BeginResult::Execute;
    }

    /// 以完整响应收尾并缓存，补全进程身份与目标代次。
    void finish(const srv::ResetFrontend::Request& request,
                const srv::ResetFrontend::Response& result,
                srv::ResetFrontend::Response* response) {
        std::lock_guard<std::mutex> lock(mutex_);
        srv::ResetFrontend::Response completed = result;
        completed.frontend_instance_id = instance_id_;
        completed.target_epoch = request.target_epoch;
        store(request, completed);
        *response = completed;
    }

    /// 以结果码和消息收尾并缓存。
    void finish(const srv::ResetFrontend::Request& request, std::uint8_t outcome,
                const std::string& message, srv::ResetFrontend::Response* response) {
        std::lock_guard<std::mutex> lock(mutex_);
        const auto completed = make(request, outcome, message);
        store(request, completed);
        *response = completed;
    }

private:
    /// 一个事务的请求者、完成状态及终态响应。
    struct Entry {
        std::uint64_t requester;
        bool completed;
        srv::ResetFrontend::Response response;
    };

    /// 构造只含身份、目标代次和结果码的响应。
    srv::ResetFrontend::Response make(const srv::ResetFrontend::Request& request,
                                      std::uint8_t outcome, const std::string& message) const {
        srv::ResetFrontend::Response response;
        response.outcome = outcome;
        response.frontend_instance_id = instance_id_;
        response.target_epoch = request.target_epoch;
        response.message = message;
        return response;
    }

    /// 覆盖写入事务终态。
    void store(const srv::ResetFrontend::Request& request,
               const srv::ResetFrontend::Response& completed) {
        transactions_[request.transaction_id] =
            Entry{request.requester_instance_id, true, completed};
    }

    /// 淘汰最早的事务，避免缓存无界增长。
    void evict() {
        while (transactions_.size() > maximum_transactions_) transactions_.erase(transactions_.begin());
    }

    /// 生成进程级唯一非零标识。
    static std::uint64_t makeInstanceId() {
        std::random_device device;
        const std::uint64_t value = (static_cast<std::uint64_t>(device()) << 32) ^ device();
        return value == 0 ? 1 : value;
    }

    /// 保留的事务数上限，事务号按递增使用，最早的事务先淘汰。
    static constexpr std::size_t maximum_transactions_ = 256;
    const std::uint64_t instance_id_ = makeInstanceId();
    std::map<std::uint64_t, Entry> transactions_;
    mutable std::mutex mutex_;
};

}  // namespace localization_interfaces
