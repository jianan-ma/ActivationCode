#include "widget.h"
#include "ui_widget.h"
#include <QDebug>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    setWindowTitle("激活码生成器");
    ui->lineEdit_2->setText(getMachineCode());
    ui->dateEdit->setDate(QDate::currentDate());
}

Widget::~Widget()
{
    delete ui;
}

QString Widget::tenToHexL(int ten)
{
    QString a="0123456789abcdef";
    QString res;
    if(ten>255)
    {
        res=a.at(ten/4096);
        res.append(a.at(ten/256%16));
        res.append(a.at(ten/16%16));
        res.append(a.at(ten%16));
    }
    else
    {
        res="00";
        res.append(a.at(ten/16));
        res.append(a.at(ten%16));
    }
    return res;
}

QString Widget::hexToBin(QString hex,int maxL)
{
    QString bin = QString::number(hex.toInt(nullptr,16),2);
    while (bin.length()<maxL) {
        bin.prepend('0');
    }
    return bin;
}

QString Widget::intToBin(int ten, int maxL)
{
    QString bin = QString::number(ten,2);
    while (bin.length()<maxL) {
        bin.prepend('0');
    }
    return bin;
}

QString Widget::getMachineCode()
{
    QString text;
    //获取非00-00-00-00-00-00的mac地址
    QRegExp regmac("00.00.00.00.00.00");
    foreach(QNetworkInterface interface,QNetworkInterface::allInterfaces()){
        text = interface.hardwareAddress();
        if(text.indexOf(regmac)>=0)
            continue;
        else
            break;
    }
    QString machineCode;
    for(int i=0;i<6;i++){
        machineCode.append(text.mid(0,2));
        text.remove(0,3);
    }
    return machineCode;
}

QString Widget::newFunction(QString mc, int day)
{
    QString newcode;
    for(int i=0;i<6;i++){
        int index=mc.mid(i*2,2).toUInt(nullptr,16);
        newcode.append(QString::number(pwd[index],16));
    }
    QDate date = QDate::currentDate();
    int y=date.year()-2000;
    int m=date.month();
    int d=date.day();
    QString dts = intToBin(y,7)+intToBin(m,4)+intToBin(d,5);
    qDebug()<<dts;
    int dt = dts.toInt(nullptr,2);
    QString dthex = QString::number(dt,16);
    qDebug()<<newcode<<dthex;
    QString copycode = newcode;
    copycode.replace(0,1,newcode[1]);
    copycode.replace(1,1,newcode[0]);
    copycode.replace(2,1,newcode[4]);
    copycode.replace(4,1,newcode[2]);
    copycode.replace(7,1,newcode[10]);
    copycode.replace(10,1,newcode[7]);

    QStringList binlst;
    binlst.append(hexToBin(copycode.mid(0,2)));
    binlst.append(hexToBin(copycode.mid(2,2)));
    binlst.append(hexToBin(copycode.mid(4,2)));
    binlst.append(hexToBin(copycode.mid(6,2)));
    binlst.append(hexToBin(copycode.mid(8,2)));
    binlst.append(hexToBin(copycode.mid(10,2)));
    int jy = 0;
    for(int i=7;i>=0;i--){
        int nums=0;
        for(int j=0;j<6;j++){
            if(binlst.at(j).at(i)=='1')
                nums++;
        }
        if(nums%2==1)
            jy += 1<<i;
    }
    qDebug()<<jy;
    jy += day;
    int local = day%6;
    copycode.insert(local*2,tenToHexL(jy));
    copycode.append(dthex);
    qDebug()<<copycode;
    return copycode;
}

int Widget::getValidity(QString code)
{
    QDate date = QDate::currentDate();
    int y=date.year()-2000;
    int m=date.month();
    int d=date.day();
    QString dts = intToBin(y,7)+intToBin(m,4)+intToBin(d,5);
    int dt = dts.toInt(nullptr,2);
    QString dthex = QString::number(dt,16);
    if(dthex!=code.mid(16,4)){
        qDebug()<<"code over time!";
        return 0;
    }
    code.remove(16,4);
    QString mc = getMachineCode();
    QString newcode;
    for(int i=0;i<6;i++){
        int index=mc.mid(i*2,2).toUInt(nullptr,16);
        newcode.append(QString::number(pwd[index],16));
    }

    qDebug()<<newcode<<dthex;
    QString copycode = newcode;
    copycode.replace(0,1,newcode[1]);
    copycode.replace(1,1,newcode[0]);
    copycode.replace(2,1,newcode[4]);
    copycode.replace(4,1,newcode[2]);
    copycode.replace(7,1,newcode[10]);
    copycode.replace(10,1,newcode[7]);

    QStringList binlst;
    binlst.append(hexToBin(copycode.mid(0,2)));
    binlst.append(hexToBin(copycode.mid(2,2)));
    binlst.append(hexToBin(copycode.mid(4,2)));
    binlst.append(hexToBin(copycode.mid(6,2)));
    binlst.append(hexToBin(copycode.mid(8,2)));
    binlst.append(hexToBin(copycode.mid(10,2)));
    int jy = 0;
    for(int i=7;i>=0;i--){
        int nums=0;
        for(int j=0;j<6;j++){
            if(binlst.at(j).at(i)=='1')
                nums++;
        }
        if(nums%2==1)
            jy += 1<<i;
    }
    int validity=0;
    for(int i=0;i<12;i+=2){
        if(copycode.mid(i,2)!=code.mid(i,2)){
            validity = code.mid(i,4).toInt(nullptr,16)-jy;
            code.remove(i,4);
            break;
        }
    }
    if(copycode==code){
        writeLicense(copycode,dthex,validity);
        return validity;
    }
    else
        return 0;
}

void Widget::writeLicense(QString code,QString dthex,int days)
{
    QDate yxq = QDate::currentDate().addDays(days);
    int y=yxq.year()-2000;
    int m=yxq.month();
    int d=yxq.day();
    QString dts = intToBin(y,7)+intToBin(m,4)+intToBin(d,5);
    int dt = dts.toInt(nullptr,2);
    QString yxqhex = QString::number(dt,16);

    QFile file("license.dat");
    file.open(QIODevice::WriteOnly);
    QDataStream ds(&file);
    QByteArray ba;
    ba.resize(10);
    for(int i=0;i<6;i++){
        ba[i]=uchar(code.mid(i*2,2).toUInt(nullptr,16));
    }
    ba[6]=uchar(dthex.mid(0,2).toUInt(nullptr,16));
    ba[7]=uchar(dthex.mid(2,2).toUInt(nullptr,16));
    ba[8]=uchar(yxqhex.mid(0,2).toUInt(nullptr,16));
    ba[9]=uchar(yxqhex.mid(2,2).toUInt(nullptr,16));
    ds<<(QByteArray)ba;
    file.flush();
    file.close();
}

void Widget::updateLicense()
{
    QFile file("license.dat");
    file.open(QIODevice::ReadWrite);
    QDataStream ds(&file);
    QByteArray ba;
    ds>>ba;

    QDate today = ui->dateEdit->date();//此处为测试用，实际日期请用currentDate()
    int y=today.year()-2000;
    int m=today.month();
    int d=today.day();
    QString s_today = intToBin(y,7)+intToBin(m,4)+intToBin(d,5);
    int dt = s_today.toInt(nullptr,2);
    QString hex = QString::number(dt,16);
    ba[6]=uchar(hex.mid(0,2).toUInt(nullptr,16));
    ba[7]=uchar(hex.mid(2,2).toUInt(nullptr,16));
    file.resize(0);
    file.seek(0);
    ds<<ba;
    file.flush();
    file.close();
}

void Widget::checkLicense()
{
    QFile file("license.dat");
    file.open(QIODevice::ReadOnly);
    QDataStream ds(&file);
    QByteArray ba;
    ds>>ba;

    QString code = ba.toHex();
    QString shortcode = code.mid(0,12);

    QString mc = getMachineCode();
    QString newcode;
    for(int i=0;i<6;i++){
        int index=mc.mid(i*2,2).toUInt(nullptr,16);
        newcode.append(QString::number(pwd[index],16));
    }

    QString copycode = newcode;
    copycode.replace(0,1,newcode[1]);
    copycode.replace(1,1,newcode[0]);
    copycode.replace(2,1,newcode[4]);
    copycode.replace(4,1,newcode[2]);
    copycode.replace(7,1,newcode[10]);
    copycode.replace(10,1,newcode[7]);
    if(shortcode!=copycode){
        qDebug()<<"校验不通过";
        return;
    }

    QDate lastDate;
    QString dts = code.mid(12,4);
    int idt = dts.toInt(nullptr,16);
    int y = idt>>9;
    int m = (idt>>5) & ((1<<4)-1);
    int d = idt & ((1<<5)-1);
    lastDate.setDate(y+2000,m,d);
    if(lastDate.daysTo(QDate::currentDate())<0){
        qDebug()<<"时间非法";
        return;
    }

    QDate today = QDate::currentDate();
    y=today.year()-2000;
    m=today.month();
    d=today.day();
    QString s_today = intToBin(y,7)+intToBin(m,4)+intToBin(d,5);
    int dt = s_today.toInt(nullptr,2);
    QString s_yxq = code.mid(16,4);
    if(s_yxq.toInt(nullptr,16)<dt){
        qDebug()<<"已过期";
        return;
    }
}

void Widget::on_pushButton_2_clicked()
{
    quint16 days = getValidity(ui->lineEdit->text());
    ui->result->setText(QString::number(days));
}

void Widget::on_pushButton_3_clicked()
{
    QString code=newFunction(ui->edt_machine->text(),ui->edt_time->text().toInt());
    ui->edt_activate->setText(code);
}

void Widget::on_pushButton_4_clicked()
{
    QFile file("license.dat");
    file.open(QIODevice::ReadOnly);
    QDataStream ds(&file);
    QByteArray ba;
    ds>>ba;

    QString code = ba.toHex();
    QString shortcode = code.mid(0,12);

    QString mc = getMachineCode();
    QString newcode;
    for(int i=0;i<6;i++){
        int index=mc.mid(i*2,2).toUInt(nullptr,16);
        newcode.append(QString::number(pwd[index],16));
    }

    QString copycode = newcode;
    copycode.replace(0,1,newcode[1]);
    copycode.replace(1,1,newcode[0]);
    copycode.replace(2,1,newcode[4]);
    copycode.replace(4,1,newcode[2]);
    copycode.replace(7,1,newcode[10]);
    copycode.replace(10,1,newcode[7]);
    if(shortcode!=copycode){
        qDebug()<<"校验不通过";
        return;
    }

    QDate lastDate;
    QString dts = code.mid(12,4);
    int idt = dts.toInt(nullptr,16);
    int y = idt>>9;
    int m = (idt>>5) & ((1<<4)-1);
    int d = idt & ((1<<5)-1);
    lastDate.setDate(y+2000,m,d);
    if(lastDate.daysTo(QDate::currentDate())<0){
        qDebug()<<"时间非法";
        return;
    }

    QDate today = QDate::currentDate();
    y=today.year()-2000;
    m=today.month();
    d=today.day();
    QString s_today = intToBin(y,7)+intToBin(m,4)+intToBin(d,5);
    int dt = s_today.toInt(nullptr,2);
    QString s_yxq = code.mid(16,4);
    if(s_yxq.toInt(nullptr,16)<dt){
        qDebug()<<"已过期";
        return;
    }
}

void Widget::on_pushButton_5_clicked()
{
    updateLicense();
}
