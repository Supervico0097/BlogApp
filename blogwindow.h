#ifndef BLOGWINDOW_H
#define BLOGWINDOW_H

#include <QMainWindow>
#include "additemsdialog.h"

namespace Ui {
class BlogWindow;
}

class BlogWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit BlogWindow(QWidget *parent = nullptr);
    ~BlogWindow();

    void setCurrentUser(const QString &value);
    void readFromJson();
    void FillList();

private slots:
    void on_add_pushButton_clicked();
    void on_listView_clicked(const QModelIndex &index);
    void on_delete_pushButton_3_clicked();
    void on_edit_pushButton_2_clicked();
    void on_listView_doubleClicked(const QModelIndex &index);

private:
    Ui::BlogWindow *ui;
    AddItemsDialog addItem;
    QString currentUser;
    QJsonObject mainObject;
    int indexClicked;
};

#endif // BLOGWINDOW_H
