
#ifndef RWLOCK_H
#define RWLOCK_H

struct spinlock;

struct rwlock {
  struct spinlock lock;
  int readers;
  int writer;
  int waiting_writers;
};

void initrwlock(struct rwlock *rw, char *name);
void acquire_read(struct rwlock *rw);
void release_read(struct rwlock *rw);
void acquire_write(struct rwlock *rw);
void release_write(struct rwlock *rw);

#endif
