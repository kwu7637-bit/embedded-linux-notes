#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 全局已初始化变量 -> .data 段 */
int g_init_var = 42;

/* 全局未初始化变量 -> .bss 段 */
int g_uninit_var;

/* 成员顺序不同导致的内存对齐差异 */
typedef struct {
    char a;
    int b;
    char c;
} StructBad;

typedef struct {
    int b;
    char a;
    char c;
} StructGood;

static void check_array_decay(const int *ptr)
{
    printf("  Inside function sizeof(ptr)   = %lu bytes (decayed to pointer)\n",
           (unsigned long)sizeof(ptr));
}

static void check_endianness(void)
{
    union {
        uint32_t value;
        uint8_t bytes[4];
    } test;

    test.value = 0x12345678U;
    printf("[4] Endianness (0x12345678):\n");
    printf("  Lowest addr byte[0] = 0x%02X -> %s\n",
           test.bytes[0],
           (test.bytes[0] == 0x78) ? "Little-Endian" : "Big-Endian");
}

int main(void)
{
    static int s_local_var = 7;
    const char *rodata_str = "read-only literal";
    int (*fn_ptr)(void) = main;
    unsigned char fn_bytes[sizeof(fn_ptr)];
    memcpy(fn_bytes, &fn_ptr, sizeof(fn_ptr));

    int stack_var1 = 10;
    int stack_var2 = 20;
    int *heap_ptr = (int *)malloc(sizeof(int) * 4);

    if (heap_ptr == NULL) {
        fprintf(stderr, "malloc failed\n");
        return 1;
    }
    heap_ptr[0] = 99;

    printf("[1] Memory Segments (virtual addresses):\n");
    printf("  Code  (.text)   main         : 0x");
    for (size_t i = sizeof(fn_bytes); i > 0; i--) {
        printf("%02x", fn_bytes[i - 1]);
    }
    printf("\n");
    printf("  Const (.rodata) rodata_str   : %p\n", (const void *)rodata_str);
    printf("  Data  (.data) g_init_var   : %p\n", (const void *)&g_init_var);
    printf("  Data  (.data) s_local_var  : %p\n", (const void *)&s_local_var);
    printf("  BSS   (.bss)  g_uninit_var : %p\n", (const void *)&g_uninit_var);
    printf("  Heap  (malloc) heap_ptr    : %p\n", (const void *)heap_ptr);
    printf("  Stack (auto)   stack_var1  : %p\n", (const void *)&stack_var1);
    printf("  Stack (auto)   stack_var2  : %p\n", (const void *)&stack_var2);

    int arr[10] = {0};
    printf("\n[2] Array vs Pointer sizeof:\n");
    printf("  Caller sizeof(arr)            = %lu bytes\n",
           (unsigned long)sizeof(arr));
    check_array_decay(arr);

    printf("\n[3] Struct Alignment:\n");
    printf("  sizeof(StructBad)  {char, int, char} = %lu bytes\n",
           (unsigned long)sizeof(StructBad));
    printf("  sizeof(StructGood) {int, char, char} = %lu bytes\n",
           (unsigned long)sizeof(StructGood));

    printf("\n");
    check_endianness();

    free(heap_ptr);
    return 0;
}
