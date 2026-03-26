# Project 1: 智能终端边缘控制中枢

一个面向“智能终端 / 设备智能体”方向的边缘控制中枢项目。

这个仓库的目标，不是做一个一次性的设备开关 Demo，而是逐步沉淀一套可扩展的小型终端控制底座，后续可以作为“任务型设备智能体终端”的执行层。

## 项目定位

这个项目在整体两项目路线里的位置是：

`终端控制中枢 -> 任务型设备智能体`

它更接近真实工程里的这些角色：

- `Device Manager`
- `Edge Gateway`
- `Control Daemon`

当前阶段重点是把最小闭环做出来：

1. 程序启动
2. 初始化设备管理器
3. 执行统一命令
4. 更新设备状态
5. 输出执行结果

## 当前已实现内容

当前仓库已经有第一版核心骨架：

- `Device` 设备数据模型
- `Command` 命令数据模型
- `DeviceManager` 设备管理器
- 一个最小演示入口 `src/main.cpp`
- 示例设备配置 `configs/devices.example.json`
- 架构文档和 C++ 学习文档

当前演示命令包括：

- `list_devices`
- `status <device_id>`
- `turn_on <device_id>`
- `turn_off <device_id>`
- `set_value <device_id> <value>`

## 适用场景

- 智能家居控制中枢 Demo
- 智能终端设备控制 Demo
- 设备智能体执行层原型
- 嵌入式 Linux 转“设备智能体”方向的项目沉淀

## 技术栈

- `C++17`
- `CMake`
- `JSON` 配置
- 先在 `Linux PC` 或桌面环境验证，再迁移到 `ARM Linux`

## 快速开始

### 1. 获取代码

```bash
git clone https://github.com/ysp1008/project1-edge-control-hub.git
cd project1-edge-control-hub
```

### 2. 编译

```bash
cmake -S . -B build
cmake --build build
```

### 3. 运行

```bash
./build/edge_control_hub
```

Windows 下可执行文件一般是：

```bash
build\edge_control_hub.exe
```

## 当前目录结构

```text
project1-edge-control-hub/
├─ CMakeLists.txt
├─ LICENSE
├─ README.md
├─ configs/
│  └─ devices.example.json
├─ docs/
│  ├─ architecture.md
│  ├─ cpp-basics-device-command-manager.md
│  └─ 项目代码逐行讲解笔记.md
├─ include/
│  ├─ core/
│  │  └─ command.hpp
│  └─ devices/
│     ├─ device.hpp
│     └─ device_manager.hpp
├─ src/
│  ├─ main.cpp
│  └─ devices/
│     ├─ device.cpp
│     └─ device_manager.cpp
└─ tests/
```

## 核心模块说明

### `Device`

负责表达“一个设备本身是什么”：

- `id`
- `name`
- `type`
- `online`
- `status`

### `Command`

负责表达“外部希望系统执行什么动作”：

- 命令类型
- 目标设备
- 附加值

### `DeviceManager`

负责表达“系统如何统一管理设备并执行命令”：

- 注册设备
- 查找设备
- 执行命令
- 返回执行结果

## 示例设备

当前默认演示设备：

- `light_living_room`
- `fan_bedroom`
- `temp_sensor_1`

## 示例执行链路

当前 `main.cpp` 里的演示流程是：

1. 注册 3 个设备
2. 列出所有设备
3. 打开客厅灯
4. 查询客厅灯状态
5. 更新温度传感器值
6. 再次查询温度传感器状态

## 学习文档

这个仓库不只是代码仓库，也作为“边做项目边学 C++”的记录仓库。

推荐按这个顺序阅读：

1. [架构说明](docs/architecture.md)
2. [本节涉及的 C++ 基础](docs/cpp-basics-device-command-manager.md)
3. [项目代码逐行讲解笔记](docs/项目代码逐行讲解笔记.md)

## 后续规划

下一阶段准备继续补这些能力：

- 配置读取
- 统一命令入口
- 日志与错误处理
- 规则触发
- HTTP / MQTT 扩展
- SQLite 持久化

## 当前状态

当前仓库处于第一阶段骨架搭建中。

重点不是一次性做大，而是先把“设备模型 + 命令模型 + 管理器调度”这条最小链路做扎实，再逐步扩展。

## License

本项目使用 [MIT License](LICENSE)。
