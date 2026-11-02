
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  int count = fdinfo();

  printf("Open File Descriptors: %d\n", count);

  exit(0);
}
