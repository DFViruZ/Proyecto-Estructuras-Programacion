#pragma once
#include <QWidget>

#include "RegistroPuntos.hpp"

class QLabel;
class QLineEdit;
class QPushButton;
class QTableWidget;

/**
 * Pantalla "Clasificación": tabla de jugadores ordenada de mayor a menor puntuación y
 * formulario para guardar los puntos de la última partida con un alias.
 */
class PaginaClasificacion : public QWidget {
    Q_OBJECT

public:
    PaginaClasificacion(RegistroPuntos& registro, QWidget* padre = nullptr);

    // Vuelve a leer el archivo de puntuaciones y redibuja la tabla.
    void actualizar();
    // Deja listos los puntos de una partida terminada para guardarlos con un alias.
    void establecerPuntosPendientes(int puntos);

private:
    RegistroPuntos& registro;
    bool hayPuntosPendientes = false;
    int puntosPendientes = 0;

    QTableWidget* tabla = nullptr;
    QLabel* etiquetaVacia = nullptr;
    QLabel* etiquetaPendientes = nullptr;
    QLineEdit* campoAlias = nullptr;
    QPushButton* botonGuardar = nullptr;

    void construirInterfaz();
    void actualizarPendientes();
    void guardarPuntuacion();
};
