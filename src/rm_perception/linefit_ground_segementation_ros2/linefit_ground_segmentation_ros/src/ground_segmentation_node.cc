#include <memory>
#include <geometry_msgs/msg/transform_stamped.hpp>
#include <pcl/common/transforms.h>
#include <pcl_conversions/pcl_conversions.h>
#include <pcl/point_cloud.h>
#include <rclcpp/qos.hpp>
#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/point_cloud2.hpp>
#include <tf2_ros/buffer.h>
#include <tf2_ros/transform_listener.h>
#include "ground_segmentation/ground_segmentation.h"

class SegmentationNode : public rclcpp::Node {
public:
  SegmentationNode(const rclcpp::NodeOptions &node_options);
  void scanCallback(const sensor_msgs::msg::PointCloud2::SharedPtr msg);

  // 新增过滤方法开关
  enum FilterMode {
    NO_FILTER,       // 0-无过滤
    FILTER_OBSTACLE, // 1-仅过滤障碍物
    FILTER_GROUND,   // 2-仅过滤地面
    FILTER_BOTH      // 3-同时过滤
  };

  rclcpp::Publisher<sensor_msgs::msg::PointCloud2>::SharedPtr ground_pub_;
  rclcpp::Publisher<sensor_msgs::msg::PointCloud2>::SharedPtr obstacle_pub_;
  std::shared_ptr<tf2_ros::Buffer> tf_buffer_;
  std::shared_ptr<tf2_ros::TransformListener> tf_listener_;
  rclcpp::Subscription<sensor_msgs::msg::PointCloud2>::SharedPtr cloud_sub_;
  GroundSegmentationParams params_;
  std::shared_ptr<GroundSegmentation> segmenter_;
  std::string gravity_aligned_frame_;
  
  // 新增参数
  double body_radius_;
  double min_height_;
  double max_height_;
  FilterMode filter_mode_;
};

SegmentationNode::SegmentationNode(const rclcpp::NodeOptions &node_options)
    : Node("ground_segmentation", node_options) {
  gravity_aligned_frame_ = this->declare_parameter("gravity_aligned_frame", "gravity_aligned");

  // 新增参数声明
  body_radius_ = this->declare_parameter("body_radius", 0.3);
  min_height_ = this->declare_parameter("min_height", -0.2);
  max_height_ = this->declare_parameter("max_height", 2.0);
  filter_mode_ = static_cast<FilterMode>(this->declare_parameter("filter_mode", 0));

  // 原参数配置保持不变
  params_.visualize = this->declare_parameter("visualize", params_.visualize);
  params_.n_bins = this->declare_parameter("n_bins", params_.n_bins);
  params_.n_segments = this->declare_parameter("n_segments", params_.n_segments);
  params_.max_dist_to_line = this->declare_parameter("max_dist_to_line", params_.max_dist_to_line);
  params_.max_slope = this->declare_parameter("max_slope", params_.max_slope);
  params_.min_slope = this->declare_parameter("min_slope", params_.min_slope);
  params_.long_threshold = this->declare_parameter("long_threshold", params_.long_threshold);
  params_.max_long_height = this->declare_parameter("max_long_height", params_.max_long_height);
  params_.max_start_height = this->declare_parameter("max_start_height", params_.max_start_height);
  params_.sensor_height = this->declare_parameter("sensor_height", params_.sensor_height);
  params_.line_search_angle = this->declare_parameter("line_search_angle", params_.line_search_angle);
  params_.n_threads = this->declare_parameter("n_threads", params_.n_threads);

  // 平方参数处理
  double r_min, r_max, max_fit_error;
  if (this->get_parameter("r_min", r_min)) {
    params_.r_min_square = r_min * r_min;
  }
  if (this->get_parameter("r_max", r_max)) {
    params_.r_max_square = r_max * r_max;
  }
  if (this->get_parameter("max_fit_error", max_fit_error)) {
    params_.max_error_square = max_fit_error * max_fit_error;
  }

  segmenter_ = std::make_shared<GroundSegmentation>(params_);

  // 保持原话题配置
  std::string ground_topic = this->declare_parameter("ground_output_topic", "ground_cloud");
  std::string obstacle_topic = this->declare_parameter("obstacle_output_topic", "obstacle_cloud");
  std::string input_topic = this->declare_parameter("input_topic", "input_cloud");

  cloud_sub_ = this->create_subscription<sensor_msgs::msg::PointCloud2>(
      input_topic, rclcpp::SensorDataQoS(),
      std::bind(&SegmentationNode::scanCallback, this, std::placeholders::_1));
  ground_pub_ = this->create_publisher<sensor_msgs::msg::PointCloud2>(
      ground_topic, rclcpp::SensorDataQoS());
  obstacle_pub_ = this->create_publisher<sensor_msgs::msg::PointCloud2>(
      obstacle_topic, rclcpp::SensorDataQoS());

  tf_buffer_ = std::make_shared<tf2_ros::Buffer>(this->get_clock());
  tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);
  RCLCPP_INFO(this->get_logger(), "Segmentation node initialized");
}

// 通用过滤函数
pcl::PointCloud<pcl::PointXYZ> filterCloud(const pcl::PointCloud<pcl::PointXYZ>& input,
                                          double radius, double min_z, double max_z) {
  pcl::PointCloud<pcl::PointXYZ> output;
  for (const auto& p : input) {
    const double horizontal_dist = std::hypot(p.x, p.y);
    if (horizontal_dist > radius && p.z >= min_z && p.z <= max_z) {
      output.push_back(p);
    }
  }
  return output;
}

void SegmentationNode::scanCallback(const sensor_msgs::msg::PointCloud2::SharedPtr msg) {
  // 保持原处理流程
  pcl::PointCloud<pcl::PointXYZ> cloud;
  pcl::fromROSMsg(*msg, cloud);
  
  // 坐标变换处理
  pcl::PointCloud<pcl::PointXYZ> cloud_transformed;
  bool is_original_pc = true;
  
  if (!gravity_aligned_frame_.empty()) {
    geometry_msgs::msg::TransformStamped tf_stamped;
    try {
      tf_stamped = tf_buffer_->lookupTransform(
          gravity_aligned_frame_, msg->header.frame_id, msg->header.stamp);
      Eigen::Affine3d tf;
      tf.rotate(Eigen::Quaterniond(
          tf_stamped.transform.rotation.w,
          tf_stamped.transform.rotation.x,
          tf_stamped.transform.rotation.y,
          tf_stamped.transform.rotation.z));
      pcl::transformPointCloud(cloud, cloud_transformed, tf);
      is_original_pc = false;
    } catch (tf2::TransformException &ex) {
      RCLCPP_WARN(this->get_logger(), "Transform failed: %s", ex.what());
    }
  }

  const auto& cloud_proc = is_original_pc ? cloud : cloud_transformed;

  // 执行地面分割
  std::vector<int> labels;
  segmenter_->segment(cloud_proc, &labels);

  // 分割结果
  pcl::PointCloud<pcl::PointXYZ> ground_cloud, obstacle_cloud;
  for (size_t i = 0; i < cloud.size(); ++i) {
    if (labels[i] == 1) ground_cloud.push_back(cloud[i]);
    else obstacle_cloud.push_back(cloud[i]);
  }

  // 根据模式进行过滤
  switch(filter_mode_) {
    case FILTER_OBSTACLE:
      obstacle_cloud = filterCloud(obstacle_cloud, body_radius_, min_height_, max_height_);
      break;
    case FILTER_GROUND:
      ground_cloud = filterCloud(ground_cloud, body_radius_, min_height_, max_height_);
      break;
    case FILTER_BOTH:
      ground_cloud = filterCloud(ground_cloud, body_radius_, min_height_, max_height_);
      obstacle_cloud = filterCloud(obstacle_cloud, body_radius_, min_height_, max_height_);
      break;
    case NO_FILTER:
    default: break;
  }

  // 发布结果
  auto publish_cloud = [&](const auto& cloud, auto& publisher) {
    sensor_msgs::msg::PointCloud2 output;
    pcl::toROSMsg(cloud, output);
    output.header = msg->header;
    publisher->publish(output);
  };

  publish_cloud(ground_cloud, ground_pub_);
  publish_cloud(obstacle_cloud, obstacle_pub_);
}

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<SegmentationNode>(rclcpp::NodeOptions()));
  rclcpp::shutdown();
  return 0;
}