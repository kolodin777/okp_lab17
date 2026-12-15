#include <QApplication>
#include <QDir>
#include <QIcon>
#include <QFile>

#include "mainwindow.h"
#include "platformservices.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QCoreApplication::setOrganizationName(QStringLiteral("Lab17"));
    QCoreApplication::setApplicationName(QStringLiteral("PlatformDemo"));

    PlatformServices services;
    services.initTray();

    MainWindow window(nullptr, &services);
    window.setWindowIcon(QIcon(QStringLiteral(":/icons/app.svg")));
    window.show();

    return app.exec();
}