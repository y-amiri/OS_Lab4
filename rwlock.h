#ifndef _RWLOCK_H_
#define _RWLOCK_H_

struct rwlock {
  int readers;    
  int writer_active;
  int writer_waiting;
  struct spinlock lock;
};

#endif
