#pragma once
#include "Nivel.hpp"

/** Calcula los puntos de una partida según qué tan cerca quedó del camino óptimo. */
class Puntuacion {
public:
    static constexpr int PUNTOS_MAXIMOS = 1000;

    // Puntos = round(1000 * M_opt / M_usuario) - penalización por sugerencias (mínimo 0).
    static int calcular(int movimientosOptimos, int movimientosUsuario, int sugerenciasUsadas,
                        const Nivel& nivel);
};
