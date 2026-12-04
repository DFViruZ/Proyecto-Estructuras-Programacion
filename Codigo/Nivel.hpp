#pragma once
#include <string>

/**
 * Clase abstracta que define las reglas de un nivel del modo manual.
 * Cada nivel concreto hereda de ella y sobrescribe las reglas.
 */
class Nivel {
public:
    static constexpr int ILIMITADAS = -1;

    virtual ~Nivel() = default;

    // Nombre corto del nivel.
    virtual std::string obtenerNombre() const = 0;
    // Descripción de las reglas del nivel.
    virtual std::string obtenerDescripcion() const = 0;
    // Indica si el nivel permite jugar con ese tamaño de tablero.
    virtual bool admiteTamano(int tamano) const = 0;
    // Máximo de sugerencias por partida (ILIMITADAS si no hay tope).
    virtual int obtenerSugerenciasMaximas() const = 0;
    // Puntos que se restan por cada sugerencia usada.
    virtual int obtenerPenalizacionPorSugerencia() const = 0;

    // Indica si todavía se puede pedir otra sugerencia.
    bool quedanSugerencias(int sugerenciasUsadas) const;
};

/** Nivel 1: tablero 3x3, sugerencias ilimitadas y sin penalización. */
class NivelUno final : public Nivel {
public:
    std::string obtenerNombre() const override;
    std::string obtenerDescripcion() const override;
    bool admiteTamano(int tamano) const override;
    int obtenerSugerenciasMaximas() const override;
    int obtenerPenalizacionPorSugerencia() const override;
};

/** Nivel 2: tablero 3x3 o 4x4, máximo 3 sugerencias, 100 puntos de penalización por cada una. */
class NivelDos final : public Nivel {
public:
    std::string obtenerNombre() const override;
    std::string obtenerDescripcion() const override;
    bool admiteTamano(int tamano) const override;
    int obtenerSugerenciasMaximas() const override;
    int obtenerPenalizacionPorSugerencia() const override;
};
