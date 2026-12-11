#include "tabela_model.hpp"

#include <QLocale>

void TabelaModel::definirParcelas(std::vector<financiamento::Parcela> parcelas) {
    beginResetModel();
    parcelas_ = std::move(parcelas);
    endResetModel();
}

int TabelaModel::rowCount(const QModelIndex& parent) const {
    return parent.isValid() ? 0 : static_cast<int>(parcelas_.size());
}

int TabelaModel::columnCount(const QModelIndex& parent) const { return parent.isValid() ? 0 : TotalColunas; }

QVariant TabelaModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || index.row() >= rowCount()) return {};

    if (role == Qt::TextAlignmentRole) {
        return index.column() == Numero ? int(Qt::AlignCenter) : int(Qt::AlignRight | Qt::AlignVCenter);
    }
    if (role != Qt::DisplayRole) return {};

    const auto& p = parcelas_[static_cast<std::size_t>(index.row())];
    switch (index.column()) {
        case Numero: return p.numero;
        case Prestacao: return formatarReais(p.prestacao);
        case Juros: return formatarReais(p.juros);
        case Amortizacao: return formatarReais(p.amortizacao);
        case Saldo: return formatarReais(p.saldoDevedor);
        default: return {};
    }
}

QVariant TabelaModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role != Qt::DisplayRole) return {};
    if (orientation == Qt::Vertical) return {};
    switch (section) {
        case Numero: return tr("Mês");
        case Prestacao: return tr("Prestação");
        case Juros: return tr("Juros");
        case Amortizacao: return tr("Amortização");
        case Saldo: return tr("Saldo devedor");
        default: return {};
    }
}

QString TabelaModel::formatarReais(financiamento::Centavos valor) {
    static const QLocale brasil(QLocale::Portuguese, QLocale::Brazil);
    return QStringLiteral("R$ ") + brasil.toString(static_cast<double>(valor) / 100.0, 'f', 2);
}

QString TabelaModel::paraCsv() const {
    static const QLocale brasil(QLocale::Portuguese, QLocale::Brazil);
    const auto numero = [](financiamento::Centavos v) { return brasil.toString(static_cast<double>(v) / 100.0, 'f', 2); };
    const auto semMilhar = [&](financiamento::Centavos v) { return numero(v).remove(QLatin1Char('.')); };

    QString csv = QStringLiteral("Mês;Prestação;Juros;Amortização;Saldo devedor\n");
    for (const auto& p : parcelas_) {
        csv += QStringLiteral("%1;%2;%3;%4;%5\n")
                   .arg(p.numero)
                   .arg(semMilhar(p.prestacao), semMilhar(p.juros), semMilhar(p.amortizacao),
                        semMilhar(p.saldoDevedor));
    }
    return csv;
}
