#include "Componentes.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QVBoxLayout>

#include "Estilo.hpp"
#include "Iconos.hpp"

Tarjeta::Tarjeta(const QString& titulo, QWidget* padre) : QFrame(padre) {
    setObjectName(QStringLiteral("tarjeta"));
    setAttribute(Qt::WA_StyledBackground, true);

    auto* principal = new QVBoxLayout(this);
    principal->setContentsMargins(0, 0, 0, 0);
    principal->setSpacing(0);

    auto* cabecera = new QLabel(titulo, this);
    cabecera->setObjectName(QStringLiteral("cabeceraTarjeta"));
    cabecera->setAlignment(Qt::AlignCenter);
    principal->addWidget(cabecera);

    auto* contenedor = new QWidget(this);
    disposicionCuerpo = new QVBoxLayout(contenedor);
    disposicionCuerpo->setContentsMargins(14, 12, 14, 14);
    disposicionCuerpo->setSpacing(8);
    principal->addWidget(contenedor, 1);
}

QVBoxLayout* Tarjeta::cuerpo() const { return disposicionCuerpo; }

namespace Componentes {

QLabel* crearIcono(const QString& nombre, const QColor& color, int lado) {
    auto* etiqueta = new QLabel;
    etiqueta->setPixmap(Iconos::pixmap(nombre, color, lado));
    etiqueta->setFixedSize(lado, lado);
    return etiqueta;
}

QWidget* crearCabeceraPagina(const QString& icono, const QString& titulo,
                             const QString& subtitulo, QWidget* padre) {
    auto* cabecera = new QWidget(padre);
    auto* disposicion = new QHBoxLayout(cabecera);
    disposicion->setContentsMargins(0, 0, 0, 0);
    disposicion->setSpacing(14);

    disposicion->addWidget(crearIcono(icono, Estilo::ROSA_OSCURO, 48), 0, Qt::AlignTop);

    auto* textos = new QVBoxLayout;
    textos->setSpacing(2);
    auto* etiquetaTitulo = new QLabel(titulo);
    etiquetaTitulo->setObjectName(QStringLiteral("titulo"));
    auto* etiquetaSubtitulo = new QLabel(subtitulo);
    etiquetaSubtitulo->setObjectName(QStringLiteral("subtitulo"));
    etiquetaSubtitulo->setWordWrap(true);
    textos->addWidget(etiquetaTitulo);
    textos->addWidget(etiquetaSubtitulo);
    disposicion->addLayout(textos, 1);
    return cabecera;
}

QFrame* crearSeparador() {
    auto* linea = new QFrame;
    linea->setObjectName(QStringLiteral("separador"));
    linea->setFixedHeight(1);
    return linea;
}

}  // namespace Componentes
