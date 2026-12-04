# Proyecto-Estructuras-Programacion
# Puzzle Deslizante

Proyecto de Estructuras de Programación: juego de puzzle deslizante hecho en C++ con Qt. Tiene versión de consola e interfaz gráfica, y un modo inteligente que resuelve el tablero con el algoritmo A*.

## Autores

- Juan Carlos Díaz López
- Alinne Alejandra Díaz López

## Contenido del repositorio

- `Proyecto.zip`: programa ejecutable con todas las librerías necesarias.
- `Codigo/`: código fuente del proyecto.
- `LEEME.txt`: instrucciones de uso en texto plano.

## Cómo usar el programa

Requisitos: Windows de 64 bits (Windows 10 u 11). No hace falta instalar Qt ni MinGW.

1. Abre `Proyecto.zip` en este repositorio y pulsa el icono de descarga.
2. Haz clic derecho sobre el zip y elige **Extraer todo...**. No lo ejecutes desde dentro del zip, porque no encontraría sus librerías.
3. Abre la carpeta extraída y haz doble clic en `PuzzleDeslizanteQt.exe`.

Si Windows muestra "Windows protegió su PC", pulsa **Más información** y luego **Ejecutar de todos modos**. Aparece porque el programa no está firmado digitalmente.

## Cómo jugar

**Objetivo:** ordena las piezas numeradas deslizándolas hacia el espacio vacío, hasta que queden en orden (1, 2, 3...) con el espacio vacío al final. Solo se puede mover una pieza que esté junto al espacio vacío.

**Modo manual:** haz clic en una pieza para deslizarla. El botón "Sugerir movimiento" resalta la pieza que conviene mover, y "Nuevo juego" genera otro tablero. Al resolverlo ganas puntos según qué tan cerca quedaste del camino más corto, con una penalización por cada sugerencia usada.

**Modo inteligente:** eliges el estado inicial y la meta (aleatorios o personalizados) y el tamaño del tablero. El programa calcula la solución óptima con el algoritmo A* y te la muestra paso a paso. Algunas combinaciones no tienen solución, y la pantalla avisa cuando pasa.

**Clasificación:** guarda tus puntos con un alias. Los puntos del mismo jugador se acumulan.

## Estructura del código

El código está en la carpeta `Codigo/` y se organizó por etapas, que se pueden ver en el historial de commits:

1. Estructuras base: `Tablero`, `Nivel`, `Nodo`.
2. Generador de tableros y solucionador.
3. Sesiones manual e inteligente, con pruebas.
4. Versión de consola completa.
5. Interfaz gráfica Qt.
6. Archivos de compilación (CMake y qmake).

## Compilar el código

1. Instala Qt 6 con el compilador MinGW.
2. Abre `Codigo/CMakeLists.txt` o `Codigo/PuzzleDeslizanteQt.pro` con Qt Creator.
3. Compila y ejecuta.
