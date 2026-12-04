#pragma once
#include <memory>
#include <vector>

#include <QWidget>

#include "Nivel.hpp"

/** Pantalla "Cómo jugar": reglas del juego, niveles, puntuación y modo inteligente. */
class PaginaComoJugar : public QWidget {
    Q_OBJECT

public:
    explicit PaginaComoJugar(const std::vector<std::unique_ptr<Nivel>>& niveles,
                             QWidget* padre = nullptr);
};
