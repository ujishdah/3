// ParallelNode 是一个行为树的控制节点，用于并行运行多个子节点。
#pragma once

#include "behaviortree_cpp/control_node.h"
#include "behaviortree_cpp/controls/parallel_node.h"
#include <rclcpp/rclcpp.hpp>
#include <iostream>
#include <set>

// <ParallelNode success_threshold="2" failure_threshold="2">
// xml中格式，当阈值为-1时，不限制次数，即为无限

namespace control
{
class ParallelNode : public BT::ControlNode
{
public:

    ParallelNode(const std::string& name, const BT::NodeConfig& config = BT::NodeConfig())
    : ControlNode(name, config),
    success_threshold_(-1),
    failure_threshold_(1),
    read_parameter_from_ports_(true),
    logger_(rclcpp::get_logger("ParallelNode")) 
    {}

    // 提供的输入端口列表，用于从行为树外部传递参数
    static BT::PortsList providedPorts()
    {
       return { BT::InputPort<int>("success_threshold", -1,"Number of children needed to succeed"),
                BT::InputPort<int>("failure_threshold", 1, "Number of children needed to fail") };
    }

    ~ParallelNode() override = default;

    // halt() 方法：停止所有子节点的运行并清理内部状态
    virtual void halt() override
    {
        haltChildren(); // 停止所有正在运行的子节点
        clear();        // 清理状态变量
    }
 
    size_t successThreshold() const { return success_threshold_; }  // 获取成功阈值
    size_t failureThreshold() const { return failure_threshold_; }  // 获取失败阈值

    void setSuccessThreshold(int threshold) { success_threshold_ = threshold; } // 设置成功阈值
    void setFailureThreshold(int threshold) { failure_threshold_ = threshold; } // 设置失败阈值

private:
    int success_threshold_; // 成功阈值
    int failure_threshold_; // 失败阈值

    std::set<size_t> completed_list_;   // 已完成的子节点索引
    size_t success_count_ = 0;          // 成功的子节点数量
    size_t failure_count_ = 0;          // 失败的子节点数量

    bool read_parameter_from_ports_;    // 是否从端口读取参数

    rclcpp::Logger logger_;             //日志记录器，用于记录节点的运行状态

    static constexpr const char* SUCCESS_THRESHOLD_PARAM = "success_threshold"; // 成功阈值参数名称
    static constexpr const char* FAILURE_THRESHOLD_PARAM = "failure_threshold"; // 失败阈值参数名称

    virtual BT::NodeStatus tick() override
    {
        // 如果需要，从端口读取阈值参数
        if (read_parameter_from_ports_)
        {
            // 从输入端口读取成功和失败阈值
            getInput<int>(SUCCESS_THRESHOLD_PARAM, success_threshold_);
            getInput<int>(FAILURE_THRESHOLD_PARAM, failure_threshold_);
        }

        // 清空之前的状态
        clear();

        // 遍历所有子节点并依次 tick
        for (size_t i = 0; i < children_nodes_.size(); ++i)
        {
            auto& child = children_nodes_[i];

            // 如果子节点已完成，则跳过
            if (completed_list_.count(i))
            {
                continue;
            }

            BT::NodeStatus status = child->executeTick();

            switch (status)
            {
                case BT::NodeStatus::SUCCESS:
                success_count_++;
                completed_list_.insert(i);
                break;

                case BT::NodeStatus::FAILURE:
                failure_count_++;
                completed_list_.insert(i);
                break;

                case BT::NodeStatus::RUNNING:
                break;

                default:
                throw std::logic_error("Unexpected child status");
            }

            // 如果成功计数达到阈值，返回 SUCCESS
            if (success_threshold_ > 0 && success_count_ >= static_cast<size_t>(success_threshold_))
            {
                haltRemainingChildren();
                RCLCPP_INFO(logger_, "ParallelNode returning SUCCESS");
                return BT::NodeStatus::SUCCESS;
                // std::cout << "success_count_: " << success_count_ << std::endl;
            }
            // 如果失败计数达到阈值，返回 FAILURE
            if (failure_threshold_ > 0 && failure_count_ >= static_cast<size_t>(failure_threshold_))
            {
                haltRemainingChildren();
                RCLCPP_INFO(logger_, "ParallelNode returning FAILURE");
                return BT::NodeStatus::FAILURE;
                // std::cout << "failure_count_: " << failure_count_ << std::endl;
            }
        }
        
        // 如果所有子节点完成，但未达到阈值，返回SUCCESS或FAILURE
        if (completed_list_.size() == children_nodes_.size())
        {
            BT::NodeStatus final_status = (success_count_ >= static_cast<size_t>(success_threshold_))
                                          ? BT::NodeStatus::SUCCESS : BT::NodeStatus::FAILURE;
            RCLCPP_INFO(logger_, "ParallelNode completed all children. Returning %s", final_status == BT::NodeStatus::SUCCESS ? "SUCCESS" : "FAILURE");
            return final_status;
        }

        RCLCPP_INFO(logger_, "ParallelNode is RUNNING");
        return BT::NodeStatus::RUNNING;
    }

    // 清理状态变量
    void clear()
    {
        success_count_ = 0;
        failure_count_ = 0;
        completed_list_.clear();
    }

    // 停止所有未完成的子节点
    void haltRemainingChildren()
    {
        for (size_t i = 0; i < children_nodes_.size(); ++i)
        {
            if (!completed_list_.count(i) && children_nodes_[i]->status() == BT::NodeStatus::RUNNING)
            {
                // children_nodes_[i]->halt();
                haltChildren();
                break;
            }
        }
    }
};
}