#pragma once
#include <vector>

#include "Nodo.hpp"
#include "Tablero.hpp"

/** Resultado de buscar la solución entre dos tableros. */
struct ResultadoBusqueda {
    bool encontrado = false;        // true si existe una solución
    bool limiteAlcanzado = false;   // true si se detuvo por el tope de nodos
    std::vector<Tablero> ruta;      // tableros desde el inicio hasta la meta
    std::vector<int> movimientos;   // posición de la pieza movida en cada paso
    int nodosExpandidos = 0;

    // Cantidad de movimientos de la solución.
    int obtenerPasos() const { return static_cast<int>(movimientos.size()); }
};

/**
 * Resuelve el puzzle con el algoritmo A* usando la distancia Manhattan.
 * Usa una cola de prioridad (Min-Heap) y una tabla hash de estados visitados.
 */
class Solucionador {
public:
    static constexpr int LIMITE_NODOS_SOLUCION = 400000;
    static constexpr int LIMITE_NODOS_SUGERENCIA = 20000;

    // Busca la solución óptima desde 'inicio' hasta 'meta'.
    ResultadoBusqueda resolver(const Tablero& inicio, const Tablero& meta) const;

    // Genera un árbol de altura limitada y devuelve la posición de la pieza
    // que conviene mover (-1 si no hay sugerencia).
    int sugerirMovimiento(const Tablero& actual, const Tablero& meta, int alturaMaxima) const;

private:
    // Entrada de la cola de prioridad: menor f primero; si empatan, el más profundo.
    struct EntradaCola {
        int costoF;
        int costoG;
        int indice;
        bool operator>(const EntradaCola& otra) const {
            if (costoF != otra.costoF) return costoF > otra.costoF;
            return costoG < otra.costoG;
        }
    };

    // Construye el árbol de estados en 'arbol'. Devuelve el índice del nodo meta o -1.
    int explorar(const Tablero& inicio, const Tablero& meta, int alturaMaxima, int limiteNodos,
                 std::vector<Nodo>& arbol, bool& limiteAlcanzado, int& expandidos) const;
};
