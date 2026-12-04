#pragma once
#include <random>

#include "Tablero.hpp"

/** Crea tableros aleatorios que siempre tienen solución. */
class GeneradorTablero {
public:
    // Inicializa el generador con una semilla aleatoria del sistema.
    GeneradorTablero();
    // Inicializa el generador con una semilla fija (útil para pruebas).
    explicit GeneradorTablero(unsigned int semilla);

    // Mezcla 'meta' con movimientos válidos para obtener un tablero resoluble distinto de la meta.
    Tablero mezclar(const Tablero& meta, int cantidadMovimientos);

private:
    std::mt19937 motor;
};
