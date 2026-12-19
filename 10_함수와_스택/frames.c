// 재귀 호출마다 새 스택 프레임이 낮은 주소 쪽에 생긴다 (gcc -O0)
#include <stdio.h>

void ami(int depth)
{
    int local = depth;
    char *fp = __builtin_frame_address(0);

    printf("depth %d: frame=%p  &local=%p\n", depth, (void *)fp, (void *)&local);
    if (depth < 3)
        ami(depth + 1);
}

int main(void)
{
    printf("main   : frame=%p\n", __builtin_frame_address(0));
    ami(1);
    return 0;
}
