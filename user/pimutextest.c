
#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  int id = 0;
  int fds[2];
  int pid;
  char token;

  printf("Priority Inheritance Test\n");

  if (pimutex_init(id) < 0) {
    printf("FAIL: Mutex initialization\n");
    exit(1);
  }

  if (pipe(fds) < 0) {
    printf("FAIL: Pipe creation\n");
    exit(1);
  }

  pid = fork();

  if (pid < 0) {
    printf("FAIL: Fork\n");
    exit(1);
  }

  if (pid == 0) {
    // Child: low-priority mutex owner
    setpriority(2);

    if (pimutex_lock(id) < 0) {
      printf("Child: lock failed\n");
      exit(1);
    }

    printf("Child: Mutex locked, base priority = 2\n");

    token = 'R';
    write(fds[1], &token, 1);

    // Give the parent time to block on the mutex.
    pause(10);

    printf("\nChild: Checking effective priority while holding mutex:\n");
    getprocs();

    pimutex_unlock(id);
    printf("\nChild: Mutex unlocked. Checking restored priority:\n");
    getprocs();

    exit(0);
  }

  // Parent: high-priority waiter
  read(fds[0], &token, 1);

  setpriority(20);

  token = 'G';
  write(fds[1], &token, 1);

  printf("Parent: Priority = 20, requesting mutex\n");

  if (pimutex_lock(id) < 0) {
    printf("Parent: Lock failed\n");
    exit(1);
  }

  printf("Parent: Mutex acquired after child unlock\n");

  pimutex_unlock(id);

  wait(0);

  printf("Priority Inheritance Test Completed\n");
  exit(0);
}
