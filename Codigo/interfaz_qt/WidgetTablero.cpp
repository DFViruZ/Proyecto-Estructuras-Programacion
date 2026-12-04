#include "WidgetTablero.hpp"

#include <QFont>
#include <QLinearGradient>
#include <QMouseEvent>
#include <QPainter>
#include <QPen>

#include "Estilo.hpp"

WidgetTablero::WidgetTablero(int lado, QWidget* padre) : QWidget(padre), tablero(3) {
    setFixedSize(lado, lado);
    setMouseTracking(true);
}

void WidgetTablero::establecerTablero(const Tablero& nuevoTablero) {
    tablero = nuevoTablero;
    update();
}

void WidgetTablero::establecerPiezaResaltada(int posicion) {
    piezaResaltada = posicion;
    update();
}

void WidgetTablero::establecerPiezaSeleccionada(int posicion) {
    piezaSeleccionada = posicion;
    update();
}

void WidgetTablero::establecerInteractivo(bool activo) {
    interactivo = activo;
    if (!activo) {
        posicionBajoCursor = -1;
        unsetCursor();
    }
    update();
}

QRectF WidgetTablero::rectanguloCasilla(int posicion) const {
    const int tamano = tablero.obtenerTamano();
    const double margen = width() * 0.045;
    const double espacio = width() * 0.022;
    const double lado = (width() - 2 * margen - (tamano - 1) * espacio) / tamano;
    const int fila = posicion / tamano;
    const int columna = posicion % tamano;
    return QRectF(margen + columna * (lado + espacio), margen + fila * (lado + espacio), lado,
                  lado);
}

int WidgetTablero::posicionEn(const QPointF& punto) const {
    const int total = tablero.obtenerTamano() * tablero.obtenerTamano();
    for (int posicion = 0; posicion < total; ++posicion) {
        if (rectanguloCasilla(posicion).contains(punto)) return posicion;
    }
    return -1;
}

void WidgetTablero::paintEvent(QPaintEvent*) {
    QPainter pintor(this);
    pintor.setRenderHint(QPainter::Antialiasing, true);

    const int tamano = tablero.obtenerTamano();

    // Marco rosa del tablero.
    const QRectF marco = QRectF(rect()).adjusted(1, 1, -1, -1);
    const double radioMarco = width() * 0.07;
    QLinearGradient degradadoMarco(marco.topLeft(), marco.bottomRight());
    degradadoMarco.setColorAt(0.0, Estilo::color("#F6BCD6"));
    degradadoMarco.setColorAt(1.0, Estilo::color("#E58FBA"));
    pintor.setPen(QPen(Estilo::color("#F9D7E7"), 2));
    pintor.setBrush(degradadoMarco);
    pintor.drawRoundedRect(marco, radioMarco, radioMarco);

    const double ladoCasilla = rectanguloCasilla(0).width();
    const double radioCasilla = ladoCasilla * 0.14;

    QFont fuente = font();
    fuente.setBold(true);
    fuente.setPixelSize(static_cast<int>(ladoCasilla * (tamano == 3 ? 0.5 : 0.45)));
    pintor.setFont(fuente);

    for (int posicion = 0; posicion < tamano * tamano; ++posicion) {
        const QRectF casilla = rectanguloCasilla(posicion);
        const int pieza = tablero.obtenerCasilla(posicion / tamano, posicion % tamano);

        if (pieza == Tablero::VACIO) {
            // El espacio vacío es un hueco más oscuro dentro del marco.
            pintor.setPen(Qt::NoPen);
            pintor.setBrush(Estilo::color("#E7A5C6"));
            pintor.drawRoundedRect(casilla, radioCasilla, radioCasilla);
        } else {
            // Sombra suave debajo de la pieza.
            pintor.setPen(Qt::NoPen);
            pintor.setBrush(QColor(176, 80, 130, 90));
            pintor.drawRoundedRect(casilla.translated(0, casilla.height() * 0.04), radioCasilla,
                                   radioCasilla);

            const bool bajoCursor = interactivo && posicion == posicionBajoCursor;
            QLinearGradient degradado(casilla.topLeft(), casilla.bottomLeft());
            degradado.setColorAt(0.0, Estilo::color(bajoCursor ? "#FFFCF8" : "#FFF6EE"));
            degradado.setColorAt(1.0, Estilo::color(bajoCursor ? "#FDEADF" : "#FBE2D5"));
            pintor.setBrush(degradado);
            pintor.setPen(QPen(Estilo::color("#F3C4D8"), 1.5));
            pintor.drawRoundedRect(casilla, radioCasilla, radioCasilla);

            pintor.setPen(Estilo::TEXTO_OSCURO);
            pintor.drawText(casilla, Qt::AlignCenter, QString::number(pieza));
        }

        // Selección (edición de tableros) y resaltado (sugerencias).
        if (posicion == piezaSeleccionada) {
            pintor.setBrush(QColor(213, 110, 163, 55));
            pintor.setPen(QPen(Estilo::color("#C2417F"), 3));
            pintor.drawRoundedRect(casilla.adjusted(1.5, 1.5, -1.5, -1.5), radioCasilla,
                                   radioCasilla);
        }
        if (posicion == piezaResaltada) {
            pintor.setBrush(Qt::NoBrush);
            pintor.setPen(QPen(Estilo::color("#7B3FA0"), 3.5));
            pintor.drawRoundedRect(casilla.adjusted(1.5, 1.5, -1.5, -1.5), radioCasilla,
                                   radioCasilla);
        }
    }
}

void WidgetTablero::mousePressEvent(QMouseEvent* evento) {
    if (!interactivo || evento->button() != Qt::LeftButton) return;
    const int posicion = posicionEn(evento->position());
    if (posicion >= 0) emit piezaPulsada(posicion);
}

void WidgetTablero::mouseMoveEvent(QMouseEvent* evento) {
    if (!interactivo) return;
    const int posicion = posicionEn(evento->position());
    if (posicion == posicionBajoCursor) return;
    posicionBajoCursor = posicion;
    if (posicion >= 0) {
        setCursor(Qt::PointingHandCursor);
    } else {
        unsetCursor();
    }
    update();
}

void WidgetTablero::leaveEvent(QEvent*) {
    posicionBajoCursor = -1;
    unsetCursor();
    update();
}
