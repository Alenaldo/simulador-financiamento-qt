#pragma once

#include <QMainWindow>

class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QSpinBox;
class QTableView;
class TabelaModel;

class JanelaPrincipal : public QMainWindow {
    Q_OBJECT

public:
    explicit JanelaPrincipal(QWidget* parent = nullptr);

private slots:
    void recalcular();

private:
    QDoubleSpinBox* valor_;
    QDoubleSpinBox* taxa_;
    QSpinBox* meses_;
    QComboBox* sistema_;
    QLabel* resumo_;
    QLabel* comparacao_;
    QTableView* tabela_;
    TabelaModel* model_;
};
