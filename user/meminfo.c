#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  struct meminfo_data info;

  if(meminfo(&info) < 0){
    fprintf(2, "meminfo: error al obtener informacion de memoria\n");
    exit(1);
  }

  printf("INFORMACION DE MEMORIA\n");
  printf("Tamano de pagina     : %d bytes\n", (int)info.page_size);
  printf("Marcos libres        : %d\n", (int)info.free_frames);
  printf("Memoria fisica libre : %d KiB\n", (int)info.free_mem_kib);
  printf("Memoria del proceso  : %d bytes\n", (int)info.proc_sz);

  exit(0);
}