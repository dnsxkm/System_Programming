// 블록 안의 자동 변수는 블록이 끝나면 쓸 수 없다 (슬라이드 14)
// 마지막 printf의 주석을 풀면: error: 'j' undeclared
#include <stdio.h>

int main(void)
{
    int i = 10;
    printf("i=%d\n", i);

    {
        int j = 20;
        printf("j=%d\n", j);
    }

    // printf("j=%d(again)\n", j);
    return 0;
}
