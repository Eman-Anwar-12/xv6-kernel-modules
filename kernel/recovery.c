#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "spinlock.h"
#include "defs.h"
#include "recovery.h"
#define MAX_CHECKPOINTS 32

struct checkpoint {
  int app_id;
  int state;
  int valid;
};

static struct checkpoint checkpoints[MAX_CHECKPOINTS];
static struct spinlock recovery_lock;

void
recoveryinit(void)
{
  initlock(&recovery_lock, "recovery");

  for (int i = 0; i < MAX_CHECKPOINTS; i++) {
    checkpoints[i].app_id = 0;
    checkpoints[i].state = 0;
    checkpoints[i].valid = 0;
  }

  printk("Application Checkpoint Recovery initialized\n");
}

int
checkpoint_save(int app_id, int state)
{
  if (app_id <= 0)
    return -1;

  acquire(&recovery_lock);

  int free_slot = -1;

  for (int i = 0; i < MAX_CHECKPOINTS; i++) {
    if (checkpoints[i].valid && checkpoints[i].app_id == app_id) {
      checkpoints[i].state = state;
      release(&recovery_lock);
      return 0;
    }

    if (!checkpoints[i].valid && free_slot == -1)
      free_slot = i;
  }

  if (free_slot == -1) {
    release(&recovery_lock);
    return -1;
  }

  checkpoints[free_slot].app_id = app_id;
  checkpoints[free_slot].state = state;
  checkpoints[free_slot].valid = 1;

  release(&recovery_lock);
  return 0;
}

int
checkpoint_recover(int app_id)
{
  if (app_id <= 0)
    return -1;

  acquire(&recovery_lock);

  for (int i = 0; i < MAX_CHECKPOINTS; i++) {
    if (checkpoints[i].valid && checkpoints[i].app_id == app_id) {
      int state = checkpoints[i].state;
      release(&recovery_lock);
      return state;
    }
  }

  release(&recovery_lock);
  return -1;
}

int
checkpoint_delete(int app_id)
{
  if (app_id <= 0)
    return -1;

  acquire(&recovery_lock);

  for (int i = 0; i < MAX_CHECKPOINTS; i++) {
    if (checkpoints[i].valid && checkpoints[i].app_id == app_id) {
      checkpoints[i].valid = 0;
      release(&recovery_lock);
      return 0;
    }
  }

  release(&recovery_lock);
  return -1;
}