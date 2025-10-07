#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include "hid_pnp.h"
#include "qcustomplot.h"
#include "qled.h"
#include <QProgressBar>

namespace Ui {
class Dialog;
}

class Dialog : public QDialog
{
    Q_OBJECT
    
public:
    explicit Dialog(QWidget *parent = 0);
    ~Dialog();
//    void USBIO(void);
    void restart(void);
    
private slots:

signals:

private slots:
    void led_blink();
    void ShowContextMenu(const QPoint&);
    void USBIO(void);
    void PlayMovie(int index);
private:
    Ui::Dialog *ui;
    HID_PnP *plugNPlay;
    QTimer *led_timer;
    QMovie *insert_coin_movie, *blow_movie;
    QProgressBar *progressBar;
    QLed *led_wait;
    QString zero_datetime;

    void setupGraph(QCustomPlot *customPlot);
    void setupBacChart(QCustomPlot *customPlot);
    void setupClearChart(QCustomPlot *customPlot);
    void drawClearPlot(QCustomPlot *customPlot,double bac);
    void record_data(QString* data,int length);
    void waitcoinin(void);
    void blowset(void);
    void lungfull(void);
    void graphset(void);
    void bac_graph(void);
    void clear(void);
    void delay(int ms);

};

#endif // DIALOG_H
