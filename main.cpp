#include "loginwindow.h"
#include <QApplication>
#include <QRandomGenerator>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Set application style
    a.setStyle("Fusion");

    // Set application information
    QCoreApplication::setApplicationName("Sistem Pemesanan Tiket Pesawat");
    QCoreApplication::setApplicationVersion("1.0");
    QCoreApplication::setOrganizationName("AirTravel");

    // Set default encoding (Qt6 uses UTF-8 by default)
    // QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));

    // Create and show the login window
    LoginWindow w;
    w.show();

    return a.exec();
}
