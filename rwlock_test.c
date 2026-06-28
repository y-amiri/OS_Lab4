#include "types.h"
#include "stat.h"
#include "user.h"

int
main(int argc, char *argv[])
{
  printf(1, "Starting RWLock Test\n");
  rwinit();

  if(fork() == 0) {
    rwacquire_read();
    printf(1, "[1] Reader 1 (Old) enters.\n");
    sleep(50);
    printf(1, "[4] Reader 1 (Old) leaves.\n");
    rwrelease_read();
    exit();
  }

  sleep(10);

  if(fork() == 0) {
    printf(1, "[2] Writer wants to enter.\n");
    rwacquire_write();
    printf(1, "[5] Writer ACQUIRED write lock. Writing...\n");
    sleep(20);
    printf(1, "[6] Writer leaves.\n");
    rwrelease_write();
    exit();
  }

  sleep(10);

  if(fork() == 0) {
    printf(1, "[3] Reader 2 (New) wants to enter.\n");
    rwacquire_read();
    printf(1, "[7] Reader 2 (New) ACQUIRED read lock. Success!\n");
    rwrelease_read();
    exit();
  }

  wait(); wait(); wait();
  printf(1, "Test Completed Successfully.S\n");
  exit();
}
