#include "GestorSonidos.hpp"

#include <QSoundEffect>
#include <QUrl>

GestorSonidos::GestorSonidos(QObject* padre) : QObject(padre) {
    // El orden debe coincidir con el enum Sonido.
    efectos[static_cast<int>(Sonido::Mover)] = crearEfecto(QStringLiteral("mover"), 0.6);
    efectos[static_cast<int>(Sonido::Invalido)] = crearEfecto(QStringLiteral("invalido"), 0.5);
    efectos[static_cast<int>(Sonido::Sugerencia)] = crearEfecto(QStringLiteral("sugerencia"), 0.6);
    efectos[static_cast<int>(Sonido::NuevoJuego)] = crearEfecto(QStringLiteral("nuevo"), 0.6);
    efectos[static_cast<int>(Sonido::Victoria)] = crearEfecto(QStringLiteral("victoria"), 0.7);
}

QSoundEffect* GestorSonidos::crearEfecto(const QString& nombre, double volumen) {
    auto* efecto = new QSoundEffect(this);
    efecto->setSource(QUrl(QStringLiteral("qrc:/sonidos/%1.wav").arg(nombre)));
    efecto->setVolume(static_cast<float>(volumen));
    return efecto;
}

void GestorSonidos::reproducir(Sonido sonido) {
    if (!activo) return;
    QSoundEffect* efecto = efectos[static_cast<int>(sonido)];
    // Si el mismo sonido aún está sonando (movimientos rápidos), se reinicia.
    if (efecto->isPlaying()) efecto->stop();
    efecto->play();
}

void GestorSonidos::establecerActivo(bool nuevoEstado) { activo = nuevoEstado; }

bool GestorSonidos::estaActivo() const { return activo; }
