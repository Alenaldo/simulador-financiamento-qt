#pragma once

#include <QAbstractTableModel>
#include <vector>

#include "financiamento.hpp"

// Expõe a tabela de amortização para um QTableView.
class TabelaModel : public QAbstractTableModel {
    Q_OBJECT

public:
    enum Coluna { Numero, Prestacao, Juros, Amortizacao, Saldo, TotalColunas };

    using QAbstractTableModel::QAbstractTableModel;

    void definirParcelas(std::vector<financiamento::Parcela> parcelas);

    int rowCount(const QModelIndex& parent = {}) const override;
    int columnCount(const QModelIndex& parent = {}) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    static QString formatarReais(financiamento::Centavos valor);

    // Tabela em CSV no padrão do Excel brasileiro: separador ';' e vírgula decimal, sem "R$".
    QString paraCsv() const;

private:
    std::vector<financiamento::Parcela> parcelas_;
};
