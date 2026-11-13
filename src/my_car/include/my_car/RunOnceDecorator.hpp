#pragma once
#include "behaviortree_cpp/decorator_node.h"
namespace decorator  
{
class RunOnceDecorator : public BT::DecoratorNode {
public:
    RunOnceDecorator(const std::string& name, const BT::NodeConfiguration& config)
        : BT::DecoratorNode(name, config), has_succeeded_(false) {}
    static BT::PortsList providedPorts() {
        return {BT::InputPort<bool>("reset", false, "Reset the decorator state")};
    }
    BT::NodeStatus tick() override {
        bool reset = false;
        if (getInput("reset", reset) && reset) {
            has_succeeded_ = false;
        }
        if (has_succeeded_) {
            return BT::NodeStatus::SUCCESS;
        }
        const BT::NodeStatus child_status = child_node_->executeTick();//执行子节点,把返回的状态存到child_status
        if (child_status == BT::NodeStatus::SUCCESS) {
            has_succeeded_ = true;
        }
        return child_status;
    }
    void halt() override {
        has_succeeded_ = false; // 可选：根据需求决定是否重置
        BT::DecoratorNode::halt();
    }
private:
    bool has_succeeded_;
};
}