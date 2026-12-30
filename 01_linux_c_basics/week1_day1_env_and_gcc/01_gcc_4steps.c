#include <stdio.h>

#define BASE_OFFSET 100

/* 用于在汇编输出 (.s) 中观察函数调用与宏替换 */
static int add_numbers(int a, int b)
{
    return a + b + BASE_OFFSET;
}

int main(void)
{
    int x = 12;
    int y = 30;
    int result = add_numbers(x, y);

    printf("add_numbers(%d, %d) + BASE_OFFSET(%d) = %d\n",
           x, y, BASE_OFFSET, result);
    return 0;
}
