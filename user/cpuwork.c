#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/param.h"
#include "kernel/procinfo.h"
#include "user/user.h"

#define CHILD_COUNT     3
#define WORK_ITERATIONS 200000000

static void
run_work(void)
{
  volatile uint value = 1;

  for (uint i = 0; i < WORK_ITERATIONS; i++)
    value = value * 1664525u + 1013904223u;

  exit(value == 0 ? 1 : 0);
}

int
main(int argc, char *argv[])
{
  int child_pids[CHILD_COUNT];
  int spawned = 0;
  uint start;

  start = uptime();
  for (int i = 0; i < CHILD_COUNT; i++) {
    int pid = fork();
    if (pid < 0) {
      fprintf(2, "cpuwork: fork fallo\n");
      break;
    }
    if (pid == 0)
      run_work();
    child_pids[spawned++] = pid;
  }

  pause(10);

  uint elapsed = uptime() - start;
  struct procinfo entries[NPROC];
  int count = getprocs(entries, NPROC);
  printf("Procesos creados: %d | Tiempo transcurrido: %d ticks\n", spawned,
         elapsed);

  if (count < 0) {
    fprintf(2, "cpuwork: no se pudieron consultar los despachos\n");
  } else {
    printf("PID\tDESPACHOS\n");
    for (int child = 0; child < spawned; child++) {
      int found = 0;
      for (int i = 0; i < count; i++) {
        if (entries[i].pid == child_pids[child]) {
          printf("%d\t%d\n", entries[i].pid, entries[i].dispatches);
          found = 1;
          break;
        }
      }
      if (!found)
        printf("%d\tno disponible\n", child_pids[child]);
    }
  }

  for (int i = 0; i < spawned; i++)
    wait(0);
  exit(0);
}