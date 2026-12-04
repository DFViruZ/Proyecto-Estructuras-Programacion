#include "Puntuacion.hpp"

#include <algorithm>
#include <cmath>

using namespace std;

int Puntuacion::calcular(int movimientosOptimos, int movimientosUsuario, int sugerenciasUsadas,
                         const Nivel& nivel) {
    if (movimientosOptimos <= 0 || movimientosUsuario <= 0) return 0;
    const double eficiencia =
        min(1.0, static_cast<double>(movimientosOptimos) / movimientosUsuario);
    const int puntosBase = static_cast<int>(lround(PUNTOS_MAXIMOS * eficiencia));
    const int penalizacion = sugerenciasUsadas * nivel.obtenerPenalizacionPorSugerencia();
    return max(0, puntosBase - penalizacion);
}
