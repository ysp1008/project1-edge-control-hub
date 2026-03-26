#pragma once

#include <string>
#include <vector>

#include "core/command.hpp"
#include "devices/device.hpp"

namespace edge_control_hub::devices {

// DeviceManager 是“设备调度层”。
// 它和 Device 的分工不同：
// 1. Device 负责描述“一个设备长什么样”
// 2. DeviceManager 负责“管理多个设备，并处理命令”
class DeviceManager {
public:
    // 把一个设备加入管理器。
    void add_device(Device device);

    // 返回当前所有设备。
    // `const std::vector<Device>&` 可以先这样理解：
    // 1. vector 是“动态数组”
    // 2. & 表示返回引用，不复制整份数组，性能更好
    // 3. 前面的 const 表示外部只能看，不能随便改
    const std::vector<Device>& devices() const;

    // 执行一条统一命令，并返回结果。
    core::CommandResult execute(const core::Command& command);

private:
    // 根据 id 查找设备。
    // 返回 Device*，意思是“返回设备地址”。
    // 如果没找到，就返回 nullptr。
    Device* find_device(const std::string& device_id);
    const Device* find_device(const std::string& device_id) const;

    // 管理器内部保存多个设备。
    std::vector<Device> devices_;
};

}  // namespace edge_control_hub::devices
