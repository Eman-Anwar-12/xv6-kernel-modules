
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  uint64 written = ipcwrite();
  uint64 read = ipcread();

  printf("IPC Bytes Written: %d\n", (int)written);
  printf("IPC Bytes Read: %d\n", (int)read);

  exit(0);
}
