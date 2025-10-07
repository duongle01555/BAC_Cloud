#include "hid_pnp.h"

HID_PnP::HID_PnP(QObject *parent) :
    QObject(parent)
{
}

HID_PnP::~HID_PnP() {
    CloseDevice();
}

void HID_PnP::OpenDevice() {

    if (isConnected == false) {
          device = hid_open(0x04d8, 0x0042, NULL);
          if (device) {
            isConnected = true;
            hid_set_nonblocking(device, false);
        }
    }
 }


void HID_PnP::CloseDevice() {

    hid_close(device);
    device = NULL;
    isConnected = false;

}

int HID_PnP::ReadReport(int milliseconds){

    int bytes_read;
    memset((void*)&ReadBuffer[0], 0x00, sizeof(ReadBuffer));
    if (isConnected == false){

        OpenDevice() ;
    }
    if(device){

        bytes_read = hid_read_timeout(device, ReadBuffer, sizeof(ReadBuffer),milliseconds);
        if (bytes_read==-1){
            CloseDevice();

        }

    }
    return bytes_read;
}


int HID_PnP::WriteReport(){

    int bytes_write;
    if (isConnected == false){

        OpenDevice() ;
    }
    if(device){

        bytes_write = hid_write(device, WriteBuffer, sizeof(WriteBuffer));
        if (bytes_write==-1){
            CloseDevice();

        }

    }
    memset((void*)&WriteBuffer[0], 0x00, sizeof(WriteBuffer));
    return bytes_write;

}


QString HID_PnP::GetDate(){             // Removed Year As requested by DM

    if (ReadBuffer[0]==0x80){   //0x88){
//        QString date= QString ("%1%2/%3%4").arg(ReadBuffer[12]>>4).arg(ReadBuffer[12]&0xf).arg(ReadBuffer[13]>>4).arg(ReadBuffer[13]&0xf);
        QString date= QString ("%1%2/%3%4").arg(ReadBuffer[13]>>4).arg(ReadBuffer[13]&0xf).arg(ReadBuffer[12]>>4).arg(ReadBuffer[12]&0xf);

        return date;
        }
    return 0;
}

QString HID_PnP::GetTime(){

    if (ReadBuffer[0]==0x80){   //0x88){
        QString time= QString ("%1%2:%3%4").arg(ReadBuffer[10]>>4).arg(ReadBuffer[10]&0xf).arg(ReadBuffer[9]>>4).arg(ReadBuffer[9]&0xf);
        return time;
        }
    return 0;
}
