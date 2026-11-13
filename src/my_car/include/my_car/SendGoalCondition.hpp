//SendGoalCondition.hpp
//使用里程计，含异常判断（当5s内移动小于0.25返回failure）

#pragma once

#include "behaviortree_cpp/condition_node.h"
#include "nav2_msgs/action/navigate_to_pose.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "rclcpp/rclcpp.hpp"
#include <deque>
#include "geometry_msgs/msg/pose_stamped.hpp"
#include "geometry_msgs/msg/pose_with_covariance_stamped.hpp"

namespace action
{
class SendGoalCondition : public BT::ConditionNode
{
public:
    using NavigateToPose = nav2_msgs::action::NavigateToPose;
    using GoalHandleNavigateToPose = rclcpp_action::ClientGoalHandle<NavigateToPose>;
    
    SendGoalCondition(const std::string &name, const BT::NodeConfiguration &config)
        : BT::ConditionNode(name, config),
        current_distance_(std::numeric_limits<float>::max()),
        goal_sent_(false)
    {
        std::string unique_name = "send_goal_condition_node_" +
            std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
        
        node_ = rclcpp::Node::make_shared(unique_name);
        last_update_time_ = node_ -> now();

        action_client_ = rclcpp_action::create_client<NavigateToPose>(node_, "navigate_to_pose");
        
        if (!action_client_->wait_for_action_server(std::chrono::seconds(10)))
        {
            RCLCPP_ERROR(node_->get_logger(),"Action server not available after waiting");
        }
    }

    static BT::PortsList providedPorts()
    {
        return 
        {
            BT::InputPort<float>("x"),
            BT::InputPort<float>("y"),
        };
    }

    BT::NodeStatus tick() override
    {
        float x, y, threshold = 0.5;
        if (!getInput<float>("x",x) || !getInput<float>("y", y))
        {
            throw BT::RuntimeError("missing required input [x,y]");
        }

        auto now = node_->now();
        
        if (!goal_sent_)
        {
            if (!sendGoal(x,y))
            {
                RCLCPP_ERROR(node_->get_logger(),"Failed to send goal");
                return BT::NodeStatus::FAILURE;
            }
            goal_sent_ = true;
            target_x_ = x;
            target_y_ = y;
            current_distance_ = std::numeric_limits<float>::max();
            feedback_deque_.clear();
            feedback_deque_.emplace_back(now, std::make_pair(x, y));
            return BT::NodeStatus::RUNNING;
        }
        else
        {
            if (sendGoal(x, y))
            {
                RCLCPP_INFO(node_->get_logger(),"当前距离: %.2f,阀值: %.2f",current_distance_,threshold);
            }
            
            if (current_distance_ < threshold)
            {
                RCLCPP_INFO(node_->get_logger(),"Goal reached");
                goal_sent_ = false;
                return BT::NodeStatus::SUCCESS;
            }

            while (!feedback_deque_.empty() && (now - feedback_deque_.front().first).seconds() > 5.0)
            {
                feedback_deque_.pop_front();
            }
            
            float distance_moved = calculateTotalDistanceMoved();
            RCLCPP_INFO(node_->get_logger(), "计算的总移动距离: %.2f", distance_moved);
            
            if (feedback_deque_.size() >= 2 && distance_moved < 0.25)
            {
                RCLCPP_ERROR(node_->get_logger(), "五秒内未移动");
                goal_sent_ = false;
                return BT::NodeStatus::RUNNING;
            }

            RCLCPP_INFO(node_->get_logger(),"未到达目标点，当前距离: %.2f", current_distance_);
            return BT::NodeStatus::RUNNING;
        }
    }

private:
    bool sendGoal(float x, float y)
    {
        if (!action_client_->wait_for_action_server(std::chrono::seconds(5)))
        {
            RCLCPP_ERROR(node_->get_logger(),"Action server not available after waiting");
            return false;
        }
        else
        {
            auto goal_msg = NavigateToPose::Goal();
            goal_msg.pose.header.frame_id = "map";
            goal_msg.pose.header.stamp = node_->now();
            goal_msg.pose.pose.position.x = x;
            goal_msg.pose.pose.position.y = y;
            goal_msg.pose.pose.orientation.w = 1.0;

            auto send_goal_options = rclcpp_action::Client<NavigateToPose>::SendGoalOptions();
            send_goal_options.feedback_callback = std::bind(&SendGoalCondition::feedbackCallback, this, std::placeholders::_1, std::placeholders::_2);
            
            auto goal_handle_future = action_client_ -> async_send_goal(goal_msg, send_goal_options);
            if (rclcpp::spin_until_future_complete(node_, goal_handle_future) != rclcpp::FutureReturnCode::SUCCESS)
            {
                RCLCPP_ERROR(node_->get_logger(),"send goal call failed");
                return false;
            }
            else
            {
                goal_handle_ = goal_handle_future.get();
                if (!goal_handle_)
                {
                    RCLCPP_ERROR(node_->get_logger(),"目标被拒绝");
                    return false;
                }
                else
                {
                    RCLCPP_INFO(node_->get_logger(),"发送目标: x=%.2f, y=%.2f", x, y);
                    return true;
                }
            }
        }
    }

    void feedbackCallback(GoalHandleNavigateToPose::SharedPtr,
                            const std::shared_ptr<const NavigateToPose::Feedback> feedback)
    {
        std::lock_guard<std::mutex> lock(distance_mutex_);
        float current_x = feedback->current_pose.pose.position.x;
        float current_y = feedback->current_pose.pose.position.y;

        auto now = node_->now();
        current_distance_ = std::sqrt(std::pow(target_x_ - current_x, 2) + std::pow(target_y_ - current_y, 2));
        RCLCPP_INFO(node_->get_logger(),"剩余距离: %.2f",current_distance_);

        feedback_deque_.emplace_back(now, std::make_pair(current_x, current_y));
    }

    float calculateTotalDistanceMoved()
    {
        float total_distance = 0.0;
        if (feedback_deque_.size() < 2) return total_distance;
        
        for (size_t i = 1; i < feedback_deque_.size(); ++i)
        {
            float dx = feedback_deque_[i].second.first - feedback_deque_[i-1].second.first;
            float dy = feedback_deque_[i].second.second - feedback_deque_[i-1].second.second;
            total_distance += std::sqrt(std::pow(dx, 2) + std::pow(dy, 2));
        }
        return total_distance;
    }

    rclcpp::Node::SharedPtr node_;
    rclcpp_action::Client<NavigateToPose>::SharedPtr action_client_;
    float current_distance_;
    rclcpp::Time last_update_time_;
    bool goal_sent_;
    std::mutex distance_mutex_;
    GoalHandleNavigateToPose::SharedPtr goal_handle_;
    float target_x_;
    float target_y_;
    std::deque<std::pair<rclcpp::Time, std::pair<float, float>>> feedback_deque_;
};
}