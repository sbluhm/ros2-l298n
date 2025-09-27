#include "example/utility_motors.hpp"

#include <netdb.h>
#include <sys/socket.h>
#include <chrono>
#include <cmath>
#include <cstring>
#include <iomanip>
#include <limits>
#include <memory>
#include <sstream>
#include <vector>

#include "hardware_interface/system_interface.hpp"
#include "hardware_interface/lexical_casts.hpp"
#include "hardware_interface/types/hardware_interface_type_values.hpp"
#include "rclcpp/rclcpp.hpp"

namespace example
{
hardware_interface::CallbackReturn UtilityMotorHardware::on_init(
  const hardware_interface::HardwareInfo & info)
{
  if (
    hardware_interface::SystemInterface::on_init(info) !=
    hardware_interface::CallbackReturn::SUCCESS)
  {
    return hardware_interface::CallbackReturn::ERROR;
  }

  const hardware_interface::ComponentInfo & joint = info_.joints[0];
  if (joint.command_interfaces.size() != 1)
  {
    RCLCPP_FATAL(
      get_logger(), "Joint '%s' has %zu command interfaces found. 1 expected.", joint.name.c_str(),
      joint.command_interfaces.size());
    return hardware_interface::CallbackReturn::ERROR;
  }

  if (joint.command_interfaces[0].name != hardware_interface::HW_IF_EFFORT)
  {
    RCLCPP_FATAL(
      get_logger(), "Joint '%s' have %s command interfaces found. '%s' expected.",
      joint.name.c_str(), joint.command_interfaces[0].name.c_str(),
      hardware_interface::HW_IF_EFFORT);
    return hardware_interface::CallbackReturn::ERROR;
  }

  return hardware_interface::CallbackReturn::SUCCESS;
}

hardware_interface::CallbackReturn UtilityMotorHardware::on_configure(
  const rclcpp_lifecycle::State & /*previous_state*/)
{
  RCLCPP_INFO(get_logger(), "Configuring ...please wait...");

  // reset values always when configuring hardware
  for (const auto & [name, descr] : joint_state_interfaces_)
  {
    set_state(name, 0.0);
  }
  for (const auto & [name, descr] : joint_command_interfaces_)
  {
    set_command(name, 0.0);
  }
  if (motor_driver_.connect() < 0)
  {
    return hardware_interface::CallbackReturn::ERROR;
  }

  return hardware_interface::CallbackReturn::SUCCESS;
}

hardware_interface::CallbackReturn UtilityMotorHardware::on_cleanup(
  const rclcpp_lifecycle::State & /*previous_state*/)
{
  RCLCPP_INFO(get_logger(), "Cleaning up ...please wait...");
  motor_driver_.disconnect();
  RCLCPP_INFO(get_logger(), "Successfully cleaned up!");

  return hardware_interface::CallbackReturn::SUCCESS;
}

hardware_interface::CallbackReturn UtilityMotorHardware::on_shutdown(
  const rclcpp_lifecycle::State & previous_state)
{
  return on_cleanup(previous_state);
}

hardware_interface::CallbackReturn UtilityMotorHardware::on_activate(
  const rclcpp_lifecycle::State & /*previous_state*/)
{
  // set some default values for joints
  for (const auto & [name, descr] : joint_command_interfaces_)
  {
    speed = 0.0;
    set_command(name, speed);
  }

  RCLCPP_INFO(get_logger(), "Successfully activated!");

  return hardware_interface::CallbackReturn::SUCCESS;
}

hardware_interface::CallbackReturn UtilityMotorHardware::on_deactivate(
  const rclcpp_lifecycle::State & /*previous_state*/)
{
  RCLCPP_INFO(get_logger(), "Deactivating ...please wait...");
  auto name = info_.joints[0].name + "/" + hardware_interface::HW_IF_EFFORT;
  speed = 0.0;
  set_command(name, speed);
  RCLCPP_INFO(get_logger(), "Successfully deactivated!");

  return hardware_interface::CallbackReturn::SUCCESS;
}

hardware_interface::return_type UtilityMotorHardware::read(
  const rclcpp::Time & /*time*/, const rclcpp::Duration & /*period*/)
{
  auto name = info_.joints[0].name + "/" + hardware_interface::HW_IF_EFFORT;
  set_state(name, speed);
  return hardware_interface::return_type::OK;
}

hardware_interface::return_type example::UtilityMotorHardware::write(
  const rclcpp::Time & /*time*/, const rclcpp::Duration & /*period*/)
{
  // START: This part here is for exemplary purposes - Please do not copy to your production code
  std::stringstream ss;
  std::ostringstream data;

  ss << "Writing..." << std::endl;
  ss << std::fixed << std::setprecision(2);

  auto name = info_.joints[0].name + "/" + hardware_interface::HW_IF_EFFORT;
  speed = get_command(name);

  ss << "Writing command: " << speed << std::endl;
  motor_driver_.set_motor_values(speed, 0.0);

  data << get_command(name);
  ss << "Sending data command: " << data.str() << std::endl;
  RCLCPP_INFO(get_logger(), ss.str().c_str());

  // Simulate sending commands to the hardware
  // END: This part here is for exemplary purposes - Please do not copy to your production code

  return hardware_interface::return_type::OK;
}

}  // namespace example

// Define the static instance pointer
l298n_Driver* l298n_Driver::instance_ = nullptr;

#include "pluginlib/class_list_macros.hpp"
PLUGINLIB_EXPORT_CLASS(
  example::UtilityMotorHardware, hardware_interface::SystemInterface)
