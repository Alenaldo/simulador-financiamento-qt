#include "janela_principal.hpp"

#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFile>
#include <QFileDialog>
#include <QMessageBox>
#include <QPushButton>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QSpinBox>
#include <QTableView>
#include <QVBoxLayout>
#include <cmath>
#include <stdexcept>

#include "financiamento.hpp"
#include "tabela_model.hpp"

using financiamento::Sistema;

JanelaPrincipal::JanelaPrincipal(QWidget* parent)
    : QMainWindow(parent),
      valor_(new QDoubleSpinBox),
      taxa_(new QDoubleSpinBox),
      meses_(new QSpinBox),
      sistema_(new QComboBox),
      resumo_(new QLabel),
      comparacao_(new QLabel),
      exportar_(new QPushButton(tr("Exportar CSV..."))),
      tabela_(new QTableView),
      model_(new TabelaModel(this)) {
    setWindowTitle(tr("Simulador de Financiamento"));

    valor_->setRange(100.0, 100'000'000.0);
    valor_->setPrefix(QStringLiteral("R$ "));
    valor_->setDecimals(2);
    valor_->setSingleStep(1000.0);
    valor_->setGroupSeparatorShown(true);
    valor_->setValue(200'000.0);

    taxa_->setRange(0.0, 20.0);
    taxa_->setSuffix(tr(" % a.m."));
    taxa_->setDecimals(3);
    taxa_->setSingleStep(0.05);
    taxa_->setValue(0.9);

    meses_->setRange(1, 600);
    meses_->setSuffix(tr(" meses"));
    meses_->setValue(360);

    sistema_->addItem(tr("SAC (amortização constante)"), QVariant::fromValue(int(Sistema::Sac)));
    sistema_->addItem(tr("Price (parcelas iguais)"), QVariant::fromValue(int(Sistema::Price)));

    auto* formulario = new QFormLayout;
    formulario->addRow(tr("Valor financiado:"), valor_);
    formulario->addRow(tr("Taxa de juros:"), taxa_);
    formulario->addRow(tr("Prazo:"), meses_);
    formulario->addRow(tr("Sistema:"), sistema_);

    auto* dados = new QGroupBox(tr("Dados do financiamento"));
    dados->setLayout(formulario);

    resumo_->setTextFormat(Qt::RichText);
    comparacao_->setWordWrap(true);
    auto* painelResumo = new QVBoxLayout;
    painelResumo->addWidget(resumo_);
    painelResumo->addWidget(comparacao_);
    painelResumo->addStretch();
    painelResumo->addWidget(exportar_, 0, Qt::AlignRight);
    auto* caixaResumo = new QGroupBox(tr("Resumo"));
    caixaResumo->setLayout(painelResumo);

    auto* topo = new QHBoxLayout;
    topo->addWidget(dados, 1);
    topo->addWidget(caixaResumo, 1);

    tabela_->setModel(model_);
    tabela_->verticalHeader()->hide();
    tabela_->setAlternatingRowColors(true);
    tabela_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    auto* layout = new QVBoxLayout;
    layout->addLayout(topo);
    layout->addWidget(tabela_, 1);
    auto* central = new QWidget;
    central->setLayout(layout);
    setCentralWidget(central);

    connect(valor_, qOverload<double>(&QDoubleSpinBox::valueChanged), this, &JanelaPrincipal::recalcular);
    connect(taxa_, qOverload<double>(&QDoubleSpinBox::valueChanged), this, &JanelaPrincipal::recalcular);
    connect(meses_, qOverload<int>(&QSpinBox::valueChanged), this, &JanelaPrincipal::recalcular);
    connect(sistema_, qOverload<int>(&QComboBox::currentIndexChanged), this, &JanelaPrincipal::recalcular);

    connect(exportar_, &QPushButton::clicked, this, &JanelaPrincipal::exportarCsv);

    resize(900, 640);
    recalcular();
}

void JanelaPrincipal::recalcular() {
    const auto valor = static_cast<financiamento::Centavos>(std::llround(valor_->value() * 100.0));
    const double taxa = taxa_->value() / 100.0;
    const int meses = meses_->value();
    const auto sistema = static_cast<Sistema>(sistema_->currentData().toInt());

    try {
        auto parcelas = financiamento::calcular(sistema, valor, taxa, meses);
        const auto r = financiamento::resumir(parcelas);
        model_->definirParcelas(std::move(parcelas));

        resumo_->setText(tr("<b>Total pago:</b> %1<br><b>Total de juros:</b> %2<br>"
                            "<b>Primeira parcela:</b> %3<br><b>Última parcela:</b> %4")
                             .arg(TabelaModel::formatarReais(r.totalPago), TabelaModel::formatarReais(r.totalJuros),
                                  TabelaModel::formatarReais(r.primeiraParcela),
                                  TabelaModel::formatarReais(r.ultimaParcela)));

        const auto jurosSac = financiamento::resumir(financiamento::calcular(Sistema::Sac, valor, taxa, meses)).totalJuros;
        const auto jurosPrice =
            financiamento::resumir(financiamento::calcular(Sistema::Price, valor, taxa, meses)).totalJuros;
        comparacao_->setText(jurosPrice > jurosSac
                                 ? tr("No SAC você paga %1 a menos de juros do que na Tabela Price.")
                                       .arg(TabelaModel::formatarReais(jurosPrice - jurosSac))
                                 : tr("SAC e Price têm o mesmo total de juros com estes dados."));
    } catch (const std::invalid_argument& e) {
        model_->definirParcelas({});
        resumo_->setText(tr("Dados inválidos: %1").arg(QString::fromUtf8(e.what())));
        comparacao_->clear();
    }
}

void JanelaPrincipal::exportarCsv() {
    const QString caminho = QFileDialog::getSaveFileName(this, tr("Exportar tabela"), QStringLiteral("financiamento.csv"),
                                                         tr("Planilha CSV (*.csv)"));
    if (caminho.isEmpty()) return;

    QFile arquivo(caminho);
    if (!arquivo.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        QMessageBox::warning(this, tr("Exportar tabela"), tr("Não foi possível salvar: %1").arg(arquivo.errorString()));
        return;
    }
    // O BOM faz o Excel reconhecer o arquivo como UTF-8 e mostrar os acentos certos.
    arquivo.write("\xEF\xBB\xBF");
    arquivo.write(model_->paraCsv().toUtf8());
}
