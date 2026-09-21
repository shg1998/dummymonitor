#include "printer.h"

Printer::Printer(QObject *parent)
    : QObject{parent}
{
   data_counter=0;
   log_start=false;
   for(char i=0;i<ECG_LEAD_NUM_SIZE-2;i++)
   {
       buffer[i].clear();
   }
   connect(&_delay, SIGNAL(timeout()), this, SLOT(delay_timeout()));
}

void Printer::getData(RecInData &In)
{
    Data=In;
    if (data_counter<Sample_data && log_start==true) data_log_Real();
    else  if (data_counter>=Sample_data && log_start==true)
    {
    log_start=false;
    data_counter=0;
    print();
    for(char i=0;i<ECG_LEAD_NUM_SIZE-2;i++)
    {
        buffer[i].clear();
    }
    }
    if(In.RecSetting.IsNew)
    {



            qDebug()<<"recorder[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[";
            if(true == In.RecSetting.IsStartRec )log_start=true;
    }
    if(false == In.RecSetting.IsNew)
    {
        return;
    }

}
void Printer::data_log_Real()
{
    float tempFloat=0;
    bool pos_neg=false;
data_counter+=Data.LeadsBuff[0].size();
    for(char i=0;i<ECG_LEAD_NUM_SIZE-2;i++)
    {





      //  buffer[i].clear();
        for(quint32 x=0;x<Data.LeadsBuff[i].size();x++)
        {

            tempFloat=Data.LeadsBuff[i].at(x);
            if(tempFloat==0XFFFF)
            {
                if(pos_neg==false)
                {
                    buffer[i].append(valid_data[i]+20);
                    pos_neg=true;
                }
                else
                {
                    buffer[i].append(valid_data[i]-20);
                    pos_neg=false;
                }
            }
            else
            {
                buffer[i].append((int)tempFloat);
                valid_data[i]=(int)tempFloat;
            }

            //buffer[i].append((int)tempFloat);
        }
    }
}
void Printer::print()
{
struct header_prints header;


    QLineSeries *series1 = new QLineSeries();
    QLineSeries *series2 = new QLineSeries();
     QLineSeries *series3 = new QLineSeries();
      QLineSeries *series4 = new QLineSeries();
       QLineSeries *series5 = new QLineSeries();
        QLineSeries *series6 = new QLineSeries();
         QLineSeries *series7 = new QLineSeries();
          QLineSeries *series8 = new QLineSeries();
           QLineSeries *series9 = new QLineSeries();
            QLineSeries *series10 = new QLineSeries();
             QLineSeries *series11 = new QLineSeries();
             QLineSeries *series12 = new QLineSeries();
             QLineSeries *calib = new QLineSeries();
//             quint16 num=3000;



                 for(char i=0;i<ECG_LEAD_NUM_SIZE-2;i++)
                 {
                    if(0==i)
                    {
                        for(quint32 j=0;j<buffer[i].size ();j++)
                        {
                        series1->append(j+xSignal, (buffer[i].at (j)*signal_offset)+1000);
                        }
                    }
                    if(1==i)
                    {
                            for(quint32 j=0;j<buffer[i].size ();j++)
                            {
                            series2->append(j+xSignal, (buffer[i].at (j)*signal_offset)+800);
                            }
                    }
                    if(8==i)
                    {
                        for(quint32 j=0;j<buffer[i].size ();j++)
                        {
                        series3->append(j+xSignal, (buffer[i].at (j)*signal_offset)+600);
                        }
                    }
                    if(9==i)
                    {
                            for(quint32 j=0;j<buffer[i].size ();j++)
                            {
                            series4->append(j+xSignal, (buffer[i].at (j)*signal_offset)+400);
                            }
                    }
                    if(10==i)
                    {
                        for(quint32 j=0;j<buffer[i].size ();j++)
                        {
                        series5->append(j+xSignal, (buffer[i].at (j)*signal_offset)+200);
                        }
                    }
                    if(11==i)
                    {
                            for(quint32 j=0;j<buffer[i].size ();j++)
                            {
                            series6->append(j+xSignal, (buffer[i].at (j)*signal_offset)+0);
                            }
                    }
                    if(2==i)
                    {
                        for(quint32 j=0;j<buffer[i].size ();j++)
                        {
                        series7->append(j+xSignal, (buffer[i].at (j)*signal_offset)-200);
                        }
                    }
                    if(3==i)
                    {
                            for(quint32 j=0;j<buffer[i].size ();j++)
                            {
                            series8->append(j+xSignal, (buffer[i].at (j)*signal_offset)-400);
                            }
                    }
                    if(4==i)
                    {
                        for(quint32 j=0;j<buffer[i].size ();j++)
                        {
                        series9->append(j+xSignal, (buffer[i].at (j)*signal_offset)-600);
                        }
                    }
                    if(5==i)
                    {
                            for(quint32 j=0;j<buffer[i].size ();j++)
                            {
                            series10->append(j+xSignal, (buffer[i].at (j)*signal_offset)-800);
                            }
                    }
                    if(6==i)
                    {
                        for(quint32 j=0;j<buffer[i].size ();j++)
                        {
                        series11->append(j+xSignal, (buffer[i].at (j)*signal_offset)-1000);
                        }
                    }
                    if(7==i)
                    {
                            for(quint32 j=0;j<buffer[i].size ();j++)
                            {
                            series12->append(j+xSignal, (buffer[i].at (j)*signal_offset)-1200);
                            }
                    }
              }
                 switch(Data.RecSetting.RecInfo.Sensitivity)
                 {
                 case SENSITIVITY_2_5:   calibY_offset=25;break;
                 case SENSITIVITY_5:     calibY_offset=50;break;
                 case SENSITIVITY_10:    calibY_offset=100;break;
                 case SENSITIVITY_20:    calibY_offset=200;break;
                 case SENSITIVITY_AUTO:
                 {
                     switch(Data.RecSetting.RecInfo.AutoGain)
                     {
                     case SENSITIVITY_2_5:   calibY_offset=25;break;
                     case SENSITIVITY_5:     calibY_offset=50;break;
                     case SENSITIVITY_10:    calibY_offset=100;break;
                     case SENSITIVITY_20:    calibY_offset=200;break;
                     default:                calibY_offset=100;break;
                     }break;
                 }

                 default:                header.gain="Error";
                 };
                 for(quint32 j=0;j<200;j++)
                 {
                     calib->append (calibX+j,calibY);
                 }
                 for(quint32 j=0;j<calibY_offset;j++)
                 {
                     calib->append (calibX+200,calibY+j);
                 }
                 for(quint32 j=0;j<200;j++)
                 {
                     calib->append ((calibX+200)+j,calibY+calibY_offset);
                 }
                 for(quint32 j=0;j<calibY_offset;j++)
                 {
                     calib->append (calibX+400,(calibY+calibY_offset)-j);
                 }
                 for(quint32 j=0;j<200;j++)
                 {
                     calib->append ((calibX+400)+j,calibY);
                 }
                 QChart *chart = new QChart();

                 chart->legend()->hide();



                  chart->addSeries(series1);
                chart->addSeries(series2);
                 chart->addSeries(series3);
                 chart->addSeries(series4);
                 chart->addSeries(series5);
                 chart->addSeries(series6);
                 chart->addSeries(series7);
                chart->addSeries(series8);
                 chart->addSeries(series9);
                 chart->addSeries(series10);
                 chart->addSeries(series11);
                 chart->addSeries(series12);
                 chart->addSeries(calib);
             chart->createDefaultAxes();

            chart->setX (10);



                // chart->legend()->hide();
              // chart->setTitle("test");
             //chart->axisX()->hide();
             //chart->axisY()->hide();
              QPen pen3 ;
              pen3.setWidthF(0.3);
              pen3.setBrush(QBrush("black")); // or just pen.setColor("red");
             pen3.setCapStyle(Qt::SquareCap);
             pen3.setStyle(Qt::SolidLine);
             pen3.setJoinStyle(Qt::RoundJoin);

             QValueAxis *axisX = new QValueAxis;

             axisX->setRange(0, 1000);
             axisX->setTickCount(40);

             axisX->setGridLineColor("black");
             //axisX->hide();
             axisX->setGridLinePen(pen3);
             axisX->setLabelsVisible(false);
             //axisX->hide();
             QValueAxis *axisY = new QValueAxis;

             axisY->setRange(-15, 250);
             axisY->setTickCount(58);
             axisY->setGridLineColor("black");
             axisY->setLabelsVisible(false);
             //axisY->hide();
             axisY->setGridLinePen(pen3);
               chart->axisX()->setRange(0, Sample_data);
                 chart->axisY()->setRange(-1500, 1200);
             // chart->axisY()->setGridLineColor("red");
             // chart->axisX()->setGridLineColor("red");

             //![3]

             //chart->resize(70,100);
             //![4]
                 QChartView *chartView = new QChartView(chart);
                chartView->chart()->setTheme( QChart::ChartTheme::ChartThemeQt);
              //  chartView->setMargins (QMargins::setLeft (0));
             chartView->chart()->setAxisX(axisX);
             chartView->chart()->setAxisY(axisY);
             //chartView->setBaseSize();
                 chartView->setRenderHint(QPainter::Antialiasing);
                 chartView->setRenderHint(QPainter::SmoothPixmapTransform);
                 chartView->setRenderHint(QPainter::HighQualityAntialiasing);
                 chartView->setRenderHint(QPainter::TextAntialiasing);

                 chart->setMargins (QMargins(0,0,0,0));
                 //QRectF r1(0,0,100,70);
                 chart->setPlotArea(QRectF(0,150,850 ,1100));


                 //chartView.margins ().left (0);

                 QPen pen2 ;
                 pen2.setCapStyle(Qt::MPenCapStyle);
                 pen2.setStyle(Qt::SolidLine);
                 pen2.setJoinStyle(Qt::MPenJoinStyle);
               //  pen2.setWidth(1);
                 pen2.setWidthF(0.8);
                 pen2.setBrush(QBrush("green")); // or just pen.setColor("red");
                 //series0->setPen(pen2);
                 series1->setPen(pen2);
                 series2->setPen(pen2);
                 series3->setPen(pen2);
                 series4->setPen(pen2);
                 series5->setPen(pen2);
                 series6->setPen(pen2);
                 series7->setPen(pen2);
                 series8->setPen(pen2);
                 series9->setPen(pen2);
                 series10->setPen(pen2);
                 series11->setPen(pen2);
                   series12->setPen(pen2);
     //        series12->setVisible(false);
             //![4]
             //QRect rect = chart()->plotArea().toRect();
                 //chartView->chart()->setMargins(QMargins(0,0,0,0));
              chartView->chart()->setBackgroundRoundness(0);
              //chartView->chart()->setBackgroundVisible(false);
              chartView->chart()->setPlotAreaBackgroundVisible(false);

              // chartView->chart()->setBackgroundPen(pen4);
             chartView->chart()->rect().center();
            chartView->resize(850 ,1170 );

               QPixmap p = chartView->grab();

             //QPixmap p = chartView->grab();
             //p.QPixmap(120,120);
             //    QOpenGLWidget *glWidget  = chartView->findChild<QOpenGLWidget*>();
             //    if(glWidget){
             //        QPainter painter(&p);
             //      //  QPoint d = glWidget.mapToGlobal(QPoint())-chartView.mapToGlobal(QPoint());
             //        QPoint d=  glWidget->mapToGlobal(QPoint())-chartView->mapToGlobal(QPoint());
             //        //painter.scale(64,64);
             //        painter.setCompositionMode(QPainter::CompositionMode_Source);
             //        painter.drawImage(d, glWidget->grabFramebuffer());
             //        //painter.end();
             //       // painter.setBrush(brush);
             ////        QRect r1(100, 50, 200, 150);
             ////        painter.drawRect(r1);
             ////        painter.fillRect(r1, brush);
             ////         painter.drawEllipse(r1);

             //painter.end();
             //    }

                 p.save("test2.png", "png");





              QImage img2("test2.png");

               QPainter painter(&img2);
              painter.scale(1,1);
               painter.setPen(QPen(Qt::black));
               QFont serifFont("Times", 25, QFont::Thin);
               painter.setFont(serifFont);
               painter.drawText(QPoint(ver,ann),"  I");
               painter.drawText(QPoint(ver,ann+(offset*1))," II");
               painter.drawText(QPoint(ver,ann+(offset*2)),"III");
               painter.drawText(QPoint(ver,ann+(offset*3)),"aVR");
               painter.drawText(QPoint(ver,ann+(offset*4)),"aVL");
               painter.drawText(QPoint(ver,ann+(offset*5)),"aVF");
               painter.drawText(QPoint(ver,ann+(offset*6))," V1");
               painter.drawText(QPoint(ver,ann+(offset*7))," V2");
               painter.drawText(QPoint(ver,ann+(offset*8))," V3");
               painter.drawText(QPoint(ver,ann+(offset*9))," V4");
               painter.drawText(QPoint(ver,ann+(offset*10))," V5");
               painter.drawText(QPoint(ver,ann+(offset*11))," V6");
               painter.drawText(QPoint(90,180),"1mV");
               painter.drawText(QPoint(160,sec_y),"1s");
               painter.drawText(QPoint(160+(sec_x*1),sec_y),"2s");
               painter.drawText(QPoint(160+(sec_x*2),sec_y),"3s");
               painter.drawText(QPoint(160+(sec_x*3),sec_y),"4s");
               painter.drawText(QPoint(160+(sec_x*4),sec_y),"5s");
               painter.drawText(QPoint(160+(sec_x*5),sec_y),"6s");
               painter.drawText(QPoint(160+(sec_x*6),sec_y),"7s");
              painter.setPen(QPen(Qt::white));
              QBrush brush1;
              brush1.setColor(Qt::lightGray);
              brush1.setStyle(Qt::SolidPattern);
              painter.setBrush(brush1);
              //painter.setBrush(QBrush(Qt::SolidPattern,Qt::SolidPattern));
             QRect r1(10,10,850 ,142);//box info
              painter.drawRect(r1);
             painter.setPen(QPen(Qt::black));
             //QFont newFont("Fantasy", 18, QFont::Bold, true);
             //int id = QFontDatabase::addApplicationFont("/root/ARIAL.ttf");
             //QString family = QFontDatabase::applicationFontFamilies(id).at(0);
             //QFont ARIAL(family);
             //SNAP____.setItalic(true);
             //font.AbsoluteSpacing();
             //painter.setFont(newFont);
             painter.setPen(QPen(Qt::blue));
             QFont serifFont1("Times", 18, QFont::ExtraBold);
             painter.setFont(serifFont1);
             painter.drawText(QPoint(first_col-20,first_raw),"System Info");
             painter.drawText(QPoint(first_col,second_raw),"Date :");
             painter.drawText(QPoint(first_col,third_raw),"Time :");
             painter.drawText(QPoint(first_col,fourth_raw),"Hospital :");
             painter.drawText(QPoint(first_col,five_raw),"Physician :");





             painter.drawText(QPoint(second_col-20,first_raw),"Patient Info");
             painter.drawText(QPoint(second_col,second_raw),"Name :");
             painter.drawText(QPoint(second_col,third_raw),"ID :");
             painter.drawText(QPoint(second_col,fourth_raw),"Gender :");
             painter.drawText(QPoint(second_col,five_raw),"Weight :");
             painter.drawText(QPoint(second_col,six_raw),"Height :");
             painter.drawText(QPoint(second_col,seven_raw),"Age :");
             //painter.drawText(QPoint(second_col,eight_raw),"Blood Type :");





             painter.drawText(QPoint(third_col-20,first_raw),"Recorder Setting");
             painter.drawText(QPoint(third_col,second_raw),"Rec Mode :");
              painter.drawText(QPoint(third_col,third_raw),"Gain :");
             painter.drawText(QPoint(third_col,fourth_raw),"Speed :");
             painter.drawText(QPoint(third_col,five_raw),"Filter :");
             painter.drawText(QPoint(third_col,six_raw),"Pace :");

             if(Data.RecSetting.SystemSettingInfo.CalendarType==CALENDAR_CHRISTIAN)
             {
                 header.date=Data.RecSetting.SystemSettingInfo.SysDateTime.date().toString("yyyy/MM/dd");
             }
             else
             {

                 QStringList SOLAR=  ConvertDate.MiladytoShamsi(Data.RecSetting.SystemSettingInfo.SysDateTime.date().toString("yyyy"),Data.RecSetting.SystemSettingInfo.SysDateTime.date().toString("MM"),Data.RecSetting.SystemSettingInfo.SysDateTime.date().toString("dd"));
                 header.date=SOLAR[0]+"/"+SOLAR[1]+"/"+SOLAR[2];
             }
             header.time=Data.RecSetting.SystemSettingInfo.SysDateTime.time().toString("hh:mm:ss");
             switch(Data.RecSetting.PrintModinfo.Mode)
             {
             case RECORDMODE_MANUAL_1_1:   header.rec_type="Manual 1+1";break;
             case RECORDMODE_MANUAL_3:     header.rec_type="Manual 3";break;
             case RECORDMODE_MANUAL_3_1:   header.rec_type="Manual 3+1";break;
             case RECORDMODE_MANUAL_3_2:   header.rec_type="Manual 3+2";break;
             case RECORDMODE_MANUAL_3_3:   header.rec_type="Manual 3+3";break;
             case RECORDMODE_MANUAL_6:     header.rec_type="Manual 6";break;
             case RECORDMODE_MANUAL_6_1:   header.rec_type="Manual 6+1";break;
             case RECORDMODE_MANUAL_6_2:   header.rec_type="Manual 6+2";break;
             case RECORDMODE_MANUAL_6_3:   header.rec_type="Manual 6+3";break;
             case RECORDMODE_MANUAL_12:    header.rec_type="Manual 12";break;
             case RECORDMODE_AUTO_1_1:     header.rec_type="Auto 1+1";break;
             case RECORDMODE_AUTO_3:       header.rec_type="Auto 3";break;
             case RECORDMODE_AUTO_3_1:     header.rec_type="Auto 3+1";break;
             case RECORDMODE_AUTO_3_2:     header.rec_type="Auto 3+2";break;
             case RECORDMODE_AUTO_3_3:     header.rec_type="Auto 3+3";break;
             case RECORDMODE_AUTO_6:       header.rec_type="Auto 6";break;
             case RECORDMODE_AUTO_6_3:     header.rec_type="Auto 6+3";break;
             case RECORDMODE_AUTO_6_2:     header.rec_type="Auto 6+2";break;
             case RECORDMODE_AUTO_6_1:     header.rec_type="Auto 6+1";break;
             case RECORDMODE_AUTO_12:      header.rec_type="Auto 12";break;
             case RECORDMODE_RHYTHM_1:       header.rec_type="Rhythm_1";break;
             case RECORDMODE_RHYTHM_2:       header.rec_type="Rhythm_2";break;
             case RECORDMODE_RHYTHM_3:       header.rec_type="Rhythm_3";break;
             default:                      header.rec_type="Error";break ;
             };
             if(Data.HeartRate>=20 && Data.HeartRate<=300)
             {

                 header.heart_rate=QString::number(Data.HeartRate) ;
             }
             else if(Data.HeartRate<20)
             {
                 header.heart_rate="---";
             }
             else if(Data.HeartRate>300)
             {
                 header.heart_rate="+++";
             }
             //   header.name=Data.RecSetting.PatientInfo.Name;
             if(Data.RecSetting.UserSettingInfo.Demo==STATUS_OFF)
             {
                 header.name=Data.RecSetting.PatientInfo.Name;
                 header.patient_id=Data.RecSetting.PatientInfo.ID;
                 header.hospital_ward=Data.RecSetting.SystemSettingInfo.HospitalWard;
                 header.physician_name=Data.RecSetting.PatientInfo.PhysicianName;
             }
             else
             {
                 header.name= "DEMO";
                 header.patient_id="DEMO";
                 header.hospital_ward="DEMO";
                 header.physician_name="DEMO";
             }

             switch(Data.RecSetting.PatientInfo.Gender)
             {
             case GENDER_MALE:   header.gender="Male";break;
             case GENDER_FEMALE: header.gender="Female";break;
             case GENDER_NONE:   header.gender="None";break;
             default:            header.gender="None";
             };
             header.weight=Data.RecSetting.PatientInfo.Weight;

             switch(Data.RecSetting.PatientInfo.Units.Weight)
             {
             case WEIGHT_UNIT_KG: header.weightUNIT="Kg";break;
             case WEIGHT_UNIT_LB: header.weightUNIT="LB";break;
             default:             header.weightUNIT="None";break;
             };

             header.height=Data.RecSetting.PatientInfo.Height;
             // header.height="180";
             // Data.RecSetting.PatientInfo.Units.Height=HIGHT_UNIT_CM;
             switch(Data.RecSetting.PatientInfo.Units.Height)
             {
             case HIGHT_UNIT_CM:   header.heightUNIT="Cm";break;
             case HIGHT_UNIT_FOOT: header.heightUNIT="foot";break;
             default:              header.heightUNIT="None";break;
             };
             //Data.RecSetting.PatientInfo.BloodType=O_BLOOD_POSITIVE;
             switch(Data.RecSetting.PatientInfo.BloodType)
             {
             case A_BLOOD_POSITIVE: header.blood_type="A+";break;
             case A_BLOOD_NEGATIVE: header.blood_type="A-";break;
             case B_BLOOD_POSITIVE: header.blood_type="B+";break;
             case B_BLOOD_NEGATIVE: header.blood_type="B-";break;
             case AB_BLOOD_POSITIVE:header.blood_type="AB+";break;
             case AB_BLOOD_NEGATIVE:header.blood_type="AB-";break;
             case O_BLOOD_POSITIVE: header.blood_type="O+";break;
             case O_BLOOD_NEGATIVE: header.blood_type="O-";break;
             case BLOOD_UNKNOWN:    header.blood_type="Unknown";break;
             default:               header.blood_type="Unknown";
             };
             header.age=Data.RecSetting.PatientInfo.Age;
             // header.age="35";
             // Data.RecSetting.PatientInfo.Units.Age=AGE_UNIT_YEARS;
             switch(Data.RecSetting.PatientInfo.Units.Age)
             {
             case AGE_UNIT_YEARS:   header.ageUNIT="Years";break;
             case AGE_UNIT_MONTH:   header.ageUNIT="Month";break;
             default:               header.ageUNIT="None";break;
             };

             switch(Data.RecSetting.RecInfo.Sensitivity)
             {
             case SENSITIVITY_2_5:   header.gain="2.5";break;
             case SENSITIVITY_5:     header.gain="5";break;
             case SENSITIVITY_10:    header.gain="10";break;
             case SENSITIVITY_20:    header.gain="20";break;
             case SENSITIVITY_AUTO:
             {
                 switch(Data.RecSetting.RecInfo.AutoGain)
                 {
                 case SENSITIVITY_2_5:   header.gain="Auto(2.5)";break;
                 case SENSITIVITY_5:     header.gain="Auto(5)";break;
                 case SENSITIVITY_10:    header.gain="Auto(10)";break;
                 case SENSITIVITY_20:    header.gain="Auto(20)";break;
                 default:                header.gain="Error";
                 }break;
             }

             default:                header.gain="Error";
             };
             // header.filter="0.5-150-H50-EmG";
             //  Data.RecSetting.Filterinfo.DriftFilter=STATUS_ON;
             switch(Data.RecSetting.Filterinfo.DriftFilter)
             {
             case STATUS_OFF: header.filterdrift=" ";break;
             case STATUS_ON:  header.filterdrift="Drift-";break;
             default:         header.filterdrift="error-";
             };
             // Data.RecSetting.Filterinfo.LowPassFilter=FRQ_150_HZ;
             switch(Data.RecSetting.Filterinfo.LowPassFilter)
             {
             case FRQ_OFF:     header.filterlowpass=" ";break;
             case FRQ_25_HZ:   header.filterlowpass="25-";break;
             case FRQ_35_HZ:   header.filterlowpass="35-";break;
             case FRQ_75_HZ:   header.filterlowpass="75-";break;
             case FRQ_150_HZ:  header.filterlowpass="150-";break;
             default:          header.filterlowpass="error-";
             };
             //Data.RecSetting.Filterinfo.HUMFilter=FRQ_50_HZ;
             switch(Data.RecSetting.Filterinfo.HUMFilter)
             {
             case HUM_FILTER_OFF: header.filterHUM=" ";break;
             case FRQ_50_HZ:      header.filterHUM="HUM-";break;
             case FRQ_60_HZ:      header.filterHUM="HUM-";break;
             case HUM_FILTER_ON:  header.filterHUM="HUM-";break;
             default:             header.filterHUM="error";

             };
             // Data.RecSetting.Filterinfo.EMGFilter=STATUS_OFF;
             switch(Data.RecSetting.Filterinfo.EMGFilter)
             {
             case STATUS_OFF:     header.filterEMG=" ";break;
             case STATUS_ON:      header.filterEMG="EMG";break;
             default:             header.filterEMG="error";
             };
             // header.hospital_ward=Data.RecSetting.SystemSettingInfo.HospitalWard;
             // header.hospital_ward="Milad Hospital";
             switch(Data.RecSetting.RecInfo.PaperSpeed)
             {
             case PAPER_SPEED_6_25:  {header.speed="6.25";break;}
             case PAPER_SPEED_12_5:  {header.speed="12.5";break;}
             case PAPER_SPEED_25:    {header.speed="25.0";break;}
             case PAPER_SPEED_50:    {header.speed="50.0";break;}
             default:                {header.speed="25.0";}
             };

             //header.physician_name="Dr mansoori";
             //Data.RecSetting.RecInfo.RecTime=REC_TIME_6;
             header.rec_time=QString::number(Data.RecSetting.RecInfo.RecTime+3) ;
             header.rhythm_time=QString::number((Data.RecSetting.PrintModinfo.LenOfRhythmRec+1)*30) ;
             if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_1_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6)header.rec_time="---";
             switch(Data.RecSetting.PrintModinfo.RhythmLead[0])
             {
             case ECG_LEAD_I:   header.rhythm_lead_1="I";break;
             case ECG_LEAD_II:  header.rhythm_lead_1="II";break;
             case ECG_LEAD_V1:  header.rhythm_lead_1="V1";break;
             case ECG_LEAD_V2:  header.rhythm_lead_1="V2";break;
             case ECG_LEAD_V3:  header.rhythm_lead_1="V3";break;
             case ECG_LEAD_V4:  header.rhythm_lead_1="V4";break;
             case ECG_LEAD_V5:  header.rhythm_lead_1="V5";break;
             case ECG_LEAD_V6:  header.rhythm_lead_1="V6";break;
             case ECG_LEAD_III: header.rhythm_lead_1="III";break;
             case ECG_LEAD_AVR: header.rhythm_lead_1="aVR";break;
             case ECG_LEAD_AVL: header.rhythm_lead_1="aVL";break;
             case ECG_LEAD_AVF: header.rhythm_lead_1="aVF";break;
             default:           header.rhythm_lead_1="error";
             };
             switch(Data.RecSetting.PrintModinfo.RhythmLead[1])
             {
             case ECG_LEAD_I:   header.rhythm_lead_2="I";break;
             case ECG_LEAD_II:  header.rhythm_lead_2="II";break;
             case ECG_LEAD_V1:  header.rhythm_lead_2="V1";break;
             case ECG_LEAD_V2:  header.rhythm_lead_2="V2";break;
             case ECG_LEAD_V3:  header.rhythm_lead_2="V3";break;
             case ECG_LEAD_V4:  header.rhythm_lead_2="V4";break;
             case ECG_LEAD_V5:  header.rhythm_lead_2="V5";break;
             case ECG_LEAD_V6:  header.rhythm_lead_2="V6";break;
             case ECG_LEAD_III: header.rhythm_lead_2="III";break;
             case ECG_LEAD_AVR: header.rhythm_lead_2="aVR";break;
             case ECG_LEAD_AVL: header.rhythm_lead_2="aVL";break;
             case ECG_LEAD_AVF: header.rhythm_lead_2="aVF";break;
             default:           header.rhythm_lead_2="error";
             };
             switch(Data.RecSetting.PrintModinfo.RhythmLead[2])
             {
             case ECG_LEAD_I:   header.rhythm_lead_3="I";break;
             case ECG_LEAD_II:  header.rhythm_lead_3="II";break;
             case ECG_LEAD_V1:  header.rhythm_lead_3="V1";break;
             case ECG_LEAD_V2:  header.rhythm_lead_3="V2";break;
             case ECG_LEAD_V3:  header.rhythm_lead_3="V3";break;
             case ECG_LEAD_V4:  header.rhythm_lead_3="V4";break;
             case ECG_LEAD_V5:  header.rhythm_lead_3="V5";break;
             case ECG_LEAD_V6:  header.rhythm_lead_3="V6";break;
             case ECG_LEAD_III: header.rhythm_lead_3="III";break;
             case ECG_LEAD_AVR: header.rhythm_lead_3="aVR";break;
             case ECG_LEAD_AVL: header.rhythm_lead_3="aVL";break;
             case ECG_LEAD_AVF: header.rhythm_lead_3="aVF";break;
             default:           header.rhythm_lead_3="error";
             };

             switch(Data.RecSetting.PrintModinfo.RecState)
             {
             case REC_STATE_SYNC:           header.rec_mod="Sync";break;
             case REC_STATE_REAL_TIME:       header.rec_mod="Real";break;
             default:                          header.rec_mod="error";
             };
             // Data.RecSetting.RecStatus=REC_STATUS_NORMAL;
             switch(Data.RecSetting.RecStatus)
             {
             case REC_STATUS_NORMAL:           header.rec_status="Normal ";break;
             case REC_STATUS_RHYTHM:           header.rec_status="Normal ";break;
             case REC_STATUS_REVIEW:           header.rec_status="REVIEW ";break;
             case REC_STATUS_PERIODIC:         header.rec_status="PERIODIC ";break;
             case REC_STATUS_COPY:             header.rec_status="COPY ";break;
             case REC_STATUS_PERIODIC_RHYTHM:  header.rec_status="PERIODIC ";break;
             default:                          header.rec_status="error ";
             };
             // Data.RecSetting.UserSettingInfo.Pace=STATUS_OFF;
             switch(Data.RecSetting.UserSettingInfo.Pace)
             {
             case STATUS_OFF:           header.Pace="OFF";break;
             case STATUS_ON:            header.Pace="ON";break;
             default:                   header.Pace="unknow";
             };
             // Data.RecSetting.SystemSettingInfo.Demo=STATUS_OFF;
             switch(Data.RecSetting.UserSettingInfo.Demo)
             {
             case STATUS_OFF:           header.Demo="";break;
             case STATUS_ON:            header.Demo="Demo ON";break;
             default:                   header.Demo="";
             };
             // Data.RecSetting.TypePower=TYPE_POWER_AC;
             switch(Data.RecSetting.SystemSettingInfo.PowerType)
             {
             case TYPE_POWER_AC:           header.Power="AC";break;
             case TYPE_POWER_BATTERY:      header.Power="Batt";break;
             default:                   header.Power="Unknow";
             };
             switch( Data.RecSetting.UserSettingInfo.Measurment)
             {
             case MEAS_DISABLE:           header.Measurment="OFF";break;
             case MEAS_GLOBAL:            header.Measurment="Enable(Global)";break;
             case MEAS_DETAILS:           header.Measurment="Enable(Details)";break;
             default:                     header.Measurment="Unknown";
             };
             header.empty="                              ";
             header.Dash="--------------------";

             //Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()="SAADAT";
             if(Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()=="SAADAT" || Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()=="SAADAT[M]")
             {
                 header.company=Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()+"(DENA 1210)";
             }
             else if(Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()=="DAHIAN")
             {
                 header.company=Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()+"(YASHAM 1260)";
             }
             else if(Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()=="TRIONARA")
             {
                 header.company=Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()+"(KARDIO 1210)";
             }
             else if(Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()=="URUK")
             {
                 header.company=Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()+"(EM 1210)";
             }
             else
             {
                 header.version=Data.RecSetting.Aboutinfo.MainSoftVersion;
             }

             header.version=Data.RecSetting.Aboutinfo.MainSoftVersion;

             switch( Data.RecSetting.UserSettingInfo.SmartRecord)
             {
             case STATUS_OFF:           header.rec_model="OFF";break;
             case STATUS_ON:            header.rec_model="ON";break;
             default:                     header.rec_model="Unknown";
             };
             switch( Data.RecSetting.SystemSettingInfo.NetworkSetting.Pacs)
             {
             case STATUS_OFF:           header.PACS="OFF";break;
             case STATUS_ON:            header.PACS="ON";break;
             default:                     header.PACS="Unknown";
             };
             switch( Data.RecSetting.UserSettingInfo.Save)
             {
             case DISABLE:           header.save="OFF";break;
             case ENABLE:            header.save="ON";break;
             default:                     header.save="Unknown";
             };


             painter.setPen(QPen(Qt::black));
             QFont serifFont2("Times", 18, QFont::Normal);
             painter.setFont(serifFont2);




             painter.drawText(QPoint(first_col+90,second_raw),header.date);
             painter.drawText(QPoint(first_col+90,third_raw),header.time);
             painter.drawText(QPoint(first_col+90,fourth_raw),header.hospital_ward);
             painter.drawText(QPoint(first_col+90,five_raw),header.physician_name);






             painter.drawText(QPoint(second_col+90,second_raw),header.name);
             painter.drawText(QPoint(second_col+90,third_raw),header.patient_id);
             painter.drawText(QPoint(second_col+90,fourth_raw),header.gender);
             painter.drawText(QPoint(second_col+90,five_raw),header.weight+" "+header.weightUNIT);
             painter.drawText(QPoint(second_col+90,six_raw),header.height+" "+header.heightUNIT);
             painter.drawText(QPoint(second_col+90,seven_raw),header.age+" "+header.ageUNIT);
             //painter.drawText(QPoint(second_col+90,eight_raw),header.blood_type);




             painter.drawText(QPoint(third_col+90,second_raw),header.rec_status+"-" + header.rec_type);
              painter.drawText(QPoint(third_col+90,third_raw),header.gain+" mm/mv");
             painter.drawText(QPoint(third_col+90,fourth_raw),header.speed+" mm/s");
             painter.drawText(QPoint(third_col+90,five_raw),header.filterdrift+header.filterlowpass+header.filterHUM+header.filterEMG);
             painter.drawText(QPoint(third_col+90,six_raw),header.Pace);
               img2.save("test3.png");









                 //  QString fileName = QFileDialog::getOpenFileName(0,"Open File",QString(),"PNG File(*.png)");



                //QPrinter printer;

                 //printer.setResolution(QPrinter::PrinterResolution);
                //printer.setOrientation(QPrinter::Portrait);
                //printer.setPaperSize(QPrinter::A4Small);
                //printer.setPageMargins (0,0,0,0,QPrinter::Millimeter);
                //printer.setFullPage(true);
                //printer.setResolution(72);
                //printer.setFullPage(true);

               QPageLayout mylayout;
               QPageSize mysize;
               QMarginsF mymargin;
               mymargin.setBottom (0);
                mymargin.setLeft (0);
                 mymargin.setRight (0);
                  mymargin.setTop (0);
               mysize.size (QPageSize::A4,QPageSize::Millimeter);
               mylayout.setOrientation (QPageLayout::Landscape);
               mylayout.setMargins (mymargin);
               mylayout.setMode (QPageLayout::FullPageMode);
             mylayout.setPageSize ( mysize);
               QPrinter printer(QPrinter::HighResolution);
                //printer.setOrientation(QPrinter::Landscape);
                printer.setPageLayout (mylayout);
                printer.setOutputFormat(QPrinter::PdfFormat);
                //printer.setPaperSize(QPrinter::A4);
               // printer.setPageMargins(0,0,0,0,QPrinter::Millimeter);
                printer.setFullPage( true );
              QString fileName = "/root/test1.pdf";
                printer.setOutputFileName(fileName);

                //QPainter painter;
//                painter.begin(&printer); //printer paper

//                 printer.setPaperSource(QPrinter::MaxPageSource);
//                  QPrintDialog *dlg = new QPrintDialog(&printer,0);
//                  if(dlg->exec() == QDialog::Accepted) {

                QImage img11("test3.png");// your images
               QImage img12("LOGO.jpg");
                 QImage img13("test3.png");

                painter.drawImage(0, 0, img11); // xi, yi is the position for imagei
                painter.drawImage(50,200, img12);
             img13.save("test3.png");


                                 QImage img("test3.png");

                                 QPainter painter1(&printer);
                                painter1.scale(11.3,11.7);
                                 painter1.drawImage(QPoint(0,0),img);

                                 painter1.end();




                                   //  QApplication a(argc, argv);
                                     QGraphicsScene scene;
                                     QGraphicsView view(&scene);
                                     QGraphicsPixmapItem item(QPixmap("test3.png"));
                                     scene.addItem(&item);
                                     //view.show();
                                     //return a.exec();
                                     _delay.start (3000);





                     //  }

                       // delete dlg;
             // QTextEdit parent;
             //    parent.setText("We are the world!");
             //       parent.show();
             //    QString filename = QFileDialog::getOpenFileName(&parent,"Open File",QString(),"image File(*.png)");
             //       qDebug()<<"Print file name .scaled(1100,700,Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation)is "<<filename;
             //           QPrinter printer(QPrinter::HighResolution);
             //           printer.setOutputFormat(QPrinter::NativeFormat);
             //           printer.setOutputFileName(filename);
             //           QPrintDialog*dlg = new QPrintDialog(&printer,&parent);
             //           dlg->setWindowTitle(QObject::tr("Print Document"));
             //           if(dlg->exec() == QDialog::Accepted) {
             //               parent.print(&printer);
             //           }
             //           delete dlg;

             //![5]
             //    QMainWindow window;
             //    window.setCentralWidget(chartView);
             //    window.resize(400, 300);
             //    window.showFullScreen();
             //![5]
}
void Printer::sendData()
{
    _OutData.TypeReq = TYPE_REQ_RECORDER_TO_UI;
    _OutData.IsChange=true;
    emit sendData(_OutData);
    _OutData.IsChange=false;
    _OutData.IsEndGroupRec=false;
    emit sendData(_OutData);
}
void Printer::delay_timeout()
{
      QString printer_name;
      //printer_name.append ("lp -d  ")
     _delay.stop ();
     printer_name= (Data.RecSetting.RecInfo.PrinterName);
     QProcess1.execute("lp -d  "+printer_name+" /root/test1.pdf");
     //QProcess1.execute("lp -d  HP_LaserJet_P2035 /root/test1.pdf");

     _OutData.IsEndRec=true;
     //_OutData.CountRec=counter_recorder;
     sendData();
     _OutData.IsEndRec=true;
     //_OutData.CountRec=counter_recorder;
     sendData();
     _OutData.IsEndRec=true;
     //_OutData.CountRec=counter_recorder;
     sendData();
     _OutData.IsEndRec=false;
     sendData();
}
