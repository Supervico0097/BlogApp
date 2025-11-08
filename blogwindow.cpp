#include "blogwindow.h"
#include "ui_blogwindow.h"
#include "qstringlistmodel.h"

BlogWindow::BlogWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::BlogWindow)
{
    ui->setupUi(this);
    readFromJson();
}

BlogWindow::~BlogWindow()
{
    delete ui;
}

void BlogWindow::on_add_pushButton_clicked()
{
    addItem.setModal(true);
    addItem.setCurrentUser(currentUser);
    addItem.setEditMode(false);
    int closed = addItem.exec();

    if (closed == 0)
        addItem.resetLabels();

    readFromJson();
    FillList();
    ui->edit_pushButton_2->setEnabled(false);
    ui->delete_pushButton_3->setEnabled(false);
}

void BlogWindow::setCurrentUser(const QString &value)
{
    currentUser = value;
    readFromJson();
}

void BlogWindow::readFromJson()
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

void BlogWindow::FillList()
{
    QStringList users = mainObject.keys();

    for(auto usr: users)
    {
        //if this user already exists in the json file, then just add this item to the list
        if (currentUser == usr){
            QJsonArray entries= mainObject.value(usr).toObject().value("entries").toArray();
            QStringListModel *model;
            model = new QStringListModel(this);
            QStringList list;
            for (int i=0; i<(entries.size()); i++)
            {
                list << entries.at(i).toObject().value("title").toString();

            }
            model->setStringList(list);
            ui->listView->setModel(model);
        }

    }


}

void BlogWindow::on_listView_clicked(const QModelIndex &index)
{
    ui->edit_pushButton_2->setEnabled(true);
    ui->delete_pushButton_3->setEnabled(true);
    indexClicked=index.row();
}

void BlogWindow::on_delete_pushButton_3_clicked()
{
    QStringList users = mainObject.keys();
    QJsonObject usr_temp;

    for(auto usr: users)
    {
        if (currentUser == usr)
        {
            QJsonArray entries= mainObject.value(usr).toObject().value("entries").toArray();
            entries.removeAt(indexClicked);
            qDebug()<<entries;
            usr_temp = mainObject.value(usr).toObject();
            usr_temp.remove("entries");
            usr_temp.insert("entries", entries);
            mainObject.remove(usr);
            mainObject.insert(currentUser, usr_temp);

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
            }

            else
            {
                qDebug() << "file open failed: " << "../users.json" << Qt::endl;
            }
            addItem.setMainObject(mainObject);
            FillList();

            break;
        }
    }

    ui->edit_pushButton_2->setEnabled(false);
    ui->delete_pushButton_3->setEnabled(false);

}


void BlogWindow::on_edit_pushButton_2_clicked()
{
    addItem.setModal(true);
    addItem.setCurrentUser(currentUser);
    addItem.setIndexSelected(indexClicked);
    addItem.setEditMode(true);
    addItem.onEdit();
    int closed = addItem.exec();

    if (closed == 0)
        addItem.resetLabels();

    readFromJson();
    FillList();
    ui->edit_pushButton_2->setEnabled(false);
    ui->delete_pushButton_3->setEnabled(false);
}



void BlogWindow::on_listView_doubleClicked(const QModelIndex &index)
{
    qDebug() <<"Hello";
    addItem.setModal(true);
    addItem.setCurrentUser(currentUser);
    addItem.setIndexSelected(index.row());
    addItem.setEditMode(true);
    addItem.onEdit();
    int closed = addItem.exec();

    if (closed == 0)
        addItem.resetLabels();

    readFromJson();
    FillList();
    ui->edit_pushButton_2->setEnabled(false);
    ui->delete_pushButton_3->setEnabled(false);
}

