# triorb_driver

`triorb_driver` provides an `robot_interface::RobotDriver` plugin for controlling a TriOrb omnidirectional mobile base through USB serial communication.

It implements the `robot_interface::RobotDriver` interface so it can be loaded by `robot_interface` at runtime as a shared library — no mc_rtc dependency required.

## Feature

- Serial communication through `/dev/triorb` (see [Docker](#docker) for the udev rule)
- Planar pose feedback: `[x, y, theta]`
- Planar velocity commands: `[vx, vy, wz]`
- Position control implemented through velocity commands
- Odometry-origin reset during startup
- Watchdog and zero-velocity shutdown

## Dependency

- [unified_robot_interface](https://github.com/isri-aist/unified_robot_interface)

## Installation

```sh
git clone https://github.com/isri-aist/triorb_driver.git
cd triorb_driver
mkdir build && cd build
cmake .. \
  -DCMAKE_PREFIX_PATH="/path/to/install;/opt/ros/${ROS_DISTRO}" \
  -DCMAKE_INSTALL_PREFIX=/path/to/install
cmake --build .
cmake --install .
```

The plugin is installed to `lib/robot_interface/libRobotDriverTriOrb.so`. More details about how the driver is looked up can be found [here](https://isri-aist.github.io/unified_robot_interface/docRobotInterface.html).

## Usage

Declare TriOrb and all specification in the mc_rtc yaml configuration file under `Robots`.

```yaml
Robots:
  triorb:
    module: TriOrb
    controller:
      mode: position
      time_step: 0.001
    network_interface:
      protocol: zenoh
    robot_interface:
      driver: RobotDriverTriOrb
      ip: /dev/triorb # change to the appropriate port
      port: 0

      autostart: true
```

Another example can be found in [callm_controller](test_controllers/callm_controller). This controller feature a UR5e robot, mounting on top of a TriOrb.

## Docker

`compose.yaml` runs `uri interface` with this driver and the config in `etc/`:

```sh
sudo cp udev/99-triorb.rules /etc/udev/rules.d/
sudo udevadm control --reload && sudo udevadm trigger   # creates /dev/triorb
docker compose up
```

Without the udev rule, copy `.env.example` to `.env` and set `TRIORB_DEVICE` to the TriOrb's `/dev/serial/by-id/...` path. The device is bound when the container is created, so restart the container after replugging the TriOrb.

## Note

The driver uses the TriOrb MOVING_SPEED_RELATIVE command. In velocity mode, [vx, vy, wz] is sent directly to the robot. In position mode, the requested [x, y, theta] target is compared with measured odometry. The driver converts the pose error into body-relative velocity commands and sends them through the same velocity interface. The driver does not use TriOrb native position commands.

## License

See the repository license for details.
