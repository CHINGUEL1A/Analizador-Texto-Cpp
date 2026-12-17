# Analizador de Texto en C++17

Programa de consola que resume texto ingresado por el usuario y encuentra las palabras más repetidas.

## Funciones

- Cuenta líneas, palabras, bytes, vocales ASCII y dígitos.
- Normaliza las palabras a minúsculas y muestra las cinco más frecuentes.
- Resuelve empates ordenando alfabéticamente.
- Acepta varias líneas de texto; escribe :fin en una línea aparte para ver el resumen.

## Requisitos

- Un compilador compatible con C++17, como g++.
- Una terminal o consola.

## Compilar y ejecutar en Windows

~~~sh
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o analizador.exe
.\analizador.exe
~~~

## Compilar y ejecutar en Linux o macOS

~~~sh
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o analizador
./analizador
~~~

## Alcance del conteo

El tokenizador considera letras y dígitos ASCII; el conteo de bytes refleja el tamaño de la entrada codificada. Los signos de puntuación separan palabras.

## Archivo principal

- main.cpp: lectura del texto, cálculo de métricas y clasificación de palabras.

El proyecto utiliza únicamente la biblioteca estándar de C++.
