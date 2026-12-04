#include "PaginaComoJugar.hpp"

#include <QLabel>
#include <QScrollArea>
#include <QVBoxLayout>

#include "Componentes.hpp"
#include "Puntuacion.hpp"

namespace {

// Agrega una tarjeta con un párrafo de texto.
void agregarSeccion(QVBoxLayout* destino, const QString& titulo, const QString& texto) {
    auto* tarjeta = new Tarjeta(titulo);
    auto* etiqueta = new QLabel(texto);
    etiqueta->setWordWrap(true);
    etiqueta->setTextFormat(Qt::PlainText);
    tarjeta->cuerpo()->addWidget(etiqueta);
    destino->addWidget(tarjeta);
}

}  // namespace

PaginaComoJugar::PaginaComoJugar(const std::vector<std::unique_ptr<Nivel>>& niveles,
                                 QWidget* padre)
    : QWidget(padre) {
    auto* raiz = new QVBoxLayout(this);
    raiz->setContentsMargins(28, 24, 28, 24);
    raiz->setSpacing(16);
    raiz->addWidget(Componentes::crearCabeceraPagina(
        QStringLiteral("libro"), QStringLiteral("Cómo jugar"),
        QStringLiteral("Reglas, niveles y puntuación del Puzzle Deslizante.")));

    auto* desplazamiento = new QScrollArea;
    desplazamiento->setWidgetResizable(true);
    desplazamiento->setFrameShape(QFrame::NoFrame);
    desplazamiento->viewport()->setAutoFillBackground(false);

    auto* contenido = new QWidget;
    contenido->setObjectName(QStringLiteral("contenidoScroll"));
    auto* secciones = new QVBoxLayout(contenido);
    secciones->setContentsMargins(0, 0, 8, 0);
    secciones->setSpacing(14);

    agregarSeccion(secciones, QStringLiteral("Objetivo"),
                   QStringLiteral("Ordena las piezas numeradas deslizándolas hacia el espacio vacío "
                                  "hasta que queden en orden (1, 2, 3...) con el espacio vacío al "
                                  "final. Solo se puede mover una pieza que esté junto al espacio "
                                  "vacío."));

    agregarSeccion(secciones, QStringLiteral("Modo manual"),
                   QStringLiteral("Haz clic en una pieza para deslizarla. Con «Sugerir movimiento» "
                                  "se resalta en el tablero la pieza que conviene mover. «Nuevo "
                                  "juego» genera otro tablero; la partida anterior no suma "
                                  "puntos."));

    QString textoNiveles;
    for (const auto& nivel : niveles) {
        if (!textoNiveles.isEmpty()) textoNiveles += QStringLiteral("\n");
        textoNiveles += QString::fromStdString(nivel->obtenerNombre()) + QStringLiteral(": ") +
                        QString::fromStdString(nivel->obtenerDescripcion()) +
                        QStringLiteral(".");
    }
    agregarSeccion(secciones, QStringLiteral("Niveles"), textoNiveles);

    agregarSeccion(
        secciones, QStringLiteral("Puntuación"),
        QStringLiteral("Al resolver el tablero ganas hasta %1 puntos según qué tan cerca quedaste "
                       "del camino más corto: puntos = %1 × (movimientos óptimos ÷ tus movimientos), "
                       "menos la penalización de cada sugerencia usada. En la pantalla "
                       "«Clasificación» guardas tus puntos con un alias; los puntos del mismo "
                       "jugador se acumulan.")
            .arg(Puntuacion::PUNTOS_MAXIMOS));

    agregarSeccion(
        secciones, QStringLiteral("Modo inteligente"),
        QStringLiteral("Elige el estado inicial y la meta (aleatorios o personalizados; en los "
                       "personalizados haz clic en dos piezas para intercambiarlas) y el tamaño "
                       "del tablero. El programa calcula la solución óptima con el algoritmo A* y "
                       "te la muestra paso a paso. Hay combinaciones sin solución: la pantalla te "
                       "avisa cuando eso pasa."));
    secciones->addStretch(1);

    desplazamiento->setWidget(contenido);
    raiz->addWidget(desplazamiento, 1);
}
