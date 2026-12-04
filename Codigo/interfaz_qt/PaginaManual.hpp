#pragma once
#include <memory>
#include <vector>

#include <QWidget>

#include "Nivel.hpp"
#include "SesionManual.hpp"

class GestorSonidos;
class QComboBox;
class QLabel;
class QPushButton;
class WidgetTablero;

/** Pantalla "Modo manual": el jugador desliza las piezas con el ratón y puede pedir sugerencias. */
class PaginaManual : public QWidget {
    Q_OBJECT

public:
    // 'niveles' y 'sonidos' deben existir mientras exista la pantalla.
    PaginaManual(const std::vector<std::unique_ptr<Nivel>>& niveles, GestorSonidos& sonidos,
                 QWidget* padre = nullptr);

signals:
    // Se emite al resolver el puzzle, con los puntos obtenidos.
    void partidaResuelta(int puntos);

private:
    const std::vector<std::unique_ptr<Nivel>>& niveles;
    GestorSonidos& sonidos;
    SesionManual sesion;

    WidgetTablero* tablero = nullptr;
    QComboBox* comboNivel = nullptr;
    QComboBox* comboTamano = nullptr;
    QLabel* etiquetaMovimientos = nullptr;
    QLabel* etiquetaSugerencias = nullptr;
    QLabel* etiquetaPuntos = nullptr;
    QLabel* etiquetaMensaje = nullptr;
    QPushButton* botonNuevo = nullptr;
    QPushButton* botonSugerir = nullptr;

    void construirInterfaz();
    const Nivel& nivelActual() const;
    int tamanoActual() const;
    // Llena el combo de tamaños con los que admite el nivel elegido.
    void rellenarTamanos();
    // Genera un tablero nuevo con el nivel y tamaño elegidos.
    void iniciarPartida();
    // Inicia una partida nueva a petición del jugador: suena y avisa que la anterior no suma puntos.
    void iniciarPartidaNueva();
    // Refresca el tablero y los contadores con el estado de la sesión.
    void actualizar();
    void mostrarMensaje(const QString& texto);
    void alElegirNivel();
    void alPulsarPieza(int posicion);
    void alSugerir();
    void alTerminar();
};
