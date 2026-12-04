#include "Iconos.hpp"

#include <QByteArray>
#include <QPainter>
#include <QSvgRenderer>

namespace {

// Trazos SVG de cada icono en una cuadrícula de 24 x 24.
// El texto COLOR se reemplaza por el color pedido al dibujar.
struct DefinicionIcono {
    const char* nombre;
    const char* trazos;
};

const DefinicionIcono DEFINICIONES[] = {
    {"puzzle", R"svg(<path d="M7 6H9V4.5a2 2 0 1 1 4 0V6H17a1 1 0 0 1 1 1V10H19.5a2 2 0 1 1 0 4H18V18a1 1 0 0 1-1 1H7a1 1 0 0 1-1-1V7a1 1 0 0 1 1-1Z"/>)svg"},
    {"inicio", R"svg(<path d="M3 11.5 12 4l9 7.5"/><path d="M5.5 10v9a1 1 0 0 0 1 1H10v-5h4v5h3.5a1 1 0 0 0 1-1v-9"/>)svg"},
    {"mando", R"svg(<path d="M7 7h10a4 4 0 0 1 4 4.2l-.6 4.2a2.4 2.4 0 0 1-4.2 1.2L14.6 15H9.4l-1.6 1.6a2.4 2.4 0 0 1-4.2-1.2L3 11.2A4 4 0 0 1 7 7Z"/><path d="M8 9.5v3M6.5 11h3"/><circle cx="15.6" cy="10" r=".7" fill="COLOR"/><circle cx="17.6" cy="12" r=".7" fill="COLOR"/>)svg"},
    {"cerebro", R"svg(<path d="M12 5.2C11.2 3.6 8.6 3.4 7.5 5 5.6 5 4.5 6.8 5 8.4 3.4 9.4 3.4 12 5 13 4.6 15 6.1 16.9 8 16.7 8.8 18.6 11 18.8 12 17.6Z"/><path d="M12 5.2C12.8 3.6 15.4 3.4 16.5 5 18.4 5 19.5 6.8 19 8.4 20.6 9.4 20.6 12 19 13 19.4 15 17.9 16.9 16 16.7 15.2 18.6 13 18.8 12 17.6Z"/><path d="M12 5.2v12.4"/><path d="M7.5 9.5c1.3 0 2.2.6 2.7 1.8M16.5 9.5c-1.3 0-2.2.6-2.7 1.8M8 13.5c1 .1 1.8.6 2.2 1.4M16 13.5c-1 .1-1.8.6-2.2 1.4"/>)svg"},
    {"trofeo", R"svg(<path d="M8 4h8v6a4 4 0 0 1-8 0V4Z"/><path d="M8 6H5.5a.5.5 0 0 0-.5.5C5 9 6.5 10.5 8.3 10.8M16 6h2.5a.5.5 0 0 1 .5.5c0 2.5-1.5 4-3.3 4.3"/><path d="M12 14v3M9.5 17h5v3h-5ZM8 20.5h8"/>)svg"},
    {"libro", R"svg(<path d="M12 6.5C10 5 7 4.5 3.5 5v13c3.5-.500 6.5 0 8.5 1.5 2-1.5 5-2 8.5-1.5V5C17 4.5 14 5 12 6.5Z"/><path d="M12 6.5v13"/>)svg"},
    {"capas", R"svg(<path d="m12 3.5 9 4.5-9 4.5-9-4.5Z"/><path d="m3 12.2 9 4.5 9-4.5"/><path d="m3 16.4 9 4.5 9-4.5"/>)svg"},
    {"cuadricula", R"svg(<rect x="3.5" y="3.5" width="7" height="7" rx="1.5"/><rect x="13.5" y="3.5" width="7" height="7" rx="1.5"/><rect x="3.5" y="13.5" width="7" height="7" rx="1.5"/><rect x="13.5" y="13.5" width="7" height="7" rx="1.5"/>)svg"},
    {"pasos", R"svg(<ellipse cx="8.5" cy="14.5" rx="2.6" ry="4" transform="rotate(-12 8.5 14.5)"/><ellipse cx="15.5" cy="9.5" rx="2.6" ry="4" transform="rotate(12 15.5 9.5)"/><path d="M7.5 20.5h2.2M14.3 15.5h2.2"/>)svg"},
    {"bombilla", R"svg(<path d="M9.5 18h5M10.5 21h3"/><path d="M12 3a6 6 0 0 0-3.5 10.9c.6.5 1 1.2 1 2.1h5c0-.9.4-1.6 1-2.1A6 6 0 0 0 12 3Z"/>)svg"},
    {"estrella", R"svg(<path d="m12 3.5 2.6 5.4 5.9.8-4.3 4.1 1 5.9L12 16.9l-5.2 2.8 1-5.9L3.5 9.7l5.9-.8Z"/>)svg"},
    {"usuario", R"svg(<circle cx="12" cy="8" r="3.5"/><path d="M5 20c.5-4 3.5-6 7-6s6.5 2 7 6"/>)svg"},
    {"guardar", R"svg(<path d="M5 4h11l3 3v12a1 1 0 0 1-1 1H6a1 1 0 0 1-1-1V4Z"/><path d="M8 4v5h7V4M8 20v-6h8v6"/>)svg"},
    {"reproducir", R"svg(<path d="M7 5l12 7-12 7Z" fill="COLOR"/>)svg"},
    {"pausa", R"svg(<rect x="6" y="5" width="4" height="14" rx="1" fill="COLOR"/><rect x="14" y="5" width="4" height="14" rx="1" fill="COLOR"/>)svg"},
    {"izquierda", R"svg(<path d="m15 5-7 7 7 7"/>)svg"},
    {"derecha", R"svg(<path d="m9 5 7 7-7 7"/>)svg"},
    {"mezclar", R"svg(<path d="M3 7h3.5c3 0 4 2 5.5 5s2.5 5 5.5 5H21"/><path d="m18 14 3 3-3 3"/><path d="M3 17h3.5c1.5 0 2.5-.500 3.5-1.7M14 8.7c.8-1 1.7-1.7 3.5-1.7H21"/><path d="m18 4 3 3-3 3"/>)svg"},
    {"altavoz", R"svg(<path d="M4 9.5h3.5L12 6v12l-4.5-3.5H4Z"/><path d="M15.5 9.5a3.5 3.5 0 0 1 0 5M18 7a7 7 0 0 1 0 10"/>)svg"},
    {"silencio", R"svg(<path d="M4 9.5h3.5L12 6v12l-4.5-3.5H4Z"/><path d="m16 9.5 5 5M21 9.5l-5 5"/>)svg"},
    {"visto", R"svg(<path d="m5 12.5 4.5 4.5L19 7.5"/>)svg"},
};

// Se dibuja al doble de resolución para que se vea nítido en pantallas de alta densidad.
constexpr double ESCALA_PIXELES = 2.0;

}  // namespace

namespace Iconos {

QPixmap pixmap(const QString& nombre, const QColor& color, int lado, double grosor) {
    QString trazos;
    for (const DefinicionIcono& definicion : DEFINICIONES) {
        if (nombre == QLatin1String(definicion.nombre)) {
            trazos = QString::fromUtf8(definicion.trazos);
            break;
        }
    }

    const int ladoReal = static_cast<int>(lado * ESCALA_PIXELES);
    QPixmap resultado(ladoReal, ladoReal);
    resultado.fill(Qt::transparent);
    resultado.setDevicePixelRatio(ESCALA_PIXELES);
    if (trazos.isEmpty()) return resultado;

    const QString colorTexto = color.name();
    trazos.replace(QStringLiteral("COLOR"), colorTexto);
    const QString svg =
        QStringLiteral(
            "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 24 24\" fill=\"none\" "
            "stroke=\"%1\" stroke-width=\"%2\" stroke-linecap=\"round\" "
            "stroke-linejoin=\"round\">%3</svg>")
            .arg(colorTexto)
            .arg(grosor)
            .arg(trazos);

    QSvgRenderer renderizador(svg.toUtf8());
    QPainter pintor(&resultado);
    renderizador.render(&pintor, QRectF(0, 0, lado, lado));
    return resultado;
}

QIcon icono(const QString& nombre, const QColor& color, const QColor& colorMarcado, int lado) {
    QIcon resultado;
    const QPixmap normal = pixmap(nombre, color, lado);
    resultado.addPixmap(normal, QIcon::Normal, QIcon::Off);
    resultado.addPixmap(normal, QIcon::Active, QIcon::Off);
    if (colorMarcado.isValid()) {
        const QPixmap marcado = pixmap(nombre, colorMarcado, lado);
        resultado.addPixmap(marcado, QIcon::Normal, QIcon::On);
        resultado.addPixmap(marcado, QIcon::Active, QIcon::On);
    }
    return resultado;
}

}  // namespace Iconos
