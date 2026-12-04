#pragma once
#include <QColor>
#include <QIcon>
#include <QPixmap>
#include <QString>

/**
 * Íconos de línea dibujados con SVG incrustado en el código (no hace falta ningún archivo).
 * Nombres disponibles: puzzle, inicio, mando, cerebro, trofeo, libro, capas, cuadricula,
 * pasos, bombilla, estrella, usuario, guardar, reproducir, pausa, izquierda, derecha,
 * mezclar y visto.
 */
namespace Iconos {

// Dibuja el icono con ese color; 'lado' es el tamaño en píxeles lógicos.
QPixmap pixmap(const QString& nombre, const QColor& color, int lado = 24, double grosor = 1.8);

// Crea un QIcon; si se indica 'colorMarcado' se usa cuando el botón está marcado (checkable).
QIcon icono(const QString& nombre, const QColor& color, const QColor& colorMarcado = QColor(),
            int lado = 24);

}  // namespace Iconos
