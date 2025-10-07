#ifndef HID_PNP_H
#define HID_PNP_H

#include <QObject>
#include "hidapi.h"

class HID_PnP : public QObject
{
    Q_OBJECT
public:
    explicit HID_PnP(QObject *parent = 0);
    ~HID_PnP();
    unsigned char WriteBuffer[64];
    unsigned char ReadBuffer[64];
    int ReadReport(int milliseconds);
    void GetADC(int *realtime_data);
    QString GetDate();
    QString GetTime();

signals:
    
public slots:

private:
    bool isConnected;
    hid_device *device;
    void OpenDevice();
    void CloseDevice();
    int WriteReport();

};

#endif // HID_PNP_H
