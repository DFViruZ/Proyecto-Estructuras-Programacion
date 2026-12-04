#pragma once
#include <QColor>
#include <QFrame>
#include <QString>

class QLabel;
class QVBoxLayout;
class QWidget;

/**
 * Tarjeta con una cabecera rosa y un cuerpo donde se agregan los controles.
 * Se usa para los paneles "Información de la partida", "Estado inicial", etc.
 */
class Tarjeta : public QFrame {
public:
    explicit Tarjeta(const QString& titulo, QWidget* padre = nullptr);

    // Layout vertical del cuerpo de la tarjeta (debajo de la cabecera).
    QVBoxLayout* cuerpo() const;

private:
    QVBoxLayout* disposicionCuerpo = nullptr;
};

namespace Componentes {

// Etiqueta que muestra un icono dibujado con ese color.
QLabel* crearIcono(const QString& nombre, const QColor& color, int lado);

// Encabezado de una pantalla: icono grande, título y subtítulo.
QWidget* crearCabeceraPagina(const QString& icono, const QString& titulo,
                             const QString& subtitulo, QWidget* padre = nullptr);

// Línea horizontal fina para separar filas.
QFrame* crearSeparador();

}  // namespace Componentes
