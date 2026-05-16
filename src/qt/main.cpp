#include <QApplication>
#include <QDir>
#include <QFile>
#include <QLocale>

#include "MainWindow.h"

static void setDataWorkingDirectory() {
    QDir dir(QCoreApplication::applicationDirPath());
    for (int i = 0; i < 6; ++i) {
        if (QFile::exists(dir.filePath("data/rooms.json"))) {
            QDir::setCurrent(dir.absolutePath());
            return;
        }
        if (!dir.cdUp())
            break;
    }
}

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QLocale::setDefault(QLocale(QLocale::Russian, QLocale::Russia));
    QApplication::setApplicationName(QStringLiteral("ROOMRUSH"));
    QApplication::setOrganizationName(QStringLiteral("HotelBooking"));

    setDataWorkingDirectory();

    MainWindow window;
    window.show();
    return app.exec();
}
