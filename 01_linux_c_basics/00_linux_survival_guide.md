# 第 1 周：Linux 生存命令、工具链与 C 求职核心速查卡

这份文档不讲大而全的百科理论，只列你前 3 周做基础实验以及后续阅读真实开源项目时**每天必定会用到**的最小知识集合。遇到不熟的命令，随时在终端里敲一遍验证。

---

## 一、开发高频 20 个 Linux 命令

> 💡 记不住参数不要硬背，终端里随时敲 `man 命令名` 或 `命令名 --help`。

| 类别 | 命令 | 常用示例与说明 |
| :--- | :--- | :--- |
| **导航** | `pwd` | 打印当前所在绝对路径（如 `/mnt/e/linux应用驱动开发学习`） |
| **导航** | `cd` | 切换目录：`cd ..` 返回上一级，`cd ~` 回用户主目录，`cd -` 回上一个目录 |
| **导航** | `ls` | 列出文件：`ls -lh` 查看权限、大小（人类可读）与修改时间；`ls -a` 看隐藏文件 |
| **文件** | `mkdir` | 创建目录：`mkdir -p a/b/c` 递归创建多级目录 |
| **文件** | `touch` | 新建空文件或更新时间戳：`touch test.c` |
| **文件** | `cp` | 复制：`cp a.txt b.txt`；复制整个目录加 `-r`：`cp -r dir1 dir2` |
| **文件** | `mv` | 移动或重命名：`mv old.c new.c` |
| **文件** | `rm` | 删除：`rm file.txt`；删目录加 `-r`；**慎用 `rm -rf`（Linux 无回收站）** |
| **查看** | `cat` | 一次性查看小文件全部内容：`cat /proc/uptime` |
| **查看** | `head` / `tail` | 看前/后几行：`head -n 20 app.log`；实时追踪日志：`tail -f app.log` |
| **查看** | `less` | 分页查看大文件（上下键翻页，`/关键词` 搜索，按 `q` 退出） |
| **搜索** | `grep` | 在文件里搜文本：`grep -rn "main" src/`（`-r` 递归，`-n` 行号） |
| **搜索** | `find` | 按名字找文件：`find . -name "*.c"` |
| **权限** | `chmod` | 改权限：`chmod +x run.sh` 赋予可执行权限；`chmod 755 app` |
| **系统** | `ps` | 看进程：`ps aux \| grep app` |
| **系统** | `top` | 实时查看 CPU 和内存占用（按 `q` 退出） |
| **系统** | `free` / `df` | `free -h` 看内存使用；`df -h` 看磁盘空间 |
| **组合** | `\|` 与 `>`/`>>` | 管道把前一个输出传给后一个：`cat app.log \| grep ERROR`；`>` 覆盖重定向，`>>` 追加 |
| **手册** | `man` | 查系统调用与 C 库函数：`man 2 open`（系统调用）、`man 3 printf`（C 标准库） |
| **清屏** | `clear` | 清空屏幕（快捷键 `Ctrl + L`），中断卡死程序用 `Ctrl + C` |

---

## 二、GCC 编译四步与动静态库（必考原理）

把一个 `main.c` 变成可执行文件，GCC 实际做了四件事：

```bash
# 1. 预处理（展开宏、#include 头文件、去掉注释） -> .i
gcc -E main.c -o main.i

# 2. 编译（词法/语法分析，生成汇编代码） -> .s
gcc -S main.i -o main.s

# 3. 汇编（把汇编翻译成机器码目标文件） -> .o
gcc -c main.s -o main.o

# 4. 链接（把多个 .o 和用到的库打包成可执行文件）
gcc main.o -o app
```

日常调试编译通常一步写完，**务必加上警告与调试符号参数**：

```bash
gcc -std=c11 -Wall -Wextra -g main.c -o app
```

- `-Wall -Wextra`：开启尽可能多的编译器警告，帮你提前发现未初始化变量、隐式转换等隐患。
- `-g`：把源码行号和变量名信息写进可执行文件，**不加 `-g` 则 GDB 无法看源码调试**。

### 静态库（`.a`）vs 动态库（`.so`）快速体验

- **静态库 `libxxx.a`**：链接时把代码**直接复制一份塞进可执行文件**。优点是发布后不依赖外部库；缺点是体积大、库升级需要重新编译整个程序。
  ```bash
  gcc -c calc.c -o calc.o
  ar rcs libcalc.a calc.o          # 打包静态库
  gcc main.c -L. -lcalc -o app     # -L. 在当前目录找库，-lcalc 对应 libcalc.a
  ```
- **动态库 `libxxx.so`**：编译时只记录引用关系，**程序运行到内存时才加载共享库**。优点是体积小、多个进程共享同一份内存代码、更新库无需重编主程序（前提接口不变）。
  ```bash
  gcc -fPIC -shared calc.c -o libcalc.so   # -fPIC 生成位置无关代码
  gcc main.c -L. -lcalc -Wl,-rpath,. -o app
  ```

---

## 三、Makefile 与 CMake 核心骨架

### 1. Makefile 基础
当工程包含多个 `.c` 文件时，Makefile 通过比较文件时间戳实现增量编译。核心规则只有一条：

```makefile
目标(target): 依赖(prerequisites)
<TAB>命令(command)
```

> ⚠️ **新手第一大坑**：命令行前面**必须是一个真正的 TAB 制表符**，不能是 4 个或 8 个空格，否则 `make` 会直接报错 `missing separator`。

常用内置自动变量：
- `$@`：当前规则的目标文件名
- `$^`：当前规则的**全部**依赖文件列表（自动去重）
- `$<`：当前规则的**第一个**依赖文件
- `.PHONY: clean`：声明伪目标，防止目录下正好有个叫 `clean` 的文件导致 `make clean` 不执行。

### 2. CMake 极简入门（现代 GitHub C 项目标配）
目前较新的开源 C/C++ 项目几乎都用 CMake 自动生成 Makefile，你只需先记住最核心的 5 行 `CMakeLists.txt` 写法：

```cmake
cmake_minimum_required(VERSION 3.16)
project(my_demo C)

set(CMAKE_C_STANDARD 11)
add_executable(app main.c)
```

标准构建三步命令（**Out-of-source 编译，不污染源码目录**）：

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/app
```

---

## 四、GDB 调试与 Valgrind 内存检测（告别 `printf` 瞎猜）

当程序出现 **Segmentation fault (core dumped)**（段错误）或结果不符合预期时，用 GDB 直接抓现场：

```bash
gdb ./app
```

进入 `(gdb)` 交互界面后的高频 10 条命令：
1. `b main` 或 `b main.c:25`：下断点（break）
2. `r arg1 arg2`：带参数启动运行（run）
3. `n`：单步执行，**不进入**子函数内部（next）
4. `s`：单步执行，**进入**子函数内部（step）
5. `c`：继续运行直到下一个断点或程序结束（continue）
6. `p 变量名`：打印变量或表达式的值（如 `p *ptr`）
7. `info locals`：查看当前函数内所有局部变量的值
8. `bt`：查看函数调用栈（段错误崩溃后第一件事就是敲 `bt` 看死在哪一行）
9. `l`：查看当前位置附近的源码（list）
10. `q`：退出 GDB（quit）

### Valgrind 一键查内存泄漏与越界

只要代码里用了 `malloc` / `calloc` / `realloc` 或字符串操作，跑一次 Valgrind 就能看清有没有泄漏或非法读写：

```bash
valgrind --leak-check=full --show-leak-kinds=all ./app
```

理想的输出末尾应当看到：`All heap blocks were freed -- no leaks are possible` 以及 `ERROR SUMMARY: 0 errors`。

---

## 五、C 语言求职高频必补 6 个核心点

面试中最爱考的不是偏门语法，而是下面 6 块底层机制，结合 Day 1 的实验代码逐个亲手验证：

1. **指针与数组**：指针大小在 64 位 Linux 下固定为 8 字节；数组名退化为首元素指针（`sizeof(arr)` 与传参后的 `sizeof(ptr)` 区别）；指针加减 `p + 1` 偏移 `sizeof(*p)` 字节；函数指针（后续看开源库回调与驱动 `file_operations` 全靠它）。
2. **内存四区模型**：代码段（`.text`，只读）、全局/静态数据区（`.data` 已初始化、`.bss` 未初始化或初始化为 0）、栈区（局部变量、函数栈帧，向下增长、自动释放）、堆区（`malloc`/`free` 手动管理，忘了释放即内存泄漏）。
3. **结构体内存对齐**：成员按自身对齐值与默认对齐值（通常 8/4）的较小值对齐，结构体总大小为最大成员对齐值的整数倍（面试常让手算 `sizeof(struct Foo)`）。
4. **`static`、`const`、`volatile` 关键字**：
   - `static`：修饰局部变量改变生命周期（存静态区，只初始化一次）；修饰全局变量/函数限制作用域仅在本 `.c` 文件内可见。
   - `const`：只读语义；区分 `const int *p`（指针指向的值不能改）与 `int * const p`（指针本身指向的地址不能改）。
   - `volatile`：**嵌入式绝对必考**！告诉编译器不要优化对该变量的读写，每次必须从真实内存/硬件寄存器地址读取（常见于中断服务函数修改的标志位、硬件状态寄存器、多线程共享标志）。
5. **字符串与缓冲区安全**：永远警惕 `strcpy` / `sprintf` 造成栈溢出，优先用带长度上限的 `strncpy` / `snprintf` 并确保末尾手动补 `'\0'`；读行用 `fgets` 不要用已被废弃的 `gets`。
6. **大小端（Endianness）**：大端模式高字节存低地址（网络字节序），小端模式低字节存低地址（x86 与常见 ARM Linux 默认小端）；第 3 周写网络通信与解析协议包必用。
