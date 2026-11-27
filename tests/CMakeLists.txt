find_package(GTest REQUIRED)
include(GoogleTest)

# Header-only position controller.
add_executable(test_PlanarPositionControl test_PlanarPositionControl.cpp)
target_include_directories(test_PlanarPositionControl
                           PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(test_PlanarPositionControl PRIVATE GTest::gtest_main)
gtest_discover_tests(test_PlanarPositionControl)

add_executable(test_RobotDriverTriOrb test_RobotDriverTriOrb.cpp)
target_link_libraries(
  test_RobotDriverTriOrb PRIVATE unified_robot_interface::robot_driver_api
                                 GTest::gtest_main ${CMAKE_DL_LIBS})
target_compile_definitions(
  test_RobotDriverTriOrb
  PRIVATE TRIORB_DRIVER_PLUGIN_PATH="$<TARGET_FILE:RobotDriverTriOrb>")
add_dependencies(test_RobotDriverTriOrb RobotDriverTriOrb)
gtest_discover_tests(test_RobotDriverTriOrb)
