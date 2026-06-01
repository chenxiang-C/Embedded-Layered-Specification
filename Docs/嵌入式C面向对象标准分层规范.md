# 嵌入式 C 面向对象标准分层规范

版本：1.0  
适用范围：裸机、FreeRTOS、Zephyr、RT-Thread、Linux 用户态、Linux 内核态的嵌入式 C 工程  
核心方法：`struct` 嵌入、`ops` 函数表、统一接口、`container_of`、Platform 抽象、Board 装配

## 1. 目标

本规范用于指导嵌入式 C 工程的架构设计、模块开发、重构、代码审查和后续自动化代码生成。

目标不是“多分几层”，而是把变化关在正确的位置：

- 换业务流程：主要改 `App/`。
- 换协议规则：主要改 `Services/` 或协议模块。
- 换一种设备实现：新增或替换具体驱动，不改 App。
- 换一块板：主要改 `Board/`。
- 换 MCU 或厂商 SDK：主要改 `Platform/Arch/<target>/`。
- 换 RTOS 或 OS：主要改 `Osal/` 或系统适配层。

最终效果：

```text
应用层不认识 HAL。
业务层不认识 GPIOC、huart1。
设备抽象不认识具体子类。
具体驱动不选择板级资源。
Board 只装配对象和资源。
Platform 独占芯片厂商差异。
```

## 2. 标准目录结构

标准工程推荐目录：

```text
App/
  应用层：任务、业务流程、产品功能入口

Services/
  服务层：协议解析、数据处理、组合业务服务、跨设备协作

Devices/
  设备驱动层：具体设备子类，例如 gpio_led、uart_logger、uart_frame_rx

Components/
  抽象组件层：base 类型、ops 类型、统一接口、通用容器和工具

Board/
  板级装配层：对象实例化、硬件资源绑定、初始化顺序、getter

Platform/
  平台抽象层：pin、uart、i2c、spi、timer、dma、irq、storage 等平台 API

Platform/Arch/<target>/
  平台后端：stm32_hal、gd32、nxp、zephyr、linux、mock 等具体实现

Osal/
  OS 适配层：task、mutex、event、queue、time、critical section

Core/
  CubeMX 或芯片工程生成代码

Vendor/
  芯片厂商 HAL、SDK、CMSIS

Middlewares/
  FreeRTOS、协议栈、文件系统等第三方中间件

Docs/
  架构规范、模块说明、审查清单
```

如果项目暂时不想大改目录，允许短期保留 `BSP/`，但新代码应按上述职责归类。长期目标是将 `BSP` 拆成：

```text
Board/                 原 board_xxx.c 职责
Platform/              原 bsp_xxx.h 抽象职责
Platform/Arch/stm32/   原 bsp_xxx.c 中直接调用 HAL 的职责
```

## 3. 分层职责总览

### 3.1 App 层

职责：

- 创建和调度应用任务。
- 表达产品业务流程。
- 调用服务接口、设备抽象接口、Board getter。
- 不直接操作硬件。

禁止：

- 包含 `main.h`、`gpio.h`、`usart.h`、`stm32xxxx_hal*.h`。
- 包含具体设备子类头，例如 `gpio_led.h`、`uart_frame_rx.h`。
- 调用 `HAL_*`。
- 使用 `GPIO_PIN_*`、`GPIOC`、`huart1`、`UART_HandleTypeDef`。
- 实现 HAL callback。

### 3.2 Services 层

职责：

- 协议帧解析，例如 `@xxxx*`。
- 数据分析、过滤、状态机、业务服务。
- 多个设备对象的组合逻辑。
- 面向 App 提供更接近业务语义的 API。

规则：

- 可以依赖 `Components/` 抽象接口。
- 可以依赖 `Devices/` 暴露的抽象句柄接口。
- 不直接依赖 HAL/CubeMX。
- 不选择板级硬件资源。
- 不应成为“什么都放”的杂物层。

### 3.3 Devices 层

职责：

- 实现某一类具体设备或驱动对象。
- 将父类 `base` 嵌入具体对象。
- 实现父类 `ops` 表。
- 通过 `Platform/` 访问硬件能力。
- 持有本设备的运行时状态、环形缓冲、轻量状态机、任务通知目标等。

示例：

```text
Devices/Inc/gpio_led.h
Devices/Src/gpio_led.c

Devices/Inc/uart_frame_rx.h
Devices/Src/uart_frame_rx.c

Devices/Inc/uart_logger.h
Devices/Src/uart_logger.c
```

`uart_frame_rx` 这类模块应放在 `Devices/`，因为它是“基于 UART 的具体接收设备对象”，包含 UART 接收启动、字节缓存、帧完成检测和事件通知。协议字段的业务解释放在 `Services/`。

### 3.4 Components 层

职责：

- 定义抽象父类。
- 定义 `ops` 表。
- 提供统一接口。
- 提供通用工具，例如 `container_of`、ring buffer、list、crc。

规则：

- 不依赖 App、Services、Devices、Board、Platform、HAL。
- 只包含 C 标准头或项目最底层通用头。
- 不能出现具体硬件名。

### 3.5 Board 层

职责：

- 创建静态对象实例。
- 创建静态缓冲区。
- 绑定真实硬件资源。
- 调用具体对象 init。
- 决定初始化顺序。
- 提供父类句柄 getter。

Board 只做“装配”，不做“行为”。

允许：

```c
uart_frame_rx_init(&s_uart1_rx,
                   "uart1_rx",
                   platform_uart_get(PLATFORM_UART_1),
                   s_uart1_rx_buffer,
                   sizeof(s_uart1_rx_buffer));

s_console = uart_logger_get_base(&s_uart1_logger);
```

禁止：

- 协议解析。
- 帧头帧尾状态机。
- 业务判断。
- 复杂 RTOS 同步策略。
- 大段中断处理逻辑。
- 直接给 App 暴露具体子类对象。

### 3.6 Platform 层

职责：

- 定义跨芯片、跨 OS 的硬件能力接口。
- 将 GPIO、UART、I2C、SPI、DMA、Timer 等能力抽象成项目 API。
- 通过 `ops` 或函数接口分发到具体后端。
- 隔离 STM32 HAL、NXP SDK、Linux fd、Zephyr `struct device` 等差异。

Platform 是“芯片/OS 能力边界”，不是业务层。

示例：

```text
Platform/Inc/platform_uart.h
Platform/Src/platform_uart.c
Platform/Arch/stm32/platform_uart_stm32.c
Platform/Arch/zephyr/platform_uart_zephyr.c
Platform/Arch/linux/platform_uart_linux.c
```

### 3.7 Osal 层

职责：

- 抽象任务、事件、互斥、队列、临界区、时间。
- 隔离裸机、FreeRTOS、Zephyr、Linux pthread 等差异。

规则：

- ISR 可调用的 API 必须在命名或文档中明确，例如 `osal_event_give_from_isr()`。
- 任务上下文 API 和 ISR 上下文 API 不得混用。

## 4. 标准依赖方向

允许：

```text
App
  -> Services
  -> Components public API
  -> Board getter
  -> Osal

Services
  -> Components
  -> Devices public API
  -> Osal

Devices
  -> Components
  -> Platform
  -> Osal

Board
  -> Devices concrete headers
  -> Components
  -> Platform resource handles
  -> Osal init helpers

Platform
  -> Osal
  -> Platform/Arch selected backend

Platform/Arch/<target>
  -> Core / Vendor / OS native API

Components
  -> C standard headers only
```

禁止：

```text
App -> Platform/Arch
App -> Core / Vendor / HAL
App -> concrete device private fields
Services -> Core / Vendor / HAL
Components -> any upper layer
Platform -> App / Services
Vendor -> project business code
```

## 5. C 语言 OOP 规则

### 5.1 父类

父类定义公共状态、公共接口和 `ops` 表。

```c
struct led_base;

typedef int (*led_on_func_t)(struct led_base *base);
typedef int (*led_off_func_t)(struct led_base *base);

struct led_ops {
    led_on_func_t on;
    led_off_func_t off;
};

struct led_base {
    const struct led_ops *ops;
    const char *name;
};
```

规则：

- `ops` 使用 `const struct xxx_ops *`。
- 父类公共接口检查 `NULL`。
- 父类不访问子类字段。
- 父类不包含具体子类头。

### 5.2 子类

子类嵌入父类并实现 `ops`。

```c
struct gpio_led {
    struct led_base base;
    platform_pin_t pin;
    bool is_active_high;
};
```

规则：

- 工业默认将 `base` 放在第一个字段。
- 即使 `base` 是第一个字段，ops 函数中也统一使用 `container_of`。
- ops 函数必须 `static`。
- ops 表必须 `static const`。

```c
static int gpio_led_on(struct led_base *base)
{
    struct gpio_led *self = NULL;

    if (base == NULL) {
        return -1;
    }

    self = container_of(base, struct gpio_led, base);
    return platform_pin_write(self->pin, self->is_active_high);
}

static const struct led_ops gpio_led_ops = {
    .on = gpio_led_on,
    .off = gpio_led_off,
};
```

### 5.3 向上转型

Board 层负责把子类对象转成父类句柄：

```c
s_led1_base = &s_led1.base;
```

App 和 Services 不应拿到子类指针。

### 5.4 向下转型

只有子类内部 ops 函数允许使用：

```c
self = container_of(base, struct gpio_led, base);
```

App、Services、Board 不应为了访问子类私有字段而向下转型。

## 6. Platform 设计规范

### 6.1 Platform API

Platform API 面向能力，而不是面向厂商。

推荐：

```c
int platform_pin_write(platform_pin_t pin, bool level);
int platform_uart_tx(platform_uart_t uart,
                     const uint8_t *data,
                     uint16_t size,
                     uint32_t timeout_ms);
int platform_uart_rx_it(platform_uart_t uart,
                        uint8_t *data,
                        uint16_t size);
```

不推荐：

```c
int stm32_uart_tx(UART_HandleTypeDef *huart, ...);
void platform_gpio_write(GPIO_TypeDef *port, uint16_t pin, ...);
```

### 6.2 Platform 后端

STM32 后端可以包含 HAL：

```c
#include "usart.h"
#include "stm32g4xx_hal.h"
```

但这些头只能出现在：

```text
Platform/Arch/stm32/
Core/
Vendor/
```

不应出现在：

```text
App/
Services/
Devices/
Components/
Board/Inc
Platform/Inc
```

### 6.3 不同系统的 Platform 策略

裸机 / FreeRTOS + HAL：

- 必须由项目实现 `Platform/`。
- HAL 只是厂商寄存器封装，不是完整 device model。
- Platform 后端调用 HAL 或寄存器。

Zephyr：

- Zephyr 已有 device model。
- `Platform/Arch/zephyr` 应薄封装 Zephyr generic driver API。
- 不应重复实现一套完整 driver registry。

RT-Thread：

- RT-Thread 已有 `rt_device` 模型。
- `Platform/Arch/rtthread` 应对接现有 device API。

Linux 用户态：

- 优先使用 libgpiod、i2c-dev、spidev、termios、sysfs/iio 等已有接口。
- `Platform/Arch/linux` 封装 fd、ioctl、read/write/poll 等。

Linux 内核态：

- 直接遵守 kernel driver model。
- Platform 概念对应内核 bus/device/driver/class，不再自造应用态风格 Platform。

## 7. Board 设计规范

Board 目录推荐：

```text
Board/Inc/board_led.h
Board/Src/board_led.c
Board/Inc/board_console.h
Board/Src/board_console.c
Board/Inc/board_sensor.h
Board/Src/board_sensor.c
```

公共头只暴露：

- init
- getter
- 必要的枚举句柄

示例：

```c
#ifndef BOARD_LED_H
#define BOARD_LED_H

struct led_base;

int board_led_init(void);
struct led_base *board_led_get_status(void);

#endif
```

Board `.c` 示例：

```c
#include "board_led.h"
#include "gpio_led.h"
#include "platform_pin.h"

static struct gpio_led s_status_led;
static struct led_base *s_status_led_base;

int board_led_init(void)
{
    int rc;

    rc = gpio_led_init(&s_status_led,
                       "status",
                       platform_pin_get(PLATFORM_PIN_STATUS_LED),
                       true);
    if (rc != 0) {
        return rc;
    }

    s_status_led_base = &s_status_led.base;
    return 0;
}

struct led_base *board_led_get_status(void)
{
    return s_status_led_base;
}
```

Board 禁止：

- 实现协议解析。
- 实现 UART 接收状态机。
- 保存业务状态。
- 直接被 App 当作服务层使用。

## 8. UART 帧接收标准设计

对于 `@xxxx*` 这类帧，标准分层如下：

```text
Platform/Arch/stm32
  HAL_UART_RxCpltCallback
    -> platform_uart ISR dispatcher

Platform
  platform_uart_register_rx_callback()
  platform_uart_rx_it()

Devices
  uart_frame_rx
    -> 每字节写入环形缓冲
    -> 轻量状态机判断 @...*
    -> 完整帧到达后通知任务
    -> 重新启动接收

Services
  protocol_service
    -> 等待完整帧事件
    -> 读取帧
    -> 校验、字段解析、业务语义转换

App
  app task
    -> 调用 service API
```

ISR 中只允许：

- 保存收到的字节。
- 更新轻量状态机。
- 发出任务通知。
- 重新启动下一次接收。

ISR 中禁止：

- `printf`。
- 阻塞式 UART 发送。
- 完整协议解析。
- 动态内存分配。
- 调用普通任务上下文 RTOS API。

推荐唤醒方式：

- 单个接收对象唤醒一个固定任务：task notification。
- 多个事件源：event group 或 queue。
- 传递数据块：stream buffer/message buffer。
- 高吞吐 UART：DMA circular buffer + IDLE interrupt。

## 9. 环形缓冲规范

单生产者/单消费者 SPSC：

- ISR 是唯一生产者。
- 任务是唯一消费者。
- 生产者只写 `head`。
- 消费者只写 `tail`。
- 写入顺序：先写数据，再更新 `head`。
- 读取顺序：先判断非空，再读数据，再更新 `tail`。
- 保留一个空位区分满/空。

必须定义满策略：

```text
DROP_NEW      丢弃新数据
DROP_OLD      覆盖旧数据
COUNT_ONLY    丢弃并累计 overflow_count
ERROR_RETURN  返回错误给上层
```

多生产者或多消费者禁止直接使用裸 SPSC 算法，必须改用：

- 临界区。
- mutex。
- queue。
- stream buffer。
- message buffer。
- 专用 lock-free MPMC 结构。

## 10. OSAL 规范

OSAL 应提供最小必要接口：

```text
osal_task
osal_event
osal_mutex
osal_queue
osal_time
osal_critical
```

命名必须区分上下文：

```c
int osal_event_give(osal_event_t *event);
int osal_event_give_from_isr(osal_event_t *event,
                             osal_isr_wakeup_t *wakeup);
```

裸机：

- 可以将部分 OSAL 实现为空操作或临界区。

FreeRTOS：

- task notification、queue、mutex 映射到 FreeRTOS API。

Zephyr：

- 映射到 `k_sem`、`k_msgq`、`k_mutex`、`k_work`。

Linux 用户态：

- 映射到 pthread、eventfd、poll、mutex、condition variable。

## 11. include 规范

原则：

- 谁使用，谁包含。
- 能前向声明就前向声明。
- 公共头文件自包含，但不泄露下层细节。

App 公共/源文件禁止包含：

```c
#include "main.h"
#include "gpio.h"
#include "usart.h"
#include "stm32g4xx_hal.h"
#include "platform_uart_stm32.h"
#include "gpio_led.h"
```

Platform 公共头禁止包含：

```c
#include "stm32g4xx_hal.h"
#include "usart.h"
```

Board 公共头禁止包含：

```c
#include "gpio_led.h"
#include "uart_frame_rx.h"
#include "platform_uart_stm32.h"
```

## 12. 命名规范

目录和文件：

```text
App/Src/app_xxx.c
Services/Src/xxx_service.c
Devices/Src/concrete_xxx.c
Components/Src/xxx_base.c
Board/Src/board_xxx.c
Platform/Src/platform_xxx.c
Platform/Arch/stm32/platform_xxx_stm32.c
Osal/Src/osal_xxx.c
```

符号：

- App：`app_xxx`
- Service：`xxx_service`
- Device concrete：`gpio_led_xxx`、`uart_frame_rx_xxx`
- Base：`xxx_base_xxx`
- Board：`board_xxx`
- Platform：`platform_xxx`
- OSAL：`osal_xxx`
- 文件内静态对象：`s_xxx`
- 宏：`MODULE_NAME_XXX`

## 13. `static` 与 `const`

必须 `static`：

- 文件内 helper 函数。
- 子类 ops 函数。
- 子类 ops 表。
- Board 对象实例。
- Board 内部句柄。
- 内部缓冲区。
- Platform 后端私有注册表。

必须 `const`：

- ops 表实例。
- 不修改的字符串。
- 不修改的输入 buffer。
- 只读配置表。
- Platform 后端能力表。

推荐：

```c
static const struct led_ops gpio_led_ops = {
    .on = gpio_led_on,
    .off = gpio_led_off,
};
```

## 14. 初始化规范

推荐启动顺序：

```text
芯片启动
  -> Vendor HAL / clock / pinmux 基础初始化
  -> Osal 基础初始化
  -> Platform 后端注册
  -> Board 对象装配
  -> Services 初始化
  -> App 初始化
  -> Scheduler start
```

FreeRTOS + STM32 可落地为：

```text
main()
  -> HAL_Init()
  -> SystemClock_Config()
  -> MX_GPIO_Init()
  -> MX_USARTx_UART_Init()
  -> osal_init()
  -> platform_init()
  -> board_init()
  -> app_init()
  -> osKernelStart()
```

规则：

- 硬件基础初始化早于 Platform 后端注册。
- Platform 后端注册早于 Board 装配。
- Board 装配早于 App 使用 getter。
- 事件通知目标必须在启动中断接收前设置完成。
- init 函数应返回状态码。

## 15. 错误处理规范

推荐返回值：

```text
0       成功
< 0     错误
```

规则：

- 不允许静默吞掉关键错误。
- init 失败必须向上传播。
- getter 可返回 `NULL`，上层统一接口必须防御。
- ISR 错误只记录轻量状态或计数。
- 复杂错误恢复放任务上下文。
- 断言只用于编程错误，不用于可恢复运行时错误。

## 16. 新增模块流程

以新增温度传感器为例：

1. 定义抽象：

```text
Components/Inc/sensor_base.h
Components/Src/sensor_base.c
```

2. 定义具体设备：

```text
Devices/Inc/ntc_sensor.h
Devices/Src/ntc_sensor.c
```

3. 定义平台能力：

```text
Platform/Inc/platform_adc.h
Platform/Src/platform_adc.c
Platform/Arch/stm32/platform_adc_stm32.c
```

4. 定义板级装配：

```text
Board/Inc/board_sensor.h
Board/Src/board_sensor.c
```

5. 定义服务：

```text
Services/Inc/temperature_service.h
Services/Src/temperature_service.c
```

6. App 使用：

```c
temperature_service_get_celsius(&value);
```

App 不直接 include `ntc_sensor.h`，不直接调用 `platform_adc_read()`。

## 17. 跨平台落地规则

### 17.1 裸机

- `Osal/` 可退化为空实现和临界区。
- `Platform/Arch/<mcu>/` 直接操作寄存器或厂商 SDK。
- App 不应直接碰寄存器。

### 17.2 FreeRTOS

- FreeRTOS 只是 kernel，不是 device model。
- 必须由项目提供 Platform 和 Board。
- ISR 到任务推荐 task notification。

### 17.3 Zephyr

- Zephyr 已有 device model。
- Platform 后端应薄封装 `const struct device *` 和 generic driver API。
- 不应重复实现 Zephyr 已有 driver registry。

### 17.4 RT-Thread

- RT-Thread 已有 `rt_device` 模型。
- Platform 后端对接 `rt_device_find/open/read/write/control`。

### 17.5 Linux 用户态

- Platform 后端对接 libgpiod、termios、i2c-dev、spidev、eventfd、poll。
- 优先使用内核已有驱动，不自己重写驱动。

### 17.6 Linux 内核态

- 遵守 Linux driver model。
- 使用 bus/device/driver/class。
- 使用内核已有 subsystem，例如 gpio、i2c、spi、leds、input、iio。
- `container_of`、ops 表、回调、probe/remove 是标准模式。

## 18. 代码审查清单

合入前必须检查：

- App 是否没有 HAL、CubeMX、硬件宏。
- App 是否没有具体子类头。
- Services 是否没有 HAL/CubeMX。
- Devices 是否通过 Platform 访问硬件。
- Components 是否完全独立。
- Board 是否只做对象装配。
- Platform 公共头是否没有厂商 HAL 泄漏。
- Platform 后端是否独占厂商 API。
- 子类是否 `base + ops + container_of`。
- ops 表是否 `static const`。
- 内部符号是否 `static`。
- 输入指针是否 `NULL` 检查。
- ISR 是否只做轻量动作。
- FromISR API 是否使用正确。
- 环形缓冲并发模型是否写清。
- 初始化顺序是否可证明。
- Keil/GCC 构建是否 0 error、0 warning。

## 19. 推荐检查命令

检查 App/Services/Devices/Components 是否泄露 HAL：

```powershell
rg -n 'HAL_|GPIO[A-Z]|GPIO_PIN_|UART_HandleTypeDef|#include "gpio.h"|#include "usart.h"|stm32.*hal|#include "main.h"' App Services Devices Components Board\Inc Platform\Inc
```

检查公共头是否泄露实现：

```powershell
rg -n '#include "(gpio_led|uart_frame_rx|uart_log|loop_buffer|platform_.*_stm32|gpio|usart|main)\.h"' App\Inc Services\Inc Devices\Inc Components\Inc Board\Inc Platform\Inc
```

检查非 static 内部符号：

```powershell
rg -n '^(void|int|uint[0-9]+_t|bool|struct [a-zA-Z_][a-zA-Z0-9_]* \*?) [a-zA-Z_][a-zA-Z0-9_]*\(' App Services Devices Components Board Platform Osal
```

Keil 全量构建：

```powershell
& 'D:\Keil5\UV4\UV4.exe' -r 'MDK-ARM\opp_rtos_stm32.uvprojx' -t 'opp_rtos_stm32'
```

## 20. 权威依据

本规范依据如下资料整理：

- `F:\norm\zhaoming_embedded` 本地教材仓库，重点章节包括第 10 章 ops 放进对象、第 13 章 container_of、第 15 章 Platform 抽象、第 16 章 Linux 风格分层。
- Zephyr Device Driver Model：`struct device` 将 `config`、`api`、`data` 分离，generic driver API 经由驱动 `api` 映射到具体实现。  
  https://docs.zephyrproject.org/latest/kernel/drivers/index.html
- Linux Kernel Driver Model：Linux 通过 bus、device、driver、class 组织大规模设备驱动。  
  https://docs.kernel.org/5.10/driver-api/driver-model/index.html
- GObject：C 语言中用实例结构、类结构和虚函数实现对象系统。  
  https://docs.gtk.org/gobject/tutorial.html
- FreeRTOS Direct-to-Task Notifications：任务通知是 ISR 唤醒固定任务的轻量机制。  
  https://www.freertos.org/Documentation/02-Kernel/02-Kernel-features/03-Direct-to-task-notifications/01-Task-notifications
- `zhaoming-embedded` ch15 platform 示例：  
  https://github.com/ZhaoChengBo/zhaoming-embedded/tree/master/oop-in-c/code/15-platform

## 21. 规范执行原则

遇到分层争议时，按以下顺序判断：

1. 谁拥有状态，代码就放谁那里。
2. 谁选择硬件资源，谁就是 Board。
3. 谁调用 HAL/寄存器，谁就必须在 Platform 后端。
4. 谁表达业务语义，谁就不能在 Platform。
5. 谁只提供稳定抽象，谁就不能依赖具体实现。
6. 中断里只做必要动作，复杂工作交给任务。
7. 抽象必须隔离真实变化；不隔离变化的抽象应删除。

