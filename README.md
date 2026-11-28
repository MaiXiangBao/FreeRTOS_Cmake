# STM32 / FreeRTOS 工程编译与烧录

仓库中的示例工程各自独立。请选择包含 `CMakeLists.txt` 的工程目录，并在该目录中执行以下步骤。不要直接在仓库根目录构建。

## 1. 准备工具

安装并确保以下工具已加入 `PATH`：

- CMake（3.19 或更高版本）
- Ninja
- Arm GNU Toolchain（包含 `arm-none-eabi-gcc`、`arm-none-eabi-objcopy` 等）
- OpenOCD

可在 PowerShell 检查前三项：

```powershell
cmake --version
ninja --version
arm-none-eabi-gcc --version
openocd --version
```

## 2. 进入要编译的工程目录

例如编译基础工程：

```powershell
cd "C:\Users\16954\Desktop\FreeRTOS_Study\FreeTROS_BASE"
```

或者选择某一个示例工程：

```powershell
cd "C:\Users\16954\Desktop\FreeRTOS_Study\1.FreeRTOS_TaskCreat and Delete\TaskCreat and Delete(Dynamic)"
```

确认当前目录有 `CMakeLists.txt`：

```powershell
Get-ChildItem CMakeLists.txt
```

## 3. 使用 Ninja 配置并编译

在工程目录中首次构建时运行：

```powershell
mkdir build
cd build
cmake -G Ninja ..
cmake --build .
```

如果 `build` 目录已经存在，不必再次运行 `mkdir build`；进入已有目录后重新执行 `cmake -G Ninja ..` 和 `cmake --build .` 即可。

编译完成后，当前工程的 `.elf`、`.hex`、`.bin` 和 `.map` 文件会生成在 `build` 目录中。

## 4. 使用 OpenOCD 烧录

保持当前目录在工程的 `build` 子目录，并连接好 ST-Link 与目标板。运行：

```powershell
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c "program REF_RTOS.hex verify reset exit"
```

本仓库这些工程的 CMake 目标名为 `REF_RTOS`，因此生成的 HEX 文件名是 `REF_RTOS.hex`。如果所选工程生成了其他名称，请将命令中的文件名替换为 `build` 目录中实际生成的 `.hex` 文件名。例如，只有实际文件名为 `Core-STM32F4.hex` 时，才使用：

```powershell
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c "program Core-STM32F4.hex verify reset exit"
```

OpenOCD 成功写入并验证后会复位目标板并退出。若找不到 `interface/stlink.cfg` 或 `target/stm32f4x.cfg`，请检查 OpenOCD 是否正确安装及其脚本目录配置。
