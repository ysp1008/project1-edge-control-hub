#include "devices/device_manager.hpp"

#include <sstream>
#include <utility>

namespace edge_control_hub::devices {

namespace {

// 把一个 Device 对象格式化成一行可读文本。
// 这里放在匿名命名空间里，表示这个辅助函数只给当前 cpp 文件内部使用。
std::string format_device_line(const Device& device) {
    std::ostringstream oss;
    oss << device.id
        << " | name=" << device.name
        << " | type=" << device.type
        << " | online=" << (device.online ? "true" : "false");

    if (device.has_status_key("power")) {
        oss << " | power=" << device.get_status_or("power", "unknown");
    }

    if (device.has_status_key("temperature")) {
        oss << " | temperature=" << device.get_status_or("temperature", "unknown");
    }

    if (device.has_status_key("value")) {
        oss << " | value=" << device.get_status_or("value", "unknown");
    }

    return oss.str();
}

// 统一构造“设备没找到”的错误结果。
core::CommandResult make_device_not_found_result(const std::string& device_id) {
    return {false, "device not found: " + device_id};
}

}  // namespace

// 接收一个 Device 对象，并把它放进内部数组 devices_。
// `std::move(device)` 你现在先记结论：
// 这里是“把这个临时对象的内容交给 vector 保存”，避免多一次不必要拷贝。
void DeviceManager::add_device(Device device) {
    devices_.push_back(std::move(device));
}

const std::vector<Device>& DeviceManager::devices() const {
    return devices_;
}

core::CommandResult DeviceManager::execute(const core::Command& command) {
    // switch 是“按不同命令类型分支处理”。
    // 你可以把它理解成多个 if/else 的更清晰写法。
    switch (command.type) {
        case core::CommandType::ListDevices: {
            if (devices_.empty()) {
                return {true, "no devices registered"};
            }

            std::ostringstream oss;
            oss << "registered devices:" << '\n';
            for (const auto& device : devices_) {
                // `const auto& device`
                // 1. auto：让编译器自动推断类型
                // 2. &：按引用访问，不复制整个对象
                // 3. const：这次循环里只读，不修改
                oss << "- " << format_device_line(device) << '\n';
            }
            return {true, oss.str()};
        }

        case core::CommandType::Status: {
            // `const Device* device`
            // 可以先理解成“一个只读的设备指针”。
            // 如果找不到设备，这个指针就是 nullptr。
            const Device* device = find_device(command.device_id);
            if (device == nullptr) {
                return make_device_not_found_result(command.device_id);
            }

            return {true, format_device_line(*device)};
        }

        case core::CommandType::TurnOn:
        case core::CommandType::TurnOff: {
            // 这里要改设备状态，所以拿到的是可修改的 Device*。
            Device* device = find_device(command.device_id);
            if (device == nullptr) {
                return make_device_not_found_result(command.device_id);
            }

            if (!device->has_status_key("power")) {
                return {false, "device does not support power control: " + command.device_id};
            }

            const std::string next_power = (command.type == core::CommandType::TurnOn) ? "on" : "off";
            device->set_status("power", next_power);
            return {true, "power updated: " + command.device_id + " -> " + next_power};
        }

        case core::CommandType::SetValue: {
            Device* device = find_device(command.device_id);
            if (device == nullptr) {
                return make_device_not_found_result(command.device_id);
            }

            // 第一版先做最简单的逻辑：
            // 如果设备原本就有 temperature，就把 set_value 视为修改温度；
            // 否则就写入通用 value 字段。
            if (device->has_status_key("temperature")) {
                device->set_status("temperature", command.value);
            } else {
                device->set_status("value", command.value);
            }

            return {true, "value updated: " + command.device_id + " -> " + command.value};
        }
    }

    return {false, "unsupported command"};
}

Device* DeviceManager::find_device(const std::string& device_id) {
    // 范围 for 循环。
    // 可以理解成“把 devices_ 里的每个 device 依次拿出来看一遍”。
    for (auto& device : devices_) {
        if (device.id == device_id) {
            return &device;
        }
    }

    return nullptr;
}

const Device* DeviceManager::find_device(const std::string& device_id) const {
    for (const auto& device : devices_) {
        if (device.id == device_id) {
            // `&device` 表示“把 device 的地址返回出去”。
            return &device;
        }
    }

    return nullptr;
}

}  // namespace edge_control_hub::devices
