
#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "spinlock.h"
#include "proc.h"
#include "syscall.h"
#include "defs.h"

extern uint64 sys_trace(void);
extern uint64 sys_setpriority(void);
extern uint64 sys_getprocs(void);
extern uint64 sys_meminfo(void);
extern uint64 sys_getcpu(void);
extern uint64 sys_diskstats(void);
extern uint64 sys_fsused(void);
extern uint64 sys_fstotal(void);
extern uint64 sys_ipcwrite(void);
extern uint64 sys_ipcread(void);
extern uint64 sys_klog(void);
extern uint64 sys_fdinfo(void);
extern uint64 sys_pimutex_init(void);
extern uint64 sys_pimutex_lock(void);
extern uint64 sys_pimutex_unlock(void);
extern uint64 sys_checkpoint_save(void);
extern uint64 sys_checkpoint_recover(void);
extern uint64 sys_checkpoint_delete(void);

// Fetch the uint64 at addr from the current process.
int
fetchaddr(uint64 addr, uint64 *ip)
{
  struct proc *p = myproc();
  if (addr >= p->sz ||
      addr + sizeof(uint64) > p->sz)
    return -1;
  if (copyin(p->pagetable, p->sz, (char *)ip, addr, sizeof(*ip)) != 0)
    return -1;
  return 0;
}

int
fetchstr(uint64 addr, char *buf, int max)
{
  struct proc *p = myproc();
  if (copyinstr(p->pagetable, p->sz, buf, addr, max) < 0)
    return -1;
  return strlen(buf);
}

static uint64
argraw(int n)
{
  struct proc *p = myproc();
  switch (n) {
  case 0: return p->trapframe->a0;
  case 1: return p->trapframe->a1;
  case 2: return p->trapframe->a2;
  case 3: return p->trapframe->a3;
  case 4: return p->trapframe->a4;
  case 5: return p->trapframe->a5;
  }
  panic("argraw");
  return -1;
}

void
argint(int n, int *ip)
{
  *ip = argraw(n);
}

void
argaddr(int n, uint64 *ip)
{
  *ip = argraw(n);
}

int
argstr(int n, char *buf, int max)
{
  uint64 addr;
  argaddr(n, &addr);
  return fetchstr(addr, buf, max);
}

// System call handler prototypes.
extern uint64 sys_fork(void);
extern uint64 sys_exit(void);
extern uint64 sys_wait(void);
extern uint64 sys_pipe(void);
extern uint64 sys_read(void);
extern uint64 sys_kill(void);
extern uint64 sys_exec(void);
extern uint64 sys_fstat(void);
extern uint64 sys_chdir(void);
extern uint64 sys_dup(void);
extern uint64 sys_getpid(void);
extern uint64 sys_sbrk(void);
extern uint64 sys_pause(void);
extern uint64 sys_uptime(void);
extern uint64 sys_open(void);
extern uint64 sys_write(void);
extern uint64 sys_mknod(void);
extern uint64 sys_unlink(void);
extern uint64 sys_link(void);
extern uint64 sys_mkdir(void);
extern uint64 sys_close(void);
extern uint64 sys_sync(void);

static uint64 (*syscalls[])(void) = {
  [SYS_fork]    = sys_fork,
  [SYS_exit]    = sys_exit,
  [SYS_wait]    = sys_wait,
  [SYS_pipe]    = sys_pipe,
  [SYS_read]    = sys_read,
  [SYS_kill]    = sys_kill,
  [SYS_exec]    = sys_exec,
  [SYS_fstat]   = sys_fstat,
  [SYS_chdir]   = sys_chdir,
  [SYS_dup]     = sys_dup,
  [SYS_getpid]  = sys_getpid,
  [SYS_sbrk]    = sys_sbrk,
  [SYS_pause]   = sys_pause,
  [SYS_uptime]  = sys_uptime,
  [SYS_open]    = sys_open,
  [SYS_write]   = sys_write,
  [SYS_mknod]   = sys_mknod,
  [SYS_unlink]  = sys_unlink,
  [SYS_link]    = sys_link,
  [SYS_mkdir]   = sys_mkdir,
  [SYS_close]   = sys_close,
  [SYS_sync]    = sys_sync,
  [SYS_trace]   = sys_trace,
  [SYS_setpriority] = sys_setpriority,
  [SYS_getprocs] = sys_getprocs,
  [SYS_meminfo] = sys_meminfo,
  [SYS_getcpu]  = sys_getcpu,
  [SYS_diskstats] = sys_diskstats,
  [SYS_fsused]  = sys_fsused,
  [SYS_fstotal] = sys_fstotal,
  [SYS_ipcwrite] = sys_ipcwrite,
  [SYS_ipcread] = sys_ipcread,
  [SYS_klog] = sys_klog,
  [SYS_fdinfo] = sys_fdinfo,
  [SYS_pimutex_init] = sys_pimutex_init,
  [SYS_pimutex_lock] = sys_pimutex_lock,
  [SYS_pimutex_unlock] = sys_pimutex_unlock,
  [SYS_checkpoint_save] = sys_checkpoint_save,
  [SYS_checkpoint_recover] = sys_checkpoint_recover,
  [SYS_checkpoint_delete] = sys_checkpoint_delete,
};

void
syscall(void)
{
  int num;
  struct proc *p = myproc();

  num = p->trapframe->a7;

  if(num > 0 && num < NELEM(syscalls) && syscalls[num]){
    p->trapframe->a0 = syscalls[num]();

    if((p->tmask & (1 << num)) != 0){
      printk("%d: syscall %d -> %ld\n",
             p->pid, num, p->trapframe->a0);
    }
  } else {
    p->trapframe->a0 = -1;
  }
}
