#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <fstream>
#include <functional>
#include <memory>
#include <sstream>
#include <string>
#include <vector>
#include <tinyxml2.h>
#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/transform_stamped.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <nav_msgs/msg/occupancy_grid.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include <rm_decision_interfaces/msg/robot_status.hpp>
#include <std_msgs/msg/string.hpp>
#include <tf2_msgs/msg/tf_message.hpp>
// ============================================================================
// 虚拟裁判系统 / 虚拟机器人
//   （从 hx_Sentry_jc_tdt_2025/src/zhuanfa 原样移植，第二套代码里没改逻辑，
//     只把下面两个默认路径改成第二套代码自己的文件；有 Gazebo 的那套仿真不用它）
//   1) 把 caipan 发到 /zhuanfa 的 RobotStatus 转发成 /sentry/robot_status
//      （替代真车 rm_serial_driver 的裁判数据）
//   2) 提供 RViz2 需要的虚拟机器人世界：/map、/robot_description、/tf、/Odometry
//   3) 提供一个可动的虚拟底盘：订阅 Nav2 的 /cmd_vel 并积分成位姿，
//      让行为树发到 /goal_pose 的目标由 Nav2 规划/避障后驱动到这里
// ============================================================================
namespace
{
struct MapMeta
{
  std::string image_path;
  float resolution = 0.05f;
  double origin_x = 0.0;
  double origin_y = 0.0;
  double origin_z = 0.0;
  int negate = 0;
  double occupied_thresh = 0.65;
  double free_thresh = 0.25;
};

bool parse_map_yaml(const std::string & yaml_path, MapMeta & meta)
{
  std::ifstream yf(yaml_path);
  if (!yf) { return false; }
  std::string line;
  while (std::getline(yf, line))
  {
    if (line.rfind("image:", 0) == 0)
    {
      std::istringstream iss(line.substr(6));
      iss >> meta.image_path;
    }
    else if (line.rfind("resolution:", 0) == 0)
    {
      std::istringstream iss(line.substr(11));
      double r = 0.0;
      if (iss >> r) { meta.resolution = static_cast<float>(r); }
    }
    else if (line.rfind("origin:", 0) == 0)
    {
      size_t lb = line.find('['), rb = line.find(']');
      if (lb != std::string::npos && rb != std::string::npos && rb > lb)
      {
        std::istringstream iss(line.substr(lb + 1, rb - lb - 1));
        char c;
        iss >> meta.origin_x >> c >> meta.origin_y >> c >> meta.origin_z;
      }
    }
    else if (line.rfind("negate:", 0) == 0)
    {
      std::istringstream iss(line.substr(7));
      iss >> meta.negate;
    }
    else if (line.rfind("occupied_thresh:", 0) == 0)
    {
      std::istringstream iss(line.substr(16));
      iss >> meta.occupied_thresh;
    }
    else if (line.rfind("free_thresh:", 0) == 0)
    {
      std::istringstream iss(line.substr(12));
      iss >> meta.free_thresh;
    }
  }
  if (meta.image_path.empty()) { return false; }
  // 相对路径按 yaml 所在目录解析
  if (meta.image_path.front() != '/')
  {
    size_t slash = yaml_path.find_last_of('/');
    std::string dir = (slash == std::string::npos) ? "" : yaml_path.substr(0, slash + 1);
    meta.image_path = dir + meta.image_path;
  }
  return true;
}

// 读取二值 PGM(P5)。允许头部出现 '#' 注释行。
bool read_pgm_p5(const std::string & path, int & w, int & h, std::vector<uint8_t> & data)
{
  std::ifstream pf(path, std::ios::binary);
  if (!pf) { return false; }
  std::string magic;
  if (!(pf >> magic) || magic != "P5") { return false; }

  auto next_int = [&pf]() -> int {
      std::string tok;
      while (pf >> tok)
      {
        if (!tok.empty() && tok[0] == '#')
        {
          std::getline(pf, tok);
          continue;
        }
        return std::atoi(tok.c_str());
      }
      return -1;
    };

  w = next_int();
  h = next_int();
  const int maxval = next_int();
  if (w <= 0 || h <= 0 || maxval != 255) { return false; }
  pf.get();  // 头部结束的单个换行
  data.assign(static_cast<size_t>(w) * h, 0);
  pf.read(reinterpret_cast<char *>(data.data()), static_cast<std::streamsize>(data.size()));
  return static_cast<bool>(pf);
}

// 把 PGM 转成 OccupancyGrid。
//   mode = "trinary"      : 与 nav2 map_server 完全一致的 trinary 语义（默认）
//   mode = "cartographer" : 白=自由、黑=占据、灰=未知（cartographer 导出的 png/pgm）
//   mode = "ros"          : 白=占据、黑=自由（早期手写地图的相反语义）
// flip_vertical=true 时按 map_server 的方式上下翻转（PGM 第一行是"最上面一行"，
// 而 OccupancyGrid 的第 0 行是"最下面一行"）。图片右下角就是原图左上角。
bool load_pgm_to_grid(const MapMeta & meta, const std::string & frame_id,
    const std::string & mode, bool flip_vertical,
    nav_msgs::msg::OccupancyGrid & grid)
{
  int w = 0, h = 0;
  std::vector<uint8_t> data;
  if (!read_pgm_p5(meta.image_path, w, h, data)) { return false; }

  grid.header.frame_id = frame_id;
  grid.info.width = static_cast<uint32_t>(w);
  grid.info.height = static_cast<uint32_t>(h);
  grid.info.resolution = meta.resolution;
  grid.info.origin.position.x = meta.origin_x;
  grid.info.origin.position.y = meta.origin_y;
  grid.info.origin.position.z = meta.origin_z;
  grid.info.origin.orientation.x = 0.0;
  grid.info.origin.orientation.y = 0.0;
  grid.info.origin.orientation.z = 0.0;
  grid.info.origin.orientation.w = 1.0;
  grid.data.assign(data.size(), -1);

  const bool trinary = (mode != "cartographer" && mode != "ros");
  for (int y = 0; y < h; ++y)
  {
    const size_t src_row = flip_vertical ? static_cast<size_t>(h - 1 - y)
                                         : static_cast<size_t>(y);
    const uint8_t * src = data.data() + src_row * static_cast<size_t>(w);
    int8_t * dst = grid.data.data() + static_cast<size_t>(y) * static_cast<size_t>(w);
    for (int x = 0; x < w; ++x)
    {
      const int v = src[x];
      if (trinary)
      {
        double occ = (255.0 - static_cast<double>(v)) / 255.0;
        if (meta.negate) { occ = 1.0 - occ; }
        if (occ >= meta.occupied_thresh) { dst[x] = 100; }
        else if (occ <= meta.free_thresh) { dst[x] = 0; }
        else { dst[x] = -1; }
      }
      else if (mode == "cartographer")
      {
        if (v < 128) { dst[x] = 100; }
        else if (v >= 240) { dst[x] = 0; }
        else { dst[x] = -1; }
      }
      else  // "ros"
      {
        if (v == 255) { dst[x] = 100; }
        else if (v == 0) { dst[x] = 0; }
        else { dst[x] = -1; }
      }
    }
  }
  return true;
}

bool read_file(const std::string & path, std::string & out)
{
  std::ifstream f(path);
  if (!f) { return false; }
  std::ostringstream ss;
  ss << f.rdbuf();
  out = ss.str();
  return !out.empty();
}

// ra/rb 是 rpy 角，转成四元数（URDF 固定的 ZYX 顺序）
void rpy_to_quaternion(double roll, double pitch, double yaw,
  double & qx, double & qy, double & qz, double & qw)
{
  const double cr = std::cos(roll * 0.5), sr = std::sin(roll * 0.5);
  const double cp = std::cos(pitch * 0.5), sp = std::sin(pitch * 0.5);
  const double cy = std::cos(yaw * 0.5), sy = std::sin(yaw * 0.5);
  qx = sr * cp * cy - cr * sp * sy;
  qy = cr * sp * cy + sr * cp * sy;
  qz = cr * cp * sy - sr * sp * cy;
  qw = cr * cp * cy + sr * sp * sy;
}

// out = a * b，四元数顺序均为 (x, y, z, w)
void quaternion_multiply(const double a[4], const double b[4], double out[4])
{
  out[0] = a[3] * b[0] + a[0] * b[3] + a[1] * b[2] - a[2] * b[1];
  out[1] = a[3] * b[1] - a[0] * b[2] + a[1] * b[3] + a[2] * b[0];
  out[2] = a[3] * b[2] + a[0] * b[1] - a[1] * b[0] + a[2] * b[3];
  out[3] = a[3] * b[3] - a[0] * b[0] - a[1] * b[1] - a[2] * b[2];
}

// 一个待发布的关节变换（parent -> child 固定偏移 + 可选绕轴转动）
struct JointTransform
{
  std::string parent;
  std::string child;
  double x = 0.0, y = 0.0, z = 0.0;
  double qw = 1.0, qx = 0.0, qy = 0.0, qz = 0.0;   // origin 的固定旋转
  bool is_wheel = false;                            // 连续转动关节（轮子）
  double axis_x = 0.0, axis_y = 0.0, axis_z = 1.0;  // 转动轴
  double angle = 0.0;                               // 当前转动角
};

// 从 URDF 里解析所有关节，root 返回从未作为 child 出现的那个 link。
// 这样 TF 永远和机器人描述一致，不会出现"模型只画出一个盒子"的情况。
bool parse_urdf_joints(const std::string & urdf,
  std::vector<JointTransform> & joints, std::string & root)
{
  tinyxml2::XMLDocument doc;
  if (doc.Parse(urdf.c_str()) != tinyxml2::XML_SUCCESS) { return false; }
  const tinyxml2::XMLElement * robot = doc.FirstChildElement("robot");
  if (!robot) { return false; }

  std::vector<std::string> child_links;
  for (const tinyxml2::XMLElement * j = robot->FirstChildElement("joint");
    j != nullptr; j = j->NextSiblingElement("joint"))
  {
    const char * type = j->Attribute("type");
    if (type && (std::string(type) == "floating" || std::string(type) == "planar")) { continue; }
    const tinyxml2::XMLElement * parent = j->FirstChildElement("parent");
    const tinyxml2::XMLElement * child = j->FirstChildElement("child");
    if (!parent || !child) { continue; }
    const char * pname = parent->Attribute("link");
    const char * cname = child->Attribute("link");
    if (!pname || !cname) { continue; }

    JointTransform jt;
    jt.parent = pname;
    jt.child = cname;
    if (const tinyxml2::XMLElement * origin = j->FirstChildElement("origin"))
    {
      // URDF 的 origin 用的是两个字符串属性：xyz="x y z" 与 rpy="r p y"。
      // 之前按 x=/y=/z=/roll= 分开读，结果所有关节偏移都取默认值 0，
      // 轮子/雷达/相机全塌缩到 base_link 原点、被底盘包住，
      // 于是 RViz 里只看得到一个长方体。这里两种写法都兼容。
      double roll = 0.0, pitch = 0.0, yaw = 0.0;
      if (const char * xyz = origin->Attribute("xyz"))
      {
        std::istringstream s(xyz);
        s >> jt.x >> jt.y >> jt.z;
      }
      else
      {
        origin->QueryDoubleAttribute("x", &jt.x);
        origin->QueryDoubleAttribute("y", &jt.y);
        origin->QueryDoubleAttribute("z", &jt.z);
      }
      if (const char * rpy = origin->Attribute("rpy"))
      {
        std::istringstream s(rpy);
        s >> roll >> pitch >> yaw;
      }
      else
      {
        origin->QueryDoubleAttribute("roll", &roll);
        origin->QueryDoubleAttribute("pitch", &pitch);
        origin->QueryDoubleAttribute("yaw", &yaw);
      }
      rpy_to_quaternion(roll, pitch, yaw, jt.qx, jt.qy, jt.qz, jt.qw);
    }
    if (const tinyxml2::XMLElement * axis = j->FirstChildElement("axis"))
    {
      axis->QueryDoubleAttribute("x", &jt.axis_x);
      axis->QueryDoubleAttribute("y", &jt.axis_y);
      axis->QueryDoubleAttribute("z", &jt.axis_z);
    }
    // 连续关节且子 link 名字里带 wheel → 当成轮子做滚动动画
    if (type && std::string(type) == "continuous" &&
      std::string(cname).find("wheel") != std::string::npos)
    {
      jt.is_wheel = true;
    }
    joints.push_back(jt);
    child_links.push_back(jt.child);
  }

  // root = 所有 link 里没做过 child 的那个
  for (const tinyxml2::XMLElement * l = robot->FirstChildElement("link");
    l != nullptr; l = l->NextSiblingElement("link"))
  {
    const char * name = l->Attribute("name");
    if (!name) { continue; }
    bool is_child = false;
    for (const auto & c : child_links) { if (c == name) { is_child = true; break; } }
    if (!is_child) { root = name; break; }
  }
  return !joints.empty() && !root.empty();
}
}  // namespace

class VirtualRefereeNode : public rclcpp::Node
{
public:
  VirtualRefereeNode() : Node("robot_status_relay")
  {
    // ---------------- 虚拟裁判转发 ----------------
    const std::string input_topic = this->declare_parameter<std::string>("input_topic", "/zhuanfa");
    const std::string output_topic =
      this->declare_parameter<std::string>("output_topic", "/sentry/robot_status");
    subscription_ = this->create_subscription<rm_decision_interfaces::msg::RobotStatus>(
      input_topic, 10, std::bind(&VirtualRefereeNode::statusCallback, this, std::placeholders::_1));
    status_publisher_ =
      this->create_publisher<rm_decision_interfaces::msg::RobotStatus>(output_topic, 10);

    // ---------------- 虚拟机器人世界 ----------------
    odom_publisher_ = this->create_publisher<nav_msgs::msg::Odometry>("/Odometry", 10);
    auto latched_qos = rclcpp::QoS(1).transient_local();
    map_publisher_ = this->create_publisher<nav_msgs::msg::OccupancyGrid>("/map", latched_qos);
    desc_publisher_ = this->create_publisher<std_msgs::msg::String>("/robot_description", latched_qos);
    // 避障可视化：把 /map 膨胀后发到 /inflated_map（只给 RViz 看，不参与导航决策）
    inflate_publisher_ =
      this->create_publisher<nav_msgs::msg::OccupancyGrid>("/inflated_map", latched_qos);
    // /tf 必须是 tf2_msgs/TFMessage，用单个 TransformStamped 发是收不到的
    tf_publisher_ = this->create_publisher<tf2_msgs::msg::TFMessage>("/tf", 100);

    // ---------------- 参数 ----------------
    // 虚拟机器人的初始位姿（map 坐标系里的出生点）。
    // virtual_z 是 base_footprint 离地高度，URDF 里 base_link 又比它高 0.14，
    // 所以这里保持 0.0，车才会正好"站"在地面上。
    this->declare_parameter<double>("virtual_x", 0.0);
    this->declare_parameter<double>("virtual_y", 0.0);
    this->declare_parameter<double>("virtual_z", 0.0);
    this->declare_parameter<double>("virtual_yaw", 0.0);
    this->declare_parameter<bool>("publish_joint_tf", true);
    this->declare_parameter<double>("wheel_radius", 0.07);
    this->declare_parameter<std::string>("map_yaml_path",
      "src/rm_nav_bringup/map/2000.yaml");
    this->declare_parameter<std::string>("urdf_path",
      "src/my_car/urdf/sentry.urdf");
    // 地图灰度语义：trinary=map_server 语义（RMUL.yaml 用这个），
    //              cartographer=白是空地，ros=白是占据
    this->declare_parameter<std::string>("map_mode", "trinary");
    // PGM 第一行是最上面一行，OccupancyGrid 第 0 行是最下面一行，需要翻转
    this->declare_parameter<bool>("flip_vertical", true);
    // 避障可视化：把 /map 膨胀后发到 /inflated_map 用的膨胀半径(m)
    this->declare_parameter<double>("inflation_radius", 0.15);
    // 发布标准的 map->odom->base 链（Nav2 需要）
    this->declare_parameter<std::string>("odom_frame", "odom");

    // ---------------- 虚拟机器人初始状态 ----------------
    vx_ = this->get_parameter("virtual_x").as_double();
    vy_ = this->get_parameter("virtual_y").as_double();
    vz_ = this->get_parameter("virtual_z").as_double();
    yaw_ = this->get_parameter("virtual_yaw").as_double();
    wheel_radius_ = std::max(0.01, this->get_parameter("wheel_radius").as_double());

    // 初始化默认的 RobotStatus 消息（在收到 caipan 数据前先占位）
    current_message_.robot_id = 0;
    current_message_.current_hp = 0;
    current_message_.game_process = 1;
    current_message_.self_aim = 0;
    current_message_.aim_x = 0.0;
    current_message_.aim_y = 0.0;

    loadMapAndRobotDescription();

    // ---------------- 导航底盘：把 Nav2 的 /cmd_vel 积分成位姿（闭环） ----------------
    cmd_vel_sub_ = this->create_subscription<geometry_msgs::msg::Twist>(
      "/cmd_vel", 10, std::bind(&VirtualRefereeNode::cmdVelCallback, this, std::placeholders::_1));

    // ---------------- 主循环 10 Hz ----------------
    timer_ = this->create_wall_timer(std::chrono::milliseconds(100),
      std::bind(&VirtualRefereeNode::tick, this));
  }

private:
  // ------------------------------------------------------------------
  // 加载地图与 URDF
  // ------------------------------------------------------------------
  void loadMapAndRobotDescription()
  {
    MapMeta meta;
    const std::string yaml_path = this->get_parameter("map_yaml_path").as_string();
    const std::string mode = this->get_parameter("map_mode").as_string();
    const bool flip = this->get_parameter("flip_vertical").as_bool();

    if (parse_map_yaml(yaml_path, meta) &&
      load_pgm_to_grid(meta, "map", mode, flip, map_msg_))
    {
      map_msg_.header.stamp = this->now();
      RCLCPP_INFO(this->get_logger(),
        "Map loaded: %s (%ux%u, res=%.3f, origin=[%.2f, %.2f, %.2f], mode=%s, flip=%s)",
        meta.image_path.c_str(), map_msg_.info.width, map_msg_.info.height,
        meta.resolution, meta.origin_x, meta.origin_y, meta.origin_z,
        mode.c_str(), flip ? "true" : "false");
    }
    else
    {
      RCLCPP_WARN(this->get_logger(), "Failed to load map from %s, /map will be empty",
        yaml_path.c_str());
    }

    buildInflatedMap();

    const std::string urdf_path = this->get_parameter("urdf_path").as_string();
    if (read_file(urdf_path, robot_description_))
    {
      RCLCPP_INFO(this->get_logger(), "URDF loaded: %s (%zu bytes)",
        urdf_path.c_str(), robot_description_.size());
      if (parse_urdf_joints(robot_description_, joint_tfs_, root_link_))
      {
        std::string names;
        for (const auto & j : joint_tfs_) { names += " " + j.child; }
        RCLCPP_INFO(this->get_logger(), "TF joints parsed: root=%s, %zu joints ->%s",
          root_link_.c_str(), joint_tfs_.size(), names.c_str());
      }
      else
      {
        RCLCPP_WARN(this->get_logger(),
          "Failed to parse joints from URDF, TF will only have the base link");
      }
    }
    else
    {
      RCLCPP_WARN(this->get_logger(), "Failed to load URDF from %s, RobotModel will be empty",
        urdf_path.c_str());
    }
  }

  // ------------------------------------------------------------------
  // 避障可视化：把 /map 占据格按 inflation_radius 膨胀后发到 /inflated_map
  // （只给 RViz2 看，障碍本体=100、膨胀区=55、空地=0；不参与导航/决策）
  // ------------------------------------------------------------------
  void buildInflatedMap()
  {
    inflated_msg_ = nav_msgs::msg::OccupancyGrid();
    if (map_msg_.data.empty()) { return; }
    const int w = static_cast<int>(map_msg_.info.width);
    const int h = static_cast<int>(map_msg_.info.height);
    const double res = map_msg_.info.resolution > 0.0 ? map_msg_.info.resolution : 0.05;
    const double infl = std::max(0.0, this->get_parameter("inflation_radius").as_double());
    const int R = static_cast<int>(std::ceil(infl / res));
    inflated_msg_.header.frame_id = "map";
    inflated_msg_.info = map_msg_.info;
    inflated_msg_.data.assign(static_cast<size_t>(w) * h, 0);
    int occ = 0;
    for (int y = 0; y < h; ++y)
    {
      for (int x = 0; x < w; ++x)
      {
        if (map_msg_.data[static_cast<size_t>(y) * w + x] < 65) { continue; }
        ++occ;
        inflated_msg_.data[static_cast<size_t>(y) * w + x] = 100;
      }
    }
    for (int y = 0; y < h; ++y)
    {
      for (int x = 0; x < w; ++x)
      {
        if (inflated_msg_.data[static_cast<size_t>(y) * w + x] != 100) { continue; }
        for (int dy = -R; dy <= R; ++dy)
        {
          for (int dx = -R; dx <= R; ++dx)
          {
            if (dx * dx + dy * dy > R * R) { continue; }
            const int nx = x + dx, ny = y + dy;
            if (nx < 0 || ny < 0 || nx >= w || ny >= h) { continue; }
            const size_t ni = static_cast<size_t>(ny) * w + nx;
            if (inflated_msg_.data[ni] < 55) { inflated_msg_.data[ni] = 55; }
          }
        }
      }
    }
    RCLCPP_INFO(this->get_logger(),
      "膨胀地图已生成: %dx%d, 障碍 %d 格, 膨胀半径 %.2f m (%d 格)",
      w, h, occ, infl, R);
  }

  // ------------------------------------------------------------------
  // 10 Hz 主循环
  // ------------------------------------------------------------------
  void tick()
  {
    const rclcpp::Time now = this->now();
    double dt = 0.1;
    if (last_tick_.nanoseconds() > 0)
    {
      dt = (now - last_tick_).seconds();
      if (dt <= 0.0 || dt > 1.0) { dt = 0.1; }  // 首帧或卡顿，退回标称周期
    }
    last_tick_ = now;

    updateMotion(dt);
    publishOdom(now);
    publishTf(now);
    publishStatus();

    // robot_description / map 用 transient_local，但每 5 秒重发一次，
    // 保证后启动的 rviz2 一定能收到
    if (++latched_tick_ >= 50)
    {
      latched_tick_ = 0;
      if (!map_msg_.data.empty())
      {
        map_msg_.header.stamp = now;
        map_publisher_->publish(map_msg_);
      }
      if (!inflated_msg_.data.empty())
      {
        inflated_msg_.header.stamp = now;
        inflate_publisher_->publish(inflated_msg_);
      }
      if (!robot_description_.empty())
      {
        std_msgs::msg::String s;
        s.data = robot_description_;
        desc_publisher_->publish(s);
      }
    }
  }

  // 虚拟底盘运动：把 Nav2 的 /cmd_vel 积分成位姿（车体坐标系速度 -> map 坐标系位移）
  void updateMotion(double dt)
  {
    const double step_x = vx_cmd_ * dt;
    const double step_y = vy_cmd_ * dt;
    vx_ += step_x * std::cos(yaw_) - step_y * std::sin(yaw_);
    vy_ += step_x * std::sin(yaw_) + step_y * std::cos(yaw_);
    yaw_ += wz_cmd_ * dt;
    wheel_angle_ += std::hypot(step_x, step_y) / wheel_radius_;
    this->set_parameter(rclcpp::Parameter("virtual_x", vx_));
    this->set_parameter(rclcpp::Parameter("virtual_y", vy_));
    this->set_parameter(rclcpp::Parameter("virtual_yaw", yaw_));
    for (auto & j : joint_tfs_)
    {
      if (j.is_wheel) { j.angle = wheel_angle_; }
    }
    RCLCPP_INFO_THROTTLE(this->get_logger(), *this->get_clock(), 2000,
      "cmd_vel drive: pos=(%.2f, %.2f) yaw=%.2f cmd=(%.2f, %.2f, %.2f)",
      vx_, vy_, yaw_, vx_cmd_, vy_cmd_, wz_cmd_);
  }

  void publishOdom(const rclcpp::Time & now)
  {
    nav_msgs::msg::Odometry odom;
    odom.header.stamp = now;
    odom.header.frame_id = this->get_parameter("odom_frame").as_string();
    odom.child_frame_id = "base_footprint";
    odom.pose.pose.position.x = vx_;
    odom.pose.pose.position.y = vy_;
    odom.pose.pose.position.z = vz_;
    const double half = yaw_ * 0.5;
    odom.pose.pose.orientation.x = 0.0;
    odom.pose.pose.orientation.y = 0.0;
    odom.pose.pose.orientation.z = std::sin(half);
    odom.pose.pose.orientation.w = std::cos(half);
    odom_publisher_->publish(odom);
  }

  void publishTf(const rclcpp::Time & now)
  {
    tf2_msgs::msg::TFMessage msg;
    // 收集到一条 TFMessage 里一起发，/tf 的话题类型必须是 tf2_msgs/TFMessage
    auto add_tf = [&msg, &now](const std::string & parent, const std::string & child,
        double x, double y, double z, double qw, double qx, double qy, double qz) {
        geometry_msgs::msg::TransformStamped t;
        t.header.stamp = now;
        t.header.frame_id = parent;
        t.child_frame_id = child;
        t.transform.translation.x = x;
        t.transform.translation.y = y;
        t.transform.translation.z = z;
        t.transform.rotation.w = qw;
        t.transform.rotation.x = qx;
        t.transform.rotation.y = qy;
        t.transform.rotation.z = qz;
        msg.transforms.push_back(t);
      };

    const double half = yaw_ * 0.5;
    const std::string root = root_link_.empty() ? std::string("base_footprint") : root_link_;
    // 标准 TF 树：map -> odom（虚拟车无漂移，这里取单位变换）-> base
    const std::string odom_frame = this->get_parameter("odom_frame").as_string();
    add_tf("map", odom_frame, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0);
    add_tf(odom_frame, root, vx_, vy_, vz_, std::cos(half), 0.0, 0.0, std::sin(half));

    if (this->get_parameter("publish_joint_tf").as_bool())
    {
      for (const auto & j : joint_tfs_)
      {
        double qx = j.qx, qy = j.qy, qz = j.qz, qw = j.qw;
        if (j.is_wheel && std::abs(j.angle) > 1e-6)
        {
          const double h = j.angle * 0.5;
          const double s = std::sin(h);
          const double rot[4] = {j.axis_x * s, j.axis_y * s, j.axis_z * s, std::cos(h)};
          const double q0[4] = {j.qx, j.qy, j.qz, j.qw};
          double out[4];
          quaternion_multiply(q0, rot, out);
          qx = out[0]; qy = out[1]; qz = out[2]; qw = out[3];
        }
        add_tf(j.parent, j.child, j.x, j.y, j.z, qw, qx, qy, qz);
      }
    }
    tf_publisher_->publish(msg);
  }

  void publishStatus()
  {
    if (!status_publisher_) { return; }
    status_publisher_->publish(current_message_);
    RCLCPP_INFO_THROTTLE(this->get_logger(), *this->get_clock(), 5000,
      "Publishing RobotStatus to %s", status_publisher_->get_topic_name());
  }

  // ------------------------------------------------------------------
  // 回调
  // ------------------------------------------------------------------
  void statusCallback(const std::shared_ptr<rm_decision_interfaces::msg::RobotStatus> msg)
  {
    // 更新当前存储的消息为最新的接收到的消息
    current_message_ = *msg;
    RCLCPP_INFO_THROTTLE(this->get_logger(), *this->get_clock(), 5000,
      "Received new RobotStatus message and updated the stored data");
  }

  void cmdVelCallback(const geometry_msgs::msg::Twist::SharedPtr msg)
  {
    vx_cmd_ = msg->linear.x;
    vy_cmd_ = msg->linear.y;
    wz_cmd_ = msg->angular.z;
  }

  // ---------------- 订阅者 ----------------
  rclcpp::Subscription<rm_decision_interfaces::msg::RobotStatus>::SharedPtr subscription_;
  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_sub_;

  // ---------------- 发布者 ----------------
  rclcpp::Publisher<rm_decision_interfaces::msg::RobotStatus>::SharedPtr status_publisher_;
  rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr odom_publisher_;
  rclcpp::Publisher<nav_msgs::msg::OccupancyGrid>::SharedPtr map_publisher_;
  rclcpp::Publisher<nav_msgs::msg::OccupancyGrid>::SharedPtr inflate_publisher_;
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr desc_publisher_;
  rclcpp::Publisher<tf2_msgs::msg::TFMessage>::SharedPtr tf_publisher_;

  // Nav2 /cmd_vel 指令
  double vx_cmd_ = 0.0;
  double vy_cmd_ = 0.0;
  double wz_cmd_ = 0.0;

  // ---------------- 状态 ----------------
  rclcpp::TimerBase::SharedPtr timer_;
  rm_decision_interfaces::msg::RobotStatus current_message_;
  nav_msgs::msg::OccupancyGrid map_msg_;
  nav_msgs::msg::OccupancyGrid inflated_msg_;
  std::string robot_description_;
  std::vector<JointTransform> joint_tfs_;
  std::string root_link_;

  double vx_ = 0.0, vy_ = 0.0, vz_ = 0.06, yaw_ = 0.0;
  double wheel_angle_ = 0.0;
  double wheel_radius_ = 0.07;
  rclcpp::Time last_tick_{0, 0, RCL_ROS_TIME};
  int latched_tick_ = 0;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<VirtualRefereeNode>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
// ---------------------------------------------------------------------------
// 启动示例：
//   ros2 run zhuanfa zhuanfa_node
//   ros2 run zhuanfa zhuanfa_node --ros-args -p virtual_x:=4.0 -p virtual_y:=-3.0
//   ros2 run caipan caipan_node --ros-args -p game_process:=4 -p self_aim:=0
//     -p current_hp:=500 -p bullets_fired:=700
// ---------------------------------------------------------------------------
