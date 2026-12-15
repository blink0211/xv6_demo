#include "kernel/param.h"
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int g(int x)
{
  return x + 3;
}

int f(int x)
{
  return g(x);
}

void main(void)
{
  // printf("%d %d\n", f(8)+1, 13);
  // exit(0);

  // unsigned int i = 0x00646c72; //小端序，从低地址开始读
  // int c1 = 0x64, c2 = 0x6c, c3 = 0x72;
  // printf("c1:%c,c2:%c,c3:%c\n", c1, c2, c3);
  // printf("%c%c%c\n", c1, c2, c3);
  // printf("H%x Wo%s", 57616, &i);

	printf("x=%d y=%d", 3);

  exit(0);
}
