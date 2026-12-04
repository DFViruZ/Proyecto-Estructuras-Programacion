#include "RegistroPuntos.hpp"

#include <algorithm>
#include <cctype>
#include <ctime>
#include <fstream>
#include <sstream>

using namespace std;

RegistroPuntos::RegistroPuntos(string rutaArchivo) : rutaArchivo(move(rutaArchivo)) {}

bool RegistroPuntos::esAliasValido(const string& alias) {
    if (alias.empty() || alias.size() > 20) return false;
    for (char caracter : alias) {
        const unsigned char c = static_cast<unsigned char>(caracter);
        if (caracter == ';' || iscntrl(c)) return false;
    }
    return true;
}

string RegistroPuntos::obtenerFechaActual() {
    const time_t ahora = time(nullptr);
    tm local{};
#ifdef _WIN32
    localtime_s(&local, &ahora);
#else
    localtime_r(&ahora, &local);
#endif
    char texto[32];
    strftime(texto, sizeof(texto), "%Y-%m-%d %H:%M", &local);
    return texto;
}

bool RegistroPuntos::cargar(map<string, JugadorPuntos>& jugadores) const {
    jugadores.clear();
    ifstream archivo(rutaArchivo);
    if (!archivo.is_open()) return true;  // aún no existe: no hay puntuaciones

    string linea;
    while (getline(archivo, linea)) {
        istringstream campos(linea);
        JugadorPuntos jugador;
        string textoPuntos;
        if (!getline(campos, jugador.alias, ';')) continue;
        if (!getline(campos, textoPuntos, ';')) continue;
        getline(campos, jugador.fecha);
        try {
            jugador.puntos = stoi(textoPuntos);
        } catch (const exception&) {
            continue;  // línea dañada: se ignora
        }
        if (esAliasValido(jugador.alias)) jugadores[jugador.alias] = jugador;
    }
    // Al terminar la lectura solo debe quedar activo eof; otra cosa es un error de lectura.
    return archivo.eof();
}

bool RegistroPuntos::guardar(const map<string, JugadorPuntos>& jugadores) const {
    ofstream archivo(rutaArchivo, ios::trunc);
    if (!archivo.is_open()) return false;
    for (const auto& par : jugadores) {
        const JugadorPuntos& jugador = par.second;
        archivo << jugador.alias << ';' << jugador.puntos << ';' << jugador.fecha << '\n';
    }
    archivo.flush();
    return archivo.good();
}

bool RegistroPuntos::agregarPuntos(const string& alias, int puntos) {
    if (!esAliasValido(alias) || puntos < 0) return false;
    map<string, JugadorPuntos> jugadores;
    if (!cargar(jugadores)) return false;

    JugadorPuntos& jugador = jugadores[alias];
    jugador.alias = alias;
    jugador.puntos += puntos;  // acumula los puntos del mismo jugador
    jugador.fecha = obtenerFechaActual();
    return guardar(jugadores);
}

vector<JugadorPuntos> RegistroPuntos::obtenerReporteOrdenado() const {
    map<string, JugadorPuntos> jugadores;
    cargar(jugadores);
    vector<JugadorPuntos> reporte;
    for (const auto& par : jugadores) reporte.push_back(par.second);
    // Mayor a menor puntuación; si empatan, por alias.
    sort(reporte.begin(), reporte.end(),
              [](const JugadorPuntos& a, const JugadorPuntos& b) {
                  if (a.puntos != b.puntos) return a.puntos > b.puntos;
                  return a.alias < b.alias;
              });
    return reporte;
}
