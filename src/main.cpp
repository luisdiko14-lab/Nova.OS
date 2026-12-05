#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QProcess>
#include <QStandardPaths>
#include <QDebug>
#include <QObject>
#include <QStringList>

class NovaController final : public QObject
{
    Q_OBJECT

public:
    using QObject::QObject;

    Q_INVOKABLE bool launch(const QString &application)
    {
        QString program;
        QStringList arguments;

        if (application == QStringLiteral("browser")) {
            program = QStringLiteral("chromium");
            arguments << QStringLiteral("--no-first-run")
                      << QStringLiteral("--disable-session-crashed-bubble");
        } else if (application == QStringLiteral("files")) {
            program = QStringLiteral("thunar");
        } else if (application == QStringLiteral("terminal")) {
            program = QStringLiteral("x-terminal-emulator");
        } else {
            qWarning() << "NOVA: unknown application request:" << application;
            return false;
        }

        const QString executable = QStandardPaths::findExecutable(program);
        if (executable.isEmpty()) {
            qWarning() << "NOVA: application is not installed:" << program;
            return false;
        }

        const bool started = QProcess::startDetached(executable, arguments);
        if (!started) {
            qWarning() << "NOVA: could not start:" << executable;
        }
        return started;
    }
};

int main(int argc, char *argv[])
{
    QGuiApplication application(argc, argv);
    QGuiApplication::setApplicationName(QStringLiteral("NOVA Shell"));
    QGuiApplication::setOrganizationName(QStringLiteral("NOVA OS"));

    NovaController controller;
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("Nova"), &controller);
    engine.load(QUrl(QStringLiteral("qrc:/Main.qml")));

    if (engine.rootObjects().isEmpty()) {
        qCritical() << "NOVA Shell could not load its QML interface.";
        return 1;
    }

    return application.exec();
}

#include "main.moc"
