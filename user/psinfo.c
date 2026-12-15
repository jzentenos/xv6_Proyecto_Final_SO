#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/param.h"
#include "kernel/procinfo.h"
#include "user/user.h"

static char *
state_name(int state)
{
  switch (state) {
  case PROCINFO_SLEEPING:
    return "SLEEPING";
  case PROCINFO_RUNNABLE:
    return "RUNNABLE";
  case PROCINFO_RUNNING:
    return "RUNNING";
  case PROCINFO_ZOMBIE:
    return "ZOMBIE";
  default:
    return "UNKNOWN";
  }
}

int
main(int argc, char *argv[])
{
  struct procinfo entries[NPROC];
  int count = getprocs(entries, NPROC);

  if (count < 0) {
    fprintf(2, "psinfo: no se pudo consultar la tabla de procesos\n");
    exit(1);
  }

  printf("PID\tNOMBRE\tESTADO\tDESPACHOS\n");
  for (int i = 0; i < count; i++)
    printf("%d\t%s\t%s\t%d\n", entries[i].pid, entries[i].name,
           state_name(entries[i].state), entries[i].dispatches);

  exit(0);
}