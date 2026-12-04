#pragma once
#include <QWidget>

/** Pantalla "Inicio": bienvenida con accesos directos a las secciones principales. */
class PaginaInicio : public QWidget {
    Q_OBJECT

public:
    explicit PaginaInicio(QWidget* padre = nullptr);

signals:
    void abrirModoManual();
    void abrirModoInteligente();
    void abrirClasificacion();
};
