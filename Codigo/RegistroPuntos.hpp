#pragma once
#include <map>
#include <string>
#include <vector>

/** Datos acumulados de un jugador. */
struct JugadorPuntos {
    std::string alias;
    int puntos = 0;
    std::string fecha;  // fecha de la última partida
};

/**
 * Maneja el archivo de texto de puntuaciones.
 * Cada línea tiene el formato: alias;puntos;fecha
 * Hay una línea por jugador y sus puntos se acumulan.
 */
class RegistroPuntos {
public:
    explicit RegistroPuntos(std::string rutaArchivo = "puntuaciones.txt");

    // Indica si el alias es aceptable (no vacío, máx. 20 caracteres, sin ';' ni control).
    static bool esAliasValido(const std::string& alias);

    // Suma puntos al jugador (lo crea si no existe) y guarda el archivo.
    bool agregarPuntos(const std::string& alias, int puntos);

    // Devuelve los jugadores ordenados de mayor a menor puntuación.
    std::vector<JugadorPuntos> obtenerReporteOrdenado() const;

private:
    std::string rutaArchivo;

    // Lee el archivo; si no existe todavía se considera vacío.
    bool cargar(std::map<std::string, JugadorPuntos>& jugadores) const;
    // Escribe todos los jugadores en el archivo.
    bool guardar(const std::map<std::string, JugadorPuntos>& jugadores) const;
    // Fecha y hora actual con formato AAAA-MM-DD HH:MM.
    static std::string obtenerFechaActual();
};
