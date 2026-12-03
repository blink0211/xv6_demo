// pingpong: 在父子进程间通过两条管道往返传递一个字节,
// 并测量每秒完成的交换次数 (exchanges per second)。
// pa: parent -> child,  ap: child -> parent
#include "kernel/types.h"
#include "user/user.h"

#define NEXCH 100000  // 总交换次数

int
main(int argc, char *argv[])
{
  int pa[2], ap[2];
  char b;
  int pid, t0, dt, i, n;

  if(pipe(pa) < 0 || pipe(ap) < 0){
    fprintf(2, "pingpong: pipe failed\n");
    exit(1);
  }

  pid = fork();
  if(pid < 0){
    fprintf(2, "pingpong: fork failed\n");
    exit(1);
  }

  if(pid == 0){
    // ---- 子进程:从 pa 读,向 ap 写 ----
    close(pa[1]);   // 关掉自己不用的端
    close(ap[0]);
    for(;;){
      n = read(pa[0], &b, 1);
      if(n < 0)
        exit(1);
      if(n == 0)
        exit(0);    // 父进程关了写端 → 正常收工
      b++;          // 每轮加一,证明字节真的走了一个来回
      if(write(ap[1], &b, 1) != 1)
        exit(1);
    }
  }

  // ---- 父进程:向 pa 写,从 ap 读 ----
  close(pa[0]);
  close(ap[1]);

  b = 65;           // 'A'
  t0 = uptime();
  for(i = 0; i < NEXCH; i++){
    if(write(pa[1], &b, 1) != 1)
      exit(1);
    if(read(ap[0], &b, 1) != 1)
      exit(1);
  }
  dt = uptime() - t0;

  close(pa[1]);     // 让子进程的 read 返回 0,通知它结束
  close(ap[0]);
  wait(0);

  printf("%d exchanges in %d ticks (1 tick = 0.1s)\n", NEXCH, dt);
  if(dt > 0)
    printf("%d exchanges/second\n", NEXCH * 10 / dt);
  else
    printf("too fast to measure; increase NEXCH\n");
  printf("last byte: %d\n", b);   // = 65 + NEXCH (mod 256)
  exit(0);
}
