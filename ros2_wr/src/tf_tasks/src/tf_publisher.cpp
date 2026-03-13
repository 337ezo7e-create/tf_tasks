#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "tf2_ros/transform_broadcaster.hpp"

class TFPublisher : public rclcpp::Node
{
public:
    TFPublisher()
        : Node("tf_publisher")
    {

        tf_broadcaster_ =
            std::make_unique<tf2_ros::TransformBroadcaster>(*this);
        start_time_ = this->get_clock()->now();
        timer = this->create_wall_timer(
            std::chrono::milliseconds(20),
            std::bind(&TFPublisher::cb_tf_pub, this));
    }

private:
    void cb_tf_pub()
    {
        geometry_msgs::msg::TransformStamped t1, t2, t3, t4;

        double t = (this->get_clock()->now() - start_time_).seconds();
        double theta = M_PI / 4 * sin(2 * M_PI * 0.5 * t);

        t1.header.stamp = this->get_clock()->now();
        t1.header.frame_id = "world";
        t1.child_frame_id = "base_link";

        t1.transform.translation.x = 0.0;
        t1.transform.translation.y = 0.0;
        t1.transform.translation.z = 0.0;

        t1.transform.rotation.x = 0.0;
        t1.transform.rotation.y = 0.0;
        t1.transform.rotation.z = 0.0;
        t1.transform.rotation.w = 1.0;

        t2.header.stamp = this->get_clock()->now();
        t2.header.frame_id = "base_link";
        t2.child_frame_id = "link1";

        t2.transform.translation.x = 0.0;
        t2.transform.translation.y = 0.0;
        t2.transform.translation.z = 0.0;

        t2.transform.rotation.x = 0.0;
        t2.transform.rotation.y = 0.0;
        t2.transform.rotation.z = sin(theta / 2.0);
        t2.transform.rotation.w = cos(theta / 2.0);

        t3.header.stamp = this->get_clock()->now();
        t3.header.frame_id = "link1";
        t3.child_frame_id = "link2";

        t3.transform.translation.x = 0.3;
        t3.transform.translation.y = 0.0;
        t3.transform.translation.z = 0.0;

        t3.transform.rotation.x = 0.0;
        t3.transform.rotation.y = 0.0;
        t3.transform.rotation.z = 0.0;
        t3.transform.rotation.w = 1.0;

        t4.header.stamp = this->get_clock()->now();
        t4.header.frame_id = "link2";
        t4.child_frame_id = "end_effector";

        t4.transform.translation.x = 0.2;
        t4.transform.translation.y = 0.0;
        t4.transform.translation.z = 0.0;

        t4.transform.rotation.x = 0.0;
        t4.transform.rotation.y = 0.0;
        t4.transform.rotation.z = 0.0;

        t4.transform.rotation.w = 1.0;

        tf_broadcaster_->sendTransform({t1, t2, t3, t4});
    }

    rclcpp::TimerBase::SharedPtr timer;
    rclcpp::Time start_time_;
    std::shared_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<TFPublisher>());
    rclcpp::shutdown();
    return 0;
}