#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void
print_mem(char *etiqueta)
{
  struct meminfo_data info;
  if(meminfo(&info) == 0){
    printf("[%s]\n", etiqueta);
    printf("  Marcos libres: %d | Fisica libre: %d KiB | Proceso: %d bytes\n",
           (int)info.free_frames, (int)info.free_mem_kib, (int)info.proc_sz);
  } else {
    printf("[%s] Error al llamar meminfo\n", etiqueta);
  }
}

int
main(int argc, char *argv[])
{
  printf("=== PRUEBA DE GESTION DE MEMORIA (MEMTEST) ===\n");
  print_mem("1. Estado inicial");

  // Solicitar exactamente 10 paginas (40960 bytes) directamente con sbrk
  int bytes = 4096 * 10;
  char *ptr = sbrk(bytes);
  if(ptr == SBRK_ERROR){
    printf("Error al solicitar memoria con sbrk\n");
    exit(1);
  }

  // Escribir datos en cada pagina solicitada para forzar su asignacion fisica (vmfault)
  for(int i = 0; i < bytes; i += 4096){
    ptr[i] = 'X';
  }
  print_mem("2. Tras solicitar y escribir 10 paginas");

  // Liberar exactamente las 10 paginas solicitadas
  if(sbrk(-bytes) == SBRK_ERROR){
    printf("Error al liberar memoria con sbrk\n");
    exit(1);
  }
  print_mem("3. Tras liberar la memoria");

  // Prueba de seguridad y validacion
  printf("\n=== PRUEBA DE SEGURIDAD Y VALIDACION ===\n");
  int r1 = meminfo((struct meminfo_data*)0);
  printf("Puntero NULL -> retorno: %d (esperado: -1)\n", r1);

  int r2 = meminfo((struct meminfo_data*)0xFFFFFFFFFFFFFFFF);
  printf("Direccion invalida -> retorno: %d (esperado: -1)\n", r2);

  exit(0);
}