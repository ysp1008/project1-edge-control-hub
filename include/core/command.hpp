#pragma once

#include <string>

namespace edge_control_hub::core {

// 枚举类型。
// 你可以把它理解成“只能从这几个固定选项里选一个”。
// 这样比直接用字符串更稳，因为拼写错误更容易被发现。
enum class CommandType {
    ListDevices,
    Status,
    TurnOn,
    TurnOff,
    SetValue
};

// 命令对象。
// 后面不管命令来自命令行、HTTP，还是 MQTT，
// 都可以先整理成这个统一结构，再交给 DeviceManager 处理。
struct Command {
    // 命令类型，例如 TurnOn / Status。
    CommandType type;

    // 要操作哪个设备。
    // 对于 list_devices 这种命令，这个字段可以为空。
    std::string device_id;

    // 命令附加值。
    // 例如 set_value 时，可以把目标值放在这里。
    std::string value;
};

// 命令执行结果。
// 这样调用方不用自己猜成功还是失败，统一看这里的 success 和 message 即可。
struct CommandResult {
    bool success {false};
    std::string message;
};

}  // namespace edge_control_hub::core
