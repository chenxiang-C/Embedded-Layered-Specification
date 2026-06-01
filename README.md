# opp_rtos_stm32

`opp_rtos_stm32` 是一个基于 STM32G431 + FreeRTOS + STM32 HAL 的嵌入式 C 工程。工程使用 Keil MDK-ARM 管理构建，同时保留 STM32CubeMX `.ioc` 配置。

## 工程特点

- 采用分层架构组织业务、服务、设备、平台和 OS 适配代码。
- 使用 C 语言面向对象风格：`struct` 嵌入、`ops` 函数表、base 统一接口和 `container_of`。
- 通过 `Platform/Arch/stm32` 隔离 STM32 HAL 和 CubeMX 生成代码。
- 通过 `Board` 层完成具体设备实例化、硬件资源绑定和初始化顺序管理。
- 通过 `Osal` 层隔离 FreeRTOS 任务和临界区接口。

## 目录说明

```text
App/          应用层，任务入口和产品业务流程
Services/     服务层，协议解析、数据处理和业务服务 API
Devices/      设备层，具体设备对象和驱动对象
Components/   组件层，base、ops、统一接口和通用工具
Board/        板级装配层，静态实例、资源绑定和 getter
Platform/     平台抽象层，GPIO、UART 等硬件能力 API
Osal/         OS 适配层，FreeRTOS 相关封装
Core/         STM32CubeMX 生成代码
Drivers/      STM32 HAL/CMSIS 驱动
Middlewares/  FreeRTOS 中间件
MDK-ARM/      Keil MDK 工程文件
Docs/         工程文档和分层规范
```

## 主要工程文件

- CubeMX 配置：`opp_rtos_stm32.ioc`
- Keil 工程：`MDK-ARM/opp_rtos_stm32.uvprojx`
- Keil 配置：`MDK-ARM/opp_rtos_stm32.uvoptx`
- 启动文件：`MDK-ARM/startup_stm32g431xx.s`
- 分层规范：[Docs/代码分层规范说明.md](Docs/代码分层规范说明.md)

## 构建方式

推荐使用 Keil uVision 打开：

```text
MDK-ARM/opp_rtos_stm32.uvprojx
```

命令行全量构建示例：

```powershell
& 'D:\Keil5\UV4\UV4.exe' -r 'MDK-ARM\opp_rtos_stm32.uvprojx' -t 'opp_rtos_stm32'
```

构建产物位于 `MDK-ARM/opp_rtos_stm32/`，该目录属于生成输出，不提交到仓库。

## 分层约束

开发新模块前请先阅读：

- [Docs/代码分层规范说明.md](Docs/代码分层规范说明.md)

核心原则：

- App 不直接包含 `main.h`、`gpio.h`、`usart.h` 或 HAL 头文件。
- Services 不直接调用 HAL，不选择板级硬件资源。
- Devices 通过 Platform API 访问硬件能力。
- Components 不依赖任何上层或硬件后端。
- Board 只做对象装配和资源绑定。
- Platform 后端是唯一允许直接调用 STM32 HAL 的项目代码位置。

