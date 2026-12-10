#include <QApplication>
#include <QDir>
#include <QFile>
#include <QIcon>
#include <QStringConverter>
#include <QTextStream>

#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QCoreApplication::setOrganizationName(QStringLiteral("University"));
    QCoreApplication::setApplicationName(QStringLiteral("DeployDemo"));
    QCoreApplication::setApplicationVersion(QStringLiteral("1.0.0"));

    app.setWindowIcon(QIcon(QStringLiteral(":/icons/app.svg")));

    // Режим самопроверки для командной строки: окно не показывается,
    // отчёт записывается в файл, код возврата 0 – все проверки в норме,
    // 2 – есть отказы. Нужен для проверки дистрибутива на чистой машине
    // и для автоматизации развёртывания.
    const QStringList args = QCoreApplication::arguments();
    const int selfCheckIndex = args.indexOf(QStringLiteral("--self-check"));
    if (selfCheckIndex >= 0) {
        MainWindow probe;
        const QString report = probe.runSelfCheck();

        QString path = QStringLiteral("selfcheck.txt");
        if (selfCheckIndex + 1 < args.size() && !args.at(selfCheckIndex + 1).startsWith(QLatin1Char('-')))
            path = args.at(selfCheckIndex + 1);
        else
            path = QDir(QCoreApplication::applicationDirPath()).filePath(path);

        QFile file(path);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
            QTextStream stream(&file);
            stream.setEncoding(QStringConverter::Utf8);
            stream << report << Qt::endl;
        }

        QTextStream console(stdout);
        console.setEncoding(QStringConverter::Utf8);
        console << report << Qt::endl;

        return probe.selfCheckPassed() ? 0 : 2;
    }

    MainWindow window;
    window.show();

    return app.exec();
}
