#include "PaginaManual.hpp"

#include <QApplication>
#include <QComboBox>
#include <QGridLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSignalBlocker>
#include <QVBoxLayout>

#include "Componentes.hpp"
#include "Estilo.hpp"
#include "GestorSonidos.hpp"
#include "Iconos.hpp"
#include "WidgetTablero.hpp"

namespace {
constexpr int LADO_TABLERO = 300;
}

PaginaManual::PaginaManual(const std::vector<std::unique_ptr<Nivel>>& niveles,
                           GestorSonidos& sonidos, QWidget* padre)
    : QWidget(padre), niveles(niveles), sonidos(sonidos) {
    construirInterfaz();
    iniciarPartida();
    mostrarMensaje(QStringLiteral("Desliza las piezas hacia el espacio vacío para ordenar el tablero."));
}

void PaginaManual::construirInterfaz() {
    auto* raiz = new QVBoxLayout(this);
    raiz->setContentsMargins(28, 24, 28, 24);
    raiz->setSpacing(18);

    raiz->addWidget(Componentes::crearCabeceraPagina(
        QStringLiteral("mando"), QStringLiteral("Modo Manual"),
        QStringLiteral("Ordena las piezas y completa el tablero.")));

    tablero = new WidgetTablero(LADO_TABLERO);
    connect(tablero, &WidgetTablero::piezaPulsada, this, &PaginaManual::alPulsarPieza);

    auto* tarjeta = new Tarjeta(QStringLiteral("Información de la partida"));
    tarjeta->setMinimumWidth(330);
    auto* filas = new QGridLayout;
    filas->setHorizontalSpacing(12);
    filas->setVerticalSpacing(8);
    filas->setColumnStretch(1, 1);
    tarjeta->cuerpo()->addLayout(filas);

    comboNivel = new QComboBox;
    for (const auto& nivel : niveles) {
        comboNivel->addItem(QString::fromStdString(nivel->obtenerNombre()));
        comboNivel->setItemData(comboNivel->count() - 1,
                                QString::fromStdString(nivel->obtenerDescripcion()),
                                Qt::ToolTipRole);
    }
    comboNivel->setMinimumWidth(120);
    comboTamano = new QComboBox;
    comboTamano->setMinimumWidth(120);

    auto crearValor = [] {
        auto* etiqueta = new QLabel;
        etiqueta->setObjectName(QStringLiteral("valorInfo"));
        return etiqueta;
    };
    etiquetaMovimientos = crearValor();
    etiquetaSugerencias = crearValor();
    etiquetaPuntos = crearValor();

    struct FilaInfo {
        const char* icono;
        const char* texto;
        QWidget* valor;
    };
    const FilaInfo datos[] = {
        {"capas", "Nivel:", comboNivel},
        {"cuadricula", "Tamaño:", comboTamano},
        {"pasos", "Movimientos:", etiquetaMovimientos},
        {"bombilla", "Sugerencias:", etiquetaSugerencias},
        {"estrella", "Puntos:", etiquetaPuntos},
    };
    int fila = 0;
    for (const FilaInfo& dato : datos) {
        if (fila > 0) filas->addWidget(Componentes::crearSeparador(), fila++, 0, 1, 3);
        filas->addWidget(Componentes::crearIcono(QString::fromUtf8(dato.icono), Estilo::ROSA, 22),
                         fila, 0);
        auto* texto = new QLabel(QString::fromUtf8(dato.texto));
        texto->setObjectName(QStringLiteral("etiquetaInfo"));
        filas->addWidget(texto, fila, 1);
        filas->addWidget(dato.valor, fila, 2, Qt::AlignRight);
        ++fila;
    }

    botonNuevo = new QPushButton(QStringLiteral(" Nuevo juego"));
    botonNuevo->setObjectName(QStringLiteral("primario"));
    botonNuevo->setIcon(Iconos::icono(QStringLiteral("reproducir"), Qt::white, QColor(), 20));
    botonNuevo->setIconSize(QSize(20, 20));
    botonNuevo->setCursor(Qt::PointingHandCursor);
    connect(botonNuevo, &QPushButton::clicked, this, [this] { iniciarPartidaNueva(); });

    botonSugerir = new QPushButton(QStringLiteral(" Sugerir movimiento"));
    botonSugerir->setObjectName(QStringLiteral("secundario"));
    botonSugerir->setIcon(Iconos::icono(QStringLiteral("bombilla"), Estilo::ROSA_OSCURO, QColor(), 20));
    botonSugerir->setIconSize(QSize(20, 20));
    botonSugerir->setCursor(Qt::PointingHandCursor);
    connect(botonSugerir, &QPushButton::clicked, this, &PaginaManual::alSugerir);

    auto* rejilla = new QGridLayout;
    rejilla->setHorizontalSpacing(24);
    rejilla->setVerticalSpacing(16);
    rejilla->addWidget(tablero, 0, 0, Qt::AlignTop | Qt::AlignLeft);
    rejilla->addWidget(tarjeta, 0, 1, Qt::AlignTop);
    rejilla->addWidget(botonNuevo, 1, 0);
    rejilla->addWidget(botonSugerir, 1, 1);
    rejilla->setColumnMinimumWidth(0, LADO_TABLERO);
    rejilla->setColumnStretch(1, 1);
    raiz->addLayout(rejilla);

    etiquetaMensaje = new QLabel;
    etiquetaMensaje->setObjectName(QStringLiteral("mensaje"));
    etiquetaMensaje->setWordWrap(true);
    raiz->addWidget(etiquetaMensaje);
    raiz->addStretch(1);

    // Los combos se conectan al final para que llenarlos no dispare partidas nuevas.
    rellenarTamanos();
    connect(comboNivel, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this](int) { alElegirNivel(); });
    connect(comboTamano, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this](int) { iniciarPartidaNueva(); });
}

const Nivel& PaginaManual::nivelActual() const { return *niveles[comboNivel->currentIndex()]; }

int PaginaManual::tamanoActual() const {
    const int tamano = comboTamano->currentData().toInt();
    return tamano > 0 ? tamano : Tablero::TAMANO_MINIMO;
}

void PaginaManual::rellenarTamanos() {
    const int previo = comboTamano->currentData().toInt();
    const QSignalBlocker bloqueo(comboTamano);
    comboTamano->clear();
    for (int tamano = Tablero::TAMANO_MINIMO; tamano <= Tablero::TAMANO_MAXIMO; ++tamano) {
        if (nivelActual().admiteTamano(tamano)) {
            comboTamano->addItem(QStringLiteral("%1 x %1").arg(tamano), tamano);
        }
    }
    const int indice = comboTamano->findData(previo);
    comboTamano->setCurrentIndex(indice >= 0 ? indice : 0);
}

void PaginaManual::alElegirNivel() {
    rellenarTamanos();
    iniciarPartida();
    sonidos.reproducir(Sonido::NuevoJuego);
    mostrarMensaje(QString::fromStdString(nivelActual().obtenerNombre()) + QStringLiteral(": ") +
                   QString::fromStdString(nivelActual().obtenerDescripcion()) + QStringLiteral("."));
}

void PaginaManual::iniciarPartida() {
    QApplication::setOverrideCursor(Qt::WaitCursor);
    const bool generada = sesion.iniciar(nivelActual(), tamanoActual());
    QApplication::restoreOverrideCursor();

    tablero->establecerPiezaResaltada(-1);
    if (!generada) {
        QMessageBox::warning(this, QStringLiteral("Puzzle Deslizante"),
                             QStringLiteral("No se pudo generar un tablero. Intenta de nuevo."));
    }
    actualizar();
}

void PaginaManual::iniciarPartidaNueva() {
    iniciarPartida();
    sonidos.reproducir(Sonido::NuevoJuego);
    mostrarMensaje(QStringLiteral("Nuevo juego iniciado (el anterior no suma puntos)."));
}

void PaginaManual::actualizar() {
    if (sesion.estaActiva()) tablero->establecerTablero(sesion.obtenerTablero());
    const bool jugable = sesion.estaActiva() && !sesion.estaResuelto();
    tablero->establecerInteractivo(jugable);
    botonSugerir->setEnabled(jugable);

    etiquetaMovimientos->setText(QString::number(sesion.obtenerMovimientos()));
    const int maximo = sesion.obtenerSugerenciasMaximas();
    if (maximo == Nivel::ILIMITADAS) {
        etiquetaSugerencias->setText(
            QStringLiteral("%1 / ∞").arg(sesion.obtenerSugerenciasUsadas()));
    } else {
        etiquetaSugerencias->setText(
            QStringLiteral("%1 / %2").arg(sesion.obtenerSugerenciasUsadas()).arg(maximo));
    }
    etiquetaPuntos->setText(QString::number(sesion.calcularPuntos()));
}

void PaginaManual::mostrarMensaje(const QString& texto) { etiquetaMensaje->setText(texto); }

void PaginaManual::alPulsarPieza(int posicion) {
    tablero->establecerPiezaResaltada(-1);
    switch (sesion.mover(posicion)) {
        case ResultadoMovimiento::Invalido:
            sonidos.reproducir(Sonido::Invalido);
            mostrarMensaje(QStringLiteral(
                "Movimiento inválido: la pieza debe estar junto al espacio vacío."));
            break;
        case ResultadoMovimiento::Valido:
            sonidos.reproducir(Sonido::Mover);
            mostrarMensaje(QString());
            actualizar();
            break;
        case ResultadoMovimiento::Resuelto:
            sonidos.reproducir(Sonido::Mover);
            actualizar();
            alTerminar();
            break;
    }
}

void PaginaManual::alSugerir() {
    QApplication::setOverrideCursor(Qt::WaitCursor);
    const ResultadoSugerencia sugerencia = sesion.sugerir();
    QApplication::restoreOverrideCursor();

    switch (sugerencia.estado) {
        case EstadoSugerencia::Obtenida: {
            const int tamano = sesion.obtenerTamano();
            const int fila = sugerencia.posicion / tamano;
            const int columna = sugerencia.posicion % tamano;
            const int pieza = sesion.obtenerTablero().obtenerCasilla(fila, columna);
            tablero->establecerPiezaResaltada(sugerencia.posicion);
            sonidos.reproducir(Sonido::Sugerencia);
            mostrarMensaje(QStringLiteral("Sugerencia: mueve la pieza %1 (fila %2, columna %3).")
                               .arg(pieza)
                               .arg(fila + 1)
                               .arg(columna + 1));
            break;
        }
        case EstadoSugerencia::SinSugerenciasRestantes:
            sonidos.reproducir(Sonido::Invalido);
            mostrarMensaje(QStringLiteral("Ya no te quedan sugerencias en este nivel."));
            break;
        case EstadoSugerencia::NoDisponible:
            sonidos.reproducir(Sonido::Invalido);
            mostrarMensaje(QStringLiteral("No hay sugerencia disponible."));
            break;
    }
    actualizar();
}

void PaginaManual::alTerminar() {
    const int puntos = sesion.calcularPuntos();
    sonidos.reproducir(Sonido::Victoria);
    mostrarMensaje(QStringLiteral("¡Puzzle resuelto! Pulsa «Nuevo juego» para jugar otra vez."));
    QMessageBox::information(
        this, QStringLiteral("¡Puzzle resuelto!"),
        QStringLiteral("Tus movimientos: %1\nMovimientos óptimos: %2\nSugerencias usadas: %3\n\n"
                       "Puntos obtenidos: %4")
            .arg(sesion.obtenerMovimientos())
            .arg(sesion.obtenerMovimientosOptimos())
            .arg(sesion.obtenerSugerenciasUsadas())
            .arg(puntos));
    emit partidaResuelta(puntos);
}
