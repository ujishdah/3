#pragma once
#include "behaviortree_cpp/decorator_node.h"
namespace decorator
{
// 自定义WhileNotSuccess节点    一直执行，直到子节点成功返回SUCCESS
class WhileNotSuccess : public BT :: DecoratorNode
{
public:
    WhileNotSuccess(const std::string& name, const BT::NodeConfiguration& config)
        : DecoratorNode(name, config)
    {}
    static BT::PortsList providedPorts()
    {
        return {};
    }
    BT::NodeStatus tick() override
    {
        while (true)
        {
            const BT::NodeStatus child_status = child_node_->executeTick();
            if (child_status == BT::NodeStatus::SUCCESS)
            {
                return BT::NodeStatus::SUCCESS;
            }
            // 等待一秒钟以避免快速循环
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    }
};
}