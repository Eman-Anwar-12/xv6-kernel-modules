#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define TEST_APP_ID 1501
#define TEST_STATE  12345

int
main(void)
{
  int pid = fork();

  if (pid < 0) {
    printf("FAIL: fork failed\n");
    exit(1);
  }

  if (pid == 0) {
    printf("Child: Saving application checkpoint...\n");

    if (checkpoint_save(TEST_APP_ID, TEST_STATE) < 0) {
      printf("FAIL: checkpoint save failed\n");
      exit(1);
    }

    printf("Child: Checkpoint saved successfully\n");
    exit(0);
  }

  wait(0);

  printf("Parent: Recovering checkpoint...\n");

  int state = checkpoint_recover(TEST_APP_ID);

  if (state != TEST_STATE) {
    printf("FAIL: checkpoint recovery failed\n");
    exit(1);
  }

  printf("PASS: Checkpoint recovered successfully\n");
  printf("Recovered state: %d\n", state);

  if (checkpoint_delete(TEST_APP_ID) < 0) {
    printf("FAIL: checkpoint delete failed\n");
    exit(1);
  }

  printf("PASS: Checkpoint deleted successfully\n");

  if (checkpoint_recover(TEST_APP_ID) != -1) {
    printf("FAIL: Deleted checkpoint still exists\n");
    exit(1);
  }

  printf("PASS: Deleted checkpoint is no longer available\n");

  exit(0);
}