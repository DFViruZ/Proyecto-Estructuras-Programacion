#include "Nivel.hpp"

using namespace std;

bool Nivel::quedanSugerencias(int sugerenciasUsadas) const {
    const int maximo = obtenerSugerenciasMaximas();
    return maximo == ILIMITADAS || sugerenciasUsadas < maximo;
}

string NivelUno::obtenerNombre() const { return "Nivel 1"; }

string NivelUno::obtenerDescripcion() const {
    return "Tablero 3x3, sugerencias ilimitadas y sin penalización";
}

bool NivelUno::admiteTamano(int tamano) const { return tamano == 3; }

int NivelUno::obtenerSugerenciasMaximas() const { return ILIMITADAS; }

int NivelUno::obtenerPenalizacionPorSugerencia() const { return 0; }

string NivelDos::obtenerNombre() const { return "Nivel 2"; }

string NivelDos::obtenerDescripcion() const {
    return "Tablero 3x3 o 4x4, máximo 3 sugerencias, -100 puntos por sugerencia";
}

bool NivelDos::admiteTamano(int tamano) const { return tamano == 3 || tamano == 4; }

int NivelDos::obtenerSugerenciasMaximas() const { return 3; }

int NivelDos::obtenerPenalizacionPorSugerencia() const { return 100; }
