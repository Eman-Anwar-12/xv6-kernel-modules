
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  uint64 total = diskstats();

  printf("Total Disk I/O Operations: %d\n", (int)total);

  exit(0);
}
