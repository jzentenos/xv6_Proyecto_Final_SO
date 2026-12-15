#define PROCINFO_SLEEPING 2
#define PROCINFO_RUNNABLE 3
#define PROCINFO_RUNNING  4
#define PROCINFO_ZOMBIE   5

struct procinfo {
  int pid;
  char name[16];
  int state;
  int dispatches;
};