#include "SesionManual.hpp"

#include <algorithm>

#include "Puntuacion.hpp"

using namespace std;

SesionManual::SesionManual() : meta(3), tablero(3) {}

int SesionManual::obtenerMovimientosMezcla() const { return tamano == 3 ? 30 : 25; }

bool SesionManual::iniciar(const Nivel& nivelElegido, int tamanoElegido) {
    nivel = &nivelElegido;
    tamano = tamanoElegido;
    meta = Tablero(tamano);
    return reiniciar();
}

bool SesionManual::reiniciar() {
    activa = false;
    resuelto = false;
    if (nivel == nullptr) return false;

    // Misma estrategia que PartidaManual: si la búsqueda es muy pesada, se mezcla menos.
    int movimientosMezcla = obtenerMovimientosMezcla();
    for (int intento = 0; intento < 6; ++intento) {
        const Tablero candidato = generador.mezclar(meta, movimientosMezcla);
        const ResultadoBusqueda resultado = solucionador.resolver(candidato, meta);
        if (resultado.encontrado) {
            tablero = candidato;
            movimientosOptimos = resultado.obtenerPasos();
            movimientosUsuario = 0;
            sugerenciasUsadas = 0;
            activa = true;
            return true;
        }
        movimientosMezcla = max(5, movimientosMezcla - 5);
    }
    return false;
}

ResultadoMovimiento SesionManual::mover(int posicion) {
    if (!activa || resuelto || !tablero.mover(posicion)) return ResultadoMovimiento::Invalido;
    ++movimientosUsuario;
    if (tablero == meta) {
        resuelto = true;
        return ResultadoMovimiento::Resuelto;
    }
    return ResultadoMovimiento::Valido;
}

ResultadoSugerencia SesionManual::sugerir() {
    ResultadoSugerencia resultado;
    if (!activa || resuelto) return resultado;
    if (!nivel->quedanSugerencias(sugerenciasUsadas)) {
        resultado.estado = EstadoSugerencia::SinSugerenciasRestantes;
        return resultado;
    }
    const int posicion = solucionador.sugerirMovimiento(tablero, meta, ALTURA_SUGERENCIA);
    if (posicion < 0) return resultado;  // NoDisponible
    ++sugerenciasUsadas;
    resultado.estado = EstadoSugerencia::Obtenida;
    resultado.posicion = posicion;
    return resultado;
}

const Tablero& SesionManual::obtenerTablero() const { return tablero; }

int SesionManual::obtenerTamano() const { return tamano; }

int SesionManual::obtenerMovimientos() const { return movimientosUsuario; }

int SesionManual::obtenerMovimientosOptimos() const { return movimientosOptimos; }

int SesionManual::obtenerSugerenciasUsadas() const { return sugerenciasUsadas; }

int SesionManual::obtenerSugerenciasMaximas() const {
    return nivel == nullptr ? Nivel::ILIMITADAS : nivel->obtenerSugerenciasMaximas();
}

int SesionManual::obtenerSugerenciasRestantes() const {
    const int maximo = obtenerSugerenciasMaximas();
    if (maximo == Nivel::ILIMITADAS) return Nivel::ILIMITADAS;
    return max(0, maximo - sugerenciasUsadas);
}

bool SesionManual::estaActiva() const { return activa; }

bool SesionManual::estaResuelto() const { return resuelto; }

int SesionManual::calcularPuntos() const {
    if (!activa) return 0;
    // Con 0 movimientos se calcula como si fuera 1, así se ve el puntaje máximo disponible.
    return Puntuacion::calcular(movimientosOptimos, max(1, movimientosUsuario), sugerenciasUsadas,
                                *nivel);
}
