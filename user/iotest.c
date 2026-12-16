                                                                                                                                                                                                                                                #include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "user/user.h"

#define TESTFILE "iotest.tmp"

int main(void)
{
  int fd;
  int bytes_written;
  int bytes_read;
  int write_start;
  int write_end;
  int read_start;
  int read_end;
  char write_buffer[BSIZE];
  char read_buffer[BSIZE];

  // Prepara un bloque conocido para verificarlo despues de leerlo.
  memset(write_buffer, 'x', sizeof(write_buffer));

  // Crea el archivo temporal y mide la escritura del bloque.
  fd = open(TESTFILE, O_CREATE | O_RDWR);
  if(fd < 0) {
    fprintf(2, "iotest: no se pudo crear %s\n", TESTFILE);
    exit(1);
  }

  write_start = uptime();
  bytes_written = write(fd, write_buffer, sizeof(write_buffer));
  write_end = uptime();
  close(fd);
  if(bytes_written != sizeof(write_buffer)) {
    fprintf(2, "iotest: error al escribir en %s\n", TESTFILE);
    unlink(TESTFILE);
    exit(1);
  }

  // Reabre desde el inicio para leer el mismo bloque.
  fd = open(TESTFILE, O_RDONLY);
  if(fd < 0) {
    fprintf(2, "iotest: no se pudo reabrir %s\n", TESTFILE);
    unlink(TESTFILE);
    exit(1);
  }

  // Mide la lectura; despues elimina el archivo temporal.
  read_start = uptime();
  bytes_read = read(fd, read_buffer, sizeof(read_buffer));
  read_end = uptime();
  close(fd);
  unlink(TESTFILE);
  if(bytes_read != sizeof(read_buffer)) {
    fprintf(2, "iotest: error al leer %s\n", TESTFILE);
    exit(1);
  }

  if(memcmp(write_buffer, read_buffer, sizeof(write_buffer)) != 0) {
    fprintf(2, "iotest: los datos leidos no coinciden\n");
    exit(1);
  }

  printf("iotest base: %d bytes\n", BSIZE);
  printf("write(): 1 llamada, %d bytes, %d ticks\n",
         bytes_written, write_end - write_start);
  printf("read():  1 llamada, %d bytes, %d ticks\n",
         bytes_read, read_end - read_start);
  exit(0);
}