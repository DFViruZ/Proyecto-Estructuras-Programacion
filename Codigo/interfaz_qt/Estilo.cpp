#include "Estilo.hpp"

namespace Estilo {

QString hojaDeEstilos() {
    return QString::fromUtf8(R"qss(
* {
    font-family: "Segoe UI", "Noto Sans", "Helvetica Neue", Arial, sans-serif;
    font-size: 14px;
    color: #4E2A49;
}

#raiz {
    background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #FFF4F9, stop:1 #FBE2EE);
}

QDialog, QMessageBox {
    background: #FFF6FA;
}

QToolTip {
    background: #FFF6FA;
    color: #4E2A49;
    border: 1px solid #E7BCD2;
    padding: 4px;
}

/* ---------- Barra lateral ---------- */
#barraLateral {
    background: #FEF7FA;
    border: none;
    border-right: 1px solid #F3D3E2;
}

QLabel#nombreApp {
    font-size: 20px;
    font-weight: 700;
    color: #5E2A5A;
}

QPushButton#nav {
    text-align: left;
    padding: 10px 14px;
    border: none;
    border-radius: 10px;
    background: transparent;
    color: #5E2A5A;
    font-size: 15px;
}
QPushButton#nav:hover {
    background: #FBE3EE;
}
QPushButton#nav:checked {
    color: white;
    font-weight: 600;
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #E58EB9, stop:1 #D56EA3);
}

/* ---------- Títulos ---------- */
QLabel#titulo {
    font-size: 30px;
    font-weight: 700;
    color: #5E2A5A;
}
QLabel#subtitulo {
    font-size: 14px;
    color: #7D5B73;
}
QLabel#mensaje {
    font-size: 14px;
    color: #7D5B73;
}

/* ---------- Tarjetas ---------- */
QFrame#tarjeta {
    background: #FFF9FC;
    border: 1px solid #F0CADB;
    border-radius: 12px;
}
QLabel#cabeceraTarjeta {
    background: #F7D5E5;
    color: #5E2A5A;
    font-weight: 700;
    font-size: 15px;
    padding: 8px 12px;
    border: none;
    border-top-left-radius: 11px;
    border-top-right-radius: 11px;
}
QLabel#etiquetaInfo {
    font-size: 14px;
    color: #4E2A49;
}
QLabel#valorInfo {
    font-size: 17px;
    font-weight: 700;
    color: #5E2A5A;
}
QLabel#pasoActual {
    font-size: 18px;
    font-weight: 700;
    color: #5E2A5A;
}
QFrame#separador {
    background: #F3D9E6;
    border: none;
    min-height: 1px;
    max-height: 1px;
}

/* ---------- Botones ---------- */
QPushButton {
    padding: 6px 16px;
    border-radius: 8px;
    background: #FFF8FB;
    border: 1px solid #E7AFCB;
    color: #5E2A5A;
}
QPushButton:hover {
    background: #FCE7F1;
}
QPushButton:disabled {
    color: #C9A9BA;
    background: #F6E6EE;
    border: 1px solid #F0D8E4;
}

QPushButton#primario {
    color: white;
    font-weight: 600;
    font-size: 15px;
    padding: 10px 18px;
    border-radius: 10px;
    border: 1px solid #C25A92;
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #E283B2, stop:1 #CE6399);
}
QPushButton#primario:hover {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #EC93BE, stop:1 #D673A5);
}
QPushButton#primario:pressed {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #CE6399, stop:1 #BC4F89);
}
QPushButton#primario:disabled {
    color: white;
    background: #EBC5D8;
    border: 1px solid #EBC5D8;
}

QPushButton#secundario {
    color: #5E2A5A;
    font-weight: 600;
    font-size: 15px;
    padding: 10px 18px;
    border-radius: 10px;
    background: #FFF8FB;
    border: 1.5px solid #E7AFCB;
}
QPushButton#secundario:hover {
    background: #FCE7F1;
}
QPushButton#secundario:pressed {
    background: #F8D3E4;
}
QPushButton#secundario:disabled {
    color: #C9A9BA;
    background: #F6E6EE;
    border: 1.5px solid #F0D8E4;
}

QPushButton#pequeno {
    padding: 4px 12px;
    font-size: 13px;
}

/* ---------- Tarjetas de acción de la pantalla de inicio ---------- */
QPushButton#tarjetaAccion {
    background: #FFF9FC;
    border: 1px solid #F0CADB;
    border-radius: 14px;
    padding: 0px;
}
QPushButton#tarjetaAccion:hover {
    background: #FCE7F1;
    border: 1px solid #E7AFCB;
}
QLabel#tituloAccion {
    font-size: 16px;
    font-weight: 700;
    color: #5E2A5A;
}
QLabel#descripcionAccion {
    font-size: 13px;
    color: #7D5B73;
}

/* ---------- Campos ---------- */
QComboBox {
    background: white;
    border: 1px solid #E7BCD2;
    border-radius: 8px;
    padding: 4px 10px;
    color: #4E2A49;
    min-height: 22px;
}
QComboBox QAbstractItemView {
    background: white;
    color: #4E2A49;
    selection-background-color: #F8D3E4;
    selection-color: #4E2A49;
    border: 1px solid #E7BCD2;
    outline: 0;
}

QLineEdit {
    background: white;
    border: 1px solid #E7BCD2;
    border-radius: 8px;
    padding: 6px 10px;
    color: #4E2A49;
    selection-background-color: #F8D3E4;
    selection-color: #4E2A49;
}
QLineEdit:focus {
    border: 1px solid #D56EA3;
}
QLineEdit:disabled {
    background: #F6E6EE;
    color: #C9A9BA;
    border: 1px solid #F0D8E4;
}

QRadioButton {
    spacing: 8px;
    color: #4E2A49;
}
QRadioButton::indicator {
    width: 14px;
    height: 14px;
    border-radius: 9px;
    border: 2px solid #D56EA3;
    background: white;
}
QRadioButton::indicator:checked {
    background: qradialgradient(cx:0.5, cy:0.5, radius:0.5, fx:0.5, fy:0.5,
                                stop:0 #D56EA3, stop:0.5 #D56EA3, stop:0.6 white, stop:1 white);
}

/* ---------- Tabla de clasificación ---------- */
QTableWidget {
    background: #FFFBFD;
    alternate-background-color: #FCEBF3;
    border: 1px solid #F0CADB;
    border-radius: 8px;
    gridline-color: #F3D9E6;
    color: #4E2A49;
    font-size: 15px;
}
QTableWidget::item {
    padding: 6px;
    color: #4E2A49;
}
QHeaderView {
    background: transparent;
}
QHeaderView::section {
    background: #F3C8DC;
    color: #5E2A5A;
    font-weight: 700;
    font-size: 15px;
    padding: 8px;
    border: none;
    border-right: 1px solid #EBB4CF;
}

/* ---------- Áreas con desplazamiento ---------- */
QScrollArea {
    background: transparent;
    border: none;
}
QWidget#contenidoScroll {
    background: transparent;
}
QScrollBar:vertical {
    background: transparent;
    width: 10px;
    margin: 2px;
}
QScrollBar::handle:vertical {
    background: #EBB4CF;
    border-radius: 4px;
    min-height: 30px;
}
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
    height: 0px;
}
)qss");
}

}  // namespace Estilo
