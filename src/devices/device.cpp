#include "devices/device.hpp"

namespace edge_control_hub::devices {

// 判断状态表里有没有某个 key。
bool Device::has_status_key(const std::string& key) const {
    return status.find(key) != status.end();
}

// 读取状态值。
// 如果找不到，就返回 fallback。
std::string Device::get_status_or(const std::string& key, const std::string& fallback) const {
    const auto it = status.find(key);
    if (it == status.end()) {
        return fallback;
    }

    return it->second;
}

// 写入或更新状态值。没有就新增，有了就更新
// `status[key] = value;` 的意思和 C 里“通过下标访问数组”有点像，
// 但这里的下标不是数字，而是字符串 key。
void Device::set_status(const std::string& key, const std::string& value) {
    status[key] = value;
}

}  // namespace edge_control_hub::devices
