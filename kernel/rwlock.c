
#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "spinlock.h"
#include "proc.h"
#include "rwlock.h"
#include "defs.h"

void
initrwlock(struct rwlock *rw, char *name)
{
  initlock(&rw->lock, name);
  rw->readers = 0;
  rw->writer = 0;
  rw->waiting_writers = 0;
}

void
acquire_read(struct rwlock *rw)
{
  acquire(&rw->lock);

  while (rw->writer || rw->waiting_writers > 0) {
    sleep_prepare(rw);
    release(&rw->lock);
    sleep();
    acquire(&rw->lock);
  }

  rw->readers++;
  release(&rw->lock);
}

void
release_read(struct rwlock *rw)
{
  acquire(&rw->lock);

  rw->readers--;

  if (rw->readers == 0)
    wakeup(rw);

  release(&rw->lock);
}

void
acquire_write(struct rwlock *rw)
{
  acquire(&rw->lock);

  rw->waiting_writers++;

  while (rw->writer || rw->readers > 0) {
    sleep_prepare(rw);
    release(&rw->lock);
    sleep();
    acquire(&rw->lock);
  }

  rw->waiting_writers--;
  rw->writer = 1;

  release(&rw->lock);
}

void
release_write(struct rwlock *rw)
{
  acquire(&rw->lock);

  rw->writer = 0;
  wakeup(rw);

  release(&rw->lock);
}
