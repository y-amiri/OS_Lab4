#include "types.h"
#include "stat.h"
#include "user.h"

int
main(int argc, char *argv[])
{
  printf(1, "Starting Ticket Lock Test...\n");
  tinit();

  int i;
  for(i = 0; i < 5; i++) {
    if(fork() == 0) {
      sleep(i * 2); 
      tacquire();
      
      volatile uint j;
      for(j = 0; j < 500000; j++) {
      }

      trelease();
      exit();
    }
  }

  for(i = 0; i < 5; i++) {
    wait();
  }

  printf(1, "Ticket Lock Test Completed Successfully.\n");
  exit();
}
