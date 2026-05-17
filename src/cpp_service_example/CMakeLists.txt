cmake_minimum_required(VERSION 3.8)
project(cpp_service_example)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(rosidl_default_generators REQUIRED)

# 生成服务接口
rosidl_generate_interfaces(${PROJECT_NAME}
  "srv/AddTwoInts.srv"
  DEPENDENCIES std_msgs   # 因为服务中使用了 int64 类型，依赖 std_msgs
)

# 服务端可执行文件
add_executable(server src/server.cpp)
ament_target_dependencies(server rclcpp)
# 链接生成的接口库
target_link_libraries(server ${PROJECT_NAME}__rosidl_typesupport_cpp)

# 客户端可执行文件
add_executable(client src/client.cpp)
ament_target_dependencies(client rclcpp)
target_link_libraries(client ${PROJECT_NAME}__rosidl_typesupport_cpp)

install(TARGETS server client
  DESTINATION lib/${PROJECT_NAME})

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  set(ament_cmake_copyright_FOUND TRUE)
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
