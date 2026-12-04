#include "Partida.hpp"

#include <algorithm>

#include "Puntuacion.hpp"

using namespace std;

Partida::Partida(InterfazJuego& interfaz, int tamano)
    : interfaz(interfaz), tamano(tamano) {}

int Partida::obtenerMovimientosMezcla() const { return tamano == 3 ? 30 : 25; }

PartidaManual::PartidaManual(InterfazJuego& interfaz, int tamano, const Nivel& nivel,
                             RegistroPuntos& registro)
    : Partida(interfaz, tamano),
      nivel(nivel),
      registro(registro),
      meta(tamano),
      tablero(tamano) {}

bool PartidaManual::iniciarJuegoNuevo() {
    interfaz.mostrarMensaje("Generando tablero y calculando la solución óptima...");
    int movimientosMezcla = obtenerMovimientosMezcla();
    for (int intento = 0; intento < 6; ++intento) {
        const Tablero candidato = generador.mezclar(meta, movimientosMezcla);
        const ResultadoBusqueda resultado = solucionador.resolver(candidato, meta);
        if (resultado.encontrado) {
            tablero = candidato;
            movimientosOptimos = resultado.obtenerPasos();
            movimientosUsuario = 0;
            sugerenciasUsadas = 0;
            return true;
        }
        // Si la búsqueda fue muy pesada, se prueba con un tablero más sencillo.
        movimientosMezcla = max(5, movimientosMezcla - 5);
    }
    return false;
}

void PartidaManual::mostrarEstado() {
    interfaz.mostrarTablero(tablero);
    string texto = "Movimientos: " + to_string(movimientosUsuario) +
                        " | Sugerencias usadas: " + to_string(sugerenciasUsadas);
    if (nivel.obtenerSugerenciasMaximas() != Nivel::ILIMITADAS) {
        texto += " de " + to_string(nivel.obtenerSugerenciasMaximas());
    }
    interfaz.mostrarMensaje(texto);
}

bool PartidaManual::procesarMovimiento(int posicion) {
    if (!tablero.mover(posicion)) {
        interfaz.mostrarMensaje("Movimiento inválido: la pieza debe estar junto al espacio vacío.");
        return true;
    }
    ++movimientosUsuario;
    if (tablero == meta) {
        interfaz.mostrarTablero(tablero);
        finalizarPartida();
        return false;
    }
    return true;
}

void PartidaManual::procesarSugerencia() {
    if (!nivel.quedanSugerencias(sugerenciasUsadas)) {
        interfaz.mostrarMensaje("Ya no te quedan sugerencias en este nivel.");
        return;
    }
    const int posicion = solucionador.sugerirMovimiento(tablero, meta, ALTURA_SUGERENCIA);
    if (posicion < 0) {
        interfaz.mostrarMensaje("No hay sugerencia disponible.");
        return;
    }
    ++sugerenciasUsadas;
    const int pieza = tablero.obtenerCasillas()[posicion];
    interfaz.mostrarMensaje("Sugerencia: mueve la pieza " + to_string(pieza) + " (fila " +
                            to_string(posicion / tamano + 1) + ", columna " +
                            to_string(posicion % tamano + 1) + ").");
}

void PartidaManual::finalizarPartida() {
    const int puntos =
        Puntuacion::calcular(movimientosOptimos, movimientosUsuario, sugerenciasUsadas, nivel);
    interfaz.mostrarMensaje("¡Puzzle resuelto! Tus movimientos: " +
                            to_string(movimientosUsuario) + " | Movimientos óptimos: " +
                            to_string(movimientosOptimos) + " | Puntos: " +
                            to_string(puntos));

    string alias = interfaz.pedirAlias();
    while (!RegistroPuntos::esAliasValido(alias)) {
        interfaz.mostrarMensaje(
            "Alias no válido (1 a 20 caracteres, sin punto y coma). Intenta de nuevo.");
        alias = interfaz.pedirAlias();
    }
    if (registro.agregarPuntos(alias, puntos)) {
        interfaz.mostrarMensaje("Puntuación guardada para " + alias + ".");
    } else {
        interfaz.mostrarMensaje("No se pudo guardar la puntuación en el archivo.");
    }
}

void PartidaManual::jugar() {
    interfaz.mostrarMensaje("=== MODO MANUAL - " + nivel.obtenerNombre() + " (" +
                            to_string(tamano) + "x" + to_string(tamano) + ") ===");
    if (!iniciarJuegoNuevo()) {
        interfaz.mostrarMensaje("No se pudo generar un tablero. Intenta de nuevo.");
        return;
    }

    bool continuar = true;
    while (continuar) {
        mostrarEstado();
        const AccionJugador accion = interfaz.pedirAccion(tablero);
        switch (accion.tipo) {
            case TipoAccion::Mover:
                continuar = procesarMovimiento(accion.posicion);
                break;
            case TipoAccion::Sugerir:
                procesarSugerencia();
                break;
            case TipoAccion::NuevoJuego:
                if (!iniciarJuegoNuevo()) {
                    interfaz.mostrarMensaje("No se pudo generar un tablero. Intenta de nuevo.");
                    continuar = false;
                } else {
                    interfaz.mostrarMensaje("Nuevo juego iniciado (el anterior no suma puntos).");
                }
                break;
            case TipoAccion::Salir:
                interfaz.mostrarMensaje("Partida terminada sin puntuación.");
                continuar = false;
                break;
        }
    }
}

PartidaInteligente::PartidaInteligente(InterfazJuego& interfaz, int tamano)
    : Partida(interfaz, tamano) {}

bool PartidaInteligente::leerTablero(const string& descripcion, Tablero& resultado) {
    while (true) {
        const vector<int> casillas = interfaz.pedirCasillas(tamano, descripcion);
        if (casillas.empty()) return false;  // el jugador canceló
        if (!Tablero::sonCasillasValidas(casillas, tamano)) {
            interfaz.mostrarMensaje(
                "Tablero no válido: usa cada número de 0 a " +
                to_string(tamano * tamano - 1) + " exactamente una vez.");
            continue;
        }
        resultado = Tablero(tamano, casillas);
        return true;
    }
}

bool PartidaInteligente::elegirMeta(Tablero& meta) {
    const int opcion = interfaz.pedirOpcion(
        "¿Cuál será la meta?",
        {"Meta estándar (1, 2, 3... y el vacío al final)", "Escribir una meta personalizada"});
    if (opcion == 0) return false;
    if (opcion == 1) {
        meta = Tablero(tamano);
        return true;
    }
    return leerTablero("la META", meta);
}

bool PartidaInteligente::elegirInicio(const Tablero& meta, Tablero& inicio) {
    const int opcion = interfaz.pedirOpcion(
        "¿Cuál será el punto de inicio?",
        {"Inicio aleatorio", "Escribir un inicio personalizado"});
    if (opcion == 0) return false;
    if (opcion == 1) {
        inicio = generador.mezclar(meta, obtenerMovimientosMezcla());
        return true;
    }
    while (true) {
        if (!leerTablero("el INICIO", inicio)) return false;
        if (inicio.esAlcanzableDesde(meta)) return true;
        interfaz.mostrarMensaje(
            "Desde ese inicio es imposible llegar a la meta (paridad distinta). Escribe otro.");
    }
}

void PartidaInteligente::mostrarSolucion(const ResultadoBusqueda& resultado) {
    const int pasos = resultado.obtenerPasos();
    interfaz.mostrarMensaje("Solución encontrada en " + to_string(pasos) +
                            " movimientos (nodos expandidos: " +
                            to_string(resultado.nodosExpandidos) + ").");
    interfaz.mostrarMensaje("Estado inicial:");
    interfaz.mostrarTablero(resultado.ruta.front());
    if (pasos == 0) {
        interfaz.mostrarMensaje("El inicio ya es la meta.");
        return;
    }
    for (int paso = 1; paso <= pasos; ++paso) {
        if (!interfaz.esperarSiguientePaso()) {
            interfaz.mostrarMensaje("Ejecución detenida.");
            return;
        }
        const int posicion = resultado.movimientos[paso - 1];
        const int pieza = resultado.ruta[paso - 1].obtenerCasillas()[posicion];
        interfaz.mostrarMensaje("Paso " + to_string(paso) + " de " + to_string(pasos) +
                                ": mover la pieza " + to_string(pieza));
        interfaz.mostrarTablero(resultado.ruta[paso]);
    }
    interfaz.mostrarMensaje("¡Meta alcanzada!");
}

void PartidaInteligente::jugar() {
    interfaz.mostrarMensaje("=== MODO INTELIGENTE (" + to_string(tamano) + "x" +
                            to_string(tamano) + ") ===");
    Tablero meta(tamano);
    Tablero inicio(tamano);
    if (!elegirMeta(meta)) return;
    if (!elegirInicio(meta, inicio)) return;

    interfaz.mostrarMensaje("Meta elegida:");
    interfaz.mostrarTablero(meta);
    interfaz.mostrarMensaje("Buscando la solución con A*...");
    const ResultadoBusqueda resultado = solucionador.resolver(inicio, meta);
    if (!resultado.encontrado) {
        if (resultado.limiteAlcanzado) {
            interfaz.mostrarMensaje(
                "La búsqueda superó el límite de nodos; prueba con un inicio más cercano a la meta.");
        } else {
            interfaz.mostrarMensaje("No existe solución entre ese inicio y esa meta.");
        }
        return;
    }
    mostrarSolucion(resultado);
}
