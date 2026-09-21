#ifndef PRINTER_H
#define PRINTER_H

#include <QObject>
#include "ModuleData.h"
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtCharts/QChartView>
#include <QLineSeries>
#include <QImage>
#include<QOpenGLWidget>
#include<QPoint>
#include <QPrinter>
#include <QtGui>
#include <QtCore>
#include<QFileDialog>
#include <QTextEdit>
#include <QPrintDialog>
#include <QtCharts>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#include <QtCharts/QAbstractBarSeries>
#include <QtCharts/QPercentBarSeries>
#include <QtCharts/QStackedBarSeries>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QLineSeries>
#include <QtCharts/QSplineSeries>
#include <QtCharts/QScatterSeries>
#include <QtCharts/QAreaSeries>
#include <QtCharts/QLegend>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtCore/QRandomGenerator>
#include <QtCharts/QBarCategoryAxis>
#include <QtWidgets/QApplication>
#include <QtCharts/QValueAxis>
#include <qdateconvertor.h>
class Printer : public QObject
{
    Q_OBJECT
    public:
        explicit Printer(QObject *parent = nullptr);
    ~Printer(){};
    signals:
        void sendData(RecOutData);

    public slots:
        void getData(RecInData &In);
        void delay_timeout();
    private:
        #define ann 240
        #define offset 80
        #define marjin 70
        #define sec_x 105
        #define sec_y 1167
        #define ver 20 //anottation
        #define xSignal 600
        #define Sample_data 8130
        #define signal_offset 1.2
        #define first_col 50
        #define second_col 320
        #define third_col 610
        #define first_raw 35
        #define second_raw 60
        #define third_raw 75
        #define fourth_raw 90
        #define five_raw 105
        #define six_raw 120
        #define seven_raw 135
        #define eight_raw 150
        #define nine_raw 165
        #define calibY 950
        #define calibX 420
       // #define calibY_offset 100
        struct header_prints {

            QString date;
            QString time;
            QString rec_type;
            QString heart_rate;
            QString name;
            QString patient_id;
            QString gender;
            QString weight;
            QString weightUNIT;
            QString height;
            QString heightUNIT;
            QString blood_type;
            QString age;
            QString ageUNIT;
            QString gain;
            QString filterdrift;
            QString filterEMG;
            QString filterHUM;
            QString filterlowpass;
            QString hospital_ward;
            QString speed;
            QString physician_name;
            QString rec_time;
            QString rhythm_time;
            QString rhythm_lead_1;
            QString rhythm_lead_2;
            QString rhythm_lead_3;
            QString lead_mode;
            QString rec_mod;
            QString empty;
            QString company;
            QString version;
            QString rec_status;
            QString Pace;
            QString Demo;
            QString Power;
             QString Dash;
             QString Measurment;
             QString rec_model;
        QString PACS;
        QString save;
        };
        RecInData Data;
        RecOutData  _OutData;
        qint16 valid_data[13];
        QVector<qint16> buffer[ECG_LEAD_NUM_SIZE];
        quint16 data_counter;
        quint16 calibY_offset;
        bool log_start;
        void data_log_Real();
        void print();
        QProcess QProcess1;
        QTimer _delay;
        void sendData();
        QDateConvertor ConvertDate;

};

#endif // PRINTER_H
