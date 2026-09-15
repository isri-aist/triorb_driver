#include "CallMController.h"

#include <mc_rbdyn/RobotLoader.h>

CallMController::CallMController(mc_rbdyn::RobotModulePtr rm, double dt, const mc_rtc::Configuration & config)
: mc_control::MCController({rm, mc_rbdyn::RobotLoader::get_robot_module("TriOrb")}, dt)
{
  solver().addConstraintSet(contactConstraint);
  solver().addConstraintSet(kinematicsConstraint);
  solver().addTask(postureTask);
  solver().setContacts({{}});

  mc_rtc::log::success("CallMController init done ");
}

bool CallMController::run()
{
  return mc_control::MCController::run();
}

void CallMController::reset(const mc_control::ControllerResetData & reset_data)
{
  mc_control::MCController::reset(reset_data);

  robots().robot("ur5e").posW(sva::PTransformd(Eigen::Vector3d(0.0, 0.0, 0.6)));
  addContact({"triorb", "ur5e", "Base", "Base"});

  triorbPostureTask_ = std::make_shared<mc_tasks::PostureTask>(solver(), 1, 1, 1);
  solver().addTask(triorbPostureTask_);
}

CONTROLLER_CONSTRUCTOR("CallMController", CallMController)
