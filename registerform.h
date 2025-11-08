#ifndef REGISTERFORM_H
#define REGISTERFORM_H

#include <QDialog>
#include "QString"
#include <QJsonDocument>
#include <QJsonParseError>
#include <QJsonObject>
#include <QJsonValue>
#include <QJsonArray>
#include <QFile>

namespace Ui {
class registerForm;
}

class registerForm : public QDialog
{
    Q_OBJECT

public:
    explicit registerForm(QWidget *parent = nullptr);
    ~registerForm();
    void writeToJson(QString ID, QString email, QString password);
    void readFromJson();
    bool validateRegistration(QString ID);
    bool validateLogin(QString ID, QString Password);
    void resetForm();




private slots:
    void on_Cancel_PushButton_clicked();
    void on_register_PushButton_clicked();

private:
    Ui::registerForm *ui;
    QJsonObject mainObject;
};



#endif // REGISTERFORM_H
