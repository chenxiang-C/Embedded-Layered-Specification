# 嵌入式 C 面向对象分层规范（草案）

状态：草案，待项目负责人确认后转正。

本文档依据 `F:\norm\zhaoming_embedded` 中《C 语言面向对象编程·嵌入式实战》的分层教学，并参考 Zephyr、Linux Kernel、GObject、FreeRTOS 的官方资料和开源工程实践整理。

本文档不替项目负责人擅自决定尚未确认的工程口径。凡是影响目录结构、模块职责边界、代码迁移范围的事项，均以“待确认”标出。

## 1. 目标

本规范用于指导嵌入式 C 工程的模块开发、代码审查、重构和后续自动化代码生成。

核心目标：

- 应用层只表达业务，不直接认识硬件、HAL、CubeMX 生成代码、具体子类。
- 设备能力通过抽象父类、`ops` 函数表和统一接口表达。
- 具体实现通过子类承载，子类通过 `container_of` 从父类指针恢复自身对象。
- Board 层只承担板级装配职责，不沉淀协议、状态机、业务流程。
- BSP/Platform 层是 HAL、寄存器、厂商 SDK 的边界。
- 中断、RTOS 同步、异步事件处理必须有明确上下文，不允许隐式阻塞或竞态。
- 代码结构必须让“换硬件不改应用”成为默认结果。

## 2. 待确认决策项

以下事项未确认前，本文档只给出原则和候选方案，不强行定稿。

### 2.1 规范适用范围

待确认：

- 方案 A：只针对当前 `STM32 + FreeRTOS + HAL` 工程。
- 方案 B：写成跨 `裸机 / FreeRTOS / Zephyr / RT-Thread / Linux` 的通用规范。

本文草案的硬规则以当前 `STM32 + FreeRTOS + HAL` 工程可落地为基线，同时保留跨平台说明。

### 2.2 是否新增独立 Platform 层

待确认：

- 方案 A：沿用当前 `BSP/Inc + BSP/Src`，由 BSP 承担 HAL/寄存器边界。
- 方案 B：新增 `Platform/`，把“芯片/厂商差异”从 `BSP/` 中独立出来。

本文草案暂不创建目录结构，只规定职责边界。

### 2.3 Board 层是否只做绑定

待确认：

- 是否把 `board_xxx.c` 明确限制为对象实例化、硬件资源绑定、子类初始化、父类 getter。
- UART 接收启动、环形缓冲、帧头帧尾判断、任务通知是否必须放入 `Services` 具体对象。

本文草案建议 Board 只做绑定，但在正式规范中需由项目负责人确认。

### 2.4 文档落地方式

待确认：

- 覆盖 `Docs/代码分层说明指导书.md`。
- 新建正式文档并保留旧文档。

本文草案独立保存，不覆盖旧文档。

## 3. 推荐分层模型

### 3.1 当前工程可落地分层

```text
App/
  应用层：任务、业务流程、业务调用

Services/
  服务层/具体实现层：具体子类、协议服务、接收服务、业务服务封装

Components/
  抽象组件层：base 类型、ops 类型、统一接口、通用工具

BSP/
  board 层 + BSP 层：
  board_xxx.c 负责对象装配和硬件资源绑定
  bsp_xxx.c 负责 HAL/寄存器访问封装

Core/
  CubeMX 生成代码：main、gpio、usart、tim、FreeRTOS 入口

Drivers/
  ST HAL/CMSIS

Middlewares/
  FreeRTOS 等第三方中间件
```

### 3.2 若未来新增 Platform 层

该方案待确认。

```text
App/
Services/
Components/
Board/
Platform/
  platform_xxx.h / platform_xxx.c
  arch/stm32/xxx_board.c
  arch/nxp/xxx_board.c
BSP 或 Vendor/
Core/
Drivers/
Middlewares/
```

新增 `Platform/` 的目的不是多套一层，而是当工程需要跨 MCU 厂商复用时，将 STM32 HAL、NXP SDK、GD32 SDK 等差异收拢到 `Platform/arch/<mcu>/`。

如果项目长期只面向单一 STM32 系列，沿用当前 BSP 边界即可。

## 4. 依赖方向

允许依赖方向：

```text
App
  -> Services public API
  -> BSP board API
  -> Components base API
  -> RTOS API

Services concrete/service
  -> Components base API
  -> BSP hardware API
  -> RTOS API（仅当该服务负责异步/同步机制）

BSP board
  -> Services concrete child
  -> Components base API
  -> Core generated handles/macros（仅 .c）

BSP hardware
  -> Core generated headers
  -> HAL / registers

Components base
  -> C standard headers only

Core / Drivers / Middlewares
  -> 厂商或中间件代码
```

禁止方向：

```text
App -> HAL / CubeMX / concrete child / BSP hardware API
Components -> BSP / Services / HAL / CubeMX
公共头文件 -> 不必要的下层实现头
Core/Drivers/Middlewares -> App/Services/Components/BSP
```

## 5. App 层规范

App 层只表达业务流程。

允许：

```c
led_base_on(board_led_get_led1());
log_service_print(board_log_get_uart(), "hello\r\n");
board_loop_wait_frame(portMAX_DELAY);
loop_base_read(board_loop_get_uart_loop(), &byte, 1U);
vTaskDelay(pdMS_TO_TICKS(100U));
```

禁止：

```c
#include "main.h"
#include "gpio.h"
#include "usart.h"
#include "gpio_led.h"
#include "uart_log.h"
#include "loop_buffer.h"
#include "bsp_uart.h"

HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_SET);
HAL_UART_Receive_IT(&huart1, &byte, 1U);
```

规则：

- App 可以创建任务，但任务函数中不得直接操作 HAL。
- App 可以等待服务层提供的事件，例如“完整帧到达”。
- App 不应知道具体数据来自 UART、SPI、DMA 还是模拟输入，除非该业务本身就是硬件测试程序。
- App 不做板级资源选择，例如 `huart1`、`GPIOC`、`GPIO_PIN_8`。
- App 不做中断回调实现。

## 6. Components/Base 层规范

Base 层职责：

- 定义抽象父类结构体。
- 定义 `ops` 函数表。
- 提供统一公共接口。
- 做公共参数防御。
- 不访问任何具体子类字段。

文件命名：

```text
Components/Inc/xxx_base.h
Components/Src/xxx_base.c
```

示例：

```c
struct xxx_base;

typedef int (*xxx_start_func_t)(struct xxx_base *base);
typedef int (*xxx_stop_func_t)(struct xxx_base *base);

struct xxx_ops {
    xxx_start_func_t start;
    xxx_stop_func_t stop;
};

struct xxx_base {
    const struct xxx_ops *ops;
    const char *name;
};
```

硬规则：

- `ops` 字段使用 `const struct xxx_ops *`。
- `ops` 表实例由子类定义为 `static const`。
- Base 公共接口必须检查 `NULL`。
- 必填虚函数未实现时，必须返回错误或触发断言策略。
- 可选虚函数未实现时，必须有明确默认行为。
- Base 层不得包含 `bsp_xxx.h`、`gpio.h`、`usart.h`、`stm32xxxx_hal*.h`、具体子类头。

## 7. Services/具体实现层规范

Services 可以放两类代码：

- 具体子类：如 `gpio_led.c`、`uart_log.c`、`loop_buffer.c`、`uart_frame_rx.c`。
- 面向 App 的服务封装：如 `log_service.c`、`protocol_service.c`。

子类职责：

- 定义具体对象结构。
- 嵌入父类对象。
- 实现父类 `ops` 表。
- 在 init 中调用父类 init。
- 通过 BSP/Platform API 访问硬件。

示例：

```c
struct gpio_led {
    struct led_base base;
    void *gpio_port;
    uint16_t gpio_pin;
    bool is_active_high;
};
```

子类实现函数：

```c
static void gpio_led_on(struct led_base *base)
{
    struct gpio_led *led = NULL;

    if (base == NULL) {
        return;
    }

    led = container_of(base, struct gpio_led, base);
    ...
}
```

硬规则：

- 子类 `.h` 可以包含父类头。
- 子类 `.h` 不应包含 BSP/HAL/CubeMX 头。
- 子类 `.c` 可以包含 BSP 公共头。
- 子类 ops 函数必须为 `static`。
- 子类 ops 表必须为 `static const`。
- 子类从父类指针恢复自身对象必须使用 `container_of`。
- 子类不负责选择 `GPIOC`、`GPIO_PIN_8`、`huart1` 等真实板级资源。

## 8. Board 层规范

Board 层职责建议：

- 创建具体子类对象实例。
- 创建该板真实使用的静态缓冲区、静态对象。
- 绑定真实硬件资源，例如 `GPIOC`、`GPIO_PIN_8`、`huart1`。
- 调用子类 init。
- 保存父类句柄。
- 提供 getter 给 App。

文件命名：

```text
BSP/Inc/board_xxx.h
BSP/Src/board_xxx.c
```

公共头示例：

```c
#ifndef BOARD_LED_H
#define BOARD_LED_H

struct led_base;

void board_led_init(void);
struct led_base *board_led_get_led1(void);

#endif
```

`.c` 示例：

```c
#include "board_led.h"
#include "gpio_led.h"
#include "gpio.h"

static struct gpio_led s_led1;
static struct led_base *s_led1_base;

void board_led_init(void)
{
    gpio_led_init(&s_led1, "led1", GPIOC, GPIO_PIN_8, true);
    s_led1_base = &s_led1.base;
}

struct led_base *board_led_get_led1(void)
{
    return s_led1_base;
}
```

硬规则：

- `board_xxx.h` 不暴露具体子类头、BSP 硬件头、CubeMX 头。
- `board_xxx.c` 可以包含具体子类头和 CubeMX 生成头。
- Board 层变量必须 `static`。
- getter 返回父类指针，不返回子类指针。
- Board 层不应长期沉淀协议解析、帧状态机、RTOS 同步策略。

待确认规则：

- 是否将 UART 接收启动、帧尾判断、任务通知全部从 Board 移入 Services 的 `uart_frame_rx` 类模块。

## 9. BSP/Platform 层规范

BSP/Platform 职责：

- 封装 HAL、寄存器、厂商 SDK。
- 提供项目内部稳定硬件 API。
- 隔离 `UART_HandleTypeDef`、`GPIO_TypeDef`、`GPIO_PIN_*` 等厂商细节。
- 收拢中断入口并分发到项目回调。

文件命名：

```text
BSP/Inc/bsp_xxx.h
BSP/Src/bsp_xxx.c
```

公共头示例：

```c
#ifndef BSP_UART_H
#define BSP_UART_H

#include <stdint.h>

typedef void (*bsp_uart_rx_callback_t)(void *ctx, void *user_ctx);

void bsp_uart_tx(void *ctx,
                 const uint8_t *data,
                 uint16_t size,
                 uint32_t timeout);
void bsp_uart_rx_it(void *ctx, uint8_t *data, uint16_t size);
void bsp_uart_register_rx_callback(void *ctx,
                                   bsp_uart_rx_callback_t callback,
                                   void *user_ctx);

#endif
```

硬规则：

- BSP 公共头尽量不包含 CubeMX/HAL 头。
- BSP `.c` 可以包含 `gpio.h`、`usart.h`、HAL 头。
- BSP `.c` 必须检查指针和长度。
- 阻塞式 HAL API 必须明确阻塞边界。
- 中断回调入口应收口在 BSP 或 Core 用户代码区，不应散落到 App。
- 如果使用 HAL callback 分发，回调注册表必须有容量上限和失败策略。

## 10. C 语言 OOP 规则

### 10.1 封装

- 对外暴露最小必要接口。
- 内部对象、缓冲区、ops 表、helper 函数全部 `static`。
- 公共头不泄露实现细节。

### 10.2 继承

- 子类结构体嵌入父类结构体。
- 工业默认建议父类字段放在第一个成员。
- 即使父类不在第一个字段，向下转型也必须用 `container_of`。

### 10.3 多态

- 父类保存 `const struct xxx_ops *ops`。
- 子类定义 `static const struct xxx_ops xxx_ops`。
- 父类统一接口只通过 `ops` 分发，不 `switch` 具体类型。

### 10.4 向上转型

```c
struct led_base *base = &s_gpio_led.base;
```

Board 层可以做向上转型，并只把父类句柄交给上层。

### 10.5 向下转型

```c
struct gpio_led *led = container_of(base, struct gpio_led, base);
```

只有子类内部 ops 函数允许从父类指针恢复子类对象。

## 11. 初始化顺序规范

当前 STM32 + FreeRTOS 工程建议：

```text
main()
  -> HAL_Init()
  -> SystemClock_Config()
  -> MX_GPIO_Init()
  -> MX_USARTx_UART_Init()
  -> MX_TIMx_Init()
  -> MX_FREERTOS_Init()
      -> default task
          -> app_init()
              -> board_xxx_init()
              -> service_xxx_start()
              -> xTaskCreate(...)
```

规则：

- CubeMX 外设初始化必须早于 Board 绑定。
- Board init 必须早于 App 使用 getter。
- Services 若需要 RTOS 对象，应在 scheduler 可用后初始化。
- ISR 启动接收前，接收对象、缓冲区、回调、任务通知目标必须已准备好。
- init 函数应返回状态码，或明确规定失败后进入错误处理。

## 12. 中断与 RTOS 规范

ISR 中允许：

- 读取硬件状态。
- 保存少量数据到预分配缓冲区。
- 更新轻量状态机。
- 使用 `xTaskNotifyGiveFromISR()`、`xQueueSendFromISR()`、`xSemaphoreGiveFromISR()` 等 FromISR API。
- 调用 `portYIELD_FROM_ISR()`。

ISR 中禁止：

- 阻塞等待。
- 调用普通 `xSemaphoreTake()`、`xQueueSend()` 等非 FromISR API。
- 调用 `printf`、日志服务、阻塞 UART 发送。
- 动态内存分配。
- 复杂协议解析。
- 长循环处理大块数据。

推荐：

- 单个 ISR 唤醒一个固定任务：优先 task notification。
- 多生产者/多消费者：使用 queue、stream buffer、message buffer 或 event group。
- 数据吞吐高：优先 DMA circular buffer + IDLE interrupt + 批量解析。

## 13. UART 帧接收规范

以 `@xxxx*` 帧为例：

推荐流程：

```text
UART ISR
  -> BSP 分发接收完成回调
  -> Services 接收对象写环形缓冲
  -> Services 轻量状态机判断是否看到完整帧
  -> 完整帧到达时通知解析任务
  -> 重新启动接收

App 解析任务
  -> 阻塞等待完整帧事件
  -> 读取缓冲区
  -> 提取 @...*
  -> 校验和业务解析
```

不推荐：

- 每收到一个字节就唤醒任务。
- 中断中做完整协议解析。
- 等收到 `*` 后才把数据放入环形缓冲。
- App 直接操作 UART HAL 回调。

待确认：

- 该 UART 帧接收对象是否标准命名为 `uart_frame_rx`。
- 该模块放在 `Services/` 还是未来独立 `Drivers/`。

## 14. 环形缓冲并发规范

单生产者/单消费者模型：

- ISR 是唯一生产者，只写 `head`。
- 任务是唯一消费者，只写 `tail`。
- 生产者写入顺序：先写数据，再更新 `head`。
- 消费者读取顺序：先判断 `head != tail`，再读数据，再更新 `tail`。
- 保留一个空位区分满/空。

必须记录：

- 缓冲区容量。
- 满时策略：丢新数据、丢旧数据、计数溢出、返回错误。
- 是否允许批量读写。
- 是否允许多个任务读取。

多生产者或多消费者：

- 不允许沿用裸 SPSC 算法。
- 必须使用临界区、锁、RTOS queue/stream buffer，或重构数据流。

## 15. include 规则

原则：

- 谁使用，谁包含。
- 能前向声明就前向声明。
- 公共头自包含，但不泄露下层细节。

公共头允许：

```c
#include <stdint.h>
#include <stdbool.h>
struct xxx_base;
```

公共头谨慎允许：

```c
#include "xxx_base.h"
```

公共头禁止：

```c
#include "gpio.h"
#include "usart.h"
#include "stm32g4xx_hal.h"
#include "gpio_led.h"
#include "uart_log.h"
#include "bsp_uart.h"
```

## 16. 命名规范

文件命名：

```text
App:          app_xxx.h / app_xxx.c
Base:         xxx_base.h / xxx_base.c
Concrete:     concrete_xxx.h / concrete_xxx.c
Service:      xxx_service.h / xxx_service.c
Board:        board_xxx.h / board_xxx.c
BSP:          bsp_xxx.h / bsp_xxx.c
```

符号命名：

- 公共函数必须带模块前缀。
- BSP 函数使用 `bsp_` 前缀。
- Board 函数使用 `board_` 前缀。
- 文件内静态变量使用 `s_` 前缀。
- 布尔变量使用 `is_`、`has_`、`can_` 前缀。
- 宏使用全大写模块前缀。

## 17. `static` 与 `const`

必须 `static`：

- 文件内 helper 函数。
- 子类 ops 函数。
- 子类 ops 表。
- Board 对象实例。
- Board 内部父类句柄。
- 内部缓冲区。

必须 `const`：

- ops 表实例：`static const struct xxx_ops xxx_ops`。
- base 中 ops 指针：`const struct xxx_ops *ops`。
- 不修改的输入 buffer：`const uint8_t *data`。
- 不修改的字符串：`const char *name`。

## 18. 错误处理规范

推荐返回值：

```c
0       成功
< 0     错误
```

规则：

- init 函数必须能表达失败。
- getter 可以返回 `NULL`，上层统一接口必须能防御。
- BSP 不应静默吞掉关键错误；至少提供返回值或错误计数。
- ISR 中错误只能记录轻量状态，不做复杂恢复。
- 对不可能恢复的编程错误，可以使用断言或进入统一错误处理。

## 19. 新增模块流程

以新增 `sensor` 为例：

1. 建立父类：

```text
Components/Inc/sensor_base.h
Components/Src/sensor_base.c
```

2. 建立具体子类：

```text
Services/Inc/ntc_sensor.h
Services/Src/ntc_sensor.c
```

3. 建立 BSP/Platform 访问：

```text
BSP/Inc/bsp_adc.h
BSP/Src/bsp_adc.c
```

4. 建立 Board 绑定：

```text
BSP/Inc/board_sensor.h
BSP/Src/board_sensor.c
```

5. App 使用：

```c
sensor_base_read(board_sensor_get_ntc(), &value);
```

App 不直接 include `ntc_sensor.h`，不直接调用 `bsp_adc_read()`。

## 20. 审查清单

合入前必须检查：

- App 是否没有 `HAL_`、`GPIO_PIN_`、`UART_HandleTypeDef`。
- App 是否没有包含 `main.h`、`gpio.h`、`usart.h`、具体子类头、BSP 硬件头。
- Components 是否完全不依赖 BSP/HAL/CubeMX/Services。
- Board 头是否只暴露 init 和 getter。
- Board `.c` 是否只做绑定和实例化。
- 子类是否嵌入父类。
- 子类是否使用 `static const ops`。
- 子类 ops 函数是否为 `static`。
- 子类是否使用 `container_of`。
- BSP 公共头是否隔离 HAL 类型。
- ISR 是否只做轻量工作。
- RTOS API 是否区分任务上下文和 ISR 上下文。
- 非公共符号是否 `static`。
- 不修改的指针参数是否 `const`。
- Keil rebuild 是否 `0 Error(s), 0 Warning(s)`。

## 21. 推荐搜索命令

检查 App/Components/Services/BSP 公共头是否泄露硬件：

```powershell
rg -n 'HAL_|GPIO[A-Z]|GPIO_PIN_|UART_HandleTypeDef|#include "gpio.h"|#include "usart.h"|stm32.*hal|#include "main.h"' App Components Services BSP\Inc
```

检查公共头是否泄露实现：

```powershell
rg -n '#include "(gpio_led|uart_log|loop_buffer|bsp_gpio|bsp_uart|gpio|usart|main)\.h"' BSP\Inc Services\Inc Components\Inc App\Inc
```

Keil 全量构建：

```powershell
& 'D:\Keil5\UV4\UV4.exe' -r 'MDK-ARM\opp_rtos_stm32.uvprojx' -t 'opp_rtos_stm32'
```

## 22. 外部工程实践依据

Zephyr Device Driver Model 说明其设备模型负责初始化系统中的驱动，并且 UART、SPI、I2C 等驱动类型通过 generic type API 使用；其 `struct device` 将 `config`、`api`、`data` 分离，`api` 映射通用子系统 API 到具体驱动实现。  
参考：https://docs.zephyrproject.org/latest/kernel/drivers/index.html

Linux Kernel Driver Model 证明大型 C 工程会用 driver、device、bus、class 等边界组织设备模型。  
参考：https://www.kernel.org/doc/html/v5.15/driver-api/driver-model/index.html

GObject 官方教程展示了 C 语言中通过实例结构和类结构表达对象、虚函数和继承关系的成熟做法。  
参考：https://docs.gtk.org/gobject/tutorial.html

FreeRTOS Direct-to-Task Notifications 是 ISR 唤醒固定任务的轻量机制，适合“串口接收完成后通知解析任务”这类场景。  
参考：https://www.freertos.org/Documentation/02-Kernel/04-API-references/05-Direct-to-task-notifications/00-RTOS-task-notifications

`zhaoming-embedded` ch15 platform 示例展示了 `drivers/led`、`platform`、`platform/arch/<mcu>` 的分层方式，其中应用层和设备驱动层跨 MCU 不变，MCU 厂家差异收拢在 arch 后端。  
参考：https://github.com/ZhaoChengBo/zhaoming-embedded/tree/master/oop-in-c/code/15-platform

## 23. 转正条件

本文档转为正式规范前，必须完成：

1. 项目负责人确认第 2 章四个待确认决策项。
2. 根据确认结果删除不适用方案。
3. 若选择新增 `Platform/`，补充目录迁移规则。
4. 若选择当前 `BSP/` 结构，明确 BSP 与 Board 在同一目录下的命名隔离规则。
5. 用当前工程跑一遍第 21 章搜索命令。
6. Keil 全量 rebuild 通过。

