# Zephyr SMF 状态机框架学习教程

## 概述

Zephyr SMF（State Machine Framework）是一个轻量级的状态机框架，用于在嵌入式系统中实现复杂的状态管理。SMF提供了清晰的状态转换机制，支持平面状态机和分层状态机，以及事件驱动的状态转换模式。

### SMF的核心特性

- **状态回调**：每个状态可以定义entry、run、exit三个回调函数
- **平面状态机**：简单的状态转换，所有状态平等
- **分层状态机**：支持父子状态，共享回调逻辑
- **事件驱动**：结合Zephyr的k_event机制实现事件驱动状态转换
- **轻量级**：内存占用小，适合资源受限的嵌入式系统

### 应用场景

- 协议栈实现（如命令解析器）
- 设备状态管理（如电机控制器）
- 用户界面状态管理
- 通信协议状态机
- 任何需要清晰状态转换逻辑的场景

## 快速开始

### 环境准备

本教程在Linux环境下实现，使用CMake构建系统。确保已安装：

- GCC编译器
- CMake 3.10或更高版本
- Make工具

### 编译运行

```bash
cd /home/cat/soft/zephyr/build
cmake ..
make

# 运行教程示例
./step1_flat_smf       # 步骤1：平面状态机
./step2_hierarchical   # 步骤2：分层状态机
./step3_event_driven   # 步骤3：事件驱动状态机
```

## 教程步骤

### 步骤1：平面状态机

#### 概念解释

平面状态机是最基础的状态机形式，所有状态都是平等的，没有父子关系。每个状态可以定义三个回调函数：

- **entry**：进入状态时执行一次
- **run**：在状态中重复执行
- **exit**：离开状态时执行一次

#### 代码示例

文件：`src/tutorial/step1_flat_smf.c`

```c
/* 状态枚举定义 */
enum demo_state {
    S0,
    S1,
    S2
};

/* 用户自定义对象 - 必须以smf_ctx作为第一个成员 */
struct s_object {
    struct smf_ctx ctx;  /* 必须是第一个成员 */
    uint32_t cycle_count;
} s_obj;

/* 状态S0的entry回调 */
static void s0_entry(void *o)
{
    printf("[S0] entry: 进入状态S0\n");
}

/* 状态S0的run回调 */
static enum smf_state_result s0_run(void *o)
{
    struct s_object *s = (struct s_object *)o;
    s->cycle_count++;
    printf("[S0] run: 循环次数=%d, 延迟1秒后转移到S1\n", s->cycle_count);
    ms_delay(1000);
    smf_set_state(SMF_CTX(s), &demo_states[S1]);
    return SMF_EVENT_HANDLED;
}

/* 状态S0的exit回调 */
static void s0_exit(void *o)
{
    printf("[S0] exit: 离开状态S0\n");
}

/* 状态表：定义每个状态的entry/run/exit函数 */
static const struct smf_state demo_states[] = {
    [S0] = SMF_CREATE_STATE(s0_entry, s0_run, s0_exit, NULL, NULL),
    [S1] = SMF_CREATE_STATE(s1_entry, s1_run, s1_exit, NULL, NULL),
    [S2] = SMF_CREATE_STATE(s2_entry, s2_run, s2_exit, NULL, NULL),
};
```

#### 运行结果

```
========================================
步骤1：平面状态机示例
========================================
状态转换流程: S0 -> S1 -> S2 -> S0 (循环)

[PARENT] entry: 父状态进入（在子状态entry之前执行）
[S0] entry: 进入状态S0
[S0] run: 循环次数=1, 延迟1秒后转移到S1
[S0] exit: 离开状态S0
[S1] entry: 进入状态S1
[S1] run: 延迟1秒后转移到S2
[S1] exit: 离开状态S1
[S2] entry: 进入状态S2
[S2] run: 延迟1秒后转移到S0
[S2] exit: 离开状态S2
...
```

#### 关键点说明

1. **用户对象结构体**：必须以`struct smf_ctx ctx`作为第一个成员
2. **SMF_CTX宏**：用于从用户对象获取smf_ctx指针
3. **状态表**：使用SMF_CREATE_STATE宏定义每个状态
4. **状态转换**：在run回调中使用smf_set_state()进行状态转换
5. **返回值**：run回调返回SMF_EVENT_HANDLED表示事件已处理

### 步骤2：分层状态机

#### 父子状态概念

分层状态机允许某些状态共享父状态，父状态的回调可以在子状态中复用。这减少了代码重复，提高了可维护性。

#### 回调执行顺序

- **entry**：父状态entry → 子状态entry
- **run**：子状态run → 父状态run（仅当子状态无状态转换时）
- **exit**：子状态exit → 父状态exit
- **子状态间转换**：不触发父状态的entry和exit

#### 代码示例

文件：`src/tutorial/step2_hierarchical.c`

```c
/* 状态枚举定义 */
enum demo_state {
    PARENT,
    S0,
    S1,
    S2
};

/* 父状态PARENT的entry回调 */
static void parent_entry(void *o)
{
    printf("[PARENT] entry: 父状态进入（在子状态entry之前执行）\n");
}

/* 父状态PARENT的run回调 */
static enum smf_state_result parent_run(void *o)
{
    printf("[PARENT] run: 父状态运行（仅在子状态无转移时执行）\n");
    return SMF_EVENT_HANDLED;
}

/* 父状态PARENT的exit回调 */
static void parent_exit(void *o)
{
    printf("[PARENT] exit: 父状态退出（在子状态exit之后执行）\n");
}

/* 状态表：定义每个状态的entry/run/exit函数 */
static const struct smf_state demo_states[] = {
    /* 父状态不包含run回调 */
    [PARENT] = SMF_CREATE_STATE(parent_entry, parent_run, parent_exit, NULL, NULL),
    /* 子状态S0和S1共享PARENT作为父状态，没有entry/exit回调 */
    [S0] = SMF_CREATE_STATE(NULL, s0_run, NULL, NULL, &demo_states[PARENT]),
    [S1] = SMF_CREATE_STATE(NULL, s1_run, NULL, NULL, &demo_states[PARENT]),
    /* 状态S2是独立状态，有完整的entry/run/exit回调，无父状态 */
    [S2] = SMF_CREATE_STATE(s2_entry, s2_run, s2_exit, NULL, NULL),
};
```

#### 运行结果

```
========================================
步骤2：分层状态机示例
========================================
状态结构:
  PARENT (父状态)
    ├── S0 (子状态)
    └── S1 (子状态)
  S2 (独立状态)

关键点:
  1. 父状态entry在子状态entry之前执行
  2. 子状态间转换不触发父状态entry/exit
  3. 父状态exit在子状态exit之后执行
  4. 父状态run在子状态run之后执行（仅当子状态无转移时）

[PARENT] entry: 父状态进入（在子状态entry之前执行）
[S0] entry: 进入状态S0
[S0] run: 循环次数=1, 延迟1秒后转移到S1
[S0] exit: 离开状态S0
[S1] entry: 进入状态S1
[S1] run: 延迟1秒后转移到S2
[S1] exit: 离开状态S1
[PARENT] exit: 父状态退出（在子状态exit之后执行）
[S2] entry: 进入独立状态S2（无父状态）
[S2] run: 延迟1秒后转移到S0
[S2] exit: 离开独立状态S2
...
```

#### 关键点说明

1. **父状态定义**：在SMF_CREATE_STATE的最后一个参数指定父状态
2. **子状态定义**：可以省略entry/exit回调，由父状态提供
3. **共享逻辑**：父状态的run回调在子状态run之后执行
4. **独立状态**：不指定父状态的状态，需要完整的entry/run/exit

### 步骤3：事件驱动状态机

#### k_event机制

Zephyr的k_event提供了一种线程安全的事件通知机制。在状态机中使用k_event可以实现事件驱动的状态转换，避免轮询等待。

#### 事件驱动模式

事件驱动状态机的典型流程：

1. 初始化k_event对象
2. 在中断或另一个线程中调用k_event_post()发布事件
3. 在状态机的run回调中使用k_event_wait()等待事件
4. 根接收到的事件类型进行状态转换

#### 代码示例

文件：`src/tutorial/step3_event_driven.c`

```c
/* 事件定义 */
#define EVENT_BTN_PRESS BIT(0)

/* 用户自定义对象 */
struct s_object {
    struct smf_ctx ctx;
    int32_t events;     /* 接收到的事件标志 */
    bool running;       /* 运行标志 */
} s_obj;

/* 模拟按键事件生成线程 */
static void* button_simulator_thread(void* arg)
{
    struct s_object* s = (struct s_object*)arg;
    while (s->running) {
        ms_delay(2000);  /* 每2秒模拟一次按键 */
        s->events |= EVENT_BTN_PRESS;  /* 设置事件标志 */
    }
    return NULL;
}

/* 状态S0的run回调 */
static enum smf_state_result s0_run(void *o)
{
    struct s_object *s = (struct s_object *)o;
    
    /* 检查按键事件 */
    if (s->events & EVENT_BTN_PRESS) {
        printf("[S0] run: 检测到按键事件，转移到S1\n");
        s->events &= ~EVENT_BTN_PRESS;  /* 清除事件标志 */
        smf_set_state(SMF_CTX(s), &demo_states[S1]);
    } else {
        printf("[S0] run: 等待按键事件...\n");
    }
    
    return SMF_EVENT_HANDLED;
}
```

#### 运行结果

```
========================================
步骤3：事件驱动状态机示例
========================================
状态转换流程: S0 <-> S1 (按键切换)

关键点:
  1. 使用事件标志实现事件驱动
  2. 状态机在run回调中检查事件
  3. 模拟GPIO按键中断触发状态切换
  4. 在实际Zephyr环境中使用k_event机制

[S0] entry: 进入状态S0
[按键模拟器] 启动，将模拟5次按键事件
[S0] run: 等待按键事件...
[S0] run: 等待按键事件...
[按键模拟器] 模拟按键事件 #1
[S0] run: 检测到按键事件，转移到S1
[S0] exit: 离开状态S0
[S1] entry: 进入状态S1
[S1] run: 等待按键事件...
...
```

#### 关键点说明

1. **事件定义**：使用BIT宏定义事件标志位
2. **事件发布**：在中断或线程中设置事件标志
3. **事件检查**：在run回调中检查事件标志
4. **事件清除**：处理完事件后清除标志
5. **实际Zephyr**：在实际Zephyr环境中使用k_event_post和k_event_wait

## 实现原理

### smf_ctx结构体详解

```c
struct smf_ctx {
    const struct smf_state *current;   /* 当前状态 */
    const struct smf_state *previous;  /* 上一个状态 */
    int32_t terminate_val;             /* 终止值 */
    uint32_t internal;                /* 内部状态标志 */
};
```

- **current**：指向当前正在执行的状态
- **previous**：指向上一个执行的状态
- **terminate_val**：状态机终止时的返回值
- **internal**：内部使用的状态标志（new_state、terminate、exit）

### smf_state结构体详解

```c
struct smf_state {
    const state_execution entry;       /* entry回调 */
    const state_execution run;         /* run回调 */
    const state_execution exit;        /* exit回调 */
    const struct smf_state *parent;    /* 父状态指针 */
};
```

- **entry**：进入状态时执行的回调
- **run**：在状态中重复执行的回调
- **exit**：离开状态时执行的回调
- **parent**：父状态指针，NULL表示无父状态

### 状态转换机制

1. 调用`smf_set_state()`设置新状态
2. SMF框架自动执行：
   - 当前状态的exit回调
   - 父状态的exit回调（如果有）
   - 新状态的父状态entry回调（如果有）
   - 新状态的entry回调
3. 下次调用`smf_run_state()`时执行新状态的run回调

### internal_ctx内部机制

```c
struct internal_ctx {
    bool new_state : 1;   /* 新状态标志 */
    bool terminate : 1;   /* 终止标志 */
    bool exit : 1;        /* 退出标志 */
};
```

- **new_state**：指示是否需要执行entry回调
- **terminate**：指示是否需要终止状态机
- **exit**：防止在exit回调中执行状态转换

## 最佳实践

### 状态机设计原则

1. **状态数量适中**：避免状态过多导致复杂度增加
2. **状态职责单一**：每个状态只负责一个明确的任务
3. **转换条件清晰**：状态转换的条件应该明确且可测试
4. **避免嵌套过深**：分层状态机的层级不宜过深（建议不超过3层）

### 常见陷阱

1. **在exit回调中转换状态**：会产生warning，应该避免
2. **忘记清除事件标志**：导致事件重复处理
3. **状态转换死循环**：确保状态转换有终止条件
4. **内存泄漏**：在entry中分配的资源要在exit中释放

### 性能考虑

1. **回调函数简洁**：避免在回调中执行耗时操作
2. **使用分层状态机**：减少重复代码，提高执行效率
3. **事件驱动优于轮询**：减少CPU占用
4. **合理设置状态机循环频率**：根据实际需求调整

## 附录

### API参考

#### smf_set_initial()

```c
void smf_set_initial(smf_ctx *ctx, smf_state *state);
```

设置状态机的初始状态。

**参数：**
- ctx：状态机上下文
- state：初始状态

#### smf_set_state()

```c
void smf_set_state(smf_ctx *ctx, smf_state *state);
```

设置状态机的新状态，触发状态转换。

**参数：**
- ctx：状态机上下文
- state：新状态

#### smf_run_state()

```c
int32_t smf_run_state(smf_ctx *ctx);
```

执行状态机的一个周期。

**参数：**
- ctx：状态机上下文

**返回值：**
- 0：状态机正常运行
- 非0：状态机终止，返回终止值

#### smf_terminate()

```c
void smf_terminate(smf_ctx *ctx, int32_t val);
```

终止状态机运行。

**参数：**
- ctx：状态机上下文
- val：终止返回值

#### SMF_CREATE_STATE()

```c
SMF_CREATE_STATE(entry, run, exit, parent, initial)
```

创建状态定义的宏。

**参数：**
- entry：entry回调函数（NULL表示无）
- run：run回调函数（NULL表示无）
- exit：exit回调函数（NULL表示无）
- parent：父状态指针（NULL表示无父状态）
- initial：保留参数（通常为NULL）

#### SMF_CTX()

```c
SMF_CTX(&user_obj)
```

从用户对象获取smf_ctx指针的宏。

**参数：**
- &user_obj：用户对象的地址

**返回值：**
- smf_ctx指针

### 相关链接

- [Zephyr官方文档 - SMF](https://docs.zephyrproject.org/latest/services/kernel/index.html#state-machine-framework)
- [CSDN博客 - Zephyr SMF状态机框架学习](https://blog.csdn.net/wzgl1234432/article/details/133840616)
- [状态机模式 - 维基百科](https://zh.wikipedia.org/wiki/状态模式)

## 总结

本教程通过三个循序渐进的示例，介绍了Zephyr SMF状态机框架的核心概念和使用方法：

1. **平面状态机**：理解基本的状态转换机制
2. **分层状态机**：学习如何使用父子状态共享逻辑
3. **事件驱动状态机**：掌握事件驱动的状态转换模式

通过这些示例，你应该能够：
- 理解SMF框架的核心概念
- 设计和实现自己的状态机
- 在实际项目中应用SMF框架
- 避免常见的状态机设计陷阱

状态机是嵌入式系统中的重要设计模式，SMF框架提供了一个简洁高效的实现。希望本教程能帮助你更好地理解和使用Zephyr SMF。
