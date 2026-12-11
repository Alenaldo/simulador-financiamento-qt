# Simulador de Financiamento (C++/Qt)

![CI](https://github.com/Alenaldo/simulador-financiamento-qt/actions/workflows/ci.yml/badge.svg)
![C++](https://img.shields.io/badge/C%2B%2B-17-blue)
![Qt](https://img.shields.io/badge/Qt-5.15%20%7C%206-41cd52)

Aplicativo desktop em **C++ com Qt Widgets** que monta a tabela de amortização de um financiamento e compara os sistemas **SAC** e **Price**.

![Tela do simulador](docs/tela.png)

## O que faz

- Calcula prestação, juros, amortização e saldo devedor de cada mês.
- Mostra total pago, total de juros, primeira e última parcela.
- Compara SAC e Price e mostra quanto de juros um economiza sobre o outro.
- Recalcula na hora, a cada alteração nos campos.
- Exporta a tabela em CSV, pronta para abrir no Excel (separador `;`, vírgula decimal e UTF-8 com BOM).

| Sistema | Amortização | Prestação |
|---|---|---|
| **SAC** | Igual todo mês | Começa alta e diminui |
| **Price** | Começa baixa e cresce | Igual todo mês |

## Decisões de projeto

- **Valores em centavos (`int64_t`).** Os juros de cada mês são arredondados para o centavo, e a última parcela absorve a diferença. Assim a soma das amortizações fecha exatamente com o valor financiado.
- **Regra de negócio separada da interface.** `financiamento_core` não depende de Qt Widgets e é o que os testes exercitam.
- **Model/View do Qt.** A tabela é um `QAbstractTableModel` ligado a um `QTableView`.
- **Compila com Qt 6 ou Qt 5.15**, escolhido automaticamente pelo CMake.

## Testes

Testes unitários com **Qt Test**, incluindo testes orientados a dados (`_data`):

- prestação da Tabela Price conferida com a fórmula (R$ 10.000 a 1% a.m. em 12 meses = R$ 888,49);
- juros totais do SAC conferidos com P × i × (n + 1) / 2;
- saldo final zero e soma das amortizações igual ao valor financiado em 6 cenários;
- formatação em reais e conteúdo do model da tabela.

```bash
ctest --test-dir build --output-on-failure
```

## Como compilar

Requisitos: CMake 3.16+, compilador C++17 e Qt 5.15 ou Qt 6 (módulos Widgets e Test).

```bash
# Ubuntu/Debian
sudo apt install qtbase5-dev

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/simulador_financiamento
```

Para gerar a captura de tela sem abrir janela:

```bash
QT_QPA_PLATFORM=offscreen ./build/simulador_financiamento --captura docs/tela.png
```

## Estrutura

```
src/core/   financiamento.{hpp,cpp}   cálculo SAC e Price
            tabela_model.{hpp,cpp}    QAbstractTableModel da tabela
src/app/    main.cpp, janela_principal.{hpp,cpp}   interface Qt Widgets
tests/      tst_financiamento.cpp     Qt Test
```

## Licença

MIT
