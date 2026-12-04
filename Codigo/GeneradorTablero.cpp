#include "GeneradorTablero.hpp"

#include <algorithm>

using namespace std;

GeneradorTablero::GeneradorTablero() : motor(random_device{}()) {}

GeneradorTablero::GeneradorTablero(unsigned int semilla) : motor(semilla) {}

Tablero GeneradorTablero::mezclar(const Tablero& meta, int cantidadMovimientos) {
    for (int intento = 0; intento < 20; ++intento) {
        Tablero resultado = meta;
        int vacioAnterior = -1;
        for (int i = 0; i < cantidadMovimientos; ++i) {
            const int vacioActual = resultado.obtenerPosicionVacio();
            vector<int> opciones = resultado.obtenerPosicionesMovibles();
            // Se evita deshacer el movimiento anterior.
            opciones.erase(remove(opciones.begin(), opciones.end(), vacioAnterior),
                           opciones.end());
            uniform_int_distribution<size_t> distribucion(0, opciones.size() - 1);
            resultado.mover(opciones[distribucion(motor)]);
            vacioAnterior = vacioActual;
        }
        if (resultado != meta) return resultado;
    }
    // Respaldo: un solo movimiento garantiza un tablero distinto de la meta.
    Tablero resultado = meta;
    resultado.mover(resultado.obtenerPosicionesMovibles().front());
    return resultado;
}
