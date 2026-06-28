#include "types.h"
#include "stat.h"
#include "user.h"

void
producer_task(int id, int start, int end)
{
  for(int i = start; i <= end; i++) {
    produce(i);
    printf(1, "producer %d produced %d\n", id, i);
  }
  exit();
}

void
consumer_task(int id, int total_to_consume)
{
  for(int i = 0; i < total_to_consume; i++) {
    int val = consume();
    printf(1, "consumer %d consumed %d\n", id, val);
  }
  exit();
}

int
main(int argc, char *argv[])
{
  printf(1, "Starting Blocking Producer-Consumer Test\n");

  if(fork() == 0) producer_task(1, 100, 150);
  if(fork() == 0) producer_task(2, 200, 250);
  if(fork() == 0) producer_task(3, 300, 350);

  if(fork() == 0) consumer_task(1, 76);
  if(fork() == 0) consumer_task(2, 77);

  for(int i = 0; i < 5; i++) {
    wait();
  }

  exit();
}
