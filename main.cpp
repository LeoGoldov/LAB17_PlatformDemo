#include <QApplication>
#include <QCoreApplication>
#include "mainwindow.h"
#include "platformservices.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QCoreApplication::setOrganizationName("Justake206");
    QCoreApplication::setApplicationName("PlatformDemo");

    // ЛР17: платформенные службы (трей, уведомления).
    PlatformServices services;
    services.initTray();

    MainWindow window(nullptr, &services);
    window.show();

    // Связываем сигналы трея с окном.
    QObject::connect(&services, &PlatformServices::showRequested, &window, [&window] {
        window.showNormal();
        window.raise();
        window.activateWindow();
    });
    QObject::connect(&services, &PlatformServices::quitRequested, &app, &QApplication::quit);

    return app.exec();
}