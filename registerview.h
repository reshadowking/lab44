#ifndef REGISTERVIEW_H
#define REGISTERVIEW_H

#include <QDialog>

namespace Ui {
class RegisterView;
}

class RegisterView : public QDialog
{
    Q_OBJECT

public:
    explicit RegisterView(QWidget *parent = nullptr);
    ~RegisterView();

signals:
    void registrationSuccess();

private slots:
    void on_pushButtonRegister_clicked();
    void on_pushButtonCancel_clicked();

private:
    bool validateForm();

    Ui::RegisterView *ui;
};

#endif // REGISTERVIEW_H
