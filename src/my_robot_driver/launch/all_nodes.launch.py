from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        # 发布者节点
        Node(
            package='my_robot_driver',
            executable='velocity_publisher',
            name='vel_pub',
            output='screen',
            parameters=[{'interval_ms': 200}],   # 如果有参数
        ),
        # 订阅者节点
        Node(
            package='my_robot_driver',
            executable='laser_subscriber',
            name='laser_sub',
            output='screen',
        ),
        # 服务端节点
        Node(
            package='cpp_service_example',
            executable='server',
            name='add_server',
            output='screen',
        ),
        # 可选：键盘遥控（新窗口）
        Node(
            package='teleop_twist_keyboard',
            executable='teleop_twist_keyboard',
            name='teleop',
            output='screen',
            prefix='xterm -e',   # 需要安装 xterm: sudo apt install xterm
        ),
    ])
