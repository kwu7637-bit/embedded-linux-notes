# 第 1 周 Day 1：WSL2 工具链、Linux 基础命令与 C 内存实验（约 4 小时）

今天的唯一目标：**在 WSL2 Ubuntu 里配齐编译调试工具，迈出脱离 Windows IDE、在纯 Linux 命令行下编译、单步调试与观察底层内存的第一步。**

---

## 任务 1：安装并验证 WSL2 Ubuntu 工具链（约 20 分钟）

打开 Windows 开始菜单中的 **Ubuntu** 终端，输入以下命令（需输入 Ubuntu 用户密码）：

```bash
sudo apt update && sudo apt install -y build-essential gdb cmake valgrind sqlite3 libsqlite3-dev manpages-dev
```

验证关键工具全部就位：

```bash
gcc --version && make --version && cmake --version && gdb --version && valgrind --version
```

---

## 任务 2：用 10 个核心 Linux 命令热身（约 30 分钟）

逐行敲一遍下面这组命令，边敲边看终端输出（不要直接复制粘贴整段，亲手敲一遍形成肌肉记忆）：

```bash
# 1. 进入今日实验目录（注意 Windows 的 E 盘在 WSL 里是 /mnt/e）
cd /mnt/e/linux应用驱动开发学习/学习记录网站/01_linux_c_basics/week1_day1_env_and_gcc

# 2. 确认当前路径与文件列表
pwd
ls -lh

# 3. 练习创建/复制/查看/搜索/删除临时目录
mkdir -p playground
cp 01_gcc_4steps.c playground/test.c
cat playground/test.c
grep -n "add_numbers" playground/test.c
rm -rf playground

# 4. 学会查官方权威手册（按 q 退出手册，用 /关键字 搜索）
man 3 printf
```

---

## 任务 3：亲眼拆解 GCC 编译四步（约 1 小时）

用 `01_gcc_4steps.c` 一步步执行预处理、编译、汇编、链接，并查看每一步生成的中间产物：

```bash
# 第 1 步：预处理（观察 #define 宏被替换、stdio.h 被展开到数千行、注释消失）
gcc -E 01_gcc_4steps.c -o 01_gcc_4steps.i
tail -n 30 01_gcc_4steps.i

# 第 2 步：编译为汇编代码（观察 C 代码变成 x86_64 汇编指令）
gcc -S 01_gcc_4steps.i -o 01_gcc_4steps.s
cat 01_gcc_4steps.s

# 第 3 步：汇编为二进制目标文件 .o（用 file 命令看文件属性）
gcc -c 01_gcc_4steps.s -o 01_gcc_4steps.o
file 01_gcc_4steps.o

# 第 4 步：链接生成可执行程序并运行
gcc 01_gcc_4steps.o -o step_demo
./step_demo

# 清理中间产物
rm -f 01_gcc_4steps.i 01_gcc_4steps.s 01_gcc_4steps.o step_demo
```

---

## 任务 4：C 内存四区、结构体对齐与 GDB/Valgrind 首秀（约 2 小时）

### 1. 编译运行内存观察实验
```bash
gcc -std=c11 -Wall -Wextra -g 02_c_memory_and_align.c -o mem_demo
./mem_demo
```

运行后重点对照观察屏幕输出：
- 代码段、`.data`、`.bss`、堆区、栈区的真实 16 进制地址分别落在哪一块？栈区地址和堆区地址哪个大、哪个小？
- 同样包含 1 个 `int` 和 2 个 `char` 的 `StructBad` 和 `StructGood`，为什么总字节数差了 4 字节（8 vs 12）？
- 数组 `arr` 和退化成指针的 `ptr` 在 `sizeof` 上为什么结果不同？
- `0x12345678` 在内存中低地址存的第一个字节是 `0x78` 还是 `0x12`？

### 2. 用 GDB 单步调试一次
```bash
gdb ./mem_demo
```
进入 `(gdb)` 后依次输入下面命令体会断点与变量查看：
```text
b main
r
n
n
p g_init_var
info locals
c
q
```

### 3. 用 Valgrind 验证堆内存零泄漏
```bash
valgrind --leak-check=full --show-leak-kinds=all ./mem_demo
```
把 `free(heap_ptr);` 那一行临时注释掉，重新编译再跑一次 `valgrind`，亲眼看看它是怎么帮你精准抓出内存泄漏发生在第几行的，然后恢复 `free(heap_ptr);` 并清理可执行文件 `rm -f mem_demo`。

### 4. 今日复盘（最后 15 分钟）
把你今天亲眼看到的 `.i`/`.s` 现象、各内存区地址大小关系和 Valgrind 输出记入 [面试与踩坑笔记](../../notes/interview_qa.md) 的 Q1 与 Q5。
