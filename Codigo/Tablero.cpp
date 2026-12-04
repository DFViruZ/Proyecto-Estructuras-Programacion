#include "Tablero.hpp"

#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <stdexcept>

using namespace std;

namespace {
// Verifica que el tamaño esté dentro del rango soportado.
void validarTamano(int tamano) {
    if (tamano < Tablero::TAMANO_MINIMO || tamano > Tablero::TAMANO_MAXIMO) {
        throw invalid_argument("Tamaño de tablero no soportado");
    }
}
}  // namespace

Tablero::Tablero(int tamano) : tamano(tamano) {
    validarTamano(tamano);
    const int total = tamano * tamano;
    casillas.resize(total);
    for (int i = 0; i < total - 1; ++i) {
        casillas[i] = i + 1;
    }
    casillas[total - 1] = VACIO;
    posicionVacio = total - 1;
}

Tablero::Tablero(int tamano, const vector<int>& casillas) : tamano(tamano) {
    validarTamano(tamano);
    if (!sonCasillasValidas(casillas, tamano)) {
        throw invalid_argument("Las casillas no forman un tablero válido");
    }
    this->casillas = casillas;
    posicionVacio = static_cast<int>(
        find(casillas.begin(), casillas.end(), VACIO) - casillas.begin());
}

int Tablero::obtenerTamano() const { return tamano; }

int Tablero::obtenerCasilla(int fila, int columna) const {
    if (fila < 0 || fila >= tamano || columna < 0 || columna >= tamano) {
        throw out_of_range("Casilla fuera del tablero");
    }
    return casillas[fila * tamano + columna];
}

int Tablero::obtenerPosicionVacio() const { return posicionVacio; }

const vector<int>& Tablero::obtenerCasillas() const { return casillas; }

int Tablero::buscarPosicionDePieza(int pieza) const {
    auto it = find(casillas.begin(), casillas.end(), pieza);
    if (it == casillas.end()) return -1;
    return static_cast<int>(it - casillas.begin());
}

bool Tablero::puedeMover(int posicion) const {
    if (posicion < 0 || posicion >= tamano * tamano) return false;
    if (posicion == posicionVacio) return false;
    const int distanciaFilas = abs(posicion / tamano - posicionVacio / tamano);
    const int distanciaColumnas = abs(posicion % tamano - posicionVacio % tamano);
    return distanciaFilas + distanciaColumnas == 1;
}

bool Tablero::mover(int posicion) {
    if (!puedeMover(posicion)) return false;
    swap(casillas[posicion], casillas[posicionVacio]);
    posicionVacio = posicion;
    return true;
}

vector<int> Tablero::obtenerPosicionesMovibles() const {
    vector<int> movibles;
    const int fila = posicionVacio / tamano;
    const int columna = posicionVacio % tamano;
    if (fila > 0) movibles.push_back(posicionVacio - tamano);
    if (fila < tamano - 1) movibles.push_back(posicionVacio + tamano);
    if (columna > 0) movibles.push_back(posicionVacio - 1);
    if (columna < tamano - 1) movibles.push_back(posicionVacio + 1);
    return movibles;
}

int Tablero::contarInversiones() const {
    int inversiones = 0;
    const int total = tamano * tamano;
    for (int i = 0; i < total; ++i) {
        if (casillas[i] == VACIO) continue;
        for (int j = i + 1; j < total; ++j) {
            if (casillas[j] != VACIO && casillas[i] > casillas[j]) ++inversiones;
        }
    }
    return inversiones;
}

int Tablero::calcularParidad() const {
    int total = contarInversiones();
    if (tamano % 2 == 0) total += posicionVacio / tamano;
    return total % 2;
}

bool Tablero::esAlcanzableDesde(const Tablero& otro) const {
    if (tamano != otro.tamano) return false;
    return calcularParidad() == otro.calcularParidad();
}

vector<int> Tablero::obtenerPosicionesPorPieza() const {
    vector<int> posiciones(casillas.size(), 0);
    for (size_t i = 0; i < casillas.size(); ++i) {
        posiciones[casillas[i]] = static_cast<int>(i);
    }
    return posiciones;
}

int Tablero::calcularManhattan(const vector<int>& posicionesMeta) const {
    const vector<int> actuales = obtenerPosicionesPorPieza();
    int distanciaTotal = 0;
    for (int pieza = 1; pieza < tamano * tamano; ++pieza) {
        const int filaActual = actuales[pieza] / tamano;
        const int columnaActual = actuales[pieza] % tamano;
        const int filaMeta = posicionesMeta[pieza] / tamano;
        const int columnaMeta = posicionesMeta[pieza] % tamano;
        distanciaTotal += abs(filaActual - filaMeta) + abs(columnaActual - columnaMeta);
    }
    return distanciaTotal;
}

uint64_t Tablero::obtenerClave() const {
    uint64_t clave = 0;
    for (int valor : casillas) {
        clave = (clave << 4) | static_cast<uint64_t>(valor);
    }
    return clave;
}

bool Tablero::sonCasillasValidas(const vector<int>& casillas, int tamano) {
    if (tamano < TAMANO_MINIMO || tamano > TAMANO_MAXIMO) return false;
    const int total = tamano * tamano;
    if (static_cast<int>(casillas.size()) != total) return false;
    vector<bool> usado(total, false);
    for (int valor : casillas) {
        if (valor < 0 || valor >= total || usado[valor]) return false;
        usado[valor] = true;
    }
    return true;
}

bool Tablero::operator==(const Tablero& otro) const { return casillas == otro.casillas; }

bool Tablero::operator!=(const Tablero& otro) const { return !(*this == otro); }

bool Tablero::operator<(const Tablero& otro) const { return casillas < otro.casillas; }

ostream& operator<<(ostream& salida, const Tablero& tablero) {
    const int tamano = tablero.obtenerTamano();
    for (int fila = 0; fila < tamano; ++fila) {
        for (int columna = 0; columna < tamano; ++columna) {
            const int valor = tablero.obtenerCasilla(fila, columna);
            if (valor == Tablero::VACIO) {
                salida << setw(4) << '_';
            } else {
                salida << setw(4) << valor;
            }
        }
        salida << '\n';
    }
    return salida;
}
