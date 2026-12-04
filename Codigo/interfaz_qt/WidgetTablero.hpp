#pragma once
#include <QWidget>

#include "Tablero.hpp"

/**
 * Dibuja un tablero del puzzle (3x3 o 4x4) con piezas redondeadas sobre un marco rosa.
 * Puede resaltar una pieza (por ejemplo la sugerencia) o marcar una como seleccionada,
 * y avisa con una señal cuando el jugador hace clic en una casilla.
 */
class WidgetTablero : public QWidget {
    Q_OBJECT

public:
    explicit WidgetTablero(int lado = 280, QWidget* padre = nullptr);

    // Muestra este tablero.
    void establecerTablero(const Tablero& nuevoTablero);
    // Resalta una posición con un borde morado (-1 para quitar el resaltado).
    void establecerPiezaResaltada(int posicion);
    // Marca una posición como seleccionada (-1 para quitar la selección).
    void establecerPiezaSeleccionada(int posicion);
    // Si es verdadero, las casillas reaccionan al cursor y emiten piezaPulsada.
    void establecerInteractivo(bool activo);

signals:
    // Se emite con la posición (fila * tamaño + columna) de la casilla pulsada.
    void piezaPulsada(int posicion);

protected:
    void paintEvent(QPaintEvent* evento) override;
    void mousePressEvent(QMouseEvent* evento) override;
    void mouseMoveEvent(QMouseEvent* evento) override;
    void leaveEvent(QEvent* evento) override;

private:
    Tablero tablero;
    int piezaResaltada = -1;
    int piezaSeleccionada = -1;
    int posicionBajoCursor = -1;
    bool interactivo = false;

    // Rectángulo que ocupa una casilla dentro del widget.
    QRectF rectanguloCasilla(int posicion) const;
    // Posición de la casilla que contiene el punto (-1 si no hay ninguna).
    int posicionEn(const QPointF& punto) const;
};
