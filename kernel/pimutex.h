#ifndef PIMUTEX_H
#define PIMUTEX_H
struct proc;
#define NPIMUTEX 16

void pimutexinit(void);

uint64 sys_pimutex_init(void);
uint64 sys_pimutex_lock(void);
uint64 sys_pimutex_unlock(void);
void pimutex_set_base_priority(struct proc *p, int priority);

#endif