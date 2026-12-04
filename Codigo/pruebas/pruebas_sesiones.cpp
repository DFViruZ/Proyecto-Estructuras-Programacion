
#include <cstdlib>
#include <iostream>

#include "../Nivel.hpp"
#include "../SesionInteligente.hpp"
#include "../SesionManual.hpp"

using namespace std;

static int fallos = 0;

#define VERIFICAR(condicion)                                                        \
    do {                                                                            \
        if (!(condicion)) {                                                         \
            cerr << "FALLO (línea " << __LINE__ << "): " #condicion "\n";           \
            ++fallos;                                                               \
        }                                                                           \
    } while (0)

static void probarManualConSugerencias(const Nivel& nivel, int tamano) {
    SesionManual sesion;
    VERIFICAR(sesion.iniciar(nivel, tamano));
    VERIFICAR(sesion.estaActiva());
    VERIFICAR(!sesion.estaResuelto());
    VERIFICAR(sesion.obtenerMovimientos() == 0);
    VERIFICAR(sesion.obtenerMovimientosOptimos() > 0);
    VERIFICAR(sesion.calcularPuntos() == 1000);

    // Una pieza lejos del vacío no se puede mover.
    const Tablero& tablero = sesion.obtenerTablero();
    int lejana = -1;
    for (int p = 0; p < tamano * tamano; ++p) {
        if (!tablero.puedeMover(p) && p != tablero.obtenerPosicionVacio()) { lejana = p; break; }
    }
    VERIFICAR(lejana >= 0);
    VERIFICAR(sesion.mover(lejana) == ResultadoMovimiento::Invalido);
    VERIFICAR(sesion.obtenerMovimientos() == 0);

    // Se resuelve siguiendo solo las sugerencias (nivel 1 las da sin tope; nivel 2 solo 3).
    int guardia = 0;
    int sugerencias = 0;
    while (!sesion.estaResuelto() && guardia++ < 200) {
        const ResultadoSugerencia sugerencia = sesion.sugerir();
        if (sugerencia.estado == EstadoSugerencia::SinSugerenciasRestantes) break;
        VERIFICAR(sugerencia.estado == EstadoSugerencia::Obtenida);
        ++sugerencias;
        VERIFICAR(sesion.obtenerTablero().puedeMover(sugerencia.posicion));
        const ResultadoMovimiento r = sesion.mover(sugerencia.posicion);
        VERIFICAR(r != ResultadoMovimiento::Invalido);
        if (r == ResultadoMovimiento::Resuelto) VERIFICAR(sesion.estaResuelto());
    }
    if (nivel.obtenerSugerenciasMaximas() == Nivel::ILIMITADAS) {
        VERIFICAR(sesion.estaResuelto());
        VERIFICAR(sesion.obtenerSugerenciasRestantes() == Nivel::ILIMITADAS);
        // Siguiendo las sugerencias se resuelve en el mínimo posible: 1000 puntos.
        VERIFICAR(sesion.calcularPuntos() == 1000);
        VERIFICAR(sesion.mover(0) == ResultadoMovimiento::Invalido);  // ya terminó
    } else if (!sesion.estaResuelto()) {
        VERIFICAR(sugerencias == nivel.obtenerSugerenciasMaximas());
        VERIFICAR(sesion.obtenerSugerenciasRestantes() == 0);
        VERIFICAR(sesion.sugerir().estado == EstadoSugerencia::SinSugerenciasRestantes);
        VERIFICAR(sesion.obtenerSugerenciasUsadas() == 3);
        VERIFICAR(sesion.calcularPuntos() <= 700);  // -100 por cada sugerencia
    }  // (si el tablero era tan fácil que las 3 sugerencias lo resolvieron, no hay más que ver)

    // Nuevo juego reinicia los contadores.
    VERIFICAR(sesion.reiniciar());
    VERIFICAR(sesion.obtenerMovimientos() == 0 && sesion.obtenerSugerenciasUsadas() == 0);
    VERIFICAR(!sesion.estaResuelto());
}

static void probarInteligente(int tamano) {
    SesionInteligente sesion(tamano);
    VERIFICAR(sesion.obtenerTamano() == tamano);
    VERIFICAR(sesion.esConfiguracionResoluble());
    VERIFICAR(!sesion.haySolucion());
    VERIFICAR(sesion.obtenerTableroActual() == sesion.obtenerInicio());
    VERIFICAR(!sesion.intercambiarInicio(0, 1));  // inicio aleatorio: no editable

    VERIFICAR(sesion.resolver() == EstadoResolucion::Resuelto);
    VERIFICAR(sesion.haySolucion());
    const int total = sesion.obtenerTotalPasos();
    VERIFICAR(total > 0);
    VERIFICAR(sesion.obtenerPasoActual() == 0);
    VERIFICAR(!sesion.retroceder());
    VERIFICAR(sesion.obtenerTableroActual() == sesion.obtenerInicio());

    for (int paso = 1; paso <= total; ++paso) {
        VERIFICAR(sesion.avanzar());
        VERIFICAR(sesion.obtenerPiezaMovida(paso) >= 1);
        const string direccion = sesion.obtenerDireccionMovida(paso);
        VERIFICAR(direccion == "arriba" || direccion == "abajo" || direccion == "izquierda" ||
                  direccion == "derecha");
    }
    VERIFICAR(!sesion.avanzar());
    VERIFICAR(sesion.obtenerTableroActual() == sesion.obtenerMeta());
    VERIFICAR(sesion.irAlPaso(0) && sesion.obtenerTableroActual() == sesion.obtenerInicio());

    // Cambiar el inicio personalizado descarta la solución y puede hacerlo irresoluble.
    sesion.usarInicioPersonalizado();
    VERIFICAR(!sesion.haySolucion());
    VERIFICAR(sesion.esInicioPersonalizado());
    const Tablero antes = sesion.obtenerInicio();
    // Intercambiar dos piezas numeradas cambia la paridad: ya no se puede resolver.
    int a = -1, b = -1;
    for (int p = 0; p < tamano * tamano; ++p) {
        if (antes.obtenerCasillas()[p] == Tablero::VACIO) continue;
        (a < 0 ? a : b) = p;
        if (b >= 0) break;
    }
    VERIFICAR(sesion.intercambiarInicio(a, b));
    VERIFICAR(sesion.obtenerInicio() != antes);
    VERIFICAR(!sesion.esConfiguracionResoluble());
    VERIFICAR(sesion.resolver() == EstadoResolucion::SinSolucion);
    VERIFICAR(sesion.intercambiarInicio(a, b));  // se deshace
    VERIFICAR(sesion.obtenerInicio() == antes);
    VERIFICAR(sesion.esConfiguracionResoluble());
    VERIFICAR(!sesion.intercambiarInicio(a, a));
    VERIFICAR(!sesion.intercambiarInicio(-1, 2));
    VERIFICAR(!sesion.intercambiarInicio(0, tamano * tamano));

    // Meta personalizada: solo editable en ese modo; con inicio aleatorio se regenera resoluble.
    sesion.usarInicioAleatorio();
    VERIFICAR(!sesion.intercambiarMeta(0, 1));
    sesion.usarMetaPersonalizada();
    VERIFICAR(sesion.intercambiarMeta(0, 1));
    VERIFICAR(sesion.obtenerMeta() != Tablero(tamano));
    VERIFICAR(sesion.esConfiguracionResoluble());
    sesion.usarMetaEstandar();
    VERIFICAR(sesion.obtenerMeta() == Tablero(tamano));

    // Inicio igual a la meta: solución de 0 pasos.
    SesionInteligente igual(3);
    igual.usarInicioPersonalizado();
    // Se lleva el inicio a la meta con dos intercambios que se deshacen entre sí no sirven;
    // se usa un inicio ya ordenado construido por intercambios sucesivos.
    for (int p = 0; p < 9; ++p) {
        const int pieza = (p == 8) ? 0 : p + 1;
        const int actual = igual.obtenerInicio().buscarPosicionDePieza(pieza);
        if (actual != p) igual.intercambiarInicio(actual, p);
    }
    VERIFICAR(igual.obtenerInicio() == igual.obtenerMeta());
    VERIFICAR(igual.resolver() == EstadoResolucion::Resuelto);
    VERIFICAR(igual.obtenerTotalPasos() == 0);

    // Cambiar de tamaño reinicia todo.
    sesion.configurarTamano(tamano == 3 ? 4 : 3);
    VERIFICAR(sesion.obtenerTamano() == (tamano == 3 ? 4 : 3));
    VERIFICAR(!sesion.haySolucion());
    VERIFICAR(sesion.obtenerMeta() == Tablero(sesion.obtenerTamano()));
}

int main() {
    NivelUno uno;
    NivelDos dos;
    probarManualConSugerencias(uno, 3);
    probarManualConSugerencias(dos, 3);
    probarManualConSugerencias(dos, 4);
    probarInteligente(3);
    probarInteligente(4);
    if (fallos == 0) cout << "Todas las pruebas pasaron.\n";
    else cerr << fallos << " verificación(es) fallaron.\n";
    return fallos == 0 ? 0 : 1;
}
