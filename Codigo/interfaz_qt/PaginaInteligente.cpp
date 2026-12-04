#include "PaginaInteligente.hpp"

#include <QApplication>
#include <QButtonGroup>
#include <QComboBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QRadioButton>
#include <QSignalBlocker>
#include <QTimer>
#include <QVBoxLayout>

#include "Componentes.hpp"
#include "Estilo.hpp"
#include "GestorSonidos.hpp"
#include "Iconos.hpp"
#include "WidgetTablero.hpp"

namespace {
constexpr int LADO_TABLERO = 150;
constexpr int INTERVALO_REPRODUCCION_MS = 800;
}  // namespace

PaginaInteligente::PaginaInteligente(GestorSonidos& sonidos, QWidget* padre)
    : QWidget(padre), sonidos(sonidos) {
    construirInterfaz();
    conectarEventos();
    refrescar();
}

void PaginaInteligente::construirInterfaz() {
    auto* raiz = new QVBoxLayout(this);
    raiz->setContentsMargins(28, 24, 28, 24);
    raiz->setSpacing(16);

    raiz->addWidget(Componentes::crearCabeceraPagina(
        QStringLiteral("cerebro"), QStringLiteral("Modo Inteligente"),
        QStringLiteral("Configura el estado inicial y la meta, y resuelve con el algoritmo A*.")));

    auto* tarjetaInicio = new Tarjeta(QStringLiteral("Estado inicial"));
    tableroInicio = new WidgetTablero(LADO_TABLERO);
    tarjetaInicio->cuerpo()->addWidget(tableroInicio, 0, Qt::AlignHCenter);
    botonMezclar = new QPushButton(QStringLiteral(" Mezclar"));
    botonMezclar->setObjectName(QStringLiteral("pequeno"));
    botonMezclar->setIcon(Iconos::icono(QStringLiteral("mezclar"), Estilo::ROSA_OSCURO, QColor(), 16));
    botonMezclar->setIconSize(QSize(16, 16));
    botonMezclar->setCursor(Qt::PointingHandCursor);
    botonMezclar->setToolTip(QStringLiteral("Genera otro estado inicial aleatorio"));
    tarjetaInicio->cuerpo()->addWidget(botonMezclar, 0, Qt::AlignHCenter);
    tarjetaInicio->cuerpo()->addStretch(1);

    auto* tarjetaMeta = new Tarjeta(QStringLiteral("Estado meta"));
    tableroMeta = new WidgetTablero(LADO_TABLERO);
    tarjetaMeta->cuerpo()->addWidget(tableroMeta, 0, Qt::AlignHCenter);
    tarjetaMeta->cuerpo()->addStretch(1);

    auto* tarjetaConfig = new Tarjeta(QStringLiteral("Configuración"));
    tarjetaConfig->setMinimumWidth(250);
    auto* cuerpo = tarjetaConfig->cuerpo();
    cuerpo->setSpacing(4);

    auto crearTitulo = [](const QString& texto) {
        auto* etiqueta = new QLabel(texto);
        etiqueta->setStyleSheet(QStringLiteral("font-weight: 600; color: #5E2A5A;"));
        return etiqueta;
    };

    radioInicioAleatorio = new QRadioButton(QStringLiteral("Aleatorio"));
    radioInicioPersonalizado = new QRadioButton(QStringLiteral("Personalizado"));
    radioInicioAleatorio->setChecked(true);
    radioMetaEstandar = new QRadioButton;
    radioMetaPersonalizada = new QRadioButton(QStringLiteral("Personalizado"));
    radioMetaEstandar->setChecked(true);
    // Cada pareja de botones va en su propio grupo, si no se excluirían entre sí.
    auto* grupoInicio = new QButtonGroup(this);
    grupoInicio->addButton(radioInicioAleatorio);
    grupoInicio->addButton(radioInicioPersonalizado);
    auto* grupoMeta = new QButtonGroup(this);
    grupoMeta->addButton(radioMetaEstandar);
    grupoMeta->addButton(radioMetaPersonalizada);

    comboTamano = new QComboBox;
    comboTamano->addItem(QStringLiteral("3 x 3"), 3);
    comboTamano->addItem(QStringLiteral("4 x 4"), 4);

    cuerpo->addWidget(crearTitulo(QStringLiteral("Inicio:")));
    cuerpo->addWidget(radioInicioAleatorio);
    cuerpo->addWidget(radioInicioPersonalizado);
    cuerpo->addSpacing(6);
    cuerpo->addWidget(crearTitulo(QStringLiteral("Meta:")));
    cuerpo->addWidget(radioMetaEstandar);
    cuerpo->addWidget(radioMetaPersonalizada);
    cuerpo->addSpacing(6);
    cuerpo->addWidget(crearTitulo(QStringLiteral("Tamaño:")));
    cuerpo->addWidget(comboTamano);
    cuerpo->addSpacing(8);

    etiquetaAyuda = new QLabel(
        QStringLiteral("Para editar un tablero personalizado, haz clic en dos piezas para "
                       "intercambiarlas."));
    etiquetaAyuda->setObjectName(QStringLiteral("mensaje"));
    etiquetaAyuda->setWordWrap(true);
    cuerpo->addWidget(etiquetaAyuda);

    etiquetaEstado = new QLabel;
    etiquetaEstado->setWordWrap(true);
    cuerpo->addWidget(etiquetaEstado);
    cuerpo->addStretch(1);

    botonGenerar = new QPushButton(QStringLiteral(" Generar solución (A*)"));
    botonGenerar->setObjectName(QStringLiteral("primario"));
    botonGenerar->setIcon(Iconos::icono(QStringLiteral("reproducir"), Qt::white, QColor(), 20));
    botonGenerar->setIconSize(QSize(20, 20));
    botonGenerar->setCursor(Qt::PointingHandCursor);

    auto* tarjetaSolucion = new Tarjeta(QStringLiteral("Solución paso a paso"));
    auto* filaSolucion = new QHBoxLayout;
    filaSolucion->setSpacing(24);
    tableroSolucion = new WidgetTablero(LADO_TABLERO);
    filaSolucion->addWidget(tableroSolucion, 0, Qt::AlignTop);

    auto* controles = new QVBoxLayout;
    controles->setSpacing(8);
    etiquetaPaso = new QLabel;
    etiquetaPaso->setObjectName(QStringLiteral("pasoActual"));
    etiquetaDetallePaso = new QLabel;
    etiquetaDetallePaso->setObjectName(QStringLiteral("mensaje"));
    etiquetaDetallePaso->setWordWrap(true);
    controles->addWidget(etiquetaPaso);
    controles->addWidget(etiquetaDetallePaso);

    botonAnterior = new QPushButton(QStringLiteral(" Anterior"));
    botonAnterior->setIcon(Iconos::icono(QStringLiteral("izquierda"), Estilo::ROSA_OSCURO, QColor(), 16));
    botonReproducir = new QPushButton(QStringLiteral(" Reproducir"));
    botonReproducir->setObjectName(QStringLiteral("primario"));
    botonSiguiente = new QPushButton(QStringLiteral("Siguiente "));
    botonSiguiente->setIcon(Iconos::icono(QStringLiteral("derecha"), Estilo::ROSA_OSCURO, QColor(), 16));
    botonSiguiente->setLayoutDirection(Qt::RightToLeft);  // el icono queda a la derecha del texto
    for (QPushButton* boton : {botonAnterior, botonReproducir, botonSiguiente}) {
        boton->setIconSize(QSize(16, 16));
        boton->setCursor(Qt::PointingHandCursor);
    }

    auto* filaBotones = new QHBoxLayout;
    filaBotones->setSpacing(8);
    filaBotones->addWidget(botonAnterior);
    filaBotones->addWidget(botonReproducir);
    filaBotones->addWidget(botonSiguiente);
    filaBotones->addStretch(1);
    controles->addLayout(filaBotones);
    controles->addStretch(1);
    filaSolucion->addLayout(controles, 1);
    tarjetaSolucion->cuerpo()->addLayout(filaSolucion);

    auto* rejilla = new QGridLayout;
    rejilla->setHorizontalSpacing(18);
    rejilla->setVerticalSpacing(14);
    rejilla->addWidget(tarjetaInicio, 0, 0);
    rejilla->addWidget(tarjetaMeta, 0, 1);
    rejilla->addWidget(tarjetaConfig, 0, 2, 2, 1);
    rejilla->addWidget(botonGenerar, 1, 0, 1, 2, Qt::AlignVCenter);
    rejilla->addWidget(tarjetaSolucion, 2, 0, 1, 3);
    rejilla->setColumnStretch(2, 1);
    raiz->addLayout(rejilla);
    raiz->addStretch(1);

    temporizador = new QTimer(this);
    temporizador->setInterval(INTERVALO_REPRODUCCION_MS);
}

void PaginaInteligente::conectarEventos() {
    connect(tableroInicio, &WidgetTablero::piezaPulsada, this,
            [this](int posicion) { alPulsarEditable(true, posicion); });
    connect(tableroMeta, &WidgetTablero::piezaPulsada, this,
            [this](int posicion) { alPulsarEditable(false, posicion); });

    connect(radioInicioAleatorio, &QRadioButton::toggled, this, [this](bool marcado) {
        if (!marcado) return;
        detenerReproduccion();
        seleccionInicio = -1;
        sesion.usarInicioAleatorio();
        refrescar();
    });
    connect(radioInicioPersonalizado, &QRadioButton::toggled, this, [this](bool marcado) {
        if (!marcado) return;
        detenerReproduccion();
        seleccionInicio = -1;
        sesion.usarInicioPersonalizado();
        refrescar();
    });
    connect(radioMetaEstandar, &QRadioButton::toggled, this, [this](bool marcado) {
        if (!marcado) return;
        detenerReproduccion();
        seleccionInicio = seleccionMeta = -1;
        sesion.usarMetaEstandar();
        refrescar();
    });
    connect(radioMetaPersonalizada, &QRadioButton::toggled, this, [this](bool marcado) {
        if (!marcado) return;
        detenerReproduccion();
        seleccionMeta = -1;
        sesion.usarMetaPersonalizada();
        refrescar();
    });
    connect(comboTamano, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this](int) { alCambiarTamano(); });

    connect(botonMezclar, &QPushButton::clicked, this, [this] {
        detenerReproduccion();
        sonidos.reproducir(Sonido::NuevoJuego);
        sesion.mezclarInicio();
        refrescar();
    });
    connect(botonGenerar, &QPushButton::clicked, this, &PaginaInteligente::alGenerar);
    connect(botonAnterior, &QPushButton::clicked, this, [this] {
        detenerReproduccion();
        if (sesion.retroceder()) sonidos.reproducir(Sonido::Mover);
        refrescar();
    });
    connect(botonSiguiente, &QPushButton::clicked, this, [this] {
        detenerReproduccion();
        if (sesion.avanzar()) {
            sonidos.reproducir(sesion.obtenerPasoActual() == sesion.obtenerTotalPasos()
                                   ? Sonido::Victoria
                                   : Sonido::Mover);
        }
        refrescar();
    });
    connect(botonReproducir, &QPushButton::clicked, this, &PaginaInteligente::alReproducir);
    connect(temporizador, &QTimer::timeout, this, &PaginaInteligente::alTemporizador);
}

void PaginaInteligente::reiniciarSelecciones() { seleccionInicio = seleccionMeta = -1; }

void PaginaInteligente::alPulsarEditable(bool esInicio, int posicion) {
    int& seleccion = esInicio ? seleccionInicio : seleccionMeta;
    if (seleccion < 0) {
        seleccion = posicion;  // primera pieza elegida
    } else if (seleccion == posicion) {
        seleccion = -1;  // se vuelve a pulsar la misma: se cancela
    } else {
        detenerReproduccion();
        sonidos.reproducir(Sonido::Mover);
        if (esInicio) {
            sesion.intercambiarInicio(seleccion, posicion);
        } else {
            sesion.intercambiarMeta(seleccion, posicion);
        }
        seleccion = -1;
    }
    refrescar();
}

void PaginaInteligente::alCambiarTamano() {
    detenerReproduccion();
    reiniciarSelecciones();
    // Al cambiar de tamaño todo vuelve a la configuración por defecto.
    {
        const QSignalBlocker bloqueoA(radioInicioAleatorio);
        const QSignalBlocker bloqueoB(radioInicioPersonalizado);
        const QSignalBlocker bloqueoC(radioMetaEstandar);
        const QSignalBlocker bloqueoD(radioMetaPersonalizada);
        radioInicioAleatorio->setChecked(true);
        radioMetaEstandar->setChecked(true);
    }
    sesion.configurarTamano(comboTamano->currentData().toInt());
    refrescar();
}

void PaginaInteligente::alGenerar() {
    detenerReproduccion();
    QApplication::setOverrideCursor(Qt::WaitCursor);
    const EstadoResolucion estado = sesion.resolver();
    QApplication::restoreOverrideCursor();

    switch (estado) {
        case EstadoResolucion::Resuelto:
            sonidos.reproducir(Sonido::Sugerencia);
            break;
        case EstadoResolucion::SinSolucion:
            sonidos.reproducir(Sonido::Invalido);
            QMessageBox::warning(this, QStringLiteral("Sin solución"),
                                 QStringLiteral("Desde ese inicio es imposible llegar a la meta "
                                                "(paridad distinta). Intercambia otras piezas."));
            break;
        case EstadoResolucion::LimiteAlcanzado:
            sonidos.reproducir(Sonido::Invalido);
            QMessageBox::warning(this, QStringLiteral("Búsqueda demasiado larga"),
                                 QStringLiteral("La búsqueda superó el límite de nodos; prueba con "
                                                "un inicio más cercano a la meta."));
            break;
    }
    refrescar();
}

void PaginaInteligente::alReproducir() {
    if (temporizador->isActive()) {
        detenerReproduccion();
        return;
    }
    if (!sesion.haySolucion() || sesion.obtenerTotalPasos() == 0) return;
    if (sesion.obtenerPasoActual() >= sesion.obtenerTotalPasos()) sesion.irAlPaso(0);
    temporizador->start();
    botonReproducir->setText(QStringLiteral(" Pausar"));
    botonReproducir->setIcon(Iconos::icono(QStringLiteral("pausa"), Qt::white, QColor(), 16));
    refrescar();
}

void PaginaInteligente::alTemporizador() {
    if (!sesion.avanzar()) {
        detenerReproduccion();
        return;
    }
    if (sesion.obtenerPasoActual() >= sesion.obtenerTotalPasos()) {
        sonidos.reproducir(Sonido::Victoria);  // meta alcanzada
        detenerReproduccion();
    } else {
        sonidos.reproducir(Sonido::Mover);
    }
    refrescar();
}

void PaginaInteligente::detenerReproduccion() {
    temporizador->stop();
    botonReproducir->setText(QStringLiteral(" Reproducir"));
    botonReproducir->setIcon(Iconos::icono(QStringLiteral("reproducir"), Qt::white, QColor(), 16));
}

void PaginaInteligente::refrescar() {
    const bool inicioEditable = sesion.esInicioPersonalizado();
    const bool metaEditable = sesion.esMetaPersonalizada();

    tableroInicio->establecerTablero(sesion.obtenerInicio());
    tableroInicio->establecerInteractivo(inicioEditable);
    tableroInicio->establecerPiezaSeleccionada(inicioEditable ? seleccionInicio : -1);
    tableroMeta->establecerTablero(sesion.obtenerMeta());
    tableroMeta->establecerInteractivo(metaEditable);
    tableroMeta->establecerPiezaSeleccionada(metaEditable ? seleccionMeta : -1);

    const int tamano = sesion.obtenerTamano();
    radioMetaEstandar->setText(QStringLiteral("Ordenado (1–%1)").arg(tamano * tamano - 1));
    botonMezclar->setVisible(!inicioEditable);
    etiquetaAyuda->setVisible(inicioEditable || metaEditable);

    // Aviso en vivo de si desde este inicio se puede llegar a la meta.
    const bool resoluble = sesion.esConfiguracionResoluble();
    botonGenerar->setEnabled(resoluble);
    if (resoluble) {
        etiquetaEstado->setStyleSheet(QStringLiteral("color: #2E7D5B; font-weight: 600;"));
        etiquetaEstado->setText(QStringLiteral("✔ Desde este inicio se puede llegar a la meta."));
    } else {
        etiquetaEstado->setStyleSheet(QStringLiteral("color: #B23A6B; font-weight: 600;"));
        etiquetaEstado->setText(QStringLiteral(
            "✖ Desde este inicio no se puede llegar a la meta. Intercambia otra pareja de piezas."));
    }

    // Solución paso a paso.
    const bool hay = sesion.haySolucion();
    const int paso = sesion.obtenerPasoActual();
    const int total = sesion.obtenerTotalPasos();
    tableroSolucion->establecerTablero(sesion.obtenerTableroActual());
    botonAnterior->setEnabled(hay && paso > 0);
    botonSiguiente->setEnabled(hay && paso < total);
    botonReproducir->setEnabled(hay && total > 0);

    if (!hay) {
        etiquetaPaso->setText(QStringLiteral("Paso: – de –"));
        etiquetaDetallePaso->setText(QStringLiteral("Pulsa «Generar solución» para ver los pasos."));
    } else {
        etiquetaPaso->setText(QStringLiteral("Paso: %1 de %2").arg(paso).arg(total));
        if (total == 0) {
            etiquetaDetallePaso->setText(QStringLiteral("El inicio ya es la meta."));
        } else if (paso == 0) {
            etiquetaDetallePaso->setText(
                QStringLiteral("Estado inicial. Solución óptima de %1 movimientos "
                               "(nodos expandidos: %2).")
                    .arg(total)
                    .arg(sesion.obtenerNodosExpandidos()));
        } else {
            const QString direccion = QString::fromStdString(sesion.obtenerDireccionMovida(paso));
            const QString articulo = (direccion == QLatin1String("izquierda") ||
                                      direccion == QLatin1String("derecha"))
                                         ? QStringLiteral("la ")
                                         : QString();
            QString texto = QStringLiteral("Mover la pieza %1 hacia %2%3.")
                                .arg(sesion.obtenerPiezaMovida(paso))
                                .arg(articulo)
                                .arg(direccion);
            if (paso == total) texto += QStringLiteral(" ¡Meta alcanzada!");
            etiquetaDetallePaso->setText(texto);
        }
    }
}
