#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "spinlock.h"
#include "proc.h"
#include "defs.h"
#include "pimutex.h"

extern struct proc proc[NPROC];

struct pim_entry {
  struct proc *owner;
  int locked;
};

static struct pim_entry mutexes[NPIMUTEX];
static struct spinlock pim_lock;

void
pimutexinit(void)
{
  initlock(&pim_lock, "pimutex");

  for (int i = 0; i < NPIMUTEX; i++) {
    mutexes[i].owner = 0;
    mutexes[i].locked = 0;
  }
}

// Recalculate effective priority using waiters
// on all mutexes currently owned by p.
// Recalculate effective priority using waiters
// on all mutexes currently owned by p.
static void
recalculate_priority(struct proc *p)
{
  int highest;

  acquire(&p->lock);
  highest = p->base_priority;
  release(&p->lock);

  for (int i = 0; i < NPIMUTEX; i++) {
    if (mutexes[i].owner != p)
      continue;

    for (struct proc *w = proc; w < &proc[NPROC]; w++) {
      acquire(&w->lock);

      if (w->chan == &mutexes[i] &&
          w->priority > highest)
        highest = w->priority;

      release(&w->lock);
    }
  }

  acquire(&p->lock);
  p->priority = highest;
  release(&p->lock);
}

uint64
sys_pimutex_init(void)
{
  int id;

  argint(0, &id);

  if (id < 0 || id >= NPIMUTEX)
    return -1;

  acquire(&pim_lock);

  if (mutexes[id].locked) {
    release(&pim_lock);
    return -1;
  }

  mutexes[id].owner = 0;
  mutexes[id].locked = 0;

  release(&pim_lock);
  return 0;
}

uint64
sys_pimutex_lock(void)
{
  int id;
  struct proc *p = myproc();

  argint(0, &id);

  if (id < 0 || id >= NPIMUTEX)
    return -1;

  for (;;) {
    acquire(&pim_lock);

    if (!mutexes[id].locked) {
      mutexes[id].locked = 1;
      mutexes[id].owner = p;
      release(&pim_lock);
      return 0;
    }

    if (mutexes[id].owner == p) {
      release(&pim_lock);
      return -1;
    }

    struct proc *owner = mutexes[id].owner;

    sleep_prepare(&mutexes[id]);
    recalculate_priority(owner);

    release(&pim_lock);
    sleep();
  }
}

uint64
sys_pimutex_unlock(void)
{
  int id;
  struct proc *p = myproc();

  argint(0, &id);

  if (id < 0 || id >= NPIMUTEX)
    return -1;

  acquire(&pim_lock);

  if (!mutexes[id].locked || mutexes[id].owner != p) {
    release(&pim_lock);
    return -1;
  }

  mutexes[id].locked = 0;
  mutexes[id].owner = 0;

  recalculate_priority(p);

  release(&pim_lock);

  wakeup(&mutexes[id]);

  return 0;
}
void
pimutex_set_base_priority(struct proc *p, int priority)
{
  acquire(&pim_lock);

  acquire(&p->lock);
  p->base_priority = priority;
  release(&p->lock);

  recalculate_priority(p);

  release(&pim_lock);
}