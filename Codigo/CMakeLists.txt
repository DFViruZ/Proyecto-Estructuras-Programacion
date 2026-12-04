cmake_minimum_required(VERSION 3.16)
project(PuzzleDeslizante LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(MSVC)
    add_compile_options(/utf-8)  # el código fuente está en UTF-8 (tildes, ñ, ∞)
endif()

# ---------- Núcleo del juego (sin consola ni interfaz gráfica) ----------
add_library(nucleo STATIC
    Tablero.cpp
    Nivel.cpp
    Puntuacion.cpp
    GeneradorTablero.cpp
    Solucionador.cpp
    RegistroPuntos.cpp
    SesionManual.cpp
    SesionInteligente.cpp
)
target_include_directories(nucleo PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# ---------- Versión de consola (la original) ----------
add_executable(PuzzleConsola
    main.cpp
    Partida.cpp
    InterfazConsola.cpp
)
target_link_libraries(PuzzleConsola PRIVATE nucleo)

# ---------- Pruebas de la lógica de las sesiones (sin Qt) ----------
enable_testing()
add_executable(PruebasSesiones pruebas/pruebas_sesiones.cpp)
target_link_libraries(PruebasSesiones PRIVATE nucleo)
add_test(NAME PruebasSesiones COMMAND PruebasSesiones)

# ---------- Interfaz gráfica con Qt (Qt 6 o Qt 5.15) ----------
find_package(QT NAMES Qt6 Qt5 QUIET COMPONENTS Widgets Svg Multimedia)
if(DEFINED QT_VERSION_MAJOR)
    find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Svg Multimedia)
    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTORCC ON)  # incluye los sonidos (.wav) de recursos.qrc en el ejecutable

    add_executable(PuzzleDeslizanteQt WIN32
        interfaz_qt/main_qt.cpp
        interfaz_qt/VentanaPrincipal.cpp
        interfaz_qt/PaginaInicio.cpp
        interfaz_qt/PaginaManual.cpp
        interfaz_qt/PaginaInteligente.cpp
        interfaz_qt/PaginaClasificacion.cpp
        interfaz_qt/PaginaComoJugar.cpp
        interfaz_qt/WidgetTablero.cpp
        interfaz_qt/Componentes.cpp
        interfaz_qt/Estilo.cpp
        interfaz_qt/Iconos.cpp
        interfaz_qt/GestorSonidos.cpp
        interfaz_qt/recursos.qrc
    )
    target_include_directories(PuzzleDeslizanteQt PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/interfaz_qt)
    target_link_libraries(PuzzleDeslizanteQt PRIVATE
        nucleo
        Qt${QT_VERSION_MAJOR}::Widgets
        Qt${QT_VERSION_MAJOR}::Svg
        Qt${QT_VERSION_MAJOR}::Multimedia)
else()
    message(WARNING "No se encontró Qt (módulos Widgets, Svg y Multimedia): solo se compilan la consola y las pruebas.")
endif()
