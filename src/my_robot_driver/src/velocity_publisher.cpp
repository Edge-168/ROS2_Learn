#include <chrono>
#include <functional>
#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"

using namespace std::chrono_literals;

class VelocityPublisher : public rclcpp::Node
{
public:
  VelocityPublisher()
  : Node("velocity_publisher")
  {
    // 创建发布者，话题名为 /cmd_vel，队列深度 10
    publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);
    // 定时器，每隔 100ms 调用一次回调函数
    timer_ = this->create_wall_timer(
      100ms, std::bind(&VelocityPublisher::publish_velocity, this));
  }

private:
  void publish_velocity()
  {
    auto message = geometry_msgs::msg::Twist();
    // 设置线速度（前进 0.2 m/s）和角速度（旋转 0.5 rad/s）
    message.linear.x = 0.2;
    message.angular.z = 0.5;
    
    publisher_->publish(message);
    
    // 打印日志，便于观察（可选）
    RCLCPP_INFO(this->get_logger(), "Published: linear.x=%.2f, angular.z=%.2f",
                message.linear.x, message.angular.z);
  }

  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<VelocityPublisher>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
