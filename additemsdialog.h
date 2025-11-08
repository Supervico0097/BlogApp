#ifndef ADDITEMSDIALOG_H
#define ADDITEMSDIALOG_H

#include <QDialog>
#include <QJsonDocument>
#include <QJsonParseError>
#include <QJsonObject>
#include <QJsonValue>
#include <QJsonArray>
#include <QFile>

namespace Ui {
class AddItemsDialog;
}

class AddItemsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddItemsDialog(QWidget *parent = nullptr);
    ~AddItemsDialog();
    void setCurrentUser(const QString &value);
    void WriteToJson(QString title, QString content, QString currentTime);
    void ReadFromJson();
    void setMainObject(const QJsonObject &value);
    void setIndexSelected(int value);
    void onEdit();
    void setEditMode(bool value);
    void resetLabels();

private slots:
    void on_pushButton_2_clicked();
    void on_pushButton_clicked();

private:
    Ui::AddItemsDialog *ui;
    QString currentUser;
    QJsonObject mainObject;
    int indexSelected;
    bool editMode;
};

#endif // ADDITEMSDIALOG_H
