#include <memory>
#include <cmath>
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"

class LaserSubscriber : public rclcpp::Node
{
public:
  LaserSubscriber()
  : Node("laser_subscriber")
  {
    subscription_ = this->create_subscription<sensor_msgs::msg::LaserScan>(
      "/scan", 10, 
      std::bind(&LaserSubscriber::scan_callback, this, std::placeholders::_1));
  }

private:
  void scan_callback(const sensor_msgs::msg::LaserScan::SharedPtr msg)
  {
    // 计算正前方（0弧度）对应的索引
    int front_index = static_cast<int>((0.0 - msg->angle_min) / msg->angle_increment);
    
    // 边界保护
    if (front_index < 0) front_index = 0;
    if (front_index >= (int)msg->ranges.size()) front_index = msg->ranges.size() - 1;
    
    float distance = msg->ranges[front_index];
    
    // 过滤无效值（inf 或 nan）
    if (std::isfinite(distance)) {
      RCLCPP_INFO(this->get_logger(), "Front distance: %.3f m", distance);
    } else {
      RCLCPP_WARN(this->get_logger(), "Invalid laser reading");
    }
  }

  rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr subscription_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<LaserSubscriber>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
