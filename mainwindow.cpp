#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_pushButton_2_clicked()
{
    form.setModal(true);
    int state = form.exec();

    if (state == 0)
    {
        form.resetForm();
    }
}

void MainWindow::on_pushButton_clicked()
{
    if (ui->lineEdit->text() != NULL && ui->lineEdit_2->text() !=NULL)
    {
        if(form.validateLogin(ui->lineEdit->text(), ui->lineEdit_2->text())){
            blogWindow.setCurrentUser(ui->lineEdit->text());
            hide();
            blogWindow.show();
            blogWindow.FillList();
        }
        else {
            ui->lineEdit->clear();
            ui->lineEdit_2->clear();
        }
    }
}
