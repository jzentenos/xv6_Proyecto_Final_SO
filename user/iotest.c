                                                                                                                                                                                                                                                #include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "user/user.h"

#define TOTAL_BYTES (64 * 1024)
#define TESTFILE "iotest.tmp"
#define REPETITIONS 3
#define MAX_BUFFER_SIZE 1024

static void
run_trial(int buffer_size, int repetition)
{
  int fd;
  int written = 0;
  int read_total = 0;
  int write_calls = 0;
  int read_calls = 0;
  int write_start, write_end;
  int read_start, read_end;
  int request, completed, amount;
  int i;
  char buffer[MAX_BUFFER_SIZE];

  // Elimina restos de una corrida anterior y crea un archivo vacio.
  unlink(TESTFILE);
  fd = open(TESTFILE, O_CREATE | O_WRONLY);
  if(fd < 0) {
    fprintf(2, "iotest: no se pudo crear %s\n", TESTFILE);
    exit(1);
  }

  // Escribe el total solicitado y cuenta todas las llamadas a write().
  write_start = uptime();
  while(written < TOTAL_BYTES) {
    request = TOTAL_BYTES - written;
    if(request > buffer_size)
      request = buffer_size;
    memset(buffer, 'A', request);

    completed = 0;
    while(completed < request) {
      amount = write(fd, buffer + completed, request - completed);
      write_calls++;
      if(amount <= 0) {
        fprintf(2, "iotest: error al escribir en %s\n", TESTFILE);
        close(fd);
        unlink(TESTFILE);
        exit(1);
      }
      completed += amount;
      written += amount;
    }
  }
  write_end = uptime();
  close(fd);

  // Reabre desde el inicio y lee hasta recuperar todos los bytes.
  fd = open(TESTFILE, O_RDONLY);
  if(fd < 0) {
    fprintf(2, "iotest: no se pudo reabrir %s\n", TESTFILE);
    unlink(TESTFILE);
    exit(1);
  }

  read_start = uptime();
  while(read_total < TOTAL_BYTES) {
    request = TOTAL_BYTES - read_total;
    if(request > buffer_size)
      request = buffer_size;

    completed = 0;
    while(completed < request) {
      amount = read(fd, buffer + completed, request - completed);
      read_calls++;
      if(amount <= 0) {
        fprintf(2, "iotest: error al leer %s\n", TESTFILE);
        close(fd);
        unlink(TESTFILE);
        exit(1);
      }
      for(i = 0; i < amount; i++) {
        if(buffer[completed + i] != 'A') {
          fprintf(2, "iotest: los datos leidos no coinciden\n");
          close(fd);
          unlink(TESTFILE);
          exit(1);
        }
      }
      completed += amount;
      read_total += amount;
    }
  }
  read_end = uptime();
  close(fd);
  unlink(TESTFILE);

  printf("Buffer %d B, repeticion %d: write %d llamadas, %d ticks; ",
         buffer_size, repetition, write_calls, write_end - write_start);
  printf("read %d llamadas, %d ticks\n",
         read_calls, read_end - read_start);
}

int
main(void)
{
  int sizes[] = {1, 128, 1024};
  int i, repetition;

  printf("iotest: %d bytes por prueba, %d repeticiones\n",
         TOTAL_BYTES, REPETITIONS);
  for(i = 0; i < sizeof(sizes) / sizeof(sizes[0]); i++) {
    for(repetition = 1; repetition <= REPETITIONS; repetition++)
      run_trial(sizes[i], repetition);
  }
  exit(0);
}