#include "registerform.h"
#include "ui_registerform.h"
#include "QString"
#include <QDebug>

registerForm::registerForm(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::registerForm)
{
    ui->setupUi(this);
    ui->error_Label->hide();
    ui->label_5->hide();
    readFromJson();
}

registerForm::~registerForm()
{
    delete ui;
}


void registerForm::on_Cancel_PushButton_clicked()
{
    ui->Email_lineEdit->clear();
    ui->user_ID_lineEdit->clear();
    ui->Password_lineEdit->clear();
    reject();
}

void registerForm::on_register_PushButton_clicked()
{
    QString userID = ui->user_ID_lineEdit->text();
    QString Email = ui->Email_lineEdit->text();
    QString password = ui->Password_lineEdit->text();

    if (userID == NULL || Email == NULL || password == NULL)
        ui->error_Label->show();

    //if user filled all information
    else {
        if(validateRegistration(userID)){
            writeToJson(userID, Email, password);
            ui->Email_lineEdit->clear();
            ui->user_ID_lineEdit->clear();
            ui->Password_lineEdit->clear();}
    }

}

void registerForm::writeToJson(QString ID, QString email, QString password)
{
    QJsonObject usr;
    QJsonDocument document;

    usr.insert("userID", ID);
    usr.insert("Email", email);
    usr.insert("Password", password);
    mainObject.insert(ID, usr);
    document.setObject(mainObject);
    QByteArray bytes = document.toJson(QJsonDocument::Indented);
    QFile file("../users.json");

    if (file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate))
    {
        QTextStream iStream(&file);
        iStream.setCodec("utf-8");
        iStream<<bytes;
        file.close();
        accept();
    }

    else
    {
        qDebug() << "file open failed: " << "../users.json" << Qt::endl;
    }



}

void registerForm::readFromJson()
{
    QJsonDocument document;
    QFile file("../users.json");
    if (file.open( QIODevice::ReadOnly))
    {
        QByteArray bytes = file.readAll();
        file.close();

        QJsonParseError jsonError;
        document = QJsonDocument::fromJson(bytes, &jsonError);
        if (jsonError.error != QJsonParseError::NoError)
        {
           //qDebug() << "fromJson failed: " << jsonError.errorString().toStdString() << Qt::endl;
           return;
        }
        if (document.isObject())
        {
            mainObject = document.object();
        }
    }
}

bool registerForm::validateRegistration(QString ID)
{
   QStringList users = mainObject.keys();

   for(auto usr: users)
   {
       if (ID == usr){
            ui->label_5->show();
            return false;
       }
   }
   return true;
}

bool registerForm::validateLogin(QString ID, QString Password)
{
    QStringList users = mainObject.keys();

    for(auto usr: users)
    {
        if (ID == usr){
              if (mainObject.value(usr).toObject().value("Password").toString() == Password)
                  return true;
        }
    }
    return false;
}

void registerForm::resetForm()
{
    ui->Email_lineEdit->clear();
    ui->user_ID_lineEdit->clear();
    ui->Password_lineEdit->clear();
}

