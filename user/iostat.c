#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  struct iostat_data info;
  uint64 total;

  if(iostat(&info) < 0) {
    fprintf(2, "iostat: no se pudieron obtener las estadisticas\n");
    exit(1);
  }

  total = info.read_blocks + info.write_blocks;
  printf("Estadisticas de E/S de disco desde el arranque\n");
  printf("Lecturas de bloques  : %lu\n", info.read_blocks);
  printf("Escrituras de bloques: %lu\n", info.write_blocks);
  printf("Accesos totales      : %lu\n", total);
  exit(0);
}