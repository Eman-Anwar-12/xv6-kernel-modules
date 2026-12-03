
// Physical memory allocator with reference counting for COW.

#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "riscv.h"
#include "defs.h"

void freerange(void *pa_start, void *pa_end);

extern char end[];

struct run {
  struct run *next;
};

#define NPAGES (PHYSTOP / PGSIZE)

static int refcnt[NPAGES];

struct {
  struct spinlock lock;
  struct run *freelist;
  uint64 free_pages;
} kmem;

void
kinit()
{
  initlock(&kmem.lock, "kmem");
  kmem.free_pages = 0;
  kmem.freelist = 0;

  for (int i = 0; i < NPAGES; i++)
    refcnt[i] = 1;

  freerange(end, (void *)PHYSTOP);
}

void
freerange(void *pa_start, void *pa_end)
{
  char *p;

  p = (char *)PGROUNDUP((uint64)pa_start);

  for (; p + PGSIZE <= (char *)pa_end; p += PGSIZE)
    kfree(p);
}

void
kfree(void *pa)
{
  struct run *r;
  uint64 index;

  if (((uint64)pa % PGSIZE) != 0 ||
      (char *)pa < end ||
      (uint64)pa >= PHYSTOP)
    panic("kfree");

  index = (uint64)pa / PGSIZE;

  acquire(&kmem.lock);

  if (refcnt[index] < 1)
    panic("kfree: invalid reference count");

  refcnt[index]--;

  if (refcnt[index] > 0) {
    release(&kmem.lock);
    return;
  }

  release(&kmem.lock);

  memset(pa, 1, PGSIZE);
  r = (struct run *)pa;

  acquire(&kmem.lock);
  r->next = kmem.freelist;
  kmem.freelist = r;
  kmem.free_pages++;
  release(&kmem.lock);
}

void
krefinc(uint64 pa)
{
  uint64 index;

  if ((pa % PGSIZE) != 0 ||
      (char *)pa < end ||
      pa >= PHYSTOP)
    panic("krefinc");

  index = pa / PGSIZE;

  acquire(&kmem.lock);

  if (refcnt[index] < 1)
    panic("krefinc: invalid reference count");

  refcnt[index]++;

  release(&kmem.lock);
}

void *
kalloc(void)
{
  struct run *r;
  uint64 index;

  acquire(&kmem.lock);

  r = kmem.freelist;

  if (r) {
    kmem.freelist = r->next;
    index = (uint64)r / PGSIZE;
    refcnt[index] = 1;
    kmem.free_pages--;
  }

  release(&kmem.lock);

  if (r)
    memset((char *)r, 5, PGSIZE);

  return (void *)r;
}

uint64
getfreemem(void)
{
  uint64 pages;

  acquire(&kmem.lock);
  pages = kmem.free_pages;
  release(&kmem.lock);

  return pages;
}
