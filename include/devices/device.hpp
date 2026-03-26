#pragma once  // 防止头文件被重复包含

#include <string> // std::string 字符串 类型 自适应数组
#include <unordered_map>// std::unordered_map 哈希表 键值对表

namespace edge_control_hub::devices {//命名空间,防止其他Device类名冲突

// `struct` 可以先理解成“带名字的一组数据”。
// 你有 C 的基础，可以先把它看成“C 语言 struct 的增强版”：
// 1. 里面可以放数据成员
// 2. 也可以放成员函数
// 3. 默认访问权限是 public，所以写数据模型时很常用
struct Device {
    // 设备唯一标识。
    // 后面查找设备时，真正用来定位的一般不是中文名，而是这种稳定 id。
    std::string id;

    // 给人看的设备名称。
    std::string name;

    // 设备类型，例如 switch / sensor。
    std::string type;

    // 设备是否在线。
    // `{true}` 是默认值写法，表示如果创建对象时没传这个字段，就默认是 true。
    bool online {true};

    // 设备状态表。
    // 你可以把 unordered_map 先当成“字典”或“键值对表”：
    // key   -> 状态项名字，例如 "power"
    // value -> 状态项的值，例如 "off"
    //
    // 为什么这里先统一用 string？
    // 因为第一版的重点不是数据类型精细设计，而是先把设备状态管理链路跑通。
    // 后面如果项目继续演进，再拆成更严格的状态类型也不晚。
    std::unordered_map<std::string, std::string> status;

    // 判断某个状态项是否存在。
    // `const` 放在函数后面，表示这个函数不会修改当前对象本身。
    bool has_status_key(const std::string& key) const;

    // 读取某个状态项。
    // 如果找不到，就返回 fallback（兜底值）。
    std::string get_status_or(const std::string& key, const std::string& fallback) const;

    // 设置某个状态项的值。
    void set_status(const std::string& key, const std::string& value);
};

}  // namespace edge_control_hub::devices
