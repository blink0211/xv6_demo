#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/param.h"

// Fork a child to exec the command; parent waits for it to finish.
void
run(char *args[])
{
  if(fork() == 0){
    exec(args[0], args);
    fprintf(2, "xargs: exec %s failed\n", args[0]);
    exit(1);
  }
  wait(0);
}

int
main(int argc, char *argv[])
{
  char buf[512];
  char *args[MAXARG];
  int i, n;

  if(argc < 2){
    fprintf(2, "usage: xargs command [args...]\n");
    exit(1);
  }

  // args[0..argc-2]: the command and its fixed arguments, from argv.
  for(i = 1; i < argc; i++)
    args[i-1] = argv[i];

  // Read standard input one byte at a time, one line per command.
  i = 0;
  while((n = read(0, &buf[i], 1)) == 1){
    if(buf[i] == '\n'){
      buf[i] = 0;              // terminate the line as a C string
      args[argc-1] = buf;      // line becomes the last argument
      args[argc] = 0;          // exec's argv must end with a null pointer
      run(args);
      i = 0;
    } else {
      i++;
    }
  }

  // Handle a final line with no trailing newline.
  if(i > 0){
    buf[i] = 0;
    args[argc-1] = buf;
    args[argc] = 0;
    run(args);
  }
  exit(0);
}
