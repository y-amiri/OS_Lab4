#include "types.h"
#include "x86.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"
#include "spinlock.h"
#include "rwlock.h"
#include "ticketlock.h"

#define BUFFER_SIZE 10

int buffer[BUFFER_SIZE];
int head = 0;
int tail = 0;
int count = 0;
struct spinlock buffer_lock;
struct rwlock global_rwlock;

int
sys_fork(void)
{
  return fork();
}

int
sys_exit(void)
{
  exit();
  return 0;  // not reached
}

int
sys_wait(void)
{
  return wait();
}

int
sys_kill(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

int
sys_getpid(void)
{
  return myproc()->pid;
}

int
sys_sbrk(void)
{
  int addr;
  int n;

  if(argint(0, &n) < 0)
    return -1;
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

int
sys_sleep(void)
{
  int n;
  uint ticks0;

  if(argint(0, &n) < 0)
    return -1;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

// return how many clock tick interrupts have occurred
// since start.
int
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

int
sys_produce(void)
{
  int value;

  if(argint(0, &value) < 0)
    return -1;

  acquire(&buffer_lock);

  while(count == BUFFER_SIZE) {
    sleep(buffer, &buffer_lock);
  }

  buffer[tail] = value;
  tail = (tail + 1) % BUFFER_SIZE;
  count++;

  wakeup(buffer);

  release(&buffer_lock);
  return 0; 
}

int
sys_consume(void)
{
  int value;

  acquire(&buffer_lock);

  while(count == 0) {
    sleep(buffer, &buffer_lock);
  }

  value = buffer[head];
  head = (head + 1) % BUFFER_SIZE;
  count--;

  wakeup(buffer);

  release(&buffer_lock);
  return value; 
}

int
sys_rwinit(void)
{
  rwlock_init(&global_rwlock);
  return 0;
}

int
sys_rwacquire_read(void)
{
  rwlock_acquire_read(&global_rwlock);
  return 0;
}

int
sys_rwrelease_read(void)
{
  rwlock_release_read(&global_rwlock);
  return 0;
}

int
sys_rwacquire_write(void)
{
  rwlock_acquire_write(&global_rwlock);
  return 0;
}

int
sys_rwrelease_write(void)
{
  rwlock_release_write(&global_rwlock);
  return 0;
}

struct ticketLock global_tlock;

int
sys_tinit(void)
{
  ticketLock_init(&global_tlock);
  return 0;
}

int
sys_tacquire(void)
{
  ticketLock_acquire(&global_tlock);
  cprintf("User-Space Entry: PID %d entered. Ticket %d, Current Turn %d\n", myproc()->pid, global_tlock.ticket - 1, global_tlock.turn);
  return 0;
}

int
sys_trelease(void)
{
  ticketLock_release(&global_tlock);
  return 0;
}

#include "ticketlock.c"
