#pragma once
#include <string>

#include "GeneradorTablero.hpp"
#include "InterfazJuego.hpp"
#include "Nivel.hpp"
#include "RegistroPuntos.hpp"
#include "Solucionador.hpp"
#include "Tablero.hpp"

/** Clase base abstracta de una partida; cada modo de juego la especializa. */
class Partida {
public:
    Partida(InterfazJuego& interfaz, int tamano);
    virtual ~Partida() = default;

    // Ejecuta la partida completa.
    virtual void jugar() = 0;

protected:
    InterfazJuego& interfaz;
    int tamano;
    Solucionador solucionador;
    GeneradorTablero generador;

    // Cantidad de movimientos con los que se mezcla un tablero según su tamaño.
    int obtenerMovimientosMezcla() const;
};

/** Modo manual: el jugador mueve las piezas, con sugerencias y puntuación. */
class PartidaManual final : public Partida {
public:
    PartidaManual(InterfazJuego& interfaz, int tamano, const Nivel& nivel,
                  RegistroPuntos& registro);

    void jugar() override;

private:
    static constexpr int ALTURA_SUGERENCIA = 32;

    const Nivel& nivel;
    RegistroPuntos& registro;
    Tablero meta;
    Tablero tablero;
    int movimientosOptimos = 0;
    int movimientosUsuario = 0;
    int sugerenciasUsadas = 0;

    // Crea un tablero aleatorio y calcula su solución óptima; false si no se logró.
    bool iniciarJuegoNuevo();
    // Muestra el tablero y los contadores de la partida.
    void mostrarEstado();
    // Aplica el movimiento del jugador; devuelve false si la partida terminó.
    bool procesarMovimiento(int posicion);
    // Atiende una petición de sugerencia respetando las reglas del nivel.
    void procesarSugerencia();
    // Calcula puntos, pide el alias y guarda la puntuación.
    void finalizarPartida();
};

/** Modo inteligente: el programa resuelve de un inicio a una meta y muestra los pasos. */
class PartidaInteligente final : public Partida {
public:
    PartidaInteligente(InterfazJuego& interfaz, int tamano);

    void jugar() override;

private:
    // Pide un tablero al jugador hasta que sea válido; false si cancela.
    bool leerTablero(const std::string& descripcion, Tablero& resultado);
    // Obtiene la meta elegida por el jugador; false si cancela.
    bool elegirMeta(Tablero& meta);
    // Obtiene el inicio (aleatorio o escrito) compatible con la meta; false si cancela.
    bool elegirInicio(const Tablero& meta, Tablero& inicio);
    // Muestra la solución paso a paso.
    void mostrarSolucion(const ResultadoBusqueda& resultado);
};
