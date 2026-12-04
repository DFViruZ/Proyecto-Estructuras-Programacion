#pragma once
#include <cstdint>
#include <ostream>
#include <vector>

/**
 * Representa un tablero del puzzle deslizante (3x3 u 4x4).
 * Las casillas se guardan por filas; el valor 0 representa el espacio vacío.
 * Una "posición" es el índice (fila * tamaño + columna) dentro del tablero.
 */
class Tablero {
public:
    static constexpr int TAMANO_MINIMO = 3;
    static constexpr int TAMANO_MAXIMO = 4;
    static constexpr int VACIO = 0;

    // Crea el tablero ordenado (1, 2, 3 ... y el vacío al final).
    explicit Tablero(int tamano = 3);
    // Crea un tablero con las casillas indicadas (lanza excepción si no son válidas).
    Tablero(int tamano, const std::vector<int>& casillas);

    // Devuelve el tamaño (lado) del tablero.
    int obtenerTamano() const;
    // Devuelve el valor de la casilla (fila, columna).
    int obtenerCasilla(int fila, int columna) const;
    // Devuelve la posición del espacio vacío.
    int obtenerPosicionVacio() const;
    // Devuelve todas las casillas en orden de filas.
    const std::vector<int>& obtenerCasillas() const;
    // Devuelve la posición donde se encuentra una pieza (-1 si no existe).
    int buscarPosicionDePieza(int pieza) const;

    // Indica si la pieza en esa posición está junto al vacío y se puede mover.
    bool puedeMover(int posicion) const;
    // Mueve la pieza de esa posición al vacío; devuelve false si el movimiento es inválido.
    bool mover(int posicion);
    // Devuelve las posiciones de las piezas que se pueden mover.
    std::vector<int> obtenerPosicionesMovibles() const;

    // Cuenta las parejas de piezas fuera de orden (sin contar el vacío).
    int contarInversiones() const;
    // Indica si este tablero puede transformarse en 'otro' deslizando piezas.
    bool esAlcanzableDesde(const Tablero& otro) const;

    // Devuelve un vector donde el índice es la pieza y el valor su posición.
    std::vector<int> obtenerPosicionesPorPieza() const;
    // Heurística: suma de distancias Manhattan de cada pieza a su posición meta.
    int calcularManhattan(const std::vector<int>& posicionesMeta) const;
    // Devuelve un número único (4 bits por casilla) que identifica la configuración.
    std::uint64_t obtenerClave() const;

    // Comprueba que las casillas sean una permutación válida de 0..tamaño²-1.
    static bool sonCasillasValidas(const std::vector<int>& casillas, int tamano);

    bool operator==(const Tablero& otro) const;
    bool operator!=(const Tablero& otro) const;
    bool operator<(const Tablero& otro) const;

private:
    int tamano = 3;
    int posicionVacio = 0;
    std::vector<int> casillas;

    // Paridad que se conserva en cada movimiento legal (inversiones y fila del vacío si el ancho es par).
    int calcularParidad() const;
};

// Imprime el tablero con un renglón por fila.
std::ostream& operator<<(std::ostream& salida, const Tablero& tablero);
