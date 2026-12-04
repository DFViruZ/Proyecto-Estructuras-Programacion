#include <memory>
#include <vector>

#include <QApplication>

#include "Estilo.hpp"
#include "Nivel.hpp"
#include "RegistroPuntos.hpp"
#include "VentanaPrincipal.hpp"

int main(int argc, char* argv[]) {
    QApplication aplicacion(argc, argv);
    QApplication::setApplicationName(QStringLiteral("Puzzle Deslizante"));
    QApplication::setStyle(QStringLiteral("Fusion"));  // aspecto uniforme en todos los sistemas
    aplicacion.setStyleSheet(Estilo::hojaDeEstilos());

    // Se crean antes que la ventana para que existan mientras ella viva.
    RegistroPuntos registro;  // usa puntuaciones.txt, igual que la versión de consola
    std::vector<std::unique_ptr<Nivel>> niveles;
    niveles.push_back(std::make_unique<NivelUno>());
    niveles.push_back(std::make_unique<NivelDos>());

    VentanaPrincipal ventana(registro, niveles);
    ventana.show();
    return aplicacion.exec();
}
