#include <QElapsedTimer>
#include <QMovie>
#include <QTimer>
#include <QFile>
#include <QDir>
#include <QMenu>

#include "dialog.h"
#include "ui_dialog.h"

#include <math.h>

#define free_pressure_trigger  24 	//only when pressure ADC reading above 24, start counting breath volume
                                    //4096/1023=4, 4/4 = 1, pressure op-am gain = 5.7
#define required_volume     1300
#define PDISP_PERIOD		500		//500ms, read pressure sensor// /    ui->qLed_ready->setOnColor(QLed::Red);
// /    ui->Tab2_Label->setText("Please Wait.."); every 500ms

#define medium_th   0.02
#define warning_th  0.05

Dialog::Dialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialog)
{
    ui->setupUi(this);

    plugNPlay = new HID_PnP();
    led_timer = new QTimer(this);

    this->setStyleSheet("QLabel {background:transparent}");

    insert_coin_movie = new QMovie("/root/QT/BAC/rc/insert_coin_80.gif");
    ui->video_label->setMovie(insert_coin_movie);
    ui->video_label->setScaledContents(true);

    blow_movie = new QMovie("/root/QT/BAC/rc/straw_blow_80.gif");
    ui->blow_label->setMovie(blow_movie);
    ui->blow_label->setScaledContents(true);

    insert_coin_movie->start();
    progressBar = new QProgressBar(ui->stackedWidgetPage2);

    QRect rect = ui->stackedWidgetPage2->geometry();
    rect.moveTo(rect.width()/15, rect.height()/2);
    rect.setHeight(rect.height()/6);
    rect.setWidth(rect.width()*1.2);
    progressBar->setGeometry(rect);
/*
    led_wait = new QLed(ui->stackedWidgetPage3);
    led_wait->setOnColor(QLed::Red);
    led_wait->setShape();
*/
    QLabel *waitLabel = new QLabel("PLEASE\n WAIT",ui->bac_led);
    waitLabel->setAlignment(Qt::AlignCenter);


    waitLabel->setGeometry(70,50,200,150);
    waitLabel->setFont(QFont("Helvetica", 35, QFont::Bold));
    waitLabel->setStyleSheet("QLabel{color:black;}");

//    ui->led_label->setGeometry(ui->bac_led->geometry());

    setupBacChart(ui->bac_chart);// /    ui->qLed_ready->setOnColor(QLed::Red);

    // /    ui->Tab2_Label->setText("Please Wait..");
    setupClearChart(ui->clear_chart);
    connect(led_timer,SIGNAL(timeout()),this,SLOT(led_blink()));

    ui->stackedWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->stackedWidget,SIGNAL(customContextMenuRequested(const QPoint& )),this,SLOT(ShowContextMenu(const QPoint& )));
    connect(ui->stackedWidget,SIGNAL(currentChanged(int)),this,SLOT(PlayMovie(int)));

}//endof

Dialog::~Dialog()
{
    delete ui;
}

void Dialog::setupGraph(QCustomPlot *customPlot)
{
    customPlot->setAxisBackground(QPixmap("/root/QT/BAC/rc/background.jpg"));

    // set title of plot:

    customPlot->setLocale(QLocale(QLocale::English, QLocale::UnitedKingdom));
    customPlot->addGraph();
    // other axis configurations:
    customPlot->xAxis->setLabel("Time");
    customPlot->xAxis2->setVisible(true);
    customPlot->yAxis2->setVisible(true);
    customPlot->xAxis2->setTickLabels(false);
    customPlot->xAxis2->setTicks(true);
    customPlot->yAxis2->setTicks(true);
    // make left and bottom axes always transfer their ranges to right and top axes:
    connect(customPlot->xAxis, SIGNAL(rangeChanged(QCPRange)), customPlot->xAxis2, SLOT(setRange(QCPRange)));
    connect(customPlot->yAxis, SIGNAL(rangeChanged(QCPRange)), customPlot->yAxis2, SLOT(setRange(QCPRange)));

    customPlot->yAxis->setRange(0,0.15);
    customPlot->xAxis->setTickLabelType(QCPAxis::ltDateTime);
    customPlot->xAxis->setDateTimeFormat("h:mm ap");
    customPlot->xAxis->setSubGrid(true);

    customPlot->graph()->setLineStyle(QCPGraph::lsLine);
    customPlot->graph()->setAntialiasedFill(false);
    //       customPlot->xAxis->setRange(current_time + 2, 10, Qt::AlignRight);
    //       customPlot->graph(0)->removeDataBefore(current_time-10);

}

void Dialog::delay(int ms)
{
    QElapsedTimer delay_timer;
    delay_timer.start();
    while (delay_timer.elapsed()<ms)
        QApplication::processEvents();
}

void Dialog::setupBacChart(QCustomPlot *customPlot)
{
    setupGraph(customPlot);
    customPlot->setTitle("Breath Alcohol Content Chart");
    customPlot->yAxis->setLabel("Breath Alcohol Content (g/210L)");
    customPlot->yAxis2->setTickLabels(false);
    customPlot->xAxis->setDateTimeFormat("ss");
    customPlot->setMarginRight(0.1);

    QPen pen;
    pen.setColor(QColor(255, 255, 255));
    pen.setWidthF(6);
    customPlot->graph(0)->setPen(pen);
    customPlot->graph(0)->setBrush(QBrush(QColor(36, 159, 15)));
    customPlot->replot();

    QPalette lcdpalette = ui->lcdNumber->palette();
    lcdpalette.setColor(QPalette::WindowText,QColor(36, 159, 15));
    ui->lcdNumber->setPalette(lcdpalette);

}

void Dialog::setupClearChart(QCustomPlot *customPlot)
{
    setupGraph(customPlot);
    customPlot->setTitle("Estimated Residual Alcohol Clear Chart");
    customPlot->yAxis->setTickLabels(false);
    customPlot->yAxis2->setLabel("Breath Alcohol Content (g/210L)");
    customPlot->yAxis2->setTickLabels(true);

    QPen pen;
    pen.setColor(QColor(255,255,255));
    pen.setWidthF(6);
    customPlot->graph(0)->setPen(pen);
    customPlot->replot();

}
void Dialog::drawClearPlot(QCustomPlot *customPlot,double bac)
{

  double seconds_to_zero = (bac+0.00001)/0.015*3600;    //add extra to avoid 0 denominator
  QDate start_date=QDate::fromString(plugNPlay->GetDate(),"MM/dd");
  QTime start_hhmm=QTime::fromString(plugNPlay->GetTime(),"hh:mm");
  QDateTime start_date_time(start_date,start_hhmm);
  double start_time = start_date_time.toMSecsSinceEpoch()/1000.0;          // to sec: /1000 -> to min: /60 -> to hour: /60
  QDateTime midnight;
  midnight.setDate(start_date);
  double midnight_sec = midnight.toMSecsSinceEpoch()/1000.0+86400;

  customPlot->xAxis->setRange(start_time,(start_time+seconds_to_zero*1.1));

  QVector<double> x(41), y(41); // initialize with entries 0..50
  for (int i=0; i<41; ++i)
  {
      x[i] = start_time + (seconds_to_zero*i/40);
      y[i] = (-bac)/seconds_to_zero/(seconds_to_zero)*(x[i]-start_time)*(x[i]-start_time)+bac;  // let's plot a quadratic function y=-p/q/q*x*x+p   p=bac, q=bac/0.01 hours need to clear
  }

  customPlot->graph(0)->setData(x, y);
  customPlot->replot();


  QVector<QCPItemText*> textLabel(5);
  QVector<QCPItemLine*> arrow(5);

  QDateTime datetime;
  QString Sdatetime;
  QString day("Today");

  for (int i=0;i<5;i++)
  {
      // add the text label at the top:
      textLabel[i] = new QCPItemText(customPlot);
      customPlot->addItem(textLabel[i]);
 //     textLabel[i]->setPositionAlignment(Qt::AlignTop|Qt::AlignHCenter);
      textLabel[i]->position->setType(QCPItemPosition::ptAxisRectRatio);
      textLabel[i]->position->setCoords(0.1+0.2*i,0.1+0.2*i); // place position at center/top of axis rect

      datetime.setMSecsSinceEpoch(x[i*10]*1000);
      Sdatetime=datetime.toString("h:mmap");

      if (x[i*10]>midnight_sec)
          day=("Tomorrow");
      if (y[i*10]<0)
          y[i*10]=0;

      QString marker= QString ("%1 @ %2\n %3").arg(y[i*10], 0, 'f', 3).arg(Sdatetime).arg(day);
      textLabel[i]->setText(marker);
      textLabel[i]->setColor(QColor(255,255,255));
      textLabel[i]->setFont(QFont("Helvetica", 22, QFont::Bold)); // make font a bit larger

      // add the arrow:
      arrow[i] = new QCPItemLine(customPlot);
      customPlot->addItem(arrow[i]);
      arrow[i]->setPen(QPen(QColor(255,255,255)));
      arrow[i]->start->setParentAnchor(textLabel[i]->bottom);
      arrow[i]->end->setCoords(x[i*10], y[i*10]); // point to (4, 1.6) in x-y-plot coordinates
      arrow[i]->setHead(QCPLineEnding::esSpikeArrow);

  }
     zero_datetime = day+" "+Sdatetime;
     customPlot->replot();
}


void Dialog::USBIO(){
int USBin;
    //ui->Led_Ready->setText("Ready");
    //ui->Led_Ready->setStyleSheet("background-color:rgb(0,255,0)");

    waitcoinin();
    USBin=(plugNPlay->ReadBuffer[0] <<8) + plugNPlay->ReadBuffer[1];

    switch(USBin)
    {
        case 0x8001:
            blowset();
        break;

        case 0x8002:
            lungfull();
        break;

        case 0x8003:
            graphset();
        break;

        case 0x8004:
            bac_graph();
        break;

        case 0x8005:
            clear();
            restart();
        break;

        case 0x8006:
        restart();
        break;

        default:
        break;
    }//endofswitch

}//endofUSBIO

void Dialog::restart(){

   QPalette lcdpalette = ui->lcdNumber->palette();
   lcdpalette.setColor(QPalette::WindowText,QColor(36, 159, 15));
   ui->lcdNumber->setPalette(lcdpalette);
   ui->lcdNumber->display(QString (".%1").arg(0,3,'f',0,'0' ));
//    ui->lcdNumber->display(0);
   ui->stackedWidget->setCurrentIndex(0);

}//endof restart

void Dialog::waitcoinin(){

    plugNPlay->ReadReport(100);
    QApplication::processEvents();
}//endof waitcoinin

void Dialog::blowset(){

    progressBar->setValue(0);
    ui->stackedWidget->setCurrentIndex(1);
    delay(1000);

}//endof blowset


void Dialog::lungfull(){

    int bar;
    bar=(plugNPlay->ReadBuffer[4] <<8) + plugNPlay->ReadBuffer[5];
/*    if (bar > free_pressure_trigger)
    {
           ui->stackedWidget->setCurrentIndex(1);
    }
    else
    {
           ui->stackedWidget->setCurrentIndex(4);

    }
 */
     progressBar->setValue(bar);

}//endof lungfull


void Dialog::graphset(){

    //delay(200);
    ui->stackedWidget->setCurrentIndex(2);
    double start_time=QDateTime::currentDateTime().toMSecsSinceEpoch()/1000.0;          // to sec: /1000 -> to min: /60 -> to hour: /60
    ui->bac_chart->xAxis->setRange(start_time,start_time+10);                  // Maximum 30 seconds to peak, //setRange(start_time,start_time+15);

}//endof graphset


void Dialog::bac_graph(){
    int bachex=0;
    double bac_peak=0;
    QPalette lcdpalette = ui->lcdNumber->palette();

    bachex = (plugNPlay->ReadBuffer[6] <<8) + plugNPlay->ReadBuffer[7];
    bac_peak=0.0007857*bachex/100;  //0.0003666*bachex/100;
     ui->lcdNumber->display(QString (".%1").arg(bac_peak*1000,3,'f',0,'0' ));
//     ui->lcdNumber->display(bac_peak);
    double current_time = QDateTime::currentDateTime().toMSecsSinceEpoch()/1000.0;
    ui->bac_chart->graph(0)->addData(current_time,bac_peak);

    if (bac_peak>medium_th)
    {
        ui->bac_chart->graph(0)->setBrush(QBrush(QColor(255, 136, 17)));
        lcdpalette.setColor(QPalette::WindowText,QColor(255,136,17));
        ui->lcdNumber->setPalette(lcdpalette);
    }
    if (bac_peak>warning_th)
    {
        ui->bac_chart->graph(0)->setBrush(QBrush(QColor(202, 0, 0)));
        lcdpalette.setColor(QPalette::WindowText,QColor(202, 0, 0));
        ui->lcdNumber->setPalette(lcdpalette);
    }
    ui->bac_chart->replot();

}//endof bac


void Dialog::clear(){
    int bachex;
    double bac_peak=0,peak_time;
    QString record[3];

    QPalette lcdpalette = ui->lcdNumber->palette();

    bachex = (plugNPlay->ReadBuffer[6] <<8) + plugNPlay->ReadBuffer[7];
    bac_peak=0.0007857*bachex/100;  //0.0003666*bachex/100;

    ui->lcdNumber->display(QString (".%1").arg(bac_peak*1000,3,'f',0,'0' ));

    if (bac_peak>warning_th)
    {
        lcdpalette.setColor(QPalette::WindowText,QColor(202, 0, 0));
        ui->lcdNumber->setPalette(lcdpalette);
    }

    peak_time = QDateTime::currentDateTime().toMSecsSinceEpoch()/1000.0;
//    ui->bac_chart->graph(0)->addData(peak_time,bac_peak);
    ui->bac_chart->graph(0)->rescaleKeyAxis();
    ui->bac_chart->replot();
    drawClearPlot(ui->clear_chart,bac_peak);

    record[0]=plugNPlay->GetDate();
    record[1]=plugNPlay->GetTime();
    record[2]=QString::number(bac_peak,'f',3);
    record_data(record,3);

    delay(10000);
    ui->stackedWidget->setCurrentIndex(3);
    led_timer->start(1000);


    if(bac_peak>warning_th){
            ui->bac_rdg->setText(QString ("<font color='Red'>%1</font>").arg(bac_peak, 0, 'f', 3));
            ui->led_label->setText("<font color='Red'>Warning</font>");
            ui->bac_led->setOnColor(QLed::Red);
            ui->bac_msg->setText("Legal limit exceeded. Do not drive. Retest in 30 minutes.\nAs a guide, if you stop drinking alcohol now, \nyou may not be alcohol free until "+zero_datetime);
            QMovie *movie = new QMovie("/root/QT/BAC/rc/bac_warning.gif");
            ui->bac_image->setMovie(movie);
            ui->bac_image->setScaledContents(true);
            movie->start();

    }
    else if (bac_peak>medium_th){
            ui->bac_rdg->setText(QString ("<font color='Yellow'>%1</font>").arg(bac_peak, 0, 'f', 3));
            ui->led_label->setText("<font color='Yellow'>Caution</font>");
            ui->bac_led->setOnColor(QLed::Yellow);
            ui->bac_msg->setText("Do not drink alcohol for 15 minutes then retest.\nAs a guide, if you stop drinking alcohol now,\nyou may not be alcohol free until "+zero_datetime);
            ui->bac_image->setPixmap(QPixmap("/root/QT/BAC/rc/bac_caution.png"));
            ui->bac_image->setScaledContents(true);

    }
    else{
            ui->bac_rdg->setText(QString ("<font color='Green'>%1</font>").arg(bac_peak, 0, 'f', 3));
            ui->led_label->setText("<font color='Green'>Low</font>");
            ui->bac_led->setOnColor(QLed::Green);
            ui->bac_msg->setText("Under legal driving limit.\nRetest after further alcohol consumption.");
            ui->bac_image->setPixmap(QPixmap("/root/QT/BAC/rc/bac_low.png"));
            ui->bac_image->setScaledContents(true);
    }

    delay(20000);
    led_timer->stop();
    ui->bac_chart->graph(0)->clearData();
    ui->clear_chart->graph(0)->clearData();
    ui->clear_chart->clearItems();
    ui->bac_chart->graph(0)->setBrush(QBrush(QColor(128, 255, 128)));
    ui->bac_chart->replot();
    ui->clear_chart->replot();

}//endof clear




void Dialog::led_blink(){

    if(ui->bac_led->value()==false)
        ui->bac_led->setValue(true);
    else
        ui->bac_led->setValue(false);
}

void Dialog::record_data(QString* data,int length){

    QStringList filters,entryList;
    QString currentLocName;

    QDir dataFileDir("/root/history_data");
    filters << "*.log";
    entryList = dataFileDir.entryList(filters);

    if (entryList.size()!=0)
    {
        currentLocName=entryList[0];
    }
    else
    {
        currentLocName="Location-Name.log";
    }

    QFile data_file("/root/history_data/"+currentLocName);
    if (!data_file.open(QIODevice::Append))
        return;
    QTextStream stream(&data_file);
/*
     if(data_file.size()==0)
    {
        QString headers[3]={"DATE","TIME","BAC"};
        for(int i=0; i<3; i++)
        {
            stream << headers[i] <<"\t" << ",";
        }
        stream << "\n";
    }
*/
    for(int i=0; i<length; i++)
    {
        stream << data[i] <<"\t";
    }
    stream << "\n";

}

void Dialog::ShowContextMenu(const QPoint& pos){

    QPoint globalPos = ui->stackedWidget->mapToGlobal(pos);
    QMenu myMenu;
    myMenu.addAction("Exit");

    QAction* selectedItem=myMenu.exec(globalPos);
    if(selectedItem)
    {
       this->accept();

    }
    else
    {
        return;
    }
}

void Dialog::PlayMovie(int index){

    switch(index)
    {
        case 0:
            insert_coin_movie->start();
            blow_movie->stop();
        break;
        case 1:
            insert_coin_movie->stop();
            blow_movie->start();
        break;
        default:
            insert_coin_movie->stop();
            blow_movie->stop();
        break;
    }
}
