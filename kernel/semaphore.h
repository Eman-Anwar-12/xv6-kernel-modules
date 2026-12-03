#ifndef SEMAPHORE_H
#define SEMAPHORE_H


struct semaphore {
  struct spinlock lock;
  int value;
};

void sem_init(struct semaphore *s, int value, char *name);
void sem_wait(struct semaphore *s);
void sem_signal(struct semaphore *s);

#endif