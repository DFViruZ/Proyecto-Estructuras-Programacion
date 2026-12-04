#pragma once
#include <QColor>
#include <QString>

/** Paleta rosa de la aplicación y hoja de estilos (QSS) que se aplica a toda la interfaz. */
namespace Estilo {

// Crea un color a partir de un texto hexadecimal, por ejemplo "#D56EA3".
inline QColor color(const char* codigo) { return QColor(QLatin1String(codigo)); }

inline const QColor TEXTO_OSCURO = color("#5E2A5A");  // títulos y elementos activos
inline const QColor TEXTO = color("#4E2A49");         // texto normal
inline const QColor TEXTO_SUAVE = color("#7D5B73");   // subtítulos y ayudas
inline const QColor ROSA = color("#D56EA3");          // íconos y acentos
inline const QColor ROSA_OSCURO = color("#C45A93");
inline const QColor ROSA_CLARO = color("#F7D5E5");
inline const QColor BORDE = color("#F0CADB");

// Hoja de estilos completa de la aplicación.
QString hojaDeEstilos();

}  // namespace Estilo
