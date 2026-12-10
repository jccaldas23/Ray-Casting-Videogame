# Ray-Casting Videogame

Prototipo en C++ con OpenGL y GLUT (configurado para macOS).

## Requisitos

* macOS con Xcode Command Line Tools (`g++` / Apple Clang y frameworks `OpenGL` y `GLUT`).

## Compilar y ejecutar

Desde la carpeta raíz del proyecto, ejecuta:

```bash
g++ -std=c++17 -Wall -Wextra -Wno-deprecated-declarations raycaster.cpp -o raycaster -framework OpenGL -framework GLUT && ./raycaster