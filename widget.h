#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QNetworkInterface>
#include <QRegExp>
#include <QRandomGenerator>
#include <QDate>
#include <QFile>
#include <QFileInfo>
QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:

    void on_pushButton_2_clicked();

    void on_pushButton_3_clicked();

    void on_pushButton_4_clicked();

    void on_pushButton_5_clicked();

private:
    Ui::Widget *ui;
    QString tenToHexL(int ten);
    QString hexToBin(QString hex,int maxL=8);
    QString intToBin(int ten,int maxL);
    QString getMachineCode();
    QString newFunction(QString mc,int day);
    int getValidity(QString code);
    void writeLicense(QString code,QString dthex,int days);
    void updateLicense();
    void checkLicense();

    uint8_t pwd[256]={23,95,39,51,15,49,18,20,78,45,24,4,74,113,100,123,
                      0,37,34,121,127,108,25,37,37,56,20,75,34,8,112,87,
                      19,117,101,4,24,35,82,107,93,51,95,108,28,33,88,6,
                      23,26,25,65,84,56,62,33,120,1,65,87,47,51,39,43,
                      78,23,41,43,95,26,76,50,121,96,75,8,13,24,23,115,
                      40,99,123,72,52,87,5,81,117,115,42,38,59,26,38,94,
                      105,28,6,87,18,75,93,107,101,62,19,18,7,37,89,73,
                      23,92,12,59,46,48,59,10,70,7,81,59,43,77,95,107,
                      72,66,67,59,48,106,126,120,31,80,105,99,127,9,96,72,
                      70,27,47,67,32,80,33,64,112,56,13,27,10,71,63,63,
                      100,59,91,8,1,65,9,35,14,90,71,90,123,37,21,47,
                      16,62,110,69,39,55,75,30,113,122,53,73,22,29,111,29,
                      114,89,27,85,76,84,52,85,76,62,26,60,109,90,44,21,
                      20,46,115,108,19,35,58,55,55,78,27,49,12,69,105,74,
                      109,91,90,108,127,95,76,53,53,112,74,72,79,26,109,102,
                      21,10,25,68,67,17,29,22,59,80,39,97,120,104,0,109};

};
#endif // WIDGET_H
