// Loads the built plugin the way `uri interface` does (dlopen + dlsym) and
// checks its loader contract. Needs no TriOrb hardware.
#include <robot_interface/RobotDriverTemplate.h>
#include <robot_interface/driver/GripperInfo.h>

#include <gtest/gtest.h>

#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

#include <dlfcn.h>

#ifndef TRIORB_DRIVER_PLUGIN_PATH
#  error "TRIORB_DRIVER_PLUGIN_PATH must be set to the built plugin (see tests/CMakeLists.txt)"
#endif

namespace
{

using PluginFn = void (*)(std::vector<std::string> &);
using CreateFn = robot_interface::RobotDriver * (*)(const std::string &,
                                                    const std::string &,
                                                    const uint16_t &,
                                                    const std::string &,
                                                    const std::vector<robot_interface::GripperInfo> &);
using DestroyFn = void (*)(robot_interface::RobotDriver *);
using AbiFn = unsigned int (*)();

class RobotDriverTriOrbPlugin : public ::testing::Test
{
protected:
  void SetUp() override
  {
    handle_ = ::dlopen(TRIORB_DRIVER_PLUGIN_PATH, RTLD_NOW | RTLD_LOCAL);
    ASSERT_NE(handle_, nullptr) << ::dlerror();
  }

  void TearDown() override
  {
    if(handle_)
    {
      ::dlclose(handle_);
    }
  }

  template<typename Fn>
  Fn symbol(const char * name)
  {
    return reinterpret_cast<Fn>(::dlsym(handle_, name));
  }

  // Creates the driver and destroys it again if create() did not throw.
  void createAndDestroy(const std::string & endpoint)
  {
    auto create = symbol<CreateFn>("create");
    auto destroy = symbol<DestroyFn>("destroy");
    ASSERT_NE(create, nullptr);
    ASSERT_NE(destroy, nullptr);

    const uint16_t port = 0;
    destroy(create("triorb", endpoint, port, "", {}));
  }

  void * handle_ = nullptr;
};

} // namespace

TEST_F(RobotDriverTriOrbPlugin, ExportsLoaderSymbols)
{
  for(const char * name : {"ROBOT_DRIVER_PLUGIN", "create", "destroy", ROBOT_DRIVER_ABI_SYMBOL})
  {
    EXPECT_NE(::dlsym(handle_, name), nullptr) << name;
  }
}

TEST_F(RobotDriverTriOrbPlugin, MatchesRobotInterfaceAbiVersion)
{
  auto abi = symbol<AbiFn>(ROBOT_DRIVER_ABI_SYMBOL);
  ASSERT_NE(abi, nullptr);

  EXPECT_EQ(abi(), static_cast<unsigned int>(ROBOT_DRIVER_ABI_VERSION));
}

TEST_F(RobotDriverTriOrbPlugin, ListsRobotDriverTriOrb)
{
  auto plugin = symbol<PluginFn>("ROBOT_DRIVER_PLUGIN");
  ASSERT_NE(plugin, nullptr);

  std::vector<std::string> classes;
  plugin(classes);

  EXPECT_NE(std::find(classes.begin(), classes.end(), "RobotDriverTriOrb"), classes.end());
}

TEST_F(RobotDriverTriOrbPlugin, CreateRejectsEmptyEndpoint)
{
  EXPECT_THROW(createAndDestroy(""), std::invalid_argument);
}

TEST_F(RobotDriverTriOrbPlugin, CreateFailsWhenDeviceIsMissing)
{
  EXPECT_THROW(createAndDestroy("/nonexistent/triorb"), std::runtime_error);
}
