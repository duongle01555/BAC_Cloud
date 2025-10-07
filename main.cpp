#include <QApplication>
#include <QTimer>
#include "dialog.h"

int main(int argc, char *argv[])
{
    QFile File("/root/QT/BAC/rc/stylesheet/dark_orange.css");
    File.open(QFile::ReadOnly);
    QString StyleSheet = QLatin1String(File.readAll());
    QApplication a(argc, argv);
    a.setStyleSheet(StyleSheet);

    Dialog w;
    w.showFullScreen();    
    w.restart();

    QTimer *timer = new QTimer(&w);
    QObject::connect(timer,SIGNAL(timeout()),&w,SLOT(USBIO()));
    timer->start();
    return a.exec();
}
