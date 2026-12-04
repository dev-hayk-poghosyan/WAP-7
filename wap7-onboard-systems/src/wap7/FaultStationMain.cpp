#include "Wap7Configuration.h"
#include "Wap7Fs.h"
#include "FileNames.h"
#include "LogMessageHandler.h"

#include <QApplication>
#include <QDebug>
#include <QDir>
#include <QFontDatabase>
#include <QMessageBox>

int main(int argc, char *argv[])
{
    Q_INIT_RESOURCE(Wap7);

    QApplication app(argc, argv);
    app.setOrganizationName("S.M.A.R.T");
    app.setApplicationDisplayName("Wap7 FaultStation");
    app.setApplicationVersion("0.1");
    QDir const appDir(QCoreApplication::applicationDirPath());

    std::optional<LogMessageHandler> handler;
    try
    {
        handler.emplace(appDir.absoluteFilePath(FileNames::Wap7LogFileName()));
    }
    catch (std::exception const& e)
    {
        QMessageBox::critical(nullptr, qApp->applicationDisplayName(), QStringLiteral(
            "Failed to install the logging service: %1.").arg(QString::fromLocal8Bit(e.what())));

        return EXIT_FAILURE;
    }
    
    std::shared_ptr<Wap7Configuration const> staticConfig;
    const QString configPath = appDir.filePath(FileNames::Wap7Settings());
    qDebug() << "Loading settings from " << configPath;

    try
    {
        staticConfig = loadWap7Configuration(configPath);
    }
    catch (const std::exception& e)
    {
        QMessageBox::critical(nullptr, app.applicationDisplayName(),
            QStringLiteral("Failed to load config from %1 : %2")
            .arg(configPath, QString::fromLocal8Bit(e.what())));

        return 1;
    }

    // Font of the HINTS and brake system buttons, see the stylesheet in Wap7Fs.ui.
    const QString fontFile = QStringLiteral(":/Wap7/fonts/BarlowSemiCondensed-Bold.ttf");
    if (QFontDatabase::addApplicationFont(fontFile) == -1)
    {
        qWarning() << "Failed to load font" << fontFile;
    }

    Wap7Fs fs{};
    fs.init(staticConfig);
    fs.show();

    return app.exec();
}
