
#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "spinlock.h"
#include "defs.h"
#include "semaphore.h"
#include "rwlock.h"
#include "pimutex.h"

volatile static int started = 0;
static struct semaphore test_sem;
static struct rwlock test_rwlock;

// start() jumps here in supervisor mode on all CPUs.
void
main()
{
  if (cpuid() == 0) {
    consoleinit();
    printkinit();
    printk("\n");
    printk("xv6 kernel is booting\n");
    printk("\n");

    kinit();
    kvminit();
    kvminithart();
    procinit();

    pimutexinit();
    printk("Priority Inheritance Mutex initialized\n");

    recoveryinit();
    // Initialize and test semaphore
    sem_init(&test_sem, 1, "test_sem");
    printk("Semaphore initialized\n");

    sem_wait(&test_sem);
    printk("Semaphore wait successful\n");

    sem_signal(&test_sem);
    printk("Semaphore signal successful\n");

    // Initialize and test Reader-Writer Lock
    initrwlock(&test_rwlock, "test_rwlock");
    printk("Reader-Writer Lock initialized\n");

    acquire_read(&test_rwlock);
    printk("Reader lock acquired successfully\n");
    release_read(&test_rwlock);
    printk("Reader lock released successfully\n");

    acquire_write(&test_rwlock);
    printk("Writer lock acquired successfully\n");
    release_write(&test_rwlock);
    printk("Writer lock released successfully\n");

    trapinit();
    trapinithart();
    plicinit();
    plicinithart();
    binit();
    iinit();
    fileinit();
    ipcinit();
    virtio_disk_init();
    userinit();

    __atomic_store_n(&started, 1, __ATOMIC_RELEASE);
  } else {
    while (__atomic_load_n(&started, __ATOMIC_ACQUIRE) == 0)
      ;

    printk("hart %d starting\n", cpuid());
    kvminithart();
    trapinithart();
    plicinithart();
  }

  scheduler();
}
