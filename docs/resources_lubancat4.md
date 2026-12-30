# 鲁班猫 4（RK3588S · 16GB+128GB）专属学习资料库与权威网站

> **本机硬件**：野火 **LubanCat 4（鲁班猫 4，RK3588S · 16GB RAM + 128GB eMMC）**。
> **已下载到本地的官方例程**：位于同级文件夹 `e:\linux应用驱动开发学习\学习资料\lubancat_rk_code_storage\`（约 767 MB，2,208 个官方源码与测试例程文件，浅克隆自野火官方 Gitee 镜像）。

---

## 一、已下载到本地的野火官方源码导览

以下全部代码已经保存在本地目录 `e:\linux应用驱动开发学习\学习资料\lubancat_rk_code_storage\`，随时可以在 VS Code 或 WSL2 中直接打开阅读、搜索和编译对照（独立存放在 `学习资料/` 中，不会污染 `学习记录网站/` 里的个人 Git 笔记提交）：

| 本地子目录 | 核心内容 | 对应学习阶段 |
| :--- | :--- | :--- |
| `base_linux/` | `hello`、`makefile`、`file_io`、`system_programing`（进程/线程/IPC/网络）、`gpio`/`i2c`/`spi`/`uart`/`pwm` 应用层操作 | **第 1–3 周打底 & 上板后应用实战** |
| `quick_start/` | `uart`、`i2c`、`spi`、`can`、`rs485`、`wifi-ap` 快速验证代码 | **快递到货开箱验板** |
| `linux_driver/` | 从 `01_helloworld`、`03_chardev`、`07_platform_driver`、`08_device_tree` 到 `11_atomic`、`12_spinlock`、`14_mutex`、`15_timer` 等全套标准驱动 | **后续 Linux 驱动开发阶段** |
| `expansion_board/` & `test/` | `camera`、`dht11`、`mqtt`、`i2c_oled`、`spi_oled`、`key_buzzer` 等传感器与外设实验 | **驱动与应用综合练手** |
| `python_lubancat_RK_tutorial_code/` | 含 `ai/`（RKNN 模型推理示例）、`io/`、`libdemo/` | **后续 6T NPU 端侧 AI 体验** |
| `lubancat_qt_tutorial_code/` | Qt 跨平台图形界面例程（按需选学） | **可选 GUI 进阶** |

---

## 二、野火官方在线全套教材（直接浏览器阅读，体验优于 PDF）

野火采用现代化 Sphinx 在线文档站，图片清晰、代码块一键复制且持续更新，建议加入浏览器书签：

- **野火鲁班猫 RK 系列在线教材总索引**：<https://doc.embedfire.com/products/link/zh/latest/linux/ebf_lubancat_doc.html>
- **《快速使用手册—基于 LubanCat-RK3588 系列板卡》**（开箱、烧录、串口/SSH 登录、网络与风扇配置）：<https://doc.embedfire.com/linux/rk3588/quick_start/zh/latest/>
- **鲁班猫系列硬件规格与选型资料**：<https://doc.embedfire.com/lubancat-rk/hardware/ebf_lubancat_rk_hardware/zh/latest/>
- **野火官方源码组织主页**：[GitHub - LubanCat](https://github.com/LubanCat) / [Gitee - LubanCat](https://gitee.com/LubanCat)

---

## 三、野火官方百度网盘（快递到货前只需挑着下载 3 样！）

- **鲁班猫 RK 系列官方资料盘**：<https://pan.baidu.com/s/19t8AZV9SYTdjn2uObBiSGA>（提取码：`hslu`）
- **鲁班猫 RK 系列官方视频盘**：<https://pan.baidu.com/s/1Tt615yaBmWnb455lma-pgg>（提取码：`uj1j`，亦可在 B 站搜索“野火电子”直接在线看）

> ⚠️ **防塞爆硬盘提醒**：网盘里有 Android、OpenHarmony 和多个历史版本的几十 GB 系统镜像，**千万不要全选下载**！在快递到达之前，你只需要提前从网盘里挑出这 **3 个最小必备文件** 放到本地即可：
> 1. **鲁班猫 4 硬件原理图与 40Pin 引脚分布图 PDF**（放入 `学习资料/原理图与手册/`，仅几 MB，接线防烧板必备）；
> 2. **瑞芯微烧录工具包**（`RKDevTool` + `DriverAssitant` USB 驱动，放入 `学习资料/烧录工具与镜像/`，重装系统救砖必备）；
> 3. **1 份鲁班猫 4 官方最新 Ubuntu 或 Debian 系统镜像**（放入 `学习资料/烧录工具与镜像/`；出厂板子 128GB eMMC 里通常已预装好系统，插电即可开机体验，镜像用来后续折腾重装）。

---

## 四、快递到货开箱前检查单（16G+128G 顶配版）

等快递送达后，按以下顺序操作最稳（避免烧板或踩供电坑）：
1. **先装好散热片与风扇**，再核对电源规格（确认输出电压与接口匹配），严禁带电拔插 GPIO 杜邦线；
2. 用 **USB 转 TTL 串口模块** 连接电脑与鲁班猫 4 的调试串口（确认 TX 接 RX、RX 接 TX、GND 接 GND），或直接插网线从路由器后台查看板子 IP 后用本机 WSL2 执行 `ssh cat@<板子IP>` 登录；
3. 进系统后第一时间运行 `uname -a && free -h && df -h`，核实内核版本、**16GB 内存**与 **128GB eMMC** 容量无误。

---

## 五、全网主流免费嵌入式 Linux 权威网站书签

| 阶段 / 用途 | 网站名称与直链 | 什么时候查它？ |
| :--- | :--- | :--- |
| **C 语言补漏** | [网道 C 语言教程](https://wangdoc.com/clang) | 指针、结构体、内存管理、预处理器有概念模糊时 |
| **Linux API 权威字典** | [man7.org 在线手册页](https://man7.org/linux/man-pages/) | 写 `open`/`fork`/`pthread`/`epoll` 查参数与错误码 |
| **网络编程经典入门** | [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/) | 第 3 周学 Socket、字节序、TCP 阻塞/非阻塞通信 |
| **Linux 排错百科** | [ArchWiki（含中文）](https://wiki.archlinux.org) | 遇到 Linux 系统服务、SSH、网络配置疑难杂症时 |
| **国内原理向大百科** | [韦东山 / 百问网在线手册](https://book.100ask.net) | 需要把驱动或系统启动底层逻辑掰开揉碎听懂时 |
| **国际硬核免费课程** | [Bootlin 开源培训资料库](https://bootlin.com/docs/) | 进阶系统移植、驱动、Buildroot、Yocto 国际标准范式 |
| **内核源码在线神器** | [Bootlin Elixir 源码交叉检索](https://elixir.bootlin.com) | 查内核结构体、驱动框架与函数调用链，免下源码秒跳转 |
| **内核一手官方文档** | [Linux Kernel Documentation](https://docs.kernel.org/) | 查阅官方设备树绑定、子系统 API 与内核机制说明 |
