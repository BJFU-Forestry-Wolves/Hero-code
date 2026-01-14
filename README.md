# Hero-robot 固件（北京林业大学 森林狼战队） 🚀

**简要说明**

这是英雄机器人（Hero）基于 STM32F4 的固件代码仓库，使用 STM32 HAL 驱动与 FreeRTOS 做基础任务调度，项目以 Keil MDK (UVision) 为主要开发/构建环境。

---

## 目录（快速导航）
- 项目概览
- 构建与调试指南 🔧
- 项目结构与关键文件 📁
- 常见问题与排查 💡
- 贡献说明与许可证 ✅

---

## 项目概览
- 平台：STM32F4 系列（启动文件位于 `MDK-ARM/startup_stm32f407xx.s`）
- 驱动：使用 STM32 HAL（`Drivers/STM32F4xx_HAL_Driver`）与 CMSIS（`Drivers/CMSIS`）
- 操作系统：FreeRTOS（配置文件：`Inc/FreeRTOSConfig.h`）
- 构建系统：Keil MDK 项目文件位于 `MDK-ARM/Hero.uvprojx` 和 `MDK-ARM/Hero.uvoptx`

> ⚠️ 注意：原始仓库提示“使用 CV6 编译器时需注意与 FreeRTOS 的兼容性”，请在构建前确认你所用的 Keil 编译器版本与项目配置兼容，并检查 `FreeRTOSConfig.h` 中的配置项。

---

## 构建与调试（快速指南）
1. 克隆仓库并进入目录：

```bash
git clone https://github.com/BJFU-Forestry-Wolves/Hero-code.git
cd Hero-code
```

2. 打开 Keil MDK：
   - 打开 `MDK-ARM/Hero.uvprojx`，选择合适的目标（Debug/Release）与编译器工具链，点击 Build。

3. 烧写/调试：
   - 使用 ST-Link 或 J-Link 等调试器，在 Keil 中选择 Debug -> Start/Stop Debug Session，然后 Download 到设备并运行。

4. 清理已被跟踪的构建产物（如果仓库中已有编译产物被提交过）：

```bash
# 小心使用：此命令会从 git 索引中移除所有被忽略的文件（但保留在本地）
git rm -r --cached .
git add .
git commit -m "chore: remove build artifacts from tracking"
```

---

## 项目结构（简要说明）
- `Inc/`：全局头文件（外设、系统配置等）
- `Src/`：源码实现（外设驱动、系统文件、应用层逻辑）
- `Drivers/`：HAL、CMSIS 与第三方驱动
- `Algorithm/`,`Application/`：算法与应用逻辑模块
- `Periphal/`,`Modules/`：外设封装与模块化接口
- `MDK-ARM/`：Keil 项目文件与启动汇编
- `gimbal_task/`：针对云台的任务编译产物（可选，供调试/快速构建）
- `.gitignore`：已配置忽略 `.vscode/` 与各种编译产物（已补充中文注释）

---

## 关键文件清单
- `Hero.ioc`：CubeMX 配置文件（若需要可用 CubeMX 打开并重新生成）
- `Inc/stm32f4xx_hal_conf.h`：HAL 配置
- `Inc/FreeRTOSConfig.h`：FreeRTOS 配置
- `Src/main.c`：系统初始化与任务创建入口
- `MDK-ARM/Hero.uvprojx`：Keil 工程文件

---

## 常见问题与排查建议
- 构建失败（缺少头文件或库）：确认 `Drivers/` 与 `Inc/` 已包含在 Keil 的包含路径中。
- FreeRTOS 运行异常：检查 `FreeRTOSConfig.h` 的时钟、堆栈大小与优先级配置；若使用 CV6 编译器出现问题，尝试使用与项目兼容的工具链或参考 FreeRTOS 官方兼容说明。
- 运行时崩溃（HardFault/MemoryFault）：使用 Keil 调试器获取回溯，检查中断优先级与 HAL 的中断配置（`stm32f4xx_hal_conf.h` 中的中断优先级分组）。

---

## 开发规范与贡献（简短）
- 提交信息采用类型前缀（例如：`feat:`、`fix:`、`docs:`、`chore:`）。
- 先在本地建立分支、实现修改并测试，通过后发起 Pull Request 以便代码审查。

---

## 许可证 & 联系方式
- 本仓库未在根目录显示明确许可证文件（如果需要，请添加 `LICENSE`）。
- 如果你是本团队成员或需要帮助，请在仓库 Issues 中提交问题或联系项目维护者。
- 联系邮箱：leexian7137@outlook.com

**Copyright © 2025 Jees996 (Leexian) @ BJFU Forestry Wolves. All Rights Reserved.**

---


