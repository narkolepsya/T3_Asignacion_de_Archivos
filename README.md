# T3_FileSystem
File System, tarea 3. para el ramo de Sistemas Operativos. Gabriela Esparza, Jose Larrondo

## Compilar y ejecutar

En un entorno UNIX, desde la raíz del repositorio:

```sh
make clean && make
./main
```

El programa solicita el tamaño del disco (MB por defecto), el tamaño de bloque (KB), el método y los límites del tamaño de archivo (KB). El programa acepta B, KB, MB o GB como unidades explícitas. Solo los bloques completos forman parte de la capacidad utilizable.

## Asignación contigua

La simulación usa best fit hasta 4096 bloques completos inclusive y first fit para discos mayores. Best fit elige el tramo libre suficiente más pequeño y desempata por menor índice físico. First fit toma el primer tramo suficiente desde el bloque 0.

## Ciclo de simulación

La primera creación ocurre en t=2 s y se repite cada 2 s. Los tamaños se eligen uniformemente dentro del rango inclusivo. A partir de t=30 s, cada 5 s se elimina un archivo vivo al azar y se intenta un acceso a un archivo vivo. En caso de coincidencia, el orden elegido es creación, eliminación y acceso. Una creación fallida termina la corrida en ese momento.

En contigua, el acceso traduce una posición en bytes válida a un índice físico. Con los metadatos del archivo en memoria, una búsqueda contigua exitosa cuesta un acceso al bloque de datos. Los bytes de relleno del último bloque quedan fuera del rango válido.

El cierre informa la causa, la utilización por bloques, los archivos creados y eliminados, y el promedio de accesos. La fragmentación se mide al inicio y tras cada creación o eliminación exitosa. El resumen muestra el valor final y el máximo de la corrida. El porcentaje es `100 × (1 − mayor tramo libre / bloques libres)` y vale 0 % sin bloques libres.

### Ejemplos reproducibles

```sh
printf '1024 B\n256 B\ncontigua\n600 B\n600 B\n' | ./main
printf '3840 B\n256 B\ncontigua\n256 B\n256 B\n' | ./main
```

El primer ejemplo asigna los bloques 0 a 2 en t=2 s y termina por falta de espacio en t=4 s. El segundo llega a la eliminación y al acceso en t=30 s, reutiliza el bloque liberado en t=32 s y termina en t=34 s con 16 creaciones, 1 eliminación y 1 búsqueda de costo 1. El ID eliminado y la posición accedida varían entre corridas.

## Asignación enlazada

El asignador toma los bloques libres en orden de índice físico. Cada bloque reserva 4 bytes para un puntero simulado de 32 bits, de modo que un bloque de 256 B almacena hasta 252 B de datos. El último bloque usa el valor máximo de 32 bits como marca de fin. El programa comprueba que exista espacio para datos y que todos los índices físicos sean representables.

Para acceder a una posición lógica, el simulador divide la posición por la capacidad útil del bloque y sigue esa cantidad de enlaces desde el primer bloque del archivo. El costo incluye una lectura por bloque visitado y cuenta también el bloque que contiene el dato. La eliminación libera todos los bloques del archivo y borra sus enlaces.

La corrida enlazada usa el mismo calendario y el mismo resumen que la contigua. Los bloques libres separados pueden integrar una misma cadena. El cierre por falta de espacio ocurre cuando la cantidad total de bloques libres resulta insuficiente.

```sh
printf '3840 B\n256 B\nenlazada\n252 B\n252 B\n' | ./main
```

La corrida muestra una creación, una eliminación y un acceso en t=30 s. En t=32 s reutiliza el bloque liberado. En t=34 s termina por falta de espacio con 16 creaciones, 1 eliminación, 100 % de utilización y un costo medio de 1.00 lectura por búsqueda.

## Asignación indexada

El asignador reserva bloques de datos con toda su capacidad y bloques índice con referencias físicas de 4 B. El programa exige al menos dos entradas por bloque índice. Cuando hay otro índice en la cadena, la última entrada apunta a él. El último índice puede usar todas sus entradas para datos. Con bloques de 256 B, un índice final admite 64 referencias y uno con sucesor admite 63 referencias a datos.

El acceso sigue la cadena desde el primer índice y cuenta una lectura por cada índice consultado más una por el bloque de datos. La posición debe estar dentro del tamaño real del archivo. Al eliminarlo, el simulador libera ambos tipos de bloque y borra las referencias.

La salida distingue índices y datos, y ambos cuentan para la utilización. El asignador admite bloques separados y la corrida termina por falta de espacio cuando los bloques libres no alcanzan para la reserva completa.

```sh
printf '7680 B\n256 B\nindexada\n256 B\n256 B\n' | ./main
```

Cada archivo ocupa un índice y un bloque de datos. En t=30 s se crea un archivo, se elimina otro y se ejecuta un acceso de costo 2. En t=32 s se reutilizan los dos bloques liberados. En t=34 s la corrida termina con 16 creaciones, 1 eliminación y 100 % de utilización.
