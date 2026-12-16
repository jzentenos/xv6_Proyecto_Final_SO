# Proyecto xv6-RISC-V - Unidad 02

## Commit base de xv6

SHA del commit original usado como base: **fa2ddcb7ca87a77af579380a6eafd5aff163b44f**
## Integrantes

- Integrante 1: Jhon Andrioly Zenteno Sosa 
- Integrante 2: Alejandra del Rosario Ramos Mamani
- Integrante 3: Roberto Gabriel Miranda Antezana

## Descripcion

Proyecto academico basado en xv6 para RISC-V. Incluye los cuatro entregables:
inspeccion de memoria, inspeccion y planificacion de procesos, gestion de
archivos y entrada/salida, y validaciones de seguridad y proteccion. Tambien
incorpora `vmmap` e `iostat` como extensiones opcionales.

## Entregables

### Entregable 1: inspeccion de memoria

Se incluyen `meminfo` y `memtest`. `meminfo` consulta dinamicamente el tamano
del espacio del proceso y la cantidad de marcos libres mediante una syscall.
`memtest` consulta el estado inicial, solicita diez paginas con `sbrk()`,
escribe en ellas, vuelve a consultar y libera la memoria. Tambien prueba
punteros nulo e invalido para verificar el manejo de errores.

Prueba en xv6:

```text
$ meminfo
$ memtest
```

### Entregable 2: inspeccion y planificacion de procesos

Se incluyen `psinfo` y `cpuwork`, junto con la syscall `getprocs`. Cada proceso
mantiene un contador de despachos, inicializado al crearse e incrementado
cuando el planificador lo selecciona para ejecutarse. `getprocs` copia al
espacio de usuario el PID, nombre, estado y contador, validando la direccion y
el tamano del arreglo recibido. `psinfo` presenta esos datos; `cpuwork` crea
tres procesos hijos con una carga de calculo comparable, mide el tiempo
transcurrido con `uptime()` e informa los despachos observados.

Ejecutar las dos configuraciones desde la terminal del sistema anfitrion, no
desde el prompt de xv6:

```sh
make qemu CPUS=1
```

Dentro de xv6:

```text
$ psinfo
$ cpuwork
```

Salir de QEMU con `Ctrl+A` y luego `X`, y repetir desde Ubuntu con:

```sh
make qemu CPUS=3
```

Repetir cada configuracion al menos tres veces y registrar ticks y despachos
reales para compararlos. `psinfo --test-security` prueba argumentos invalidos
de `getprocs`.

### Entregable 3: archivos y entrada/salida

Se incluyen `fileinfo` e `iotest`. `fileinfo` usa `open()` y `fstat()` para
mostrar metadatos y estimar los bloques necesarios. `iotest` escribe y lee
64 KiB con buferes de 1, 128 y 1024 bytes, con tres repeticiones por tamano;
cuenta llamadas, mide ticks y comprueba los datos leidos.

Pruebas basicas en xv6:

```text
$ echo Sistemas Operativos > datos.txt
$ fileinfo datos.txt
$ ln datos.txt copia.txt
$ fileinfo copia.txt
$ rm copia.txt
$ fileinfo datos.txt
$ fileinfo archivo_inexistente.txt
$ iotest
```

La tabla de `iotest` debe registrar el tamano de bufer, repeticion, llamadas y
ticks reales de lectura y escritura. El caso de 1 byte puede tardar varios
minutos. Un resultado de `0` ticks indica que la duracion fue menor que la
resolucion del reloj.

Nota: verificar el comportamiento de `>>` antes de usarlo como evidencia de
append. En la version actual del shell, esa redireccion puede escribir desde el
inicio del archivo en vez de posicionarse al final.

### Entregable 4: seguridad, proteccion y sistemas distribuidos

Este entregable se aborda mediante validacion de argumentos y direcciones de
usuario en las syscalls agregadas, transferencia de resultados con `copyout()`
y proteccion de datos compartidos con locks. `memtest` prueba punteros nulo e
invalido para `meminfo`, y `psinfo --test-security` verifica validaciones de
`getprocs`. El analisis comparativo de xv6 y Linux debe cubrir comunicacion
entre procesos, redes, procesamiento distribuido, control de acceso y
mecanismos de seguridad.

## Extensiones opcionales implementadas

- `vmmap`: recorre la tabla de paginas del proceso y muestra paginas virtuales
  totales, paginas mapeadas, direcciones virtuales/fisicas y permisos.
- `iostat`: consulta contadores acumulados de lecturas y escrituras de bloques
  enviados al driver VirtIO desde el arranque.

Pruebas en xv6:

```text
$ vmmap
$ iostat
$ echo prueba > prueba.txt
$ iostat
$ rm prueba.txt
$ iostat
```

Las lecturas de `iostat` son operaciones que llegaron al dispositivo; una
lectura satisfecha por la cache de bloques no incrementa el contador fisico.
Los valores son acumulados desde el arranque e incluyen actividad del sistema,
no solo la del ultimo comando.


## Requisitos de software

Entorno recomendado: Ubuntu 24.04 LTS o una distribucion Linux equivalente,
instalada directamente, en una maquina virtual o mediante WSL 2.

- GNU Make y herramientas de compilacion (`build-essential`).
- Compilador y binutils cruzados para RISC-V (`gcc-riscv64-linux-gnu` y
  `binutils-riscv64-linux-gnu`).
- QEMU con `qemu-system-riscv64`, version 7.2 o superior.
- `bc` y Git.
- GDB multi-arquitectura (`gdb-multiarch`), recomendado para depuracion.

En Ubuntu, se pueden instalar con:

```sh
sudo apt update
sudo apt install git build-essential gdb-multiarch qemu-system-misc \
  gcc-riscv64-linux-gnu binutils-riscv64-linux-gnu bc
```

Verificar las herramientas:

```sh
git --version
riscv64-linux-gnu-gcc --version
qemu-system-riscv64 --version
```

## Compilacion y ejecucion

Ejecutar desde la terminal del sistema anfitrion, en la raiz del repositorio:

```sh
make
make qemu
```

Al aparecer el prompt `$`, los comandos se ejecutan dentro de xv6. Para salir
de QEMU, pulsar `Ctrl+A` y luego `X`. Cerrar QEMU antes de reconstruir `fs.img`,
ya que una instancia activa mantiene la imagen abierta.
