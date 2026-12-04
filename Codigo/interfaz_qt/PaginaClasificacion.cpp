#include "PaginaClasificacion.hpp"

#include <QAbstractItemView>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QLocale>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>

#include "Componentes.hpp"
#include "Estilo.hpp"
#include "Iconos.hpp"

PaginaClasificacion::PaginaClasificacion(RegistroPuntos& registro, QWidget* padre)
    : QWidget(padre), registro(registro) {
    construirInterfaz();
    actualizar();
    actualizarPendientes();
}

void PaginaClasificacion::construirInterfaz() {
    auto* raiz = new QVBoxLayout(this);
    raiz->setContentsMargins(28, 24, 28, 24);
    raiz->setSpacing(16);

    raiz->addWidget(Componentes::crearCabeceraPagina(
        QStringLiteral("trofeo"), QStringLiteral("Clasificación de Jugadores"),
        QStringLiteral("Puntuaciones acumuladas, ordenadas de mayor a menor.")));

    tabla = new QTableWidget(0, 4);
    tabla->setHorizontalHeaderLabels({QStringLiteral("#"), QStringLiteral("Alias"),
                                      QStringLiteral("Puntuación"), QStringLiteral("Fecha")});
    tabla->verticalHeader()->setVisible(false);
    tabla->verticalHeader()->setDefaultSectionSize(40);
    tabla->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabla->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    tabla->horizontalHeader()->setHighlightSections(false);
    tabla->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabla->setSelectionMode(QAbstractItemView::NoSelection);
    tabla->setFocusPolicy(Qt::NoFocus);
    tabla->setAlternatingRowColors(true);
    tabla->setShowGrid(true);
    raiz->addWidget(tabla, 1);

    etiquetaVacia = new QLabel(QStringLiteral("Aún no hay puntuaciones registradas."));
    etiquetaVacia->setObjectName(QStringLiteral("mensaje"));
    etiquetaVacia->setAlignment(Qt::AlignCenter);
    raiz->addWidget(etiquetaVacia);

    auto* tarjeta = new Tarjeta(QStringLiteral("Tu puntuación"));
    etiquetaPendientes = new QLabel;
    etiquetaPendientes->setObjectName(QStringLiteral("mensaje"));
    etiquetaPendientes->setWordWrap(true);
    tarjeta->cuerpo()->addWidget(etiquetaPendientes);

    auto* fila = new QHBoxLayout;
    fila->setSpacing(10);
    fila->addWidget(Componentes::crearIcono(QStringLiteral("usuario"), Estilo::ROSA, 26));
    fila->addWidget(new QLabel(QStringLiteral("Alias del jugador:")));
    campoAlias = new QLineEdit;
    campoAlias->setMaxLength(20);
    campoAlias->setPlaceholderText(QStringLiteral("Tu alias"));
    campoAlias->setMinimumWidth(200);
    fila->addWidget(campoAlias, 1);

    botonGuardar = new QPushButton(QStringLiteral(" Guardar puntuación"));
    botonGuardar->setObjectName(QStringLiteral("primario"));
    botonGuardar->setIcon(Iconos::icono(QStringLiteral("guardar"), Qt::white, QColor(), 20));
    botonGuardar->setIconSize(QSize(20, 20));
    botonGuardar->setCursor(Qt::PointingHandCursor);
    fila->addWidget(botonGuardar);
    tarjeta->cuerpo()->addLayout(fila);
    raiz->addWidget(tarjeta);

    connect(botonGuardar, &QPushButton::clicked, this, &PaginaClasificacion::guardarPuntuacion);
    connect(campoAlias, &QLineEdit::returnPressed, this, &PaginaClasificacion::guardarPuntuacion);
}

void PaginaClasificacion::actualizar() {
    const std::vector<JugadorPuntos> jugadores = registro.obtenerReporteOrdenado();
    const QLocale formatoNumero(QLocale::English);  // separador de miles con coma: 3,250

    tabla->setRowCount(static_cast<int>(jugadores.size()));
    for (int fila = 0; fila < static_cast<int>(jugadores.size()); ++fila) {
        const JugadorPuntos& jugador = jugadores[fila];
        const QString textos[] = {QString::number(fila + 1), QString::fromStdString(jugador.alias),
                                  formatoNumero.toString(jugador.puntos),
                                  QString::fromStdString(jugador.fecha)};
        for (int columna = 0; columna < 4; ++columna) {
            auto* celda = new QTableWidgetItem(textos[columna]);
            celda->setTextAlignment(Qt::AlignCenter);
            tabla->setItem(fila, columna, celda);
        }
    }
    etiquetaVacia->setVisible(jugadores.empty());
}

void PaginaClasificacion::establecerPuntosPendientes(int puntos) {
    hayPuntosPendientes = true;
    puntosPendientes = puntos;
    actualizarPendientes();
    campoAlias->setFocus();
}

void PaginaClasificacion::actualizarPendientes() {
    botonGuardar->setEnabled(hayPuntosPendientes);
    campoAlias->setEnabled(hayPuntosPendientes);
    if (hayPuntosPendientes) {
        etiquetaPendientes->setText(
            QStringLiteral("Puntos de tu última partida: %1. Escribe tu alias para guardarlos; "
                           "si ya jugaste antes, se sumarán a tus puntos.")
                .arg(puntosPendientes));
    } else {
        etiquetaPendientes->setText(
            QStringLiteral("Resuelve un tablero en el modo manual para poder guardar tu puntuación."));
    }
}

void PaginaClasificacion::guardarPuntuacion() {
    if (!hayPuntosPendientes) return;

    const QString alias = campoAlias->text().trimmed();
    if (!RegistroPuntos::esAliasValido(alias.toStdString())) {
        QMessageBox::warning(this, QStringLiteral("Alias no válido"),
                             QStringLiteral("Escribe un alias de 1 a 20 caracteres, sin punto y coma."));
        return;
    }
    if (!registro.agregarPuntos(alias.toStdString(), puntosPendientes)) {
        QMessageBox::warning(this, QStringLiteral("Puzzle Deslizante"),
                             QStringLiteral("No se pudo guardar la puntuación en el archivo."));
        return;
    }

    hayPuntosPendientes = false;
    actualizar();
    actualizarPendientes();
    QMessageBox::information(this, QStringLiteral("Puntuación guardada"),
                             QStringLiteral("Puntuación guardada para %1.").arg(alias));
}
