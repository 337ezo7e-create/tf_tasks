#include "rclcpp/rclcpp.hpp"
#include "tf2_ros/buffer.hpp"
#include "tf2_ros/transform_listener.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"

class PosePublisher : public rclcpp::Node
{
public:
    PosePublisher() : Node("pose_publisher")
    {

        tf_buffer = std::make_shared<tf2_ros::Buffer>(this->get_clock());
        tf_listener = std::make_shared<tf2_ros::TransformListener>(*tf_buffer);
        pub_ = this->create_publisher<geometry_msgs::msg::PoseStamped>("/end_effector_pose", 10);

        timer = this->create_wall_timer(std::chrono::milliseconds(100), std::bind(&PosePublisher::cb_pose_pub, this));
    }

private:
    std::shared_ptr<tf2_ros::Buffer> tf_buffer;
    std::shared_ptr<tf2_ros::TransformListener> tf_listener;
    rclcpp::TimerBase::SharedPtr timer;
    rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr pub_;

    void cb_pose_pub()
    {
        try
        {

            auto tf = tf_buffer->lookupTransform("base_link", "end_effector", tf2::TimePointZero);

            geometry_msgs::msg::PoseStamped end_effector;
            end_effector.header = tf.header;
            end_effector.pose.position.x = tf.transform.translation.x;
            end_effector.pose.position.y = tf.transform.translation.y;
            end_effector.pose.position.z = tf.transform.translation.z;

            end_effector.pose.orientation.x = tf.transform.rotation.x;
            end_effector.pose.orientation.y = tf.transform.rotation.y;
            end_effector.pose.orientation.z = tf.transform.rotation.z;
            end_effector.pose.orientation.w = tf.transform.rotation.w;

            pub_->publish(end_effector);
        }
        catch (tf2::TransformException &e)
        {
            RCLCPP_WARN(rclcpp::get_logger("pose_publisher"), "tf err: %s", e.what());
        }
    }
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<PosePublisher>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}