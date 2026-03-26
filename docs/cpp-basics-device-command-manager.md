# Device / Command / DeviceManager 这一节里的 C++ 基础

这份文档是给“有一点 C 基础，但看 C++ 代码会吃力”的学习者准备的。

这一节不要追求把所有 C++ 都学完，只要先看懂项目里已经出现的语法。

## 1. 先建立一个最重要的理解

你现在看到的这些 C++ 代码，本质上还是在做两件事：

1. 定义数据长什么样
2. 定义函数怎么处理这些数据

只是 C++ 比 C 多了一层“把数据和相关函数放在一起”的能力。

所以你可以先这样理解：

- `struct Device`：相当于“设备这种数据结构”
- `DeviceManager::execute(...)`：相当于“设备管理器这个模块里的一个函数”

## 2. `struct` 和 C 里的结构体有什么关系

先看这个：

```cpp
struct Device {
    std::string id;
    std::string name;
    std::string type;
    bool online {true};
};
```

如果你学过 C，可以先把它理解成：

```c
struct Device {
    char id[64];
    char name[64];
    char type[32];
    int online;
};
```

差别在于：

- C++ 里可以直接用 `std::string`
- C++ 里 `struct` 里面还能放函数
- C++ 里可以直接给成员默认值

所以你可以把它记成一句话：

`C++ 的 struct，是 C 结构体的增强版。`

## 3. 为什么有 `.hpp` 和 `.cpp`

你现在项目里会看到：

- `device.hpp`
- `device.cpp`

先这样理解：

- `.hpp` 放“声明”
- `.cpp` 放“实现”

### 什么叫声明

比如在 `device.hpp` 里：

```cpp
struct Device {
    bool has_status_key(const std::string& key) const;
};
```

这句话是在告诉编译器：

`Device 这个类型里，有一个叫 has_status_key 的函数。`

但这里只是先告诉你“有这个东西”，还没写具体怎么做。

### 什么叫实现

在 `device.cpp` 里：

```cpp
bool Device::has_status_key(const std::string& key) const {
    return status.find(key) != status.end();
}
```

这才是它真正的实现。

你可以把这套拆分理解成：

- `.hpp` 像接口说明书
- `.cpp` 像具体施工代码

真实项目里几乎都会这样拆，因为代码会更清楚。

## 4. `std::string` 和 C 字符数组的区别

如果在 C 里，你可能会这样存名字：

```c
char name[64];
```

在 C++ 里常见写法是：

```cpp
std::string name;
```

你先记结论：

- `char[]` 你要自己考虑长度、拷贝、结尾 `\0`
- `std::string` 更省心，适合项目开发

所以当前项目优先用 `std::string`，这样学习负担更低，也更符合现代 C++ 工程习惯。

## 5. `std::vector` 是什么

在 `DeviceManager` 里有这一句：

```cpp
std::vector<Device> devices_;
```

你可以先把 `vector` 理解成：

`会自动扩容的数组`

如果类比 C：

- C 里你经常要自己 `malloc`、自己记长度
- C++ 里 `vector` 帮你把这些常见操作封装好了

所以：

- `std::vector<Device>`：表示“很多个 Device 组成的列表”

## 6. `std::unordered_map` 是什么

这一句：

```cpp
std::unordered_map<std::string, std::string> status;
```

你可以把它看成：

`字符串键 -> 字符串值` 的字典

例如：

- `"power" -> "off"`
- `"temperature" -> "26"`

为什么第一版用它？

因为现在重点是先把“设备状态”统一收起来，而不是一开始就做复杂的数据类型设计。

## 7. `const` 是什么

你会看到很多这种写法：

```cpp
const std::string& key
```

先拆开理解：

- `std::string&`：按引用传入，不复制一份新字符串
- 前面的 `const`：表示这个参数只读，不允许函数内部修改它

所以这整句可以先记成：

`为了省拷贝，同时承诺不乱改传进来的值`

再看这个：

```cpp
bool has_status_key(...) const;
```

函数后面的 `const` 表示：

`这个函数不会修改当前对象本身`

也就是只读函数。

## 8. `&` 到底是什么

你现在会看到两种常见情况。

### 第一种：引用

```cpp
const std::string& key
```

这里的 `&` 表示引用。

你可以先把引用理解成：

`给原对象起一个别名，不复制新对象`

### 第二种：取地址

```cpp
return &device;
```

这里的 `&` 不是引用声明，而是“取地址”。

这个你在 C 里应该比较熟：

`&device` 就是把 device 的内存地址拿出来。

所以要根据位置判断 `&` 的意思：

- 写在类型后面，多半是引用
- 写在变量前面，多半是取地址

## 9. 指针在这里是怎么用的

看这句：

```cpp
Device* find_device(const std::string& device_id);
```

意思是：

这个函数会返回一个 `Device*`，也就是“设备指针”。

为什么要返回指针？

因为：

- 找到了，就返回这个设备的地址
- 没找到，就返回 `nullptr`

这很适合做“可能找到，也可能找不到”的场景。

如果你有 C 基础，可以先把它理解成：

`返回结构体地址，找不到就返回空指针`

## 10. `DeviceManager::execute(...)` 这个写法是什么意思

看这句：

```cpp
core::CommandResult DeviceManager::execute(const core::Command& command)
```

你可以拆开理解：

- 返回值类型是 `core::CommandResult`
- 函数属于 `DeviceManager`
- 函数名叫 `execute`
- 参数是 `const core::Command& command`

其中：

`DeviceManager::execute`

意思是：

`这是 DeviceManager 这个类/结构里的 execute 函数`

这和 C 里“模块名_函数名”有点像，只是 C++ 用 `::` 表示“属于谁”。

## 11. `switch` 在这里为什么有用

这段：

```cpp
switch (command.type) {
    case core::CommandType::ListDevices:
    case core::CommandType::Status:
}
```

你可以把它理解成：

`根据命令类型，走不同处理分支`

因为命令类型是固定集合，所以 `switch + enum class` 很搭配。

这比到处写字符串判断更稳。

## 12. `for (const auto& device : devices_)` 怎么读

这句很多初学者都会卡住。

```cpp
for (const auto& device : devices_)
```

你先把它翻译成中文：

`把 devices_ 里的每一个 device 依次拿出来看看，但只读，不复制`

拆开看：

- `for (... : devices_)`：范围 for，遍历整个容器
- `auto`：类型自动推断
- `&`：引用，不复制
- `const`：只读

所以它本质上就是更现代的遍历写法。

## 13. 这节你最该掌握的，不是所有语法，而是这三个角色

### Device

设备数据模型。

负责：

- 我是谁
- 我是什么类型
- 我现在什么状态

### Command

命令数据模型。

负责：

- 外部想让我干什么
- 操作哪个设备
- 附带什么值

### DeviceManager

设备调度器。

负责：

- 管设备列表
- 找设备
- 执行命令
- 返回结果

## 14. 你今天先不要死记硬背的东西

先不用急着硬背这些术语：

- 移动语义
- 模板
- 命名空间的所有细节
- 面向对象的完整理论

你当前阶段更重要的是：

1. 看懂一个 C++ 头文件在声明什么
2. 看懂一个 cpp 文件在实现什么
3. 看懂一个对象负责数据，另一个对象负责调度

这三件事一旦看懂，后面项目就能继续推进。

## 15. 下一步最适合怎么学

下一步不要同时学太多。

最适合的顺序是：

1. 先把 `Device` 看懂
2. 再看 `Command` 为什么要单独存在
3. 最后看 `DeviceManager::execute` 是怎么把命令分发下去的

如果下一轮继续，最合理的做法是：

`我逐行带你读 device.hpp 和 device.cpp，顺手把 const、引用、成员函数讲透。`
