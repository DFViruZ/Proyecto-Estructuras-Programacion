# Proyecto qmake de la interfaz Qt (alternativa a CMakeLists.txt, útil en Qt Creator).
QT       += widgets svg multimedia
CONFIG   += c++17
TARGET    = PuzzleDeslizanteQt
TEMPLATE  = app
msvc:QMAKE_CXXFLAGS += /utf-8

INCLUDEPATH += . interfaz_qt

# Núcleo del juego
SOURCES += \
    Tablero.cpp Nivel.cpp Puntuacion.cpp GeneradorTablero.cpp Solucionador.cpp \
    RegistroPuntos.cpp SesionManual.cpp SesionInteligente.cpp
HEADERS += \
    Tablero.hpp Nivel.hpp Puntuacion.hpp GeneradorTablero.hpp Solucionador.hpp Nodo.hpp \
    RegistroPuntos.hpp SesionManual.hpp SesionInteligente.hpp

# Interfaz Qt
SOURCES += \
    interfaz_qt/main_qt.cpp interfaz_qt/VentanaPrincipal.cpp interfaz_qt/PaginaInicio.cpp \
    interfaz_qt/PaginaManual.cpp interfaz_qt/PaginaInteligente.cpp \
    interfaz_qt/PaginaClasificacion.cpp interfaz_qt/PaginaComoJugar.cpp \
    interfaz_qt/WidgetTablero.cpp interfaz_qt/Componentes.cpp interfaz_qt/Estilo.cpp \
    interfaz_qt/Iconos.cpp interfaz_qt/GestorSonidos.cpp
HEADERS += \
    interfaz_qt/VentanaPrincipal.hpp interfaz_qt/PaginaInicio.hpp interfaz_qt/PaginaManual.hpp \
    interfaz_qt/PaginaInteligente.hpp interfaz_qt/PaginaClasificacion.hpp \
    interfaz_qt/PaginaComoJugar.hpp interfaz_qt/WidgetTablero.hpp interfaz_qt/Componentes.hpp \
    interfaz_qt/Estilo.hpp interfaz_qt/Iconos.hpp interfaz_qt/GestorSonidos.hpp

# Sonidos (archivos WAV incluidos en el ejecutable)
RESOURCES += interfaz_qt/recursos.qrc
