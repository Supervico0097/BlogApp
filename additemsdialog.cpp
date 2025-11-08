#include "additemsdialog.h"
#include "ui_additemsdialog.h"
#include "QString"
#include <QDebug>
#include <QDateTime>

AddItemsDialog::AddItemsDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::AddItemsDialog)
{
    ui->setupUi(this);
    ReadFromJson();
}

AddItemsDialog::~AddItemsDialog()
{
    delete ui;
}


void AddItemsDialog::on_pushButton_2_clicked()
{
    resetLabels();
    reject();
}

void AddItemsDialog::on_pushButton_clicked()
{
    ui->ownerID_label->setText("auto");
    ui->DateTime_label->setText("auto");
    QString title = ui->title_lineEdit->text();
    QString currentTime;

    if(editMode)
        currentTime = mainObject.value(currentUser).toObject().value("entries").toArray().at(indexSelected).toObject().value("datetime").toString();

    else
        currentTime = QDateTime::currentDateTime().toString();

    QString content = ui->content_textEdit->toPlainText();


    if (title != NULL && content != NULL){
        WriteToJson(title, content, currentTime);
    }

    ui->title_lineEdit->clear();
    ui->content_textEdit->clear();
}

void AddItemsDialog::setEditMode(bool value)
{
    editMode = value;
}

void AddItemsDialog::resetLabels()
{
    ui->ownerID_label->setText("auto");
    ui->DateTime_label->setText("auto");
    ui->title_lineEdit->clear();
    ui->content_textEdit->clear();
}

void AddItemsDialog::setIndexSelected(int value)
{
    indexSelected = value;
}

void AddItemsDialog::onEdit()
{
    ui->title_lineEdit->setText(mainObject.value(currentUser).toObject().value("entries").toArray().at(indexSelected).toObject().value("title").toString());
    ui->content_textEdit->setText(mainObject.value(currentUser).toObject().value("entries").toArray().at(indexSelected).toObject().value("content").toString());
    ui->ownerID_label->setText(currentUser);
    ui->DateTime_label->setText(mainObject.value(currentUser).toObject().value("entries").toArray().at(indexSelected).toObject().value("datetime").toString());
}

void AddItemsDialog::setMainObject(const QJsonObject &value)
{
    mainObject = value;
}

void AddItemsDialog::setCurrentUser(const QString &value)
{
    currentUser = value;
}

void AddItemsDialog::WriteToJson(QString title, QString content, QString currentTime)
{
    QStringList users = mainObject.keys();
    bool found = false;

    for(auto usr: users)
    {

        //if this user already exists in the json file, then just add this item to the list
        if (currentUser == usr){
            found = true;
            QJsonObject entry;
            QJsonObject usr_temp;

            entry.insert("title", title);
            entry.insert("datetime", currentTime);
            entry.insert("content", content);
            QJsonArray entries= mainObject.value(usr).toObject().value("entries").toArray();
            if(!editMode){
                entries.push_back(entry);
            }
            if (editMode){
                entries.replace(indexSelected, entry);
            }
            usr_temp = mainObject.value(usr).toObject();
            usr_temp.remove("entries");
            usr_temp.insert("entries", entries);
            mainObject.remove(usr);
            mainObject.insert(currentUser, usr_temp);
            break;
        }
    }

    //else if the user does not exist in the JSON, add new object to the json
    if (found == false)
    {
        QJsonObject usr;
        QJsonArray entries;
        QJsonObject entry;

        entry.insert("title", title);
        entry.insert("datetime", currentTime);
        entry.insert("content", content);

        entries.push_back(entry);

        usr.insert("entries", entries);

        mainObject.insert(currentUser, usr);

    }
    //remove file
    QFile file1("../blogs.json");
    file1.remove();
    //write it into a file
    QJsonDocument document;
    document.setObject(mainObject);
    QByteArray bytes = document.toJson(QJsonDocument::Indented);
    QFile file("../blogs.json");

    if (file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate))
    {
        QTextStream iStream(&file);
        iStream.setCodec("utf-8");
        iStream<<bytes;
        file.close();
        accept();
        close();
    }

    else
    {
        qDebug() << "file open failed: " << "../users.json" << Qt::endl;
    }

}

void AddItemsDialog::ReadFromJson()
{
    QJsonDocument document;
    QFile file("../blogs.json");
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
