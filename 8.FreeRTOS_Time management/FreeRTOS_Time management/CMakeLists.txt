# 设置目标系统为通用（无操作系统）
set(CMAKE_SYSTEM_NAME Generic)
# 设置系统版本号
set(CMAKE_SYSTEM_VERSION 1)
# 指定 CMake 最低版本要求
cmake_minimum_required(VERSION 3.19)

# 指定交叉编译工具链
set(CMAKE_C_COMPILER arm-none-eabi-gcc)          # C 编译器
set(CMAKE_CXX_COMPILER arm-none-eabi-g++)        # C++ 编译器
set(CMAKE_ASM_COMPILER arm-none-eabi-gcc)        # 汇编编译器
set(CMAKE_AR arm-none-eabi-ar)                   # 静态库归档工具
set(CMAKE_OBJCOPY arm-none-eabi-objcopy)         # 目标文件格式转换工具
set(CMAKE_OBJDUMP arm-none-eabi-objdump)         # 目标文件反汇编工具
set(CMAKE_SIZE arm-none-eabi-size)               # 程序体积分析工具
# 编译目标类型为静态库，跳过编译器可执行性测试
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# 设置输出可执行文件后缀为 .elf（裸机 ARM 约定）
set(CMAKE_EXECUTABLE_SUFFIX ".elf")

# 项目定义：支持 C、C++ 和汇编语言
project(REF_RTOS C CXX ASM)
# 设置 C++ 标准为 C++17
set(CMAKE_CXX_STANDARD 17)
# 设置 C 标准为 C11
set(CMAKE_C_STANDARD 11)

# 硬件浮点支持（Cortex-M4F）
add_compile_definitions(ARM_MATH_CM4;ARM_MATH_MATRIX_CHECK;ARM_MATH_ROUNDING)
add_compile_options(-mfloat-abi=hard -mfpu=fpv4-sp-d16)
add_link_options(-mfloat-abi=hard -mfpu=fpv4-sp-d16)

# CPU 架构选项
add_compile_options(-mcpu=cortex-m4 -mthumb)
# 代码优化选项：独立段、禁用公共段、不限制错误消息长度、开启所有警告
add_compile_options(-ffunction-sections -fdata-sections -fno-common -fmessage-length=0 -Wall)

# 根据构建类型设置优化级别
if ("${CMAKE_BUILD_TYPE}" STREQUAL "Release")
    message(STATUS "Release 模式：速度最大化优化")
    add_compile_options(-Ofast)
elseif ("${CMAKE_BUILD_TYPE}" STREQUAL "RelWithDebInfo")
    message(STATUS "RelWithDebInfo 模式：速度优化 + 调试信息")
    add_compile_options(-Ofast -g)
elseif ("${CMAKE_BUILD_TYPE}" STREQUAL "MinSizeRel")
    message(STATUS "MinSizeRel 模式：代码体积最小化优化")
    add_compile_options(-Os)
else ()
    message(STATUS "Debug 模式：最小优化 + 完整调试信息")
    add_compile_options(-Og -g -DDEBUG)
endif ()

# 头文件搜索路径
include_directories(
        Core/Inc                                       # 核心外设初始化头文件
        Drivers/STM32F4xx_HAL_Driver/Inc               # HAL 驱动头文件
        Drivers/STM32F4xx_HAL_Driver/Inc/Legacy         # HAL 驱动旧版头文件
        Drivers/CMSIS/Device/ST/STM32F4xx/Include       # CMSIS 设备头文件
        Drivers/CMSIS/Include                           # CMSIS 核心头文件
        Middlewares/Third_Party/FreeRTOS/Source/include  # FreeRTOS 内核头文件
        Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2  # FreeRTOS CMSIS-RTOS V2 接口
        Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F  # FreeRTOS Cortex-M4F 移植层
        Bsp                                             # 板级支持包
        Bsp/KEY                                         # 按键驱动
        Bsp/EXTI                                        # 外部中断 驱动
        Bsp/LED                                         # LED 驱动
        Bsp/TIMER                                       # 定时器 驱动
        SYSTEM                                          # 系统支持包
        SYSTEM/delay                                    # 延时头文件
        SYSTEM/usart                                    # USART 头文件
        SYSTEM/sys                                      # 系统头文件   
        UserApp                                         # 用户应用层
        UserApp/protocols                               # 通信协议
)

# 预处理器宏定义
add_definitions(-DUSE_HAL_DRIVER -DSTM32F429xx -DSTM32F4xx -DSTM32_THREAD_SAFE_FREERTOS_ALLOW_LOCKS)

# 自动收集所有源文件（递归搜索）
file(GLOB_RECURSE SOURCES
        "startup/*.*"          # 启动汇编文件
        "Drivers/*.*"          # HAL / CMSIS 驱动
        "Core/*.*"             # STM32CubeMX 生成的核心代码
        "UserApp/*.*"          # 用户应用代码
        "Middlewares/*.*"      # 中间件（FreeRTOS）
        "Bsp/*.*"              # 板级支持包
        "SYSTEM/*.*"           # 系统支持包
        "newlib_lock_glue.c"   # Newlib 线程安全锁粘合层
)

# 排除所有模板文件（如 RTC 时基模板，本项目使用 TIM 时基）
list(FILTER SOURCES EXCLUDE REGEX ".*template.*")

# FreeRTOS 只能使用一种堆实现，保留 heap_4.c，排除其余
list(FILTER SOURCES EXCLUDE REGEX ".*MemMang/heap_[^4]\\.c")

# 链接脚本路径
set(LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/STM32F429XX_FLASH.ld)

# 链接器选项
add_link_options(-Wl,-gc-sections,--print-memory-usage,-Map=${PROJECT_BINARY_DIR}/${PROJECT_NAME}.map)
add_link_options(-mcpu=cortex-m4 -mthumb)
add_link_options(-T ${LINKER_SCRIPT})
add_link_options(-specs=nano.specs -specs=nosys.specs -u _printf_float)

# 生成可执行文件
add_executable(${PROJECT_NAME} ${SOURCES})

# 输出文件路径
set(HEX_FILE ${PROJECT_BINARY_DIR}/${PROJECT_NAME}.hex)
set(BIN_FILE ${PROJECT_BINARY_DIR}/${PROJECT_NAME}.bin)

# 构建后处理：生成 HEX 和 BIN 文件（用于烧录）
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} -Oihex $<TARGET_FILE:${PROJECT_NAME}> ${HEX_FILE}
        COMMAND ${CMAKE_OBJCOPY} -Obinary $<TARGET_FILE:${PROJECT_NAME}> ${BIN_FILE}
        COMMENT "生成 ${HEX_FILE} 和 ${BIN_FILE}")
