#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/riscv.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  struct vmmap_data data;

  if(vmmap(&data) < 0){
    fprintf(2, "vmmap: error al obtener mapa de memoria virtual\n");
    exit(1);
  }

  printf("=== MAPA DE MEMORIA VIRTUAL DEL PROCESO ===\n");
  printf("Paginas virtuales totales  : %d\n", data.total_pages);
  printf("Paginas mapeadas en RAM    : %d\n", data.mapped_pages);
  printf("\nVA (Virtual)      -> PA (Fisica)       | Permisos\n");
  printf("--------------------------------------------------\n");

  for(int i = 0; i < data.count; i++){
    int f = data.entries[i].flags;
    char r = (f & PTE_R) ? 'R' : '-';
    char w = (f & PTE_W) ? 'W' : '-';
    char x = (f & PTE_X) ? 'X' : '-';
    char u = (f & PTE_U) ? 'U' : '-';

    printf("0x%x -> 0x%x | %c%c%c%c\n",
           (uint)data.entries[i].va,
           (uint)data.entries[i].pa,
           r, w, x, u);
  }

  // Prueba de seguridad con puntero invalido
  if(vmmap((struct vmmap_data*)0) == -1){
    printf("\nValidacion puntero NULL: OK (retorno -1)\n");
  }

  exit(0);
}