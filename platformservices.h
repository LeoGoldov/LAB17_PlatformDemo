#ifndef PLATFORMSERVICES_H
#define PLATFORMSERVICES_H

// QObject — базовый класс (нужен для сигналов/слотов).
#include <QObject>
// QString — для строк.
#include <QString>
// QStringList — для списков строк.
#include <QStringList>

class QMenu;
class QSystemTrayIcon;

// Платформозависимые возможности: трей, уведомления, сведения о системе.
class PlatformServices : public QObject
{
    Q_OBJECT

public:
    explicit PlatformServices(QObject *parent = nullptr);
    ~PlatformServices() override;

    // Сведения о платформе: определяются макросами при компиляции.
    static QString platformName();
    // Сведения о системе: получаются во время работы (QSysInfo).
    static QString runtimeInfo();
    // Отчёт о путях и разделителях (ЛР17).
    static QString pathReport();
    // Отчёт о кодировках (ЛР17).
    static QString encodingReport();
    // Отображение стандартных сочетаний клавиш (ЛР17).
    static QString hotkeyHint();

    void initTray();
    bool trayAvailable() const;
    void notify(const QString &title, const QString &text);

signals:
    void showRequested();
    void quitRequested();
    void logLine(const QString &line);

private:
    bool notifyViaDBus(const QString &title, const QString &text);

    QSystemTrayIcon *m_tray = nullptr;
    QMenu *m_trayMenu = nullptr;
};

#endif // PLATFORMSERVICES_H