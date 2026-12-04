#pragma once
#include <QObject>

class QSoundEffect;

/** Sonidos que emite el juego. */
enum class Sonido { Mover, Invalido, Sugerencia, NuevoJuego, Victoria };

/**
 * Carga los efectos de sonido (archivos WAV incluidos en los recursos de la aplicación)
 * y los reproduce cuando las pantallas lo piden. Se puede silenciar sin afectar al juego.
 */
class GestorSonidos : public QObject {
    Q_OBJECT

public:
    explicit GestorSonidos(QObject* padre = nullptr);

    // Reproduce el sonido indicado (no hace nada si el sonido está desactivado).
    void reproducir(Sonido sonido);
    // Activa o desactiva todos los sonidos.
    void establecerActivo(bool activo);
    // Indica si los sonidos están activados.
    bool estaActivo() const;

private:
    static constexpr int TOTAL_SONIDOS = 5;

    QSoundEffect* efectos[TOTAL_SONIDOS] = {nullptr, nullptr, nullptr, nullptr, nullptr};
    bool activo = true;

    // Crea un efecto a partir de un archivo de los recursos.
    QSoundEffect* crearEfecto(const QString& ruta, double volumen);
};
