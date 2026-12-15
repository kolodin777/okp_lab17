#ifndef PLATFORMSERVICES_H
#define PLATFORMSERVICES_H

#include <QObject>
#include <QString>
#include <QStringList>

class QMenu;
class QSystemTrayIcon;

class PlatformServices : public QObject
{
    Q_OBJECT

public:
    explicit PlatformServices(QObject *parent = nullptr);
    ~PlatformServices() override;

    static QString platformName();
    static QString runtimeInfo();
    static QString pathReport();
    static QString encodingReport();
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