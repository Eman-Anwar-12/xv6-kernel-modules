
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  volatile uint64 i;

  // Run a busy loop to allow CPU timer ticks to accumulate.
  for (i = 0; i < 50000000; i++)
    ;

  uint64 cpu = getcpu();

  printf("CPU Usage Ticks: %d\n", (int)cpu);

  exit(0);
}
