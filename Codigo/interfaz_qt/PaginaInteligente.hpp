#pragma once
#include <QWidget>

#include "SesionInteligente.hpp"

class GestorSonidos;
class QComboBox;
class QLabel;
class QPushButton;
class QRadioButton;
class QTimer;
class WidgetTablero;

/**
 * Pantalla "Modo inteligente": se elige el estado inicial, la meta y el tamaño, el programa
 * encuentra la solución óptima con A* y se reproduce paso a paso.
 */
class PaginaInteligente : public QWidget {
    Q_OBJECT

public:
    // 'sonidos' debe existir mientras exista la pantalla.
    explicit PaginaInteligente(GestorSonidos& sonidos, QWidget* padre = nullptr);

    // Detiene la reproducción automática de la solución (si está en marcha).
    void detenerReproduccion();

private:
    GestorSonidos& sonidos;
    SesionInteligente sesion;
    int seleccionInicio = -1;
    int seleccionMeta = -1;

    WidgetTablero* tableroInicio = nullptr;
    WidgetTablero* tableroMeta = nullptr;
    WidgetTablero* tableroSolucion = nullptr;
    QRadioButton* radioInicioAleatorio = nullptr;
    QRadioButton* radioInicioPersonalizado = nullptr;
    QRadioButton* radioMetaEstandar = nullptr;
    QRadioButton* radioMetaPersonalizada = nullptr;
    QComboBox* comboTamano = nullptr;
    QPushButton* botonMezclar = nullptr;
    QPushButton* botonGenerar = nullptr;
    QPushButton* botonAnterior = nullptr;
    QPushButton* botonReproducir = nullptr;
    QPushButton* botonSiguiente = nullptr;
    QLabel* etiquetaAyuda = nullptr;
    QLabel* etiquetaEstado = nullptr;
    QLabel* etiquetaPaso = nullptr;
    QLabel* etiquetaDetallePaso = nullptr;
    QTimer* temporizador = nullptr;

    void construirInterfaz();
    void conectarEventos();
    // Actualiza todos los controles con el estado de la sesión.
    void refrescar();
    void reiniciarSelecciones();
    // Maneja un clic sobre una pieza de un tablero editable (intercambia dos piezas).
    void alPulsarEditable(bool esInicio, int posicion);
    void alCambiarTamano();
    void alGenerar();
    void alReproducir();
    void alTemporizador();
};
