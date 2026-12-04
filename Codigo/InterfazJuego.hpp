#pragma once
#include <string>
#include <vector>

#include "RegistroPuntos.hpp"
#include "Tablero.hpp"

/** Tipos de acción que el jugador puede pedir durante una partida manual. */
enum class TipoAccion { Mover, Sugerir, NuevoJuego, Salir };

/** Acción elegida por el jugador; 'posicion' se usa solo con TipoAccion::Mover. */
struct AccionJugador {
    TipoAccion tipo = TipoAccion::Salir;
    int posicion = -1;
};

/**
 * Interfaz abstracta entre la lógica del juego y el usuario.
 * La lógica solo usa estos métodos, así que la consola o una interfaz gráfica
 * se pueden intercambiar heredando de esta clase.
 */
class InterfazJuego {
public:
    virtual ~InterfazJuego() = default;

    // Muestra un mensaje al jugador.
    virtual void mostrarMensaje(const std::string& mensaje) = 0;
    // Dibuja el tablero.
    virtual void mostrarTablero(const Tablero& tablero) = 0;
    // Muestra un menú y devuelve la opción elegida (1..n) o 0 para volver/salir.
    virtual int pedirOpcion(const std::string& titulo,
                            const std::vector<std::string>& opciones) = 0;
    // Pide la siguiente acción del jugador (en gráficos sería un clic sobre una pieza).
    virtual AccionJugador pedirAccion(const Tablero& tablero) = 0;
    // Pide las casillas de un tablero; devuelve un vector vacío si el jugador cancela.
    virtual std::vector<int> pedirCasillas(int tamano, const std::string& descripcion) = 0;
    // Pide el alias del jugador.
    virtual std::string pedirAlias() = 0;
    // Espera a que el jugador pida el siguiente paso; false si quiere detener.
    virtual bool esperarSiguientePaso() = 0;
    // Muestra el reporte de jugadores.
    virtual void mostrarReporte(const std::vector<JugadorPuntos>& jugadores) = 0;
};
