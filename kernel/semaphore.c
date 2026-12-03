#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "spinlock.h"
#include "proc.h"
#include "semaphore.h"
#include "defs.h"
void
sem_init(struct semaphore *s, int value, char *name)
{
  initlock(&s->lock, name);
  s->value = value;
}

void
sem_wait(struct semaphore *s)
{
  acquire(&s->lock);

  while (s->value == 0) {
    sleep_prepare(s);
    release(&s->lock);
    sleep();
    acquire(&s->lock);
  }

  s->value--;
  release(&s->lock);
}

void
sem_signal(struct semaphore *s)
{
  acquire(&s->lock);
  s->value++;
  wakeup(s);
  release(&s->lock);
}