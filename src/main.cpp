#include <iostream>// 输入输出流,std::cout << "hello" << std::endl;
#include <vector>

#include "core/command.hpp"
#include "devices/device.hpp"
#include "devices/device_manager.hpp"

// using 可以先理解成“给一个长名字起个短别名”，方便后面写代码。
using edge_control_hub::core::Command;
using edge_control_hub::core::CommandType;
using edge_control_hub::devices::Device;
using edge_control_hub::devices::DeviceManager;

int main() {
    // 创建设备管理器对象。
    DeviceManager device_manager;

    // 下面是在手动注册 3 个模拟设备。
    // 这种写法叫“列表初始化”。
    // 因为 Device 结构里字段顺序是：
    // id, name, type, online, status
    // 所以这里传值时也要按这个顺序来。
    device_manager.add_device(Device{
        "light_living_room",
        "Living Room Light",
        "switch",
        true,
        {{"power", "off"}}
    });
    device_manager.add_device(Device{
        "fan_bedroom",
        "Bedroom Fan",
        "switch",
        true,
        {{"power", "off"}}
    });
    device_manager.add_device(Device{
        "temp_sensor_1",
        "Temperature Sensor",
        "sensor",
        true,
        {{"temperature", "26"}}
    });

    // 准备几条演示命令。
    // 这样程序启动后，不需要你手动输入，也能看到“命令 -> 执行 -> 输出结果”的流程。
    const std::vector<Command> demo_commands {
        {CommandType::ListDevices, "", ""},
        {CommandType::TurnOn, "light_living_room", ""},
        {CommandType::Status, "light_living_room", ""},
        {CommandType::SetValue, "temp_sensor_1", "28"},
        {CommandType::Status, "temp_sensor_1", ""}
    };

    std::cout << "[edge_control_hub] demo start" << std::endl;
    for (const auto& command : demo_commands) {
        // 每次取一条命令，交给 DeviceManager 执行。
        const auto result = device_manager.execute(command);
        std::cout << (result.success ? "[ok] " : "[error] ") << result.message << std::endl;
    }

    return 0;
}
