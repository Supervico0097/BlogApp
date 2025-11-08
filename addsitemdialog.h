#ifndef ADDSITEMDIALOG_H
#define ADDSITEMDIALOG_H

#include <QDialog>

namespace Ui {
class addsitemdialog;
}

class addsitemdialog : public QDialog
{
    Q_OBJECT

public:
    explicit addsitemdialog(QWidget *parent = nullptr);
    ~addsitemdialog();

private:
    Ui::addsitemdialog *ui;
};

#endif // ADDSITEMDIALOG_H
