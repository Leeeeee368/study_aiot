# Zephyr SMF 状态机框架教程项目

本项目提供Zephyr SMF（State Machine Framework）状态机框架的学习教程，包含循序渐进的示例代码和详细的中文文档。

## 项目结构

```
/home/cat/soft/zephyr/
├── src/
│   ├── cmd_parser_smf.c          # 命令解析器示例（原有）
│   ├── cmd_parser_smf.h
│   ├── tutorial/
│   │   ├── step1_flat_smf.c     # 步骤1：平面状态机示例
│   │   ├── step2_hierarchical.c # 步骤2：分层状态机示例
│   │   ├── step3_event_driven.c # 步骤3：事件驱动状态机示例
│   │   └── tutorial_common.h    # 教程公共头文件
│   └── main.c                   # 命令解析器测试程序
├── include/smf/                 # SMF框架实现
│   ├── include/
│   └── src/
├── doc/
│   └── SMF_Tutorial_CN.md       # SMF框架学习教程（中文）
├── CMakeLists.txt               # CMake构建配置
└── README.md                    # 本文件
```

## 快速开始

### 编译

```bash
cd /home/cat/soft/zephyr/build
cmake ..
make
```

### 运行示例

```bash
# 命令解析器示例
./smf

# 教程步骤1：平面状态机
./step1_flat_smf

# 教程步骤2：分层状态机
./step2_hierarchical

# 教程步骤3：事件驱动状态机
./step3_event_driven
```

## 教程内容

### 步骤1：平面状态机

演示最基础的平面状态机，包含：
- 三个状态（S0、S1、S2）的循环转换
- 完整的entry/run/exit回调
- 状态转换机制

**运行命令：**
```bash
./step1_flat_smf
```

### 步骤2：分层状态机

演示父子状态共享回调，包含：
- 父状态PARENT和子状态S0、S1
- 独立状态S2
- 回调执行顺序演示

**运行命令：**
```bash
./step2_hierarchical
```

### 步骤3：事件驱动状态机

演示事件驱动的状态转换，包含：
- 使用事件标志模拟GPIO按键
- 线程安全的事件通知
- 事件驱动的状态切换

**运行命令：**
```bash
./step3_event_driven
```

## 详细文档

完整的教程文档请参考：[doc/SMF_Tutorial_CN.md](doc/SMF_Tutorial_CN.md)

文档包含：
- SMF框架概述和特性
- 每个步骤的详细说明
- 代码示例和运行结果
- 实现原理详解
- 最佳实践和常见陷阱
- API参考

## 技术栈

- C语言（C11标准）
- CMake构建系统
- Linux环境（模拟Zephyr环境）

## 学习路径

建议按照以下顺序学习：

1. **先阅读文档**：阅读`doc/SMF_Tutorial_CN.md`了解SMF框架概念
2. **运行示例**：按顺序运行三个教程示例，观察输出
3. **阅读代码**：查看每个示例的源代码，理解实现细节
4. **修改实验**：尝试修改示例代码，实验不同的状态转换逻辑
5. **实际应用**：参考命令解析器示例，将SMF应用到实际项目中

## 参考资源

- [Zephyr官方文档 - SMF](https://docs.zephyrproject.org/latest/services/kernel/index.html#state-machine-framework)
- [CSDN博客 - Zephyr SMF状态机框架学习](https://blog.csdn.net/wzgl1234432/article/details/133840616)

## 许可证

本项目仅用于学习目的。
