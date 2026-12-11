#include <QApplication>
#include <QCommandLineParser>
#include <QTimer>

#include "janela_principal.hpp"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("Simulador de Financiamento"));

    QCommandLineParser parser;
    parser.addHelpOption();
    QCommandLineOption captura(QStringLiteral("captura"),
                               QStringLiteral("Salva uma imagem da janela no arquivo e sai."),
                               QStringLiteral("arquivo.png"));
    parser.addOption(captura);
    parser.process(app);

    JanelaPrincipal janela;
    janela.show();

    if (parser.isSet(captura)) {
        const QString arquivo = parser.value(captura);
        QTimer::singleShot(200, &janela, [&janela, arquivo] {
            const bool ok = janela.grab().save(arquivo);
            QApplication::exit(ok ? 0 : 1);
        });
    }
    return app.exec();
}
