#include "types.h"
#include "stat.h"
#include "user.h"
#include "syscall.h"

void
test_cpu_counters(void)
{
  int pid;
  int i;

  for(i = 0; i < 4; i++){
    pid = fork();
    if(pid < 0){
      printf(1, "Fork failed\n");
      exit();
    }
    
    if(pid == 0){
      for(int j = 0; j < 200000; j++){
        getpid();
        if(j % 1000 == 0) sleep(1);
      }
      exit();
    }
  }

  for(i = 0; i < 4; i++){
    wait();
  }

  for(int cpu = 0; cpu < 4; cpu++) {
    int cpu_count = getcpucount(cpu, SYS_getpid);
    if(cpu_count >= 0) {
      printf(1, "CPU %d getpid count: %d\n", cpu, cpu_count);
    }
  }

  int total_calls = getcount(SYS_getpid);
  printf(1, "Total getpid count: %d\n", total_calls);
  printf(1, "Expected count: 800000\n");
}

int
main(int argc, char *argv[])
{
  test_cpu_counters();
  exit();
}
