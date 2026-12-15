#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "procinfo.h"
#include "vm.h"

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  kexit(n);
  return 0; // not reached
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
    // Lazily allocate memory for this process: increase its memory
    // size but don't allocate memory. If the processes uses the
    // memory, vmfault() will allocate it.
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

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

static int
procinfo_state(enum procstate state)
{
  switch (state) {
  case SLEEPING:
    return PROCINFO_SLEEPING;
  case RUNNABLE:
    return PROCINFO_RUNNABLE;
  case RUNNING:
    return PROCINFO_RUNNING;
  case ZOMBIE:
    return PROCINFO_ZOMBIE;
  default:
    return -1;
  }
}

uint64
sys_getprocs(void)
{
  uint64 user_addr;
  int max;
  int count = 0;
  struct proc *caller = myproc();
  struct procinfo info;

  argaddr(0, &user_addr);
  argint(1, &max);
  if (max < 0 || max > NPROC)
    return -1;
  if (max == 0)
    return 0;
  if (user_addr == 0 || user_addr >= caller->sz)
    return -1;

  uint64 total = (uint64)max * sizeof(info);
  if (total > caller->sz - user_addr)
    return -1;

  for (struct proc *p = proc; p < &proc[NPROC] && count < max; p++) {
    acquire(&p->lock);
    if (p->state == UNUSED || p->state == USED) {
      release(&p->lock);
      continue;
    }

    info.pid = p->pid;
    safestrcpy(info.name, p->name, sizeof(info.name));
    info.state = procinfo_state(p->state);
    info.dispatches = p->dispatches;
    release(&p->lock);

    if (info.state < 0)
      continue;

    uint64 dst = user_addr + (uint64)count * sizeof(info);
    if (dst < user_addr || copyout(caller->pagetable, caller->sz, dst,
                                   (char *)&info, sizeof(info)) < 0)
      return -1;
    count++;
  }

  return count;
}
