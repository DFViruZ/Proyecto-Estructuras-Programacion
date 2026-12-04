#include "PaginaInicio.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

#include "Componentes.hpp"
#include "Estilo.hpp"

namespace {

// Botón grande con icono, título y descripción.
QPushButton* crearTarjetaAccion(const QString& icono, const QString& titulo,
                                const QString& descripcion) {
    auto* boton = new QPushButton;
    boton->setObjectName(QStringLiteral("tarjetaAccion"));
    boton->setCursor(Qt::PointingHandCursor);
    boton->setFixedSize(210, 170);

    auto* disposicion = new QVBoxLayout(boton);
    disposicion->setContentsMargins(14, 16, 14, 16);
    disposicion->setSpacing(6);

    auto* etiquetaIcono = Componentes::crearIcono(icono, Estilo::ROSA_OSCURO, 48);
    auto* etiquetaTitulo = new QLabel(titulo);
    etiquetaTitulo->setObjectName(QStringLiteral("tituloAccion"));
    auto* etiquetaDescripcion = new QLabel(descripcion);
    etiquetaDescripcion->setObjectName(QStringLiteral("descripcionAccion"));
    etiquetaDescripcion->setWordWrap(true);
    etiquetaDescripcion->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
    etiquetaTitulo->setAlignment(Qt::AlignCenter);

    // Las etiquetas dejan pasar los clics para que los reciba el botón.
    for (QWidget* etiqueta : {static_cast<QWidget*>(etiquetaIcono),
                              static_cast<QWidget*>(etiquetaTitulo),
                              static_cast<QWidget*>(etiquetaDescripcion)}) {
        etiqueta->setAttribute(Qt::WA_TransparentForMouseEvents, true);
    }

    disposicion->addWidget(etiquetaIcono, 0, Qt::AlignHCenter);
    disposicion->addWidget(etiquetaTitulo);
    disposicion->addWidget(etiquetaDescripcion, 1);
    return boton;
}

}  // namespace

PaginaInicio::PaginaInicio(QWidget* padre) : QWidget(padre) {
    auto* raiz = new QVBoxLayout(this);
    raiz->setContentsMargins(28, 24, 28, 24);
    raiz->setSpacing(18);
    raiz->addStretch(1);

    auto* logo = Componentes::crearIcono(QStringLiteral("puzzle"), Estilo::ROSA_OSCURO, 96);
    raiz->addWidget(logo, 0, Qt::AlignHCenter);

    auto* titulo = new QLabel(QStringLiteral("Puzzle Deslizante"));
    titulo->setObjectName(QStringLiteral("titulo"));
    raiz->addWidget(titulo, 0, Qt::AlignHCenter);

    auto* subtitulo = new QLabel(QStringLiteral(
        "Desliza las piezas hacia el espacio vacío hasta dejar el tablero en orden."));
    subtitulo->setObjectName(QStringLiteral("subtitulo"));
    subtitulo->setWordWrap(true);
    subtitulo->setAlignment(Qt::AlignCenter);
    raiz->addWidget(subtitulo);
    raiz->addSpacing(10);

    auto* manual = crearTarjetaAccion(QStringLiteral("mando"), QStringLiteral("Modo manual"),
                                      QStringLiteral("Ordena las piezas tú mismo y gana puntos."));
    auto* inteligente = crearTarjetaAccion(
        QStringLiteral("cerebro"), QStringLiteral("Modo inteligente"),
        QStringLiteral("Mira cómo A* resuelve el puzzle paso a paso."));
    auto* clasificacion = crearTarjetaAccion(
        QStringLiteral("trofeo"), QStringLiteral("Clasificación"),
        QStringLiteral("Consulta las mejores puntuaciones."));

    auto* fila = new QHBoxLayout;
    fila->setSpacing(18);
    fila->addStretch(1);
    fila->addWidget(manual);
    fila->addWidget(inteligente);
    fila->addWidget(clasificacion);
    fila->addStretch(1);
    raiz->addLayout(fila);
    raiz->addStretch(2);

    connect(manual, &QPushButton::clicked, this, &PaginaInicio::abrirModoManual);
    connect(inteligente, &QPushButton::clicked, this, &PaginaInicio::abrirModoInteligente);
    connect(clasificacion, &QPushButton::clicked, this, &PaginaInicio::abrirClasificacion);
}
