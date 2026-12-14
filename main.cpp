#include <QApplication>
#include <QMessageBox>
#include <QIcon>

#include "mainwindow.h"
#include "postgresstartup.h"

int main(int argc, char *argv[])
{
    prepareLocalQtPlugins(argv[0]);
    QApplication app(argc, argv);

    QCoreApplication::setOrganizationName(QStringLiteral("University"));
    QCoreApplication::setApplicationName(QStringLiteral("DeployDemo"));
    QCoreApplication::setApplicationVersion(QStringLiteral("1.0.0"));

    app.setWindowIcon(QIcon(QStringLiteral(":/icons/app.svg")));

    const QString postgresError = prepareLocalPostgres();
    if (!postgresError.isEmpty()) {
        QMessageBox::warning(nullptr, QStringLiteral("PostgreSQL"), postgresError);
    }

    MainWindow window;
    window.show();

    return app.exec();
}
