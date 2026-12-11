#include "financiamento.hpp"

#include <cmath>
#include <stdexcept>

namespace financiamento {

namespace {

Centavos arredondar(double centavos) { return static_cast<Centavos>(std::llround(centavos)); }

Centavos prestacaoPrice(Centavos valor, double taxa, int meses) {
    if (taxa == 0.0) return arredondar(static_cast<double>(valor) / meses);
    return arredondar(static_cast<double>(valor) * taxa / (1.0 - std::pow(1.0 + taxa, -meses)));
}

}  // namespace

std::vector<Parcela> calcular(Sistema sistema, Centavos valorFinanciado, double taxaMensal, int meses) {
    if (valorFinanciado <= 0) throw std::invalid_argument("valor financiado deve ser positivo");
    if (meses <= 0 || meses > 600) throw std::invalid_argument("prazo deve ficar entre 1 e 600 meses");
    if (!(taxaMensal >= 0.0) || taxaMensal > 1.0) throw std::invalid_argument("taxa mensal deve ficar entre 0 e 100%");

    const Centavos prestacaoFixa = sistema == Sistema::Price ? prestacaoPrice(valorFinanciado, taxaMensal, meses) : 0;
    const Centavos amortizacaoFixa = sistema == Sistema::Sac ? arredondar(static_cast<double>(valorFinanciado) / meses) : 0;

    std::vector<Parcela> parcelas;
    parcelas.reserve(static_cast<std::size_t>(meses));
    Centavos saldo = valorFinanciado;

    for (int n = 1; n <= meses; ++n) {
        const Centavos juros = arredondar(static_cast<double>(saldo) * taxaMensal);
        Centavos amortizacao = sistema == Sistema::Price ? prestacaoFixa - juros : amortizacaoFixa;

        // A última parcela quita o que sobrou, absorvendo os centavos de arredondamento.
        if (n == meses || amortizacao > saldo) amortizacao = saldo;

        saldo -= amortizacao;
        parcelas.push_back({n, amortizacao + juros, juros, amortizacao, saldo});
    }
    return parcelas;
}

Resumo resumir(const std::vector<Parcela>& parcelas) {
    Resumo r;
    for (const Parcela& p : parcelas) {
        r.totalPago += p.prestacao;
        r.totalJuros += p.juros;
    }
    if (!parcelas.empty()) {
        r.primeiraParcela = parcelas.front().prestacao;
        r.ultimaParcela = parcelas.back().prestacao;
    }
    return r;
}

double taxaMensalEquivalente(double taxaAnual) { return std::pow(1.0 + taxaAnual, 1.0 / 12.0) - 1.0; }

}  // namespace financiamento
