#include "SesionInteligente.hpp"

#include <utility>
#include <vector>

using namespace std;

SesionInteligente::SesionInteligente(int tamanoInicial)
    : tamano(tamanoInicial), inicio(tamanoInicial), meta(tamanoInicial) {
    mezclarInicio();
}

int SesionInteligente::obtenerMovimientosMezcla() const { return tamano == 3 ? 30 : 25; }

void SesionInteligente::descartarSolucion() {
    resultado = ResultadoBusqueda();
    solucionada = false;
    pasoActual = 0;
}

void SesionInteligente::configurarTamano(int nuevoTamano) {
    tamano = nuevoTamano;
    inicioPersonalizado = false;
    metaPersonalizada = false;
    meta = Tablero(tamano);
    inicio = Tablero(tamano);
    mezclarInicio();
}

void SesionInteligente::usarMetaEstandar() {
    metaPersonalizada = false;
    meta = Tablero(tamano);
    if (!inicioPersonalizado) mezclarInicio();
    descartarSolucion();
}

void SesionInteligente::usarMetaPersonalizada() {
    metaPersonalizada = true;
    descartarSolucion();
}

bool SesionInteligente::esMetaPersonalizada() const { return metaPersonalizada; }

void SesionInteligente::usarInicioAleatorio() {
    inicioPersonalizado = false;
    mezclarInicio();
}

void SesionInteligente::usarInicioPersonalizado() {
    inicioPersonalizado = true;
    descartarSolucion();
}

bool SesionInteligente::esInicioPersonalizado() const { return inicioPersonalizado; }

void SesionInteligente::mezclarInicio() {
    descartarSolucion();
    if (inicioPersonalizado) return;
    inicio = generador.mezclar(meta, obtenerMovimientosMezcla());
}

bool SesionInteligente::intercambiar(Tablero& tablero, int posicionA, int posicionB) {
    const int total = tablero.obtenerTamano() * tablero.obtenerTamano();
    if (posicionA < 0 || posicionA >= total || posicionB < 0 || posicionB >= total ||
        posicionA == posicionB) {
        return false;
    }
    vector<int> casillas = tablero.obtenerCasillas();
    swap(casillas[posicionA], casillas[posicionB]);
    tablero = Tablero(tablero.obtenerTamano(), casillas);  // sigue siendo una permutación válida
    return true;
}

bool SesionInteligente::intercambiarInicio(int posicionA, int posicionB) {
    if (!inicioPersonalizado || !intercambiar(inicio, posicionA, posicionB)) return false;
    descartarSolucion();
    return true;
}

bool SesionInteligente::intercambiarMeta(int posicionA, int posicionB) {
    if (!metaPersonalizada || !intercambiar(meta, posicionA, posicionB)) return false;
    // Un inicio aleatorio se vuelve a generar para que siempre llegue a la nueva meta.
    if (!inicioPersonalizado) mezclarInicio();
    descartarSolucion();
    return true;
}

bool SesionInteligente::esConfiguracionResoluble() const {
    return inicio.esAlcanzableDesde(meta);
}

EstadoResolucion SesionInteligente::resolver() {
    descartarSolucion();
    if (!esConfiguracionResoluble()) return EstadoResolucion::SinSolucion;

    resultado = solucionador.resolver(inicio, meta);
    if (!resultado.encontrado) {
        return resultado.limiteAlcanzado ? EstadoResolucion::LimiteAlcanzado
                                         : EstadoResolucion::SinSolucion;
    }
    solucionada = true;
    pasoActual = 0;
    return EstadoResolucion::Resuelto;
}

bool SesionInteligente::haySolucion() const { return solucionada; }

int SesionInteligente::obtenerPasoActual() const { return pasoActual; }

int SesionInteligente::obtenerTotalPasos() const {
    return solucionada ? resultado.obtenerPasos() : 0;
}

bool SesionInteligente::irAlPaso(int paso) {
    if (!solucionada || paso < 0 || paso > obtenerTotalPasos()) return false;
    pasoActual = paso;
    return true;
}

bool SesionInteligente::avanzar() { return irAlPaso(pasoActual + 1); }

bool SesionInteligente::retroceder() { return irAlPaso(pasoActual - 1); }

int SesionInteligente::obtenerPiezaMovida(int paso) const {
    if (!solucionada || paso < 1 || paso > obtenerTotalPasos()) return 0;
    const int posicion = resultado.movimientos[paso - 1];
    return resultado.ruta[paso - 1].obtenerCasillas()[posicion];
}

string SesionInteligente::obtenerDireccionMovida(int paso) const {
    if (!solucionada || paso < 1 || paso > obtenerTotalPasos()) return "";
    const int posicion = resultado.movimientos[paso - 1];                      // donde estaba la pieza
    const int vacio = resultado.ruta[paso - 1].obtenerPosicionVacio();         // a donde se desliza
    if (vacio == posicion - tamano) return "arriba";
    if (vacio == posicion + tamano) return "abajo";
    if (vacio == posicion - 1) return "izquierda";
    return "derecha";
}

int SesionInteligente::obtenerNodosExpandidos() const {
    return solucionada ? resultado.nodosExpandidos : 0;
}

int SesionInteligente::obtenerTamano() const { return tamano; }

const Tablero& SesionInteligente::obtenerInicio() const { return inicio; }

const Tablero& SesionInteligente::obtenerMeta() const { return meta; }

const Tablero& SesionInteligente::obtenerTableroActual() const {
    return solucionada ? resultado.ruta[pasoActual] : inicio;
}
