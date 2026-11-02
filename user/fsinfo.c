
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  uint64 total = fstotal();
  uint64 used = fsused();
  uint64 free_blocks = total - used;

  printf("Filesystem Total Blocks: %d\n", (int)total);
  printf("Filesystem Used Blocks: %d\n", (int)used);
  printf("Filesystem Free Blocks: %d\n", (int)free_blocks);

  exit(0);
}
