#include <iostream>
#include <memory>
#include <vector>

#include "InterfazConsola.hpp"
#include "Nivel.hpp"
#include "Partida.hpp"
#include "RegistroPuntos.hpp"

using namespace std;

// Pregunta el tamaño de tablero entre 3x3 y 4x4; devuelve 0 si el jugador vuelve atrás.
static int elegirTamano(InterfazJuego& interfaz) {
    const int opcion = interfaz.pedirOpcion("Tamaño del tablero", {"3x3", "4x4"});
    return opcion == 0 ? 0 : opcion + 2;
}

// Modo manual: elige nivel y tamaño y juega la partida.
static void ejecutarModoManual(InterfazJuego& interfaz, RegistroPuntos& registro,
                               const vector<unique_ptr<Nivel>>& niveles) {
    vector<string> textos;
    for (const auto& nivel : niveles) {
        textos.push_back(nivel->obtenerNombre() + ": " + nivel->obtenerDescripcion());
    }
    const int opcionNivel = interfaz.pedirOpcion("Elige el nivel", textos);
    if (opcionNivel == 0) return;
    const Nivel& nivel = *niveles[opcionNivel - 1];

    int tamano = 3;
    if (nivel.admiteTamano(3) && nivel.admiteTamano(4)) {
        tamano = elegirTamano(interfaz);
        if (tamano == 0) return;
    } else if (nivel.admiteTamano(4)) {
        tamano = 4;
    }

    // Polimorfismo: se usa la clase base Partida.
    unique_ptr<Partida> partida =
        make_unique<PartidaManual>(interfaz, tamano, nivel, registro);
    partida->jugar();
}

// Modo inteligente: elige tamaño y deja que el programa resuelva.
static void ejecutarModoInteligente(InterfazJuego& interfaz) {
    const int tamano = elegirTamano(interfaz);
    if (tamano == 0) return;
    unique_ptr<Partida> partida = make_unique<PartidaInteligente>(interfaz, tamano);
    partida->jugar();
}

int main() {
    try {
        InterfazConsola interfaz;
        RegistroPuntos registro;
        vector<unique_ptr<Nivel>> niveles;
        niveles.push_back(make_unique<NivelUno>());
        niveles.push_back(make_unique<NivelDos>());

        bool salir = false;
        while (!salir) {
            const int opcion = interfaz.pedirOpcion(
                "PUZZLE DESLIZANTE", {"Modo manual", "Modo inteligente", "Reporte de jugadores"});
            switch (opcion) {
                case 1:
                    ejecutarModoManual(interfaz, registro, niveles);
                    break;
                case 2:
                    ejecutarModoInteligente(interfaz);
                    break;
                case 3:
                    interfaz.mostrarReporte(registro.obtenerReporteOrdenado());
                    break;
                default:
                    salir = true;
                    break;
            }
        }
    } catch (const exception& error) {
        cerr << "El programa terminó: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
