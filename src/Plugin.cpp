#include <triorb_driver/RobotDriverTriOrb.h>

#include <cstdint>
#include <string>
#include <vector>

extern "C"
{

  void ROBOT_DRIVER_PLUGIN(std::vector<std::string> & classes)
  {
    classes.push_back("RobotDriverTriOrb");
  }

  robot_interface::RobotDriver * create(const std::string &, const std::string & endpoint, const uint16_t & port)
  {
    return new triorb_driver::RobotDriverTriOrb(endpoint, port);
  }

  void destroy(robot_interface::RobotDriver * driver)
  {
    delete driver;
  }
}
