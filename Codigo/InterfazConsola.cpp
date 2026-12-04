#include "InterfazConsola.hpp"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace std;

string InterfazConsola::leerLinea() {
    string linea;
    if (!getline(cin, linea)) {
        throw runtime_error("Se cerró la entrada de datos");
    }
    return linea;
}

string InterfazConsola::recortar(const string& texto) {
    const size_t inicio = texto.find_first_not_of(" \t\r\n");
    if (inicio == string::npos) return "";
    const size_t fin = texto.find_last_not_of(" \t\r\n");
    return texto.substr(inicio, fin - inicio + 1);
}

bool InterfazConsola::convertirAEntero(const string& texto, int& valor) {
    try {
        size_t usados = 0;
        valor = stoi(texto, &usados);
        return usados == texto.size();
    } catch (const exception&) {
        return false;
    }
}

void InterfazConsola::mostrarMensaje(const string& mensaje) { cout << mensaje << '\n'; }

void InterfazConsola::mostrarTablero(const Tablero& tablero) {
    cout << '\n' << tablero << '\n';
}

int InterfazConsola::pedirOpcion(const string& titulo,
                                 const vector<string>& opciones) {
    while (true) {
        cout << "\n--- " << titulo << " ---\n";
        for (size_t i = 0; i < opciones.size(); ++i) {
            cout << (i + 1) << ". " << opciones[i] << '\n';
        }
        cout << "0. Volver / Salir\nOpción: ";
        int opcion = 0;
        if (convertirAEntero(recortar(leerLinea()), opcion) && opcion >= 0 &&
            opcion <= static_cast<int>(opciones.size())) {
            return opcion;
        }
        cout << "Opción no válida.\n";
    }
}

AccionJugador InterfazConsola::pedirAccion(const Tablero& tablero) {
    const int maximo = tablero.obtenerTamano() * tablero.obtenerTamano() - 1;
    while (true) {
        cout << "Número de la pieza a mover (1-" << maximo
               << "), S = sugerencia, N = nuevo juego, 0 = salir: ";
        string texto = recortar(leerLinea());
        transform(texto.begin(), texto.end(), texto.begin(),
                       [](unsigned char c) { return static_cast<char>(toupper(c)); });
        AccionJugador accion;
        if (texto == "S") {
            accion.tipo = TipoAccion::Sugerir;
            return accion;
        }
        if (texto == "N") {
            accion.tipo = TipoAccion::NuevoJuego;
            return accion;
        }
        int pieza = 0;
        if (convertirAEntero(texto, pieza)) {
            if (pieza == 0) {
                accion.tipo = TipoAccion::Salir;
                return accion;
            }
            if (pieza >= 1 && pieza <= maximo) {
                accion.tipo = TipoAccion::Mover;
                accion.posicion = tablero.buscarPosicionDePieza(pieza);
                return accion;
            }
        }
        cout << "Entrada no válida.\n";
    }
}

vector<int> InterfazConsola::pedirCasillas(int tamano, const string& descripcion) {
    const int total = tamano * tamano;
    while (true) {
        cout << "Escribe " << descripcion << ": los " << total
               << " números por filas, separados por espacios (0 = espacio vacío), "
                  "o C para cancelar:\n> ";
        const string linea = recortar(leerLinea());
        if (linea == "C" || linea == "c") return {};

        istringstream lectura(linea);
        vector<int> casillas;
        string token;
        bool correcto = true;
        while (lectura >> token) {
            int valor = 0;
            if (!convertirAEntero(token, valor)) {
                correcto = false;
                break;
            }
            casillas.push_back(valor);
        }
        if (correcto && static_cast<int>(casillas.size()) == total) return casillas;
        cout << "Entrada no válida: se esperaban exactamente " << total << " números enteros.\n";
    }
}

string InterfazConsola::pedirAlias() {
    cout << "Alias del jugador: ";
    return recortar(leerLinea());
}

bool InterfazConsola::esperarSiguientePaso() {
    cout << "Enter = siguiente paso, 0 = detener: ";
    return recortar(leerLinea()) != "0";
}

void InterfazConsola::mostrarReporte(const vector<JugadorPuntos>& jugadores) {
    cout << "\n=== REPORTE DE JUGADORES (mayor a menor puntuación) ===\n";
    if (jugadores.empty()) {
        cout << "Aún no hay puntuaciones registradas.\n";
        return;
    }
    cout << left << setw(5) << "#" << setw(22) << "Alias" << setw(10)
           << "Puntos" << "Última partida\n";
    for (size_t i = 0; i < jugadores.size(); ++i) {
        cout << left << setw(5) << (i + 1) << setw(22) << jugadores[i].alias
               << setw(10) << jugadores[i].puntos << jugadores[i].fecha << '\n';
    }
}
