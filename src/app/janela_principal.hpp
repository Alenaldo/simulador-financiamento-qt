#pragma once

#include <QMainWindow>

class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QPushButton;
class QSpinBox;
class QTableView;
class TabelaModel;

class JanelaPrincipal : public QMainWindow {
    Q_OBJECT

public:
    explicit JanelaPrincipal(QWidget* parent = nullptr);

private slots:
    void recalcular();
    void exportarCsv();

private:
    QDoubleSpinBox* valor_;
    QDoubleSpinBox* taxa_;
    QSpinBox* meses_;
    QComboBox* sistema_;
    QLabel* resumo_;
    QLabel* comparacao_;
    QPushButton* exportar_;
    QTableView* tabela_;
    TabelaModel* model_;
};
