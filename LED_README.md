# LED Control Program - led4

## 概述 (Overview)

这是一个重构后的 LED 控制程序，采用模块化设计，使用 `led8.h/led8.c` 提供的接口来控制 GPIO 端口。

## 文件结构 (File Structure)

- **led8.h**: 模块头文件，定义了 GPIO 端口操作的接口
- **led8.c**: 模块实现文件，提供端口打开、写入、关闭和释放功能
- **led4.c**: 主程序，实现 LED 流水灯序列效果
- **Makefile**: 编译配置文件

## 功能说明 (Features)

### LED 序列 (LED Sequence)
程序实现了 6 步流水灯序列：
1. **13**: LED1 和 LED3 点亮 (0x05)
2. **24**: LED2 和 LED4 点亮 (0x0A)
3. **35**: LED3 和 LED5 点亮 (0x14)
4. **46**: LED4 和 LED6 点亮 (0x28)
5. **57**: LED5 和 LED7 点亮 (0x50)
6. **68**: LED6 和 LED8 点亮 (0xA0)

每一步持续 300ms，然后循环重复。

### GPIO 端口映射 (GPIO Port Mapping)
- **GPH2 (0x56000070)**: 控制 LED1-4 (低 4 位)
- **GPH3 (0x56000074)**: 控制 LED5-8 (高 4 位)

### LED 点亮原理 (LED Lighting Principle)
LEDs 采用低电平点亮方式，因此需要对位进行取反操作 (~led_bits)。

## 编译 (Compilation)

```bash
make
```

编译后会生成 `led4` 可执行文件。

## 运行 (Usage)

```bash
sudo ./led4
```

**注意**: 需要 root 权限才能访问 `/dev/mem` 设备文件。

按 `Ctrl+C` 停止程序。

## 清理 (Clean)

```bash
make clean
```

## API 说明 (API Documentation)

### open_port_device()
```c
port_device_t* open_port_device(uint32_t port_address);
```
打开指定地址的 GPIO 端口设备，返回设备句柄。

### port_write()
```c
void port_write(port_device_t *device, uint32_t value);
```
向指定端口写入数值。

### close_port_device()
```c
void close_port_device(port_device_t *device);
```
关闭端口设备，释放映射的内存。

### free_port_device()
```c
void free_port_device(port_device_t *device);
```
释放设备结构体内存。

## 技术细节 (Technical Details)

- 使用 `mmap()` 映射物理内存地址到用户空间
- 使用 `usleep()` 实现精确的 300ms 延迟
- 支持信号处理 (SIGINT, SIGTERM)，优雅退出
- 退出时自动关闭所有 LED (写入 0x0F)

## 硬件要求 (Hardware Requirements)

适用于具有 GPH2/GPH3 端口的嵌入式 Linux 系统，如：
- Samsung S3C2440
- 类似的 ARM 开发板

## 安全提示 (Safety Notes)

- 直接访问物理内存存在风险，请谨慎操作
- 确保在正确的硬件平台上运行
- 建议先在测试环境中验证
