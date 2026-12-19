// 정수 인자 6개까지는 레지스터, 7번째부터는 스택 (x86-64, gcc -O0 -S로 확인)
#include <stdio.h>

long sum8(long a, long b, long c, long d, long e, long f, long g, long h)
{
    return a + b + c + d + e + f + g + h;
}

int main(void)
{
    printf("%ld\n", sum8(1, 2, 3, 4, 5, 6, 7, 8));
    return 0;
}
