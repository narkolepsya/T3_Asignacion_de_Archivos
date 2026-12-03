<div align="center">

# Tarea 3 — Asignación de archivos

Simulación de la asignación contigua, enlazada e indexada de archivos en disco.

---

**Universidad Diego Portales** · Escuela de Informática y Telecomunicaciones

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![GNU Make](https://img.shields.io/badge/GNU_Make-A42E2B?style=for-the-badge&logo=gnu&logoColor=white)
![Linux](https://img.shields.io/badge/Plataforma-Linux-FCC624?style=for-the-badge&logo=linux&logoColor=black)

</div>

---

## 1. Descripción del proyecto

El **simulador de asignación de archivos** administra un disco dividido en bloques de tamaño fijo. El programa recibe la capacidad del disco, el tamaño de bloque, el método de asignación y el rango de tamaños de archivo. Cada ejecución comienza con el disco vacío. Un **mapa de bits (bitmap)** registra si cada bloque físico está libre u ocupado.

Los archivos se representan en memoria. Cada uno conserva un identificador, su tamaño en bytes y los números de los bloques que tiene asignados. El método seleccionado determina qué bloques puede ocupar el archivo y cómo se localizan sus datos.

| Método | Organización de los bloques |
|:---|:---|
| **Contigua** | El archivo ocupa un tramo de bloques consecutivos. |
| **Enlazada** | Los bloques pueden estar separados. Cada uno guarda una referencia al siguiente para formar una cadena. |
| **Indexada** | Uno o más bloques índice guardan los números de los bloques que contienen los datos del archivo. |

El programa intenta crear un archivo cada **2 segundos**. Desde el segundo **30**, cada **5 segundos** se elimina un archivo elegido al azar y, si queda alguno, se consulta una **posición lógica**, es decir, un desplazamiento en bytes desde el inicio del archivo. La simulación termina cuando una creación falla por falta de espacio. En contigua también puede terminar por **fragmentación externa**, cuando hay suficientes bloques libres en total, pero están repartidos en tramos demasiado pequeños para el archivo. Además de esto, se hizo un video explicativo del programa ejecutable: [Video File System](https://youtu.be/vTHfOJoq_0c)

---

## 2. Estructura del proyecto

```text
T3_Asignacion_de_Archivos/
├── include/
│   ├── archivo.h
│   ├── asignacion.h
│   ├── disco.h
│   ├── estadisticas.h
│   ├── registro.h
│   ├── simulacion.h
│   └── terminal.h
├── src/
│   ├── archivo.cpp
│   ├── asignacion.cpp
│   ├── disco.cpp
│   ├── estadisticas.cpp
│   ├── main.cpp
│   ├── registro.cpp
│   ├── simulacion.cpp
│   └── terminal.cpp
├── .gitignore
├── Makefile
└── README.md
```

- **`include/`** contiene las declaraciones de clases, estructuras y funciones del proyecto.
- **`src/`** contiene la implementación de los módulos y el punto de entrada del programa.
- **`Makefile`** centraliza las reglas de compilación y limpieza.
- **`.gitignore`** excluye los archivos generados por la compilación y los registros de las ejecuciones.

### Responsabilidades de los módulos

| Módulo | Responsabilidad |
|:---|:---|
| `terminal` | Lee y valida los tamaños, el método de asignación y el rango de tamaños de archivo. |
| `disco` | Representa la ocupación de los bloques mediante un bitmap y registra su propietario. |
| `archivo` | Guarda el identificador, el tamaño real y los bloques asignados a cada archivo. |
| `asignacion` | Reserva bloques y traduce posiciones lógicas según el método seleccionado. |
| `simulacion` | Coordina la creación, la eliminación y el acceso con el mismo calendario para los tres métodos. |
| `estadisticas` | Actualiza los datos de ocupación y presenta el estado del disco y el resumen final. |
| `registro` | Guarda la configuración, los eventos y el resumen de cada ejecución en un archivo de texto. |
| `main` | Lee la configuración e inicia la simulación. |

---

## 3. Requisitos

- Un entorno UNIX, como Linux.
- `g++` con soporte para **C++17** y la biblioteca de enlace `pthread`.
- **GNU Make**.

---

## 4. Compilación

Desde la carpeta raíz del repositorio:

```bash
make
```

Este comando compila los módulos y genera el ejecutable **`main`**.

El comando `make clean` elimina el ejecutable y los archivos objeto. Para realizar una compilación limpia se ejecutan ambos comandos en este orden.

```bash
make clean
make
```

### Opciones utilizadas

| Opción | Propósito |
|:---|:---|
| `-std=c++17` | Selecciona el estándar C++17. |
| `-Wall` y `-Wextra` | Habilitan advertencias del compilador. |
| `-Iinclude` | Indica dónde se encuentran las cabeceras del proyecto. |
| `-lpthread` | Enlaza la biblioteca solicitada en la rúbrica. |

---

## 5. Ejecución

El programa se ejecuta en la terminal desde la carpeta raíz del repositorio. En VS Code se puede abrir desde **Terminal → Nueva terminal**.

```bash
./main
```

La configuración se ingresa **después** de iniciar el programa. Se escribe una respuesta por pregunta y se presiona **Enter**. Para cambiar de método se inicia una nueva ejecución.

| Orden | Pregunta | Qué se escribe | Condición |
|:--:|:---|:---|:---|
| 1 | Tamaño del disco | Capacidad total. Sin unidad se interpreta en **MB**. | Entero positivo. |
| 2 | Tamaño de bloque | Capacidad de cada bloque físico. Sin unidad se interpreta en **KB**. | Debe caber al menos un bloque en el disco. |
| 3 | Método de asignación | `contigua`, `enlazada` o `indexada`, con cualquier combinación de mayúsculas y minúsculas. | Se utiliza el mismo método durante toda la ejecución. |
| 4 | Tamaño mínimo de archivo | Límite inferior de los tamaños que se pueden generar. Sin unidad se interpreta en **KB**. | Entero positivo que debe caber en el disco vacío con el método seleccionado. |
| 5 | Tamaño máximo de archivo | Límite superior del mismo rango, también en **KB** por defecto. | Debe ser mayor o igual al mínimo. |

Se aceptan las unidades **B, KB, MB y GB**, con o sin espacio y en mayúsculas o minúsculas. La conversión usa múltiplos de 1024. Cuando un valor es inválido, el programa indica la causa y vuelve a solicitarlo.

Después de elegir el método se valida el tamaño de bloque. Enlazada necesita más de **4 B** por bloque para guardar el enlace y al menos un byte de datos. Indexada necesita al menos **8 B** por bloque y espacio para un bloque índice y uno de datos. Si el bloque es incompatible se solicita un nuevo tamaño antes de pedir el rango. Si la capacidad total del disco impide usar el método, se solicita otro método. El mínimo se comprueba considerando el espacio para datos y metadatos. El máximo puede superar esa capacidad y, si se genera una solicitud que no cabe, se aplica el término normal de la simulación.

### Ejemplo de ejecución

Para iniciar una simulación contigua con archivos de un tamaño fijo, se ingresan los siguientes valores, uno por línea.

```text
1025 B
256 B
contigua
600 B
600 B
```

Al ingresar el último valor comienza la simulación. El programa genera los archivos automáticamente en el disco simulado, en memoria. Con mínimo y máximo de **600 B**, todos los archivos tienen ese tamaño. Para generar tamaños distintos, se ingresa un mínimo menor que el máximo. Por ejemplo, con `128 B` y `256 B` el programa elige un tamaño al azar dentro de ese rango para cada intento de creación.

### Ejecución con entradas predefinidas

El ejemplo anterior también se puede ejecutar desde la raíz del repositorio con este comando.

```bash
printf '%s\n' '1025 B' '256 B' contigua '600 B' '600 B' | ./main
```

El primer argumento de `printf` es el **formato** `'%s\n'`. `%s` escribe una respuesta como texto y `\n` agrega un salto de línea, equivalente a presionar **Enter**. El formato se repite para cada una de las cinco respuestas.

| Respuesta en el comando | Pregunta de `./main` | Valor ingresado |
|:--|:--|:--|
| `'1025 B'` | Tamaño del disco | 1025 bytes de capacidad total. |
| `'256 B'` | Tamaño de bloque | 256 bytes por bloque. |
| `contigua` | Método de asignación | Reserva bloques consecutivos. |
| Primer `'600 B'` | Tamaño mínimo de archivo | 600 bytes. |
| Segundo `'600 B'` | Tamaño máximo de archivo | 600 bytes. Como coincide con el mínimo, todos los archivos tienen el mismo tamaño. |

Las comillas mantienen juntos el número y su unidad cuando hay un espacio. La terminal trata `'256 B'` como una sola respuesta y envía `256 B` al programa. La barra vertical `|` conecta la salida de `printf` con la entrada de `./main`, que lee esas líneas como si se hubieran escrito en la terminal. Los intervalos de la simulación se mantienen.

Cada comando inicia una corrida independiente. Para cambiar de método o de tamaños, se reemplazan los valores en el mismo orden. Estos ejemplos muestran cómo configurar los tres métodos:

```bash
printf '%s\n' '3840 B' '256 B' contigua '256 B' '256 B' | ./main
printf '%s\n' '7680 B' '256 B' enlazada '504 B' '504 B' | ./main
printf '%s\n' '7680 B' '256 B' indexada '256 B' '256 B' | ./main
```

### Salida en terminal

La consola muestra cuándo se crea o elimina cada archivo y qué bloques ocupa cada creación. Para cada acceso se informa el identificador del archivo, la posición lógica consultada, el número del **bloque físico** que contiene ese byte y el **costo** en lecturas simuladas de bloques. El identificador permite relacionar la búsqueda con los bloques que se mostraron al crear el archivo.

Después de cada creación o eliminación exitosa se muestran la ocupación y la fragmentación externa del disco. Estos valores también quedan en el registro de la ejecución. El resumen final incluye una barra de utilización, los bloques libres, los archivos creados, eliminados y presentes al cierre, la fragmentación externa final y máxima, y el promedio de lecturas por búsqueda exitosa.

### Registros de ejecución

Al iniciar la simulación se muestra la ruta del registro. Cada corrida tiene su propia carpeta dentro de `registros/`. El nombre incluye el método, la fecha y hora local en formato `AAAAMMDD_HHMMSS` y un sufijo único que distingue las ejecuciones iniciadas en el mismo segundo. Por ejemplo:

```text
registros/
└── contigua_20261202_143640_3G0QDp/
    └── ejecucion.txt
```

El archivo guarda el tamaño del disco, el tamaño de bloque, el rango de tamaños y el método. En contigua incluye la política elegida. A continuación quedan las creaciones, las eliminaciones, los accesos, los estados de ocupación, el motivo de término y las estadísticas finales. La carpeta `registros/` se genera automáticamente y se excluye mediante `.gitignore`.

En discos de hasta **4096 bloques, inclusive**, el registro dibuja el mapa ASCII inicial y el que queda después de cada creación o eliminación exitosa. A partir de **4097 bloques**, el registro avisa al inicio que omitirá el mapa y conserva los eventos y las estadísticas, incluida la fragmentación externa. El límite se aplica a la escritura del mapa y evita que el archivo crezca con cada bloque del disco en cada evento.

---

## 6. Funcionamiento de la simulación

| Momento | Operación |
|:---|:---|
| Al iniciar | Se calcula cuántos bloques completos caben en el disco y se marcan como libres. Los bytes del final que no completan un bloque quedan fuera de la capacidad asignable. |
| Cada 2 s, desde el segundo 2 | Se elige al azar un tamaño entero en bytes. Todos los tamaños comprendidos entre el mínimo y el máximo, incluidos ambos extremos, tienen la misma probabilidad. Con el tamaño obtenido se intenta crear el archivo. Si la reserva tiene éxito, se registra su ID y se muestran sus bloques. |
| Cada 5 s, desde el segundo 30 | Se elimina un archivo elegido al azar y se liberan sus bloques. Entre los archivos que siguen presentes se elige uno al azar y se selecciona una posición desde el byte 0 hasta el último byte del archivo. Si el disco queda sin archivos, se omite la búsqueda. |
| Al fallar una creación | Se informa la causa y se presenta el resumen. La solicitud fallida queda fuera del contador de creaciones. |

Cuando coinciden los eventos, primero se intenta crear el archivo, luego se realiza la eliminación y finalmente se consulta una posición lógica. Si falla la creación, el programa finaliza en ese instante. El programa mide el tiempo transcurrido con `steady_clock` y espera hasta el próximo evento. El generador aleatorio se inicializa al comenzar cada ejecución.

---

## 7. Decisiones de diseño

### Representación del disco

En `Disco`, el bitmap se implementa como un `vector<bool>`. La posición del vector corresponde al número de bloque físico, con `false` para un bloque libre y `true` para uno ocupado. Cuando se ocupa un bloque, el disco cambia su marca y guarda el identificador del archivo propietario en un vector separado. Al liberarlo, la marca vuelve a `false`.

El mapa permite buscar espacio libre por número de bloque. La lista que conserva cada `Archivo` permite liberar sus bloques directamente al eliminarlo.

### Ubicación de los datos y costo de acceso

| Método | Cómo se asigna un archivo | Cómo se localiza un byte |
|:---|:---|:---|
| **Contigua** | Se reserva un tramo consecutivo. El último bloque se reserva completo aunque el archivo solo utilice una parte. | Se suma al primer bloque el cociente entero entre la posición y el tamaño de bloque. Se cuenta una lectura del bloque de datos. |
| **Enlazada** | Se forma una cadena con bloques libres, incluso si están separados. Cada bloque reserva 4 B para el siguiente número de bloque o la marca de fin. | Se recorre la cadena desde su primer bloque. Cada bloque visitado cuenta como una lectura, incluido el que contiene el byte. |
| **Indexada** | Los datos ocupan bloques completos. Otros bloques guardan las referencias físicas necesarias para localizarlos. Al eliminar el archivo se liberan tanto sus índices como sus datos. | Se sigue la cadena de índices hasta la referencia buscada. El costo incluye cada índice consultado y la lectura final del bloque de datos. |

### Política de asignación contigua

Al iniciar la corrida se escoge una política según la cantidad de bloques físicos. Hasta **4096 bloques**, inclusive, *best fit* elige el menor tramo suficiente y desempata por la dirección más baja. Así se conservan tramos mayores cuando existe un hueco más ajustado. A partir de **4097 bloques**, *first fit* puede detener el recorrido al encontrar el primer tramo suficiente. El umbral es una decisión del simulador para limitar el tamaño de las búsquedas de *best fit*. Su conveniencia depende de la distribución de huecos y de los tamaños solicitados.

### Referencias de bloque en la asignación enlazada

Se eligieron referencias físicas de 32 bits para mantener un costo fijo de 4 B independiente del equipo. Con 16 bits se dispondría de 65 536 valores antes de reservar la marca de fin. Con 64 bits cada enlace ocuparía 8 B y reduciría la capacidad útil de cada bloque. La implementación comprueba que se puedan representar los índices del disco. En enlazada, la capacidad para datos es el tamaño de bloque menos 4 B.

### Encadenamiento de bloques índice

En un bloque índice caben tantas referencias de 4 B como permita su capacidad. El índice final puede dedicar todas sus entradas a referencias de datos. Cuando se necesita otro índice, el anterior dedica su última entrada a enlazarlo. Se exigen al menos dos entradas para que un índice intermedio pueda señalar datos y, a la vez, continuar la cadena. El cálculo del espacio requerido incluye todos los índices.

### Espacio sin utilizar dentro de un bloque

Si un archivo necesita parte de su último bloque de datos, el resto de la capacidad útil de ese bloque queda reservado. Ese espacio se denomina **fragmentación interna**. En asignación contigua, un archivo de 600 B con bloques de 256 B ocupa tres bloques. Los primeros dos almacenan 512 B y el tercero almacena los 88 B restantes. Quedan **168 B sin utilizar** dentro del último bloque.

El espacio reservado para enlaces y bloques índice corresponde a información que el método utiliza para localizar los datos. La utilización del disco incluye todos los bloques ocupados, aunque un bloque de datos solo se use en parte. El resumen muestra la fragmentación **externa** en los tres métodos, que describe cómo se distribuyen los bloques libres en el disco.

### Fragmentación externa y término

El bitmap se recorre al inicio y después de cada creación o eliminación exitosa para actualizar la ocupación. En los tres métodos se muestra el mayor tramo libre y el porcentaje de fragmentación externa, calculado como `100 × (1 − mayor tramo libre / bloques libres)`. Cuando el disco está lleno, se registra 0 %. Conservar el máximo permite identificar una dispersión anterior aunque luego se reutilicen los huecos. Una reserva contigua puede fallar con bloques libres suficientes si ningún tramo alcanza. En enlazada e indexada, el porcentaje es informativo. Ambos métodos pueden combinar bloques libres separados si el total alcanza para los datos y sus metadatos.

---

## 8. Integrantes

- **Gabriela Esparza**
- **José Larrondo**

---

<div align="center">

Desarrollado para la asignatura de **Sistemas Operativos** · 2026

</div>
