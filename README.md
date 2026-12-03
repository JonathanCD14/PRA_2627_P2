# Práctica 2: Diccionarios con tabla hash y ABB

Incluye las clases genéricas `Dict`, `TableEntry`, `HashTable`, `BSNode`, `BSTree` y `BSTreeDict`, además de cuatro programas de prueba y un `Makefile`.

`HashTable` utiliza `std::list` para las cubetas porque no se proporcionó la implementación `ListLinked<T>` de la Práctica 1. La propia especificación permite `std::list<T>` como alternativa.

Compila y ejecuta todo con `make` y ejecuta cada binario desde `bin/`. `make clean` elimina los artefactos generados.

Los ficheros de prueba de GitBook estaban referenciados como descargas y no venían entre los adjuntos; los cuatro `test*.cpp` incluidos son pruebas equivalentes basadas en las operaciones y salidas descritas en las especificaciones.
