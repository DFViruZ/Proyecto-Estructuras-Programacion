#include "VentanaPrincipal.hpp"

#include <QButtonGroup>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>

#include "Componentes.hpp"
#include "Estilo.hpp"
#include "GestorSonidos.hpp"
#include "Iconos.hpp"
#include "PaginaClasificacion.hpp"
#include "PaginaComoJugar.hpp"
#include "PaginaInicio.hpp"
#include "PaginaInteligente.hpp"
#include "PaginaManual.hpp"

VentanaPrincipal::VentanaPrincipal(RegistroPuntos& registro,
                                   const std::vector<std::unique_ptr<Nivel>>& niveles,
                                   QWidget* padre)
    : QWidget(padre) {
    setObjectName(QStringLiteral("raiz"));
    setAttribute(Qt::WA_StyledBackground, true);
    setWindowTitle(QStringLiteral("Puzzle Deslizante"));
    setWindowIcon(Iconos::icono(QStringLiteral("puzzle"), Estilo::ROSA_OSCURO, QColor(), 64));
    resize(1040, 720);
    setMinimumSize(940, 660);

    sonidos = new GestorSonidos(this);

    // Las pantallas se crean en el mismo orden que IndicePagina.
    paginas = new QStackedWidget;
    paginaInicio = new PaginaInicio;
    paginaManual = new PaginaManual(niveles, *sonidos);
    paginaInteligente = new PaginaInteligente(*sonidos);
    paginaClasificacion = new PaginaClasificacion(registro);
    paginaComoJugar = new PaginaComoJugar(niveles);
    paginas->addWidget(paginaInicio);
    paginas->addWidget(paginaManual);
    paginas->addWidget(paginaInteligente);
    paginas->addWidget(paginaClasificacion);
    paginas->addWidget(paginaComoJugar);

    auto* principal = new QHBoxLayout(this);
    principal->setContentsMargins(0, 0, 0, 0);
    principal->setSpacing(0);
    principal->addWidget(crearBarraLateral());
    principal->addWidget(paginas, 1);

    // Accesos directos de la pantalla de inicio.
    connect(paginaInicio, &PaginaInicio::abrirModoManual, this, [this] { irAPagina(Manual); });
    connect(paginaInicio, &PaginaInicio::abrirModoInteligente, this,
            [this] { irAPagina(Inteligente); });
    connect(paginaInicio, &PaginaInicio::abrirClasificacion, this,
            [this] { irAPagina(Clasificacion); });

    // Al ganar una partida, se pasa a la clasificación para guardar los puntos.
    connect(paginaManual, &PaginaManual::partidaResuelta, this, [this](int puntos) {
        paginaClasificacion->establecerPuntosPendientes(puntos);
        irAPagina(Clasificacion);
    });

    connect(paginas, &QStackedWidget::currentChanged, this, [this](int indice) {
        if (indice == Clasificacion) paginaClasificacion->actualizar();
        if (indice != Inteligente) paginaInteligente->detenerReproduccion();
    });

    irAPagina(Inicio);
}

QWidget* VentanaPrincipal::crearBarraLateral() {
    auto* barra = new QFrame;
    barra->setObjectName(QStringLiteral("barraLateral"));
    barra->setFixedWidth(224);

    auto* disposicion = new QVBoxLayout(barra);
    disposicion->setContentsMargins(14, 20, 14, 16);
    disposicion->setSpacing(6);

    // Logo y nombre de la aplicación.
    auto* logo = new QHBoxLayout;
    logo->setContentsMargins(6, 0, 0, 0);
    logo->setSpacing(10);
    logo->addWidget(Componentes::crearIcono(QStringLiteral("puzzle"), Estilo::ROSA, 40));
    auto* nombre = new QLabel(QStringLiteral("Puzzle\nDeslizante"));
    nombre->setObjectName(QStringLiteral("nombreApp"));
    logo->addWidget(nombre, 1);
    disposicion->addLayout(logo);
    disposicion->addSpacing(18);

    struct Entrada {
        const char* texto;
        const char* icono;
    };
    const Entrada entradas[] = {
        {"Inicio", "inicio"},
        {"Modo manual", "mando"},
        {"Modo inteligente", "cerebro"},
        {"Clasificación", "trofeo"},
        {"Cómo jugar", "libro"},
    };

    grupoNavegacion = new QButtonGroup(this);
    grupoNavegacion->setExclusive(true);
    for (int indice = 0; indice < 5; ++indice) {
        auto* boton = new QPushButton(QString::fromUtf8(entradas[indice].texto));
        boton->setObjectName(QStringLiteral("nav"));
        boton->setCheckable(true);
        boton->setCursor(Qt::PointingHandCursor);
        boton->setFocusPolicy(Qt::NoFocus);
        boton->setIcon(Iconos::icono(QString::fromUtf8(entradas[indice].icono),
                                     Estilo::TEXTO_OSCURO, Qt::white, 22));
        boton->setIconSize(QSize(22, 22));
        grupoNavegacion->addButton(boton, indice);
        botonesNavegacion[indice] = boton;
        disposicion->addWidget(boton);
        connect(boton, &QPushButton::clicked, this, [this, indice] { irAPagina(indice); });
    }
    disposicion->addStretch(1);

    // Botón para activar o silenciar los sonidos (no forma parte de la navegación).
    botonSonido = new QPushButton;
    botonSonido->setObjectName(QStringLiteral("nav"));
    botonSonido->setCursor(Qt::PointingHandCursor);
    botonSonido->setFocusPolicy(Qt::NoFocus);
    botonSonido->setIconSize(QSize(22, 22));
    connect(botonSonido, &QPushButton::clicked, this, [this] {
        sonidos->establecerActivo(!sonidos->estaActivo());
        actualizarBotonSonido();
    });
    disposicion->addWidget(botonSonido);
    actualizarBotonSonido();
    return barra;
}

void VentanaPrincipal::actualizarBotonSonido() {
    const bool activo = sonidos->estaActivo();
    botonSonido->setText(QString::fromUtf8(activo ? "Sonido: activado" : "Sonido: silenciado"));
    botonSonido->setIcon(Iconos::icono(QString::fromUtf8(activo ? "altavoz" : "silencio"),
                                       Estilo::TEXTO_OSCURO, QColor(), 22));
}

void VentanaPrincipal::irAPagina(int indice) {
    botonesNavegacion[indice]->setChecked(true);
    paginas->setCurrentIndex(indice);
}
