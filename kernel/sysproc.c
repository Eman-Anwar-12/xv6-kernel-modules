
#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "vm.h"
#include "pimutex.h"

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  kexit(n);
  return 0;
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return kfork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return kwait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int t;
  int n;

  argint(0, &n);
  argint(1, &t);
  addr = myproc()->sz;

  if (t == SBRK_EAGER || n < 0) {
    if (growproc(n) < 0) {
      return -1;
    }
  } else {
    if (addr + n < addr)
      return -1;
    if (addr + n > TRAPFRAME)
      return -1;
    myproc()->sz += n;
  }
  return addr;
}

uint64
sys_pause(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  if (n < 0)
    n = 0;
  acquire(&tickslock);
  ticks0 = ticks;
  while (ticks - ticks0 < n) {
    if (killed(myproc())) {
      release(&tickslock);
      return -1;
    }
    sleep_prepare(&ticks);
    release(&tickslock);
    sleep();
    acquire(&tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kkill(pid);
}

uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

uint64
sys_trace(void)
{
  int mask;
  argint(0, &mask);
  myproc()->tmask = mask;
  return 0;
}

uint64
sys_setpriority(void)
{
  int priority;

  argint(0, &priority);

  if (priority < 1 || priority > 20)
    return -1;

  pimutex_set_base_priority(myproc(), priority);

  return 0;
}

uint64
sys_getprocs(void)
{
  return getprocs();
}

uint64
sys_meminfo(void)
{
  return getfreemem() * PGSIZE;
}

uint64
sys_getcpu(void)
{
  return getcputicks();
}

uint64
sys_diskstats(void)
{
  return getdiskreads() + getdiskwrites();
}

uint64
sys_fsused(void)
{
  return getfsused();
}

uint64
sys_fstotal(void)
{
  return getfstotal();
}

uint64
sys_ipcwrite(void)
{
  return getipcwrite();
}

uint64
sys_ipcread(void)
{
  return getipcread();
}

uint64
sys_klog(void)
{
  show_events();
  return 0;
}

uint64
sys_fdinfo(void)
{
  return getopenfiles();
}
uint64
sys_checkpoint_save(void)
{
  int app_id, state;

  argint(0, &app_id);
  argint(1, &state);

  return checkpoint_save(app_id, state);
}

uint64
sys_checkpoint_recover(void)
{
  int app_id;

  argint(0, &app_id);

  return checkpoint_recover(app_id);
}

uint64
sys_checkpoint_delete(void)
{
  int app_id;

  argint(0, &app_id);

  return checkpoint_delete(app_id);
}
