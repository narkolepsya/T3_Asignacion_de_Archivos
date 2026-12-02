# T3_FileSystem
File System, tarea 3. para el ramo de Sistemas Operativos. Gabriela Esparza, Jose Larrondo

## Compilar y ejecutar

En un entorno UNIX, desde la raíz del repositorio:

```sh
make clean && make
./main
```

Ingresa el tamaño del disco (MB por defecto), el tamaño de bloque (KB), el método y los límites del tamaño de archivo (KB). Puedes indicar B, KB, MB o GB explícitamente. Solo los bloques completos forman parte de la capacidad utilizable.

## Asignación contigua

La simulación usa best fit hasta 4096 bloques completos inclusive y first fit para discos mayores. Best fit elige el tramo libre suficiente más pequeño y desempata por menor índice físico. First fit toma el primer tramo suficiente desde el bloque 0.

La primera creación ocurre en t=2 s y se repite cada 2 s. Los tamaños se eligen uniformemente dentro del rango inclusivo. A partir de t=30 s, cada 5 s se elimina un archivo vivo al azar y se intenta un acceso a un archivo vivo. En caso de coincidencia, el orden elegido es creación, eliminación y acceso. Una creación fallida termina la corrida en ese momento.

El acceso traduce una posición en bytes válida a un índice físico. Con los metadatos del archivo en memoria, una búsqueda exitosa cuesta un acceso al bloque de datos. Los bytes de relleno del último bloque quedan fuera del rango válido.

El cierre informa la causa, la utilización por bloques, los archivos creados y eliminados, y el promedio de accesos. La fragmentación se mide al inicio y tras cada creación o eliminación exitosa. El resumen muestra el valor final y el máximo de la corrida. El porcentaje es `100 × (1 − mayor tramo libre / bloques libres)` y vale 0 % sin bloques libres. Enlazada e indexada están disponibles en la configuración y su implementación está pendiente.

### Ejemplos reproducibles

```sh
printf '1024 B\n256 B\ncontigua\n600 B\n600 B\n' | ./main
printf '3840 B\n256 B\ncontigua\n256 B\n256 B\n' | ./main
```

El primer ejemplo asigna los bloques 0 a 2 en t=2 s y termina por falta de espacio en t=4 s. El segundo llega a la eliminación y al acceso en t=30 s, reutiliza el bloque liberado en t=32 s y termina en t=34 s con 16 creaciones, 1 eliminación y 1 búsqueda de costo 1. El ID eliminado y la posición accedida varían entre corridas.
