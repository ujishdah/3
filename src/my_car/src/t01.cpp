#include "behaviortree_cpp/bt_factory.h"
#include "behaviortree_cpp/behavior_tree.h"
#include <behaviortree_cpp/loggers/groot2_publisher.h>
#include "my_car/CheckAim.h"
#include "my_car/CheckAtPosition.hpp"
#include "my_car/CheckBase.hpp"
#include "my_car/CheckBloodVolume.hpp"
#include "my_car/CheckBulletsFired.hpp"
#include "my_car/CheckEnemyOutpost.hpp"
#include "my_car/CheckEnergy.hpp"
#include "my_car/CheckEnergyMechanism.hpp"
#include "my_car/CheckNoFireZone.hpp"
#include "my_car/CheckProgressGame.h"
#include "my_car/CheckRemainingTime.hpp"
#include "my_car/CheckSemanticAreaEnemy.hpp"
#include "my_car/CheckSemanticAreahome.hpp"
#include "my_car/CheckSemanticAreaMode.hpp"
#include "my_car/EnergyMechanism.hpp"
#include "my_car/FollowAction.hpp"
#include "my_car/IsAim.hpp"
#include "my_car/Iterate.hpp"
#include "my_car/MoveToHome.h"
#include "my_car/Parallel.hpp"
#include "my_car/PointOne.h"
#include "my_car/PoseBasedAttitudeMode.hpp"
#include "my_car/RandomSelector.hpp"
#include "my_car/RunOnceDecorator.hpp"
#include "my_car/semantic_map.hpp"
#include "my_car/SendGoalCondition.hpp"
#include "my_car/SendGoalSync.hpp"
#include "my_car/SendGoalThroughSync.hpp"
#include "my_car/SendStop.hpp"
#include "my_car/SetChassisMode.hpp"
#include "my_car/WaitForArrival.h"
#include "my_car/WhileNotSuccess.hpp"
#include "my_car/zhuiji01.h"
// 3v3xi（过洞哨，控制区态势驱动）专用节点
#include "my_car/LoadZoneConfig.hpp"
#include "my_car/TacticalModeSelector.hpp"
#include "my_car/TacticalStateEstimator.hpp"
#include "my_car/XiChassisMode.hpp"
#include "my_car/XiHold.hpp"
#include "my_car/XiNavigateRoute.hpp"

#include <chrono>
#include <iostream>
#include <thread>
#include <atomic>
#include <filesystem>
#include <vector>
#include <memory>
#include <algorithm>
#include <cstdlib>

// ROS2 头文件
#include <rclcpp/rclcpp.hpp>
#include <ament_index_cpp/get_package_share_directory.hpp>
using namespace BT;

std::string defaultConfigDir()
{
    try
    {
        return ament_index_cpp::get_package_share_directory("my_car") + "/xml";
    }
    catch (const std::exception&)
    {
        return "src/my_car/xml";
    }
}

// 命令行选项（给到就非交互启动，脚本 / ros2 launch 靠这个；没给 --xml 才弹菜单）：
//   --xml <xml 目录下的文件名|任意路径>   （位置参数也认，兼容老写法）
//   --groot2-port <端口>   Groot2 实时监视端口，默认 1667
//   --tick-rate <Hz>       行为树 tick 频率，默认 10
struct TreeOptions
{
    std::string xml;
    unsigned groot2_port = 1667;
    double tick_rate = 10.0;
};

TreeOptions parseArgs(int argc, char** argv, const std::string& configDir)
{
    TreeOptions opt;
    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];
        if (arg == "--ros-args") break;  // 后面是 ROS 参数，不当行为树参数
        if (arg == "--xml" || arg == "--file")
        {
            if (i + 1 < argc) opt.xml = argv[++i];
        }
        else if (arg == "--groot2-port")
        {
            if (i + 1 < argc) opt.groot2_port = static_cast<unsigned>(std::atoi(argv[++i]));
        }
        else if (arg == "--tick-rate")
        {
            if (i + 1 < argc) opt.tick_rate = std::atof(argv[++i]);
        }
        else if (!arg.empty() && arg[0] != '-')
        {
            opt.xml = arg;
        }
    }
    if (!opt.xml.empty() && !std::filesystem::exists(opt.xml))  // 只给了文件名 -> 到 xml 目录下找
    {
        opt.xml = configDir + "/" + opt.xml;
    }
    return opt;
}

std::string showConfigMenu(const std::string& configDir)
{
   std::vector<std::string> configFiles;
   std::string selectedPath = "";
     // 查找所有 XML 配置文件（首字母为 7）
    for (const auto& entry : std::filesystem::directory_iterator(configDir)) 
    {
        if (entry.path().extension() == ".xml") 
        {
           std::string filename = entry.path().filename().string();
            // 检查文件名首字母
            if (!filename.empty() && (filename[0] == '7')) 
            {
                configFiles.push_back(filename);
            }
        }
    }    
    // 如果没有找到配置文件，使用默认
    if (configFiles.empty()) {
       std::cerr << "No XML config files found in " << configDir << std::endl;
        return configDir; // 默认配置文件
    }    
    // 显示菜单
   std::cout << "\n===========================================" << std::endl;
   std::cout << "======= Select Behavior Tree Config =======" << std::endl;
   std::cout << "===========================================" << std::endl; 
    for (size_t i = 0; i < configFiles.size(); ++i) 
    {
       std::cout << "[" << i + 1 << "] " << configFiles[i] << std::endl;
    }
   std::cout << "[" << configFiles.size() + 1 << "] Manual input path" << std::endl;
   std::cout << "[0] Exit" << std::endl;
   std::cout << "===========================================" << std::endl;
   std::cout << "> ";
    // 获取用户输入
    int choice = -1;
   std::cin >> choice;
    if (choice == 0) 
    {
        exit(0);
    }
    else if (choice > 0 && choice <= static_cast<int>(configFiles.size())) 
    {
        return configDir + "/" + configFiles[choice - 1];
    }
    else if (choice == static_cast<int>(configFiles.size()) + 1) 
    {
       std::cout << "Enter full config file path: ";
       std::string manualPath;
       std::cin >> manualPath;
        return manualPath;
    }
    // 无效选择使用默认
    std::cerr << "Invalid selection, using default config" << std::endl;
    return configDir + "/7v7 timegouliantiao.xml";
}
int main(int argc, char** argv)
{
   // 初始化 ROS2
   rclcpp::init(argc, argv);
   //创建初始化 ROS2 节点
   auto node = std::make_shared<rclcpp::Node>("behavior_tree_main");

   BehaviorTreeFactory factory;

   factory.registerNodeType<WhileDoElseNode>("whiledoelse");
   // 注册节点类型，传入 ROS2 节点指针
   factory.registerNodeType<condition::CheckAim>("CheckAim"); 
   factory.registerNodeType<condition::CheckAtPosition>("CheckAtPosition");
   factory.registerNodeType<condition::CheckBase>("CheckBase");
   factory.registerNodeType<condition::CheckBloodVolume>("CheckBloodVolume");
   factory.registerNodeType<condition::CheckBulletsFired>("CheckBulletsFired");
   factory.registerNodeType<condition::CheckEnemyOutpost>("CheckEnemyOutpost");
   factory.registerNodeType<condition::CheckEnergy>("CheckEnergy");
   factory.registerNodeType<condition::CheckEnergyMechanism>("CheckEnergyMechanism");
   factory.registerNodeType<condition::CheckNoFireZone>("CheckNoFireZone");
   factory.registerNodeType<condition::CheckProgressGame>("CheckProgressGame");
   factory.registerNodeType<condition::CheckRemainingTime>("CheckRemainingTime");
   factory.registerNodeType<condition::CheckSemanticAreaEnemy>("CheckSemanticAreaEnemy");
   factory.registerNodeType<condition::CheckSemanticAreahome>("CheckSemanticAreahome");
   factory.registerNodeType<condition::CheckSemanticAreaMode>("CheckSemanticAreaMode");
   factory.registerNodeType<control::EnergyMechanism>("EnergyMechanism");
   factory.registerNodeType<action::FollowAction>("FollowAction");
   factory.registerNodeType<condition::IsAim>("IsAim");         
   factory.registerNodeType<control::Iterate>("Iterate");                                                                         
   factory.registerNodeType<MoveToHome>("MoveToHome",node);
   factory.registerNodeType<control::ParallelNode>("ParallelNode");
   factory.registerNodeType<PointOne>("PointOne",node); 
   factory.registerNodeType<Condition::PoseBasedAttitudeMode>("PoseBasedAttitudeMode");
   factory.registerNodeType<control::RandomSelector>("RandomSelector");  
   // factory.registerNodeType<control::SemanticMap>("SemanticMap");
   factory.registerNodeType<action::SendGoalCondition>("SendGoalCondition");
   factory.registerNodeType<action::SendGoalSync>("SendGoalSync");
   factory.registerNodeType<action::SendGoalThroughSync>("SendGoalThroughSync");
   factory.registerNodeType<action::SendStop>("SendStop");
    factory.registerNodeType<action::SetChassisMode>("SetChassisMode");
   factory.registerNodeType<WaitForArrival>("WaitForArrival",node);
   factory.registerNodeType<decorator::RunOnceDecorator>("RunOnceDecorator");
   factory.registerNodeType<decorator::WhileNotSuccess>("WhileNotSuccess");
   factory.registerNodeType<action::SendEnemy>("zhuiji01");
   // 3v3xi（xml/3v3xi.xml 用；区域/航点/阈值在 map/3v3xi_zones.xml）
   factory.registerNodeType<action::LoadZoneConfig>("LoadZoneConfig");
   factory.registerNodeType<action::TacticalStateEstimator>("TacticalStateEstimator");
   factory.registerNodeType<action::TacticalModeSelector>("TacticalModeSelector");
   factory.registerNodeType<action::XiChassisMode>("XiChassisMode");
   factory.registerNodeType<action::XiNavigateRoute>("XiNavigateRoute");
   factory.registerNodeType<action::XiHold>("XiHold");
   
   // 命令行给了行为树路径就直接用（非交互），没给才弹原来的选择菜单
  std::string configDir = defaultConfigDir();
  TreeOptions opt = parseArgs(argc, argv, configDir);
  std::string configPath = opt.xml;
  if (configPath.empty())
  {
      configPath = showConfigMenu(configDir);
  }
   
  std::cout << "\nLoading behavior tree from: " << configPath << std::endl;
  //创建全局黑板
  auto global_bb = BT::Blackboard::create();
  global_bb->set<rclcpp::Node::SharedPtr>("node",node);

   auto tree = factory.createTreeFromFile(configPath,global_bb);
   
   // Groot2 发布者：端口被占用（上一次没退干净 / 同时开了另一套仿真）时别让整棵树崩掉，
   // 树继续跑，只是 Groot2 连不上
   std::unique_ptr<Groot2Publisher> publisher;
   try
   {
       publisher = std::make_unique<Groot2Publisher>(tree, opt.groot2_port);
       std::cout << "Groot2 publisher listening on port " << opt.groot2_port << std::endl;
   }
   catch (const std::exception& e)
   {
       std::cerr << "Groot2Publisher 启动失败(端口 " << opt.groot2_port
                 << " 可能被占用): " << e.what() << "；行为树继续运行。" << std::endl;
   }
   
   // 创建循环执行器
   const auto period = std::chrono::milliseconds(
       static_cast<int>(1000.0 / std::max(1.0, opt.tick_rate)));
   auto timer = node->create_wall_timer(period, [&]() { tree.tickOnce(); });
   std::cout << "Behavior tree tick rate: " << opt.tick_rate << " Hz" << std::endl;

   while (rclcpp::ok()) {
        // 处理所有节点的回调
        rclcpp::spin_some(node);
        // 短暂休眠
       std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
   rclcpp::shutdown();
   return 0;
}
