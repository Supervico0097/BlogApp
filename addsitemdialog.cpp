#include "addsitemdialog.h"
#include "ui_addsitemdialog.h"

addsitemdialog::addsitemdialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::addsitemdialog)
{
    ui->setupUi(this);
}

addsitemdialog::~addsitemdialog()
{
    delete ui;
}
