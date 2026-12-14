#include "mainwindow.h"
#include "platformservices.h"

// QCheckBox — чекбокс «сворачивать в трей».
#include <QCheckBox>
// QCloseEvent — событие закрытия окна.
#include <QCloseEvent>
// QFile / QTextStream — сохранение отчёта в файл.
#include <QFile>
#include <QTextStream>
// QHBoxLayout / QVBoxLayout — компоновка.
#include <QHBoxLayout>
#include <QVBoxLayout>
// QLabel — карточка платформы.
#include <QLabel>
// QMessageBox — сообщения.
#include <QMessageBox>
// QPushButton — кнопки.
#include <QPushButton>
// QShortcut — горячие клавиши (ЛР17).
#include <QShortcut>
// QStandardPaths — стандартные пути.
#include <QStandardPaths>
// QTextEdit — поле отчёта.
#include <QTextEdit>
// QFileDialog — выбор файла для сохранения.
#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent, PlatformServices *services)
    : QWidget(parent)
    , m_services(services)
{
    setupUi();

    // ЛР17: горячие клавиши через стандартные последовательности.
    auto *saveShortcut = new QShortcut(QKeySequence::Save, this);
    connect(saveShortcut, &QShortcut::activated, this, &MainWindow::saveReport);

    auto *hideShortcut = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_T), this);
    connect(hideShortcut, &QShortcut::activated, this, &MainWindow::hideToTray);

    report(QStringLiteral("Нажмите кнопку, чтобы увидеть отчёт о платформе."));
}

void MainWindow::setupUi()
{
    setWindowTitle(QStringLiteral("PlatformDemo — кроссплатформенность (ЛР17)"));
    resize(820, 620);

    auto *root = new QVBoxLayout(this);

    // Карточка платформы.
    m_platformCard = new QLabel(this);
    m_platformCard->setStyleSheet(QStringLiteral(
        "QLabel { background: #eef4fb; border: 1px solid #b6cbe3; "
        "border-radius: 8px; padding: 10px; font-size: 13px; }"));
    m_platformCard->setText(QStringLiteral("<b>Платформа:</b> %1<br>%2")
                                .arg(PlatformServices::platformName(),
                                     PlatformServices::runtimeInfo()));
    m_platformCard->setWordWrap(true);
    root->addWidget(m_platformCard);

    // Кнопки.
    auto *btnRow = new QHBoxLayout();
    auto *pathsBtn = new QPushButton(QStringLiteral("Пути и разделители"), this);
    auto *encBtn = new QPushButton(QStringLiteral("Кодировки"), this);
    auto *noteBtn = new QPushButton(QStringLiteral("Уведомление"), this);
    auto *hotkeyBtn = new QPushButton(QStringLiteral("Горячие клавиши"), this);
    auto *trayBtn = new QPushButton(QStringLiteral("Свернуть в трей"), this);
    auto *saveBtn = new QPushButton(QStringLiteral("Сохранить отчёт"), this);

    btnRow->addWidget(pathsBtn);
    btnRow->addWidget(encBtn);
    btnRow->addWidget(noteBtn);
    btnRow->addWidget(hotkeyBtn);
    btnRow->addWidget(trayBtn);
    btnRow->addWidget(saveBtn);
    root->addLayout(btnRow);

    // Отчёт.
    m_report = new QTextEdit(this);
    m_report->setReadOnly(true);
    root->addWidget(m_report, 1);

    // Чекбокс «сворачивать в трей при закрытии».
    m_trayOnClose = new QCheckBox(QStringLiteral("Сворачивать в трей при закрытии"), this);
    m_trayOnClose->setChecked(m_services && m_services->trayAvailable());
    root->addWidget(m_trayOnClose);

    // Подключения.
    connect(pathsBtn, &QPushButton::clicked, this, &MainWindow::showPaths);
    connect(encBtn, &QPushButton::clicked, this, &MainWindow::showEncodings);
    connect(noteBtn, &QPushButton::clicked, this, &MainWindow::sendNotification);
    connect(hotkeyBtn, &QPushButton::clicked, this, &MainWindow::showHotkeyHelp);
    connect(trayBtn, &QPushButton::clicked, this, &MainWindow::hideToTray);
    connect(saveBtn, &QPushButton::clicked, this, &MainWindow::saveReport);
}

void MainWindow::report(const QString &line)
{
    m_report->append(line);
}

void MainWindow::showPaths()
{
    m_report->clear();
    report(QStringLiteral("=== ПУТИ И РАЗДЕЛИТЕЛИ ==="));
    report(PlatformServices::pathReport());
}

void MainWindow::showEncodings()
{
    m_report->clear();
    report(QStringLiteral("=== КОДИРОВКИ ==="));
    report(PlatformServices::encodingReport());
}

void MainWindow::sendNotification()
{
    if (m_services)
        m_services->notify(QStringLiteral("PlatformDemo"),
                           QStringLiteral("Проверочное уведомление"));
}

void MainWindow::hideToTray()
{
    if (m_services && m_services->trayAvailable()) {
        hide();
        m_services->notify(QStringLiteral("PlatformDemo"),
                           QStringLiteral("Окно свёрнуто в трей"));
    } else {
        report(QStringLiteral("Трей недоступен — сворачивание невозможно"));
    }
}

void MainWindow::showHotkeyHelp()
{
    m_report->clear();
    report(QStringLiteral("=== ГОРЯЧИЕ КЛАВИШИ ==="));
    report(PlatformServices::hotkeyHint());
    report(QString());
    report(QStringLiteral("Сохранить отчёт: %1")
               .arg(QKeySequence(QKeySequence::Save).toString(QKeySequence::NativeText)));
    report(QStringLiteral("Свернуть в трей: Ctrl+T"));
}

void MainWindow::saveReport()
{
    const QString path = QFileDialog::getSaveFileName(
        this, QStringLiteral("Сохранить отчёт"),
        QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation),
        QStringLiteral("Текст (*.txt)"));
    if (path.isEmpty())
        return;

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        report(QStringLiteral("Не удалось сохранить: %1").arg(file.errorString()));
        return;
    }
    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    out << m_report->toPlainText();
    file.close();

    report(QStringLiteral("Отчёт сохранён: %1").arg(path));
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    // ЛР17: сворачивание в трей при закрытии (если доступно).
    if (m_trayOnClose && m_trayOnClose->isChecked()
        && m_services && m_services->trayAvailable()) {
        event->ignore();
        hide();
        m_services->notify(QStringLiteral("PlatformDemo"),
                           QStringLiteral("Приложение свёрнуто в трей"));
        return;
    }
    QWidget::closeEvent(event);
}