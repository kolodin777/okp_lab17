#include "mainwindow.h"
#include "platformservices.h"

#include <QApplication>
#include <QCheckBox>
#include <QCloseEvent>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QShortcut>
#include <QTextEdit>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent, PlatformServices *services)
    : QWidget(parent)
    , m_services(services)
{
    setupUi();

    if (m_services) {
        connect(m_services, &PlatformServices::showRequested, this, &MainWindow::show);
        connect(m_services, &PlatformServices::showRequested, this, &MainWindow::raise);
        connect(m_services, &PlatformServices::logLine, this, [this](const QString &line) {
            report(line);
        });
        connect(m_services, &PlatformServices::quitRequested, qApp, &QApplication::quit);
    }
}

void MainWindow::setupUi()
{
    setWindowTitle(QStringLiteral("PlatformDemo — адаптация под две ОС"));
    resize(820, 640);

    auto *root = new QVBoxLayout(this);

    m_platformCard = new QLabel(this);
    m_platformCard->setWordWrap(true);
    m_platformCard->setStyleSheet(QStringLiteral(
        "QLabel { background:#f4f6fb; color:#1f2937; border:1px solid #d0d7e2; "
        "border-radius:10px; padding:14px; font-size:14px; }"));
    root->addWidget(m_platformCard);

    QString card = QStringLiteral("Платформа: %1\n%2\n%3")
                       .arg(PlatformServices::platformName(),
                            PlatformServices::runtimeInfo(),
                            PlatformServices::hotkeyHint());
    m_platformCard->setText(card);

    auto *buttons = new QHBoxLayout();
    auto *pathsBtn = new QPushButton(QStringLiteral("Пути"), this);
    auto *encBtn = new QPushButton(QStringLiteral("Кодировки"), this);
    auto *notifyBtn = new QPushButton(QStringLiteral("Уведомление"), this);
    auto *hotkeyBtn = new QPushButton(QStringLiteral("Горячие клавиши"), this);
    auto *trayBtn = new QPushButton(QStringLiteral("Свернуть в трей"), this);
    auto *saveBtn = new QPushButton(QStringLiteral("Сохранить отчёт"), this);

    buttons->addWidget(pathsBtn);
    buttons->addWidget(encBtn);
    buttons->addWidget(notifyBtn);
    buttons->addWidget(hotkeyBtn);
    buttons->addWidget(trayBtn);
    buttons->addWidget(saveBtn);
    root->addLayout(buttons);

    m_trayOnClose = new QCheckBox(QStringLiteral("При закрытии сворачивать в трей"), this);
    m_trayOnClose->setChecked(true);
    root->addWidget(m_trayOnClose);

    m_report = new QTextEdit(this);
    m_report->setReadOnly(true);
    m_report->setStyleSheet(QStringLiteral(
        "QTextEdit { background:#1e1e1e; color:#d4d4d4; font-family:Consolas, monospace; }"));
    root->addWidget(m_report, 1);

    connect(pathsBtn, &QPushButton::clicked, this, &MainWindow::showPaths);
    connect(encBtn, &QPushButton::clicked, this, &MainWindow::showEncodings);
    connect(notifyBtn, &QPushButton::clicked, this, &MainWindow::sendNotification);
    connect(hotkeyBtn, &QPushButton::clicked, this, &MainWindow::showHotkeyHelp);
    connect(trayBtn, &QPushButton::clicked, this, &MainWindow::hideToTray);
    connect(saveBtn, &QPushButton::clicked, this, &MainWindow::saveReport);

    auto *saveShortcut = new QShortcut(QKeySequence::Save, this);
    connect(saveShortcut, &QShortcut::activated, this, &MainWindow::saveReport);

    auto *toggleShortcut = new QShortcut(QKeySequence(QStringLiteral("Ctrl+T")), this);
    connect(toggleShortcut, &QShortcut::activated, this, [this]() {
        if (isVisible())
            hide();
        else
            show();
    });

    auto *helpShortcut = new QShortcut(QKeySequence(QStringLiteral("F1")), this);
    connect(helpShortcut, &QShortcut::activated, this, &MainWindow::showHotkeyHelp);
}

void MainWindow::report(const QString &line)
{
    if (m_report)
        m_report->append(line);
}

void MainWindow::showPaths()
{
    report(QStringLiteral("=== Пути ==="));
    report(PlatformServices::pathReport());
}

void MainWindow::showEncodings()
{
    report(QStringLiteral("=== Кодировки ==="));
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
                           QStringLiteral("Окно свёрнуто в системный трей"));
    } else {
        report(QStringLiteral("Трей недоступен — окно не свёрнуто"));
        QMessageBox::information(this, QStringLiteral("Трей"),
                                 QStringLiteral("Системный трей недоступен в этой сессии."));
    }
}

void MainWindow::showHotkeyHelp()
{
    report(QStringLiteral("=== Горячие клавиши ==="));
    report(PlatformServices::hotkeyHint());
}

void MainWindow::saveReport()
{
    const QString path = QFileDialog::getSaveFileName(
        this,
        QStringLiteral("Сохранить отчёт"),
        QStringLiteral("report.txt"),
        QStringLiteral("Текст (*.txt)"));

    if (path.isEmpty())
        return;

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        report(QStringLiteral("Ошибка сохранения отчёта: %1").arg(file.errorString()));
        return;
    }

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    out << QStringLiteral("PlatformDemo — отчёт\n\n");
    out << QStringLiteral("Платформа: %1\n\n").arg(PlatformServices::platformName());
    out << m_report->toPlainText() << '\n';
    out.flush();
    file.close();

    report(QStringLiteral("Отчёт сохранён: %1").arg(path));
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (m_trayOnClose->isChecked() && m_services && m_services->trayAvailable()) {
        hide();
        event->ignore();
        m_services->notify(QStringLiteral("PlatformDemo"),
                           QStringLiteral("Приложение свёрнуто в трей"));
        return;
    }
    event->accept();
}