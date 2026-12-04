#pragma once
#include <string>

#include "GeneradorTablero.hpp"
#include "Solucionador.hpp"
#include "Tablero.hpp"

/** Resultado de pedir la solución al algoritmo A*. */
enum class EstadoResolucion { Resuelto, SinSolucion, LimiteAlcanzado };

/**
 * Estado del modo inteligente pensado para interfaces orientadas a eventos (como Qt).
 * Guarda el inicio y la meta elegidos, la solución encontrada con A* y el paso que se
 * está mostrando. Cualquier cambio en el inicio, la meta o el tamaño descarta la solución.
 * Reutiliza Solucionador y GeneradorTablero, igual que PartidaInteligente.
 */
class SesionInteligente {
public:
    explicit SesionInteligente(int tamano = 3);

    // Cambia el tamaño: meta estándar e inicio aleatorio nuevos.
    void configurarTamano(int nuevoTamano);

    // Meta: ordenada (1, 2, 3... y el vacío al final) o personalizada (se edita con intercambios).
    void usarMetaEstandar();
    void usarMetaPersonalizada();
    bool esMetaPersonalizada() const;

    // Inicio: aleatorio (siempre resoluble) o personalizado (parte del tablero actual).
    void usarInicioAleatorio();
    void usarInicioPersonalizado();
    bool esInicioPersonalizado() const;
    // Genera otro inicio aleatorio (solo tiene efecto si el inicio es aleatorio).
    void mezclarInicio();

    // Intercambia dos casillas del inicio / meta; solo funciona si son personalizados.
    bool intercambiarInicio(int posicionA, int posicionB);
    bool intercambiarMeta(int posicionA, int posicionB);

    // Indica si desde el inicio actual se puede llegar a la meta actual.
    bool esConfiguracionResoluble() const;
    // Busca la solución con A*; si la encuentra queda en el paso 0.
    EstadoResolucion resolver();

    // Navegación por los pasos de la solución (0 = estado inicial).
    bool haySolucion() const;
    int obtenerPasoActual() const;
    int obtenerTotalPasos() const;
    bool irAlPaso(int paso);
    bool avanzar();
    bool retroceder();

    // Pieza que se movió para llegar al paso indicado (0 si el paso no tiene movimiento).
    int obtenerPiezaMovida(int paso) const;
    // Dirección en la que se deslizó esa pieza: "arriba", "abajo", "izquierda" o "derecha".
    std::string obtenerDireccionMovida(int paso) const;
    int obtenerNodosExpandidos() const;

    int obtenerTamano() const;
    const Tablero& obtenerInicio() const;
    const Tablero& obtenerMeta() const;
    // Tablero del paso actual (el inicio si todavía no hay solución).
    const Tablero& obtenerTableroActual() const;

private:
    int tamano = 3;
    bool inicioPersonalizado = false;
    bool metaPersonalizada = false;
    Solucionador solucionador;
    GeneradorTablero generador;
    Tablero inicio;
    Tablero meta;
    ResultadoBusqueda resultado;
    bool solucionada = false;
    int pasoActual = 0;

    int obtenerMovimientosMezcla() const;
    void descartarSolucion();
    static bool intercambiar(Tablero& tablero, int posicionA, int posicionB);
};
