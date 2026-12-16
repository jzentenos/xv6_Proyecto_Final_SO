#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "user/user.h"

// Convierte el tipo numerico de stat a texto legible
char*
tipo_archivo(short type)
{
  switch(type) {
    case T_DIR:
      return "Directorio (T_DIR)";
    case T_FILE:
      return "Archivo regular (T_FILE)";
    case T_DEVICE:
      return "Dispositivo especial (T_DEVICE)";
    default:
      return "Desconocido";
  }
}

int
main(int argc, char *argv[])
{
  int fd;
  struct stat st;
  uint bloques;

  // 1. Validar que se pase exactamente un argumento
  if(argc != 2) {
    fprintf(2, "Uso: fileinfo <ruta_archivo>\n");
    exit(1);
  }

  // 2. Abrir el archivo en modo solo lectura
  fd = open(argv[1], O_RDONLY);
  if(fd < 0) {
    fprintf(2, "fileinfo: no se pudo abrir '%s'\n", argv[1]);
    exit(1);
  }

  // 3. Obtener los metadatos del inodo asociado al descriptor
  if(fstat(fd, &st) < 0) {
    fprintf(2, "fileinfo: error al obtener metadatos (fstat) de '%s'\n", argv[1]);
    close(fd);
    exit(1);
  }

  // 4. Calcular cantidad estimada de bloques usados (redondeo hacia arriba)
  // BSIZE en xv6 es 1024 bytes (definido en kernel/fs.h)
  if(st.size == 0) {
    bloques = 0;
  } else {
    bloques = (st.size + BSIZE - 1) / BSIZE;
  }

  // 5. Imprimir reporte detallado
  printf("=== Informacion del Archivo ===\n");
  printf("Ruta               : %s\n", argv[1]);
  printf("Tipo               : %s\n", tipo_archivo(st.type));
  printf("Inodo              : %u\n", st.ino);
  printf("Tamano             : %lu bytes\n", st.size);
  printf("Enlaces            : %d\n", st.nlink);
  printf("Tamano de bloque   : %d bytes\n", BSIZE);
  printf("Bloques de datos   : %u (estimado)\n", bloques);
  printf("===============================\n");

  // 6. Cerrar descriptor y salir con exito
  close(fd);
  exit(0);
}