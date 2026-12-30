# 第 2–3 周：Linux 系统编程与网络底座（前置打底）

> **前置条件**：完成第 1 周的 Linux 基础命令、Makefile/CMake、GDB/Valgrind 及 C 语言底层内存/指针实验。

本阶段核心目标是把看懂真实 Linux C 开源项目的**四大系统编程底座**打扎实（全部在 WSL2 Ubuntu 上用最小原生实验跑通现象即可）。这 2 周一过，我们再一起从 GitHub 筛选较新且含金量高的成熟纯 C 开源项目作为正式研读与二次开发载体。

---

## 一、第 2 周：文件 I/O、多进程与 IPC 底座

1. **文件 I/O 与文件描述符（FD）**：
   - `open` / `read` / `write` / `lseek` / `close` 系统调用与标准 I/O（`fopen`/`fread`）的缓冲区别。
   - 理解进程级文件描述符表（`0=stdin`、`1=stdout`、`2=stderr`）、`dup2` 重定向以及 `fcntl` 设置非阻塞（`O_NONBLOCK`）。
2. **多进程控制**：
   - `fork()` 写时复制（COW）语义、父子进程返回值差异。
   - `exec` 族函数替换进程镜像、`wait` / `waitpid` 回收子进程资源。
   - 彻底搞懂**僵尸进程（Zombie）**产生原因与危害、**孤儿进程**如何被托管。
3. **进程间通信（IPC）**：
   - 匿名管道 `pipe` 与命名管道 `FIFO`。
   - 信号机制（`SIGINT`、`SIGCHLD`、`SIGPIPE` 处理，推荐用 `sigaction`）。
   - 共享内存（`shm_open` + `mmap`），理解为什么它是速度最快的 IPC 方式。

---

## 二、第 3 周：多线程同步与网络编程底座

1. **POSIX 多线程（`pthread`）与并发同步**：
   - `pthread_create` / `pthread_join` / `pthread_detach`。
   - 竞态条件复现与互斥锁（`pthread_mutex_t`）。
   - 条件变量（`pthread_cond_t`）解决忙等，亲手跑通一个最小**生产者-消费者模型**（理解为什么 `while` 判断条件而不是 `if`）。
2. **TCP/UDP 网络编程基础**：
   - 网络字节序（`htonl`/`htons`/`ntohl`/`ntohs`）与 IP 地址转换（`inet_pton`/`inet_ntop`）。
   - TCP 服务端/客户端标准流程：`socket` → `bind` → `listen` → `accept` / `connect`，理解三次握手、四次挥手以及 `SO_REUSEADDR` 解决 `TIME_WAIT` 端口占用。
   - 理解 TCP 字节流粘包/半包问题与简单帧边界处理。
3. **I/O 多路复用入门（看懂现代网络库的核心钥匙）**：
   - 理解为什么单线程阻塞 `read` 无法服务多客户端，对比 `select`、`poll` 与 **`epoll`**。
   - 跑通 `epoll_create1` / `epoll_ctl` / `epoll_wait` 最简非阻塞回显实验，搞清水平触发（LT）与边缘触发（ET）配合 `EAGAIN` 的基本机制。

---

## 三、第 3 周结束后的衔接

完成上述四大底座后，你已经具备读懂主流 Linux C 工程代码的前置条件。届时我们将结合你的兴趣方向，在 GitHub 上筛选较新、活跃、结构清晰且贴近求职岗位的成熟开源项目（例如现代事件循环库、边缘 MQTT 消息总线、嵌入式日志/监控代理或工业协议栈）正式进入项目实战。
