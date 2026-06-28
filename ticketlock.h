#ifndef TICKETLOCK_H
#define TICKETLOCK_H

struct ticketLock {
  uint ticket;               
  uint turn;                 
  struct spinlock lock;
};

void ticketLock_init(struct ticketLock *tl);
void ticketLock_acquire(struct ticketLock *tl);
void ticketLock_release(struct ticketLock *tl);

#endif
