#include "rclcpp/rclcpp.hpp"
#include "cpp_service_example/srv/add_two_ints.hpp"

using std::placeholders::_1;
using std::placeholders::_2;

class AddTwoIntsServer : public rclcpp::Node
{
public:
  AddTwoIntsServer() : Node("add_two_ints_server")
  {
    service_ = this->create_service<cpp_service_example::srv::AddTwoInts>(
      "add_two_ints",
      std::bind(&AddTwoIntsServer::handle, this, _1, _2));
    RCLCPP_INFO(this->get_logger(), "Service ready.");
  }

private:
  void handle(
    const std::shared_ptr<cpp_service_example::srv::AddTwoInts::Request> request,
    std::shared_ptr<cpp_service_example::srv::AddTwoInts::Response> response)
  {
    response->sum = request->a + request->b;
    RCLCPP_INFO(this->get_logger(), "Request: %ld + %ld = %ld",
                request->a, request->b, response->sum);
  }

  rclcpp::Service<cpp_service_example::srv::AddTwoInts>::SharedPtr service_;
};

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<AddTwoIntsServer>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
