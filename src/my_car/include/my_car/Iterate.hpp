#pragma once

#include "behaviortree_cpp/control_node.h"


namespace control
{
// 只有下一级返回success时才会返回success
class Iterate : public BT::ControlNode
{
public:
    Iterate (const std::string& name) : BT::ControlNode (name, {})
    {
        setRegistrationID(name);
    }

    BT::NodeStatus tick() override
    {
        const auto children_count = children_nodes_.size();

        for (unsigned int i = 0;i < children_count; ++i)
        {
            auto child_status = children_nodes_[i]->executeTick();
            if (child_status == BT::NodeStatus::RUNNING)
            {
                return BT::NodeStatus::RUNNING;
            }
            if (child_status == BT::NodeStatus::FAILURE)
            {
                return BT::NodeStatus::RUNNING;
            }
            if (child_status == BT::NodeStatus::SUCCESS)
            {
                return BT::NodeStatus::SUCCESS;
            }
        }
        return BT::NodeStatus::SUCCESS;
    }
};

}