#pragma once
#include "Tablero.hpp"

/**
 * Nodo del árbol de estados que genera el algoritmo A*.
 * Guarda el tablero, los costos g y h, y el índice de su nodo padre.
 */
struct Nodo {
    Tablero tablero;
    int costoG = 0;        // movimientos realizados desde el inicio
    int heuristicaH = 0;   // distancia Manhattan estimada hasta la meta
    int indicePadre = -1;  // índice del padre en el árbol (-1 en la raíz)
    int piezaMovida = -1;  // posición de la pieza que se movió para llegar aquí

    Nodo(const Tablero& tablero, int costoG, int heuristicaH, int indicePadre, int piezaMovida)
        : tablero(tablero),
          costoG(costoG),
          heuristicaH(heuristicaH),
          indicePadre(indicePadre),
          piezaMovida(piezaMovida) {}

    // Costo total estimado f(n) = g(n) + h(n).
    int costoF() const { return costoG + heuristicaH; }
};
