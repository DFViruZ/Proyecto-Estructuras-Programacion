#pragma once
#include <memory>
#include <vector>

#include <QWidget>

#include "Nivel.hpp"
#include "RegistroPuntos.hpp"

class GestorSonidos;
class PaginaClasificacion;
class PaginaComoJugar;
class PaginaInicio;
class PaginaInteligente;
class PaginaManual;
class QButtonGroup;
class QPushButton;
class QStackedWidget;

/**
 * Ventana principal: barra lateral de navegación a la izquierda y la pantalla activa
 * (inicio, modo manual, modo inteligente, clasificación o cómo jugar) a la derecha.
 */
class VentanaPrincipal : public QWidget {
    Q_OBJECT

public:
    // 'registro' y 'niveles' deben existir mientras exista la ventana.
    VentanaPrincipal(RegistroPuntos& registro, const std::vector<std::unique_ptr<Nivel>>& niveles,
                     QWidget* padre = nullptr);

private:
    enum IndicePagina { Inicio, Manual, Inteligente, Clasificacion, ComoJugar };

    QStackedWidget* paginas = nullptr;
    QButtonGroup* grupoNavegacion = nullptr;
    QPushButton* botonesNavegacion[5] = {nullptr, nullptr, nullptr, nullptr, nullptr};
    QPushButton* botonSonido = nullptr;
    GestorSonidos* sonidos = nullptr;
    PaginaInicio* paginaInicio = nullptr;
    PaginaManual* paginaManual = nullptr;
    PaginaInteligente* paginaInteligente = nullptr;
    PaginaClasificacion* paginaClasificacion = nullptr;
    PaginaComoJugar* paginaComoJugar = nullptr;

    QWidget* crearBarraLateral();
    // Cambia el texto y el icono del botón según los sonidos estén activados o silenciados.
    void actualizarBotonSonido();
    // Muestra una pantalla y marca su botón en la barra lateral.
    void irAPagina(int indice);
};
