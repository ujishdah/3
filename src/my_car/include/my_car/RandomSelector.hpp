//RandomSelector.hpp
#pragma once
#include "behaviortree_cpp/behavior_tree.h"
#include "behaviortree_cpp/control_node.h"
#include <random>
#include <vector>
#include <fstream>
#include <iostream>
#include <exception>
namespace control
{
class RandomSelector : public BT::ControlNode
{
public:
    RandomSelector(const std::string& name)
        : BT::ControlNode(name, {}),previous_child_index_(-1), previous_child_status_(BT::NodeStatus::IDLE)
    {}
    BT::NodeStatus tick() override
    {
        if (children_nodes_.empty())
        {
            return BT::NodeStatus::FAILURE;
        }
        if (previous_child_status_ == BT::NodeStatus::SUCCESS || previous_child_index_ == -1)
        {
            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_int_distribution<> dis(0, children_nodes_.size() - 1);
            previous_child_index_ = dis(gen);
        }
        previous_child_status_ = children_nodes_[previous_child_index_] -> executeTick();

        setStatus(BT::NodeStatus::RUNNING);
        return previous_child_status_;
    }
private:
    int previous_child_index_;
    BT::NodeStatus previous_child_status_;
};
}