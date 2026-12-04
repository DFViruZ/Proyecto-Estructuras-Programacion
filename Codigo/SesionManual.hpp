#pragma once
#include "GeneradorTablero.hpp"
#include "Nivel.hpp"
#include "Solucionador.hpp"
#include "Tablero.hpp"

/** Resultado de intentar mover una pieza. */
enum class ResultadoMovimiento { Invalido, Valido, Resuelto };

/** Estado de una petición de sugerencia. */
enum class EstadoSugerencia { Obtenida, SinSugerenciasRestantes, NoDisponible };

/** Resultado de pedir una sugerencia; 'posicion' solo es válida si el estado es Obtenida. */
struct ResultadoSugerencia {
    EstadoSugerencia estado = EstadoSugerencia::NoDisponible;
    int posicion = -1;
};

/**
 * Estado de una partida manual pensado para interfaces orientadas a eventos (como Qt).
 * A diferencia de PartidaManual, que ejecuta todo el ciclo de juego de forma bloqueante,
 * esta clase solo guarda el estado y responde a cada acción (mover, sugerir, nuevo juego).
 * Reutiliza las mismas reglas: Nivel, Solucionador, GeneradorTablero y Puntuacion.
 */
class SesionManual {
public:
    static constexpr int ALTURA_SUGERENCIA = 32;

    SesionManual();

    // Configura el nivel y el tamaño y genera un tablero nuevo; false si no se pudo generar.
    bool iniciar(const Nivel& nivel, int tamano);
    // Genera un tablero nuevo con el mismo nivel y tamaño (el anterior no suma puntos).
    bool reiniciar();

    // Desliza la pieza de esa posición al vacío.
    ResultadoMovimiento mover(int posicion);
    // Pide una sugerencia respetando las reglas del nivel (consume una sugerencia).
    ResultadoSugerencia sugerir();

    const Tablero& obtenerTablero() const;
    int obtenerTamano() const;
    int obtenerMovimientos() const;
    int obtenerMovimientosOptimos() const;
    int obtenerSugerenciasUsadas() const;
    // Sugerencias que quedan; Nivel::ILIMITADAS si el nivel no tiene tope.
    int obtenerSugerenciasRestantes() const;
    // Máximo de sugerencias del nivel; Nivel::ILIMITADAS si no hay tope.
    int obtenerSugerenciasMaximas() const;
    // Indica si hay un tablero listo para jugar.
    bool estaActiva() const;
    // Indica si el puzzle ya quedó resuelto.
    bool estaResuelto() const;
    // Puntos de la partida: parciales mientras se juega y finales al resolver.
    int calcularPuntos() const;

private:
    const Nivel* nivel = nullptr;
    int tamano = 3;
    Solucionador solucionador;
    GeneradorTablero generador;
    Tablero meta;
    Tablero tablero;
    int movimientosOptimos = 0;
    int movimientosUsuario = 0;
    int sugerenciasUsadas = 0;
    bool activa = false;
    bool resuelto = false;

    // Cantidad de movimientos con los que se mezcla un tablero según su tamaño.
    int obtenerMovimientosMezcla() const;
};
