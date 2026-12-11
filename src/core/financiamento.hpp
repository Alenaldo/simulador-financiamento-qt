#pragma once

#include <cstdint>
#include <vector>

namespace financiamento {

// Valores em centavos, para a soma das parcelas fechar exatamente com o valor financiado.
using Centavos = std::int64_t;

enum class Sistema {
    Price,  // parcelas iguais; amortização cresce com o tempo
    Sac     // amortização igual; parcelas diminuem com o tempo
};

struct Parcela {
    int numero{};
    Centavos prestacao{};
    Centavos juros{};
    Centavos amortizacao{};
    Centavos saldoDevedor{};  // saldo depois de pagar esta parcela
};

struct Resumo {
    Centavos totalPago{};
    Centavos totalJuros{};
    Centavos primeiraParcela{};
    Centavos ultimaParcela{};
};

// Monta a tabela de amortização.
//
// taxaMensal é decimal (1% ao mês = 0.01). Os juros de cada mês são arredondados para o
// centavo, e a última parcela absorve a diferença de arredondamento para o saldo chegar a zero.
//
// Lança std::invalid_argument para valor, taxa ou prazo inválidos.
std::vector<Parcela> calcular(Sistema sistema, Centavos valorFinanciado, double taxaMensal, int meses);

Resumo resumir(const std::vector<Parcela>& parcelas);

// Converte taxa anual em mensal equivalente: (1 + a)^(1/12) - 1.
double taxaMensalEquivalente(double taxaAnual);

}  // namespace financiamento
