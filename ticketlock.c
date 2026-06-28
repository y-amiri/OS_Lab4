void
ticketLock_init(struct ticketLock *tl)
{
  tl->ticket = 0;
  tl->turn = 0;
  initlock(&tl->lock, "ticket_lock");
}

void
ticketLock_acquire(struct ticketLock *tl)
{
  uint my_turn;

  acquire(&tl->lock);
  my_turn = tl->ticket;
  tl->ticket++;
  cprintf("Kernel: Process PID %d requested lock, assigned Ticket %d\n", myproc()->pid, my_turn);
  release(&tl->lock);

  while (tl->turn != my_turn) {
  }
}

void
ticketLock_release(struct ticketLock *tl)
{
  tl->turn++;
}
