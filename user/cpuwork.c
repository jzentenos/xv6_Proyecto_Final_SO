#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/param.h"
#include "kernel/procinfo.h"
#include "user/user.h"

#define CHILD_COUNT     3
#define WORK_ITERATIONS 2000000

static void
run_work(int done_fd)
{
  volatile uint value = 1;

  for (uint i = 0; i < WORK_ITERATIONS; i++)
    value = value * 1664525u + 1013904223u;

  if (write(done_fd, "x", 1) != 1)
    exit(1);
  close(done_fd);
  exit(value == 0 ? 1 : 0);
}

int
main(int argc, char *argv[])
{
  int done_pipe[2];
  int child_pids[CHILD_COUNT];
  int spawned = 0;
  uint start;

  if (pipe(done_pipe) < 0) {
    fprintf(2, "cpuwork: no se pudo crear la tuberia\n");
    exit(1);
  }

  start = uptime();
  for (int i = 0; i < CHILD_COUNT; i++) {
    int pid = fork();
    if (pid < 0) {
      fprintf(2, "cpuwork: fork fallo\n");
      break;
    }
    if (pid == 0) {
      close(done_pipe[0]);
      run_work(done_pipe[1]);
    }
    child_pids[spawned++] = pid;
  }

  close(done_pipe[1]);
  if (spawned == 0) {
    close(done_pipe[0]);
    exit(1);
  }

  char completed[CHILD_COUNT];
  int received = 0;
  while (received < spawned) {
    int n = read(done_pipe[0], completed + received, spawned - received);
    if (n <= 0)
      break;
    received += n;
  }
  close(done_pipe[0]);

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