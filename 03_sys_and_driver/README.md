# 后续阶段：系统移植与 Linux 驱动开发（野火鲁班猫 4 · RK3588S）

> **目标硬件**：野火 **LubanCat 4（RK3588S · 16GB RAM + 128GB eMMC）**。
> **本地已备好官方配套源码**：`e:\linux应用驱动开发学习\学习资料\lubancat_rk_code_storage\linux_driver\` 与 `quick_start\`（详见 [鲁班猫 4 资料库](../docs/resources_lubancat4.md)）。

---

## 核心学习模块规划

1. **开箱与交叉编译环境**：
   - 串口调试（USB 转 TTL）与网口 SSH 远程登录、`scp`/`rsync` 传文件。
   - 宿主机（x86_64 WSL2）到目标机（aarch64 ARM64）交叉编译工具链配置与实测。
   - `Bootloader (U-Boot) → Linux Kernel → RootFS → App` 完整启动链路与内核编译（**编译 RK3588 内核与 SDK 时务必放入 WSL 原生目录 `~/work` 下，不要放 `/mnt/e/` 中文路径**）。
2. **Linux 驱动核心骨架（对照野火 `linux_driver/` 实操）**：
   - 内核模块（`01_helloworld` / `02_parameter`、`insmod`/`rmmod`/`dmesg`）与 `copy_to_user`/`copy_from_user`。
   - 字符设备驱动框架（`03_chardev` / `04_moredev` / `05_chardev_led`、`cdev`、`file_operations`、`class_create`/`device_create`、`ioctl`）。
   - 设备树（DTS）与 `platform` 平台总线驱动模型（`06_device_model` / `07_platform_driver` / `08_device_tree` / `10_device_tree_overlays`）。
   - 并发与外设驱动实战：原子操作、自旋锁、信号量、互斥体、内核定时器、中断与 I2C/SPI 传感器驱动。
3. **发挥 RK3588S 16G+6T NPU 优势（可选加分项）**：
   - 结合 `python_lubancat_RK_tutorial_code/ai/` 及瑞芯微 RKNN-Toolkit2，体验端侧视觉推理或 C/C++ 边缘应用落地。
