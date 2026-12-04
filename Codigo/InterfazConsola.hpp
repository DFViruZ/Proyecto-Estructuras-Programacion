#pragma once
#include <string>
#include <vector>

#include "InterfazJuego.hpp"

/** Implementación mínima de InterfazJuego usando la consola, con capturas validadas. */
class InterfazConsola : public InterfazJuego {
public:
    void mostrarMensaje(const std::string& mensaje) override;
    void mostrarTablero(const Tablero& tablero) override;
    int pedirOpcion(const std::string& titulo, const std::vector<std::string>& opciones) override;
    AccionJugador pedirAccion(const Tablero& tablero) override;
    std::vector<int> pedirCasillas(int tamano, const std::string& descripcion) override;
    std::string pedirAlias() override;
    bool esperarSiguientePaso() override;
    void mostrarReporte(const std::vector<JugadorPuntos>& jugadores) override;

private:
    // Lee una línea completa; lanza excepción si la entrada se cerró.
    std::string leerLinea();
    // Quita espacios al inicio y al final.
    static std::string recortar(const std::string& texto);
    // Convierte texto a entero; false si no es un número entero válido.
    static bool convertirAEntero(const std::string& texto, int& valor);
};
