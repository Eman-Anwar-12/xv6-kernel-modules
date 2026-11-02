#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  uint64 memory = meminfo();

  printf("Free Memory: %d bytes\n", (int)memory);
  printf("Free Pages: %d\n", (int)(memory / 4096));

  exit(0);
}