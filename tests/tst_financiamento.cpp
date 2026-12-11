#include <QtTest>
#include <numeric>
#include <stdexcept>

#include "financiamento.hpp"
#include "tabela_model.hpp"

using financiamento::Centavos;
using financiamento::Parcela;
using financiamento::Sistema;

Q_DECLARE_METATYPE(Sistema)

class TstFinanciamento : public QObject {
    Q_OBJECT

private slots:
    void priceTemParcelasIguais() {
        // R$ 10.000,00 a 1% a.m. em 12 meses: PMT = 888,49
        const auto parcelas = financiamento::calcular(Sistema::Price, 1'000'000, 0.01, 12);

        QCOMPARE(parcelas.size(), std::size_t{12});
        for (std::size_t i = 0; i + 1 < parcelas.size(); ++i) QCOMPARE(parcelas[i].prestacao, Centavos{88'849});
        QCOMPARE(parcelas.front().juros, Centavos{10'000});
        QCOMPARE(parcelas.front().amortizacao, Centavos{78'849});
        // a última absorve o arredondamento e fica a poucos centavos das outras
        QVERIFY(std::llabs(parcelas.back().prestacao - 88'849) <= 12);
    }

    void sacTemAmortizacaoConstante() {
        const auto parcelas = financiamento::calcular(Sistema::Sac, 1'200'000, 0.01, 12);

        for (const Parcela& p : parcelas) QCOMPARE(p.amortizacao, Centavos{100'000});
        QCOMPARE(parcelas.front().prestacao, Centavos{112'000});  // 1.000,00 + 120,00 de juros
        QCOMPARE(parcelas.back().prestacao, Centavos{101'000});   // 1.000,00 + 10,00 de juros
        // juros totais no SAC: P × i × (n + 1) / 2 = 12.000 × 0,01 × 6,5 = 780,00
        QCOMPARE(financiamento::resumir(parcelas).totalJuros, Centavos{78'000});
    }

    void saldoTerminaEmZero_data() {
        QTest::addColumn<Sistema>("sistema");
        QTest::addColumn<qlonglong>("valor");
        QTest::addColumn<double>("taxa");
        QTest::addColumn<int>("meses");

        QTest::newRow("price imóvel") << Sistema::Price << 30'000'000LL << 0.009 << 360;
        QTest::newRow("sac imóvel") << Sistema::Sac << 30'000'000LL << 0.009 << 360;
        QTest::newRow("price valor quebrado") << Sistema::Price << 123'457LL << 0.0237 << 7;
        QTest::newRow("sac valor quebrado") << Sistema::Sac << 100'001LL << 0.015 << 3;
        QTest::newRow("sem juros") << Sistema::Price << 100'000LL << 0.0 << 3;
        QTest::newRow("um mês") << Sistema::Sac << 50'000LL << 0.02 << 1;
    }

    void saldoTerminaEmZero() {
        QFETCH(Sistema, sistema);
        QFETCH(qlonglong, valor);
        QFETCH(double, taxa);
        QFETCH(int, meses);

        const auto parcelas = financiamento::calcular(sistema, valor, taxa, meses);
        const Centavos amortizado = std::accumulate(parcelas.begin(), parcelas.end(), Centavos{0},
                                                    [](Centavos s, const Parcela& p) { return s + p.amortizacao; });

        QCOMPARE(parcelas.back().saldoDevedor, Centavos{0});
        QCOMPARE(amortizado, Centavos{valor});
        for (const Parcela& p : parcelas) QCOMPARE(p.prestacao, p.juros + p.amortizacao);
    }

    void sacPagaMenosJurosQuePrice() {
        const auto sac = financiamento::resumir(financiamento::calcular(Sistema::Sac, 30'000'000, 0.009, 360));
        const auto price = financiamento::resumir(financiamento::calcular(Sistema::Price, 30'000'000, 0.009, 360));

        QVERIFY(sac.totalJuros < price.totalJuros);
        QVERIFY(sac.primeiraParcela > price.primeiraParcela);
    }

    void taxaAnualEquivalente() {
        // 12,68% a.a. equivale a cerca de 1% a.m.
        QVERIFY(qAbs(financiamento::taxaMensalEquivalente(0.126825) - 0.01) < 1e-6);
    }

    void recusaDadosInvalidos() {
        QVERIFY_EXCEPTION_THROWN(financiamento::calcular(Sistema::Price, 0, 0.01, 12), std::invalid_argument);
        QVERIFY_EXCEPTION_THROWN(financiamento::calcular(Sistema::Price, 1000, -0.01, 12), std::invalid_argument);
        QVERIFY_EXCEPTION_THROWN(financiamento::calcular(Sistema::Sac, 1000, 0.01, 0), std::invalid_argument);
    }

    void modelMostraTabelaFormatada() {
        TabelaModel model;
        model.definirParcelas(financiamento::calcular(Sistema::Sac, 1'200'000, 0.01, 12));

        QCOMPARE(model.rowCount(), 12);
        QCOMPARE(model.columnCount(), int(TabelaModel::TotalColunas));
        QCOMPARE(model.data(model.index(0, TabelaModel::Prestacao)).toString(), QStringLiteral("R$ 1.120,00"));
        QCOMPARE(model.headerData(TabelaModel::Saldo, Qt::Horizontal).toString(), QStringLiteral("Saldo devedor"));
    }

    void exportaCsv() {
        TabelaModel model;
        model.definirParcelas(financiamento::calcular(Sistema::Sac, 1'200'000, 0.01, 12));

        const QStringList linhas = model.paraCsv().split(QLatin1Char('\n'), Qt::SkipEmptyParts);
        QCOMPARE(linhas.size(), 13);
        QCOMPARE(linhas[0], QStringLiteral("Mês;Prestação;Juros;Amortização;Saldo devedor"));
        QCOMPARE(linhas[1], QStringLiteral("1;1120,00;120,00;1000,00;11000,00"));
        QCOMPARE(linhas[12], QStringLiteral("12;1010,00;10,00;1000,00;0,00"));
    }

    void formataReais() {
        QCOMPARE(TabelaModel::formatarReais(123'456'789), QStringLiteral("R$ 1.234.567,89"));
        QCOMPARE(TabelaModel::formatarReais(5), QStringLiteral("R$ 0,05"));
    }
};

QTEST_GUILESS_MAIN(TstFinanciamento)
#include "tst_financiamento.moc"
