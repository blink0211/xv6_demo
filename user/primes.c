// primes: 并发素数筛 (sieve of Eratosthenes, pipeline 版)
// main 把 2..35 灌进第一条管道;每个筛进程读到的第一个数
// 一定是素数,打印它,并把剩下的数中非其倍数者传给下游。
#include "kernel/types.h"
#include "user/user.h"

// 每个筛进程的入口:lrd 是"左邻居"管道的读端
void
sieve(int lrd)
{
  int p, n;
  int rpipe[2];

  // 1. 读到的第一个数就是素数;读到 0 说明上游结束,收工
  if(read(lrd, &p, 4) != 4){
    close(lrd);
    exit(0);
  }
  printf("prime %d\n", p);

  // 2. 建右管道,fork 出下游筛进程(按需创建)
  pipe(rpipe);
  if(fork() == 0){
    close(rpipe[1]);      // 下游只读右管道,关掉它的写端
    sieve(rpipe[0]);      // 右管道的读端 = 下游的"左邻居"
  }
  close(rpipe[0]);        // 自己不读右管道,关掉读端

  // 3. 过滤:非 p 倍数的数传给下游
  while(read(lrd, &n, 4) == 4){
    if(n % p != 0)
      write(rpipe[1], &n, 4);
  }

  // 4. 上游读空 → 关右管道写端,通知下游"没数据了";
  //    再等下游退出,自己才退(链式收尸)
  close(lrd);
  close(rpipe[1]);
  wait(0);
  exit(0);
}

int
main(void)
{
  int p[2], i;

  pipe(p);
  if(fork() == 0){
    close(p[1]);          // 第一个筛进程只读,关掉写端
    sieve(p[0]);
  }
  close(p[0]);            // main 只写,关掉读端

  for(i = 2; i <= 35; i++)
    write(p[1], &i, 4);
  close(p[1]);            // 写完关闭 → 触发整条流水线的连锁 EOF

  wait(0);                // 等整条流水线全部结束
  exit(0);
}
