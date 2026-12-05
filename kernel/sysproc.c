#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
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
uint64 sys_fortune(void)
{
    static const char *quotes[] = {
        "Why so serious?",
        "Hello, World!",
        "Eat. Sleep. Code.",
        "Bugs are features!",
        "Keep calm and code.",
        "Code never lies.",
        "Works on my machine!",
        "Trust the compiler!"
    };

    static uint seed = 0;
    static uint last_ticks = 0;


    uint64 addr;
    int n;

    argaddr(0, &addr);
    argint(1, &n);

    if(n <= 0)
        return -1;

    acquire(&tickslock);

    uint t = ticks;

    if(seed==0 || t != last_ticks) {
        seed = t + 1;
        last_ticks = t;
    }

    seed = seed * 1664525U + 1013904223U;
    int index = seed % 8;

    release(&tickslock);

    const char *quote = quotes[index];
    int len = strlen(quote);

    if(len >= n)
        len = n - 1;

    char buf[128];

    memmove(buf, quote, len);
    buf[len] = '\0';

    if(copyout(myproc()->pagetable,myproc()->sz, addr, buf, len + 1) < 0)
        return -1;

    return len;
}