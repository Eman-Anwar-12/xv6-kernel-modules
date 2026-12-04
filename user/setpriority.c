#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if (argc != 2) {
    printf("Usage: setpriority priority\n");
    exit(1);
  }

  int priority = atoi(argv[1]);

  if (setpriority(priority) < 0) {
    printf("Invalid priority! Use 1 to 20.\n");
    exit(1);
  }

  printf("Priority changed successfully.\n");
  exit(0);
}