#ifndef WELCOMEVIEW_H
#define WELCOMEVIEW_H

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>

namespace Ui {
class WelcomeView;
}

class WelcomeView : public QWidget
{
    Q_OBJECT

public:
    explicit WelcomeView(QWidget *parent = nullptr);
    ~WelcomeView();

signals:
    void patientManagementRequested();
    void doctorManagementRequested();
    void departmentManagementRequested();

private slots:
    void on_btPatient_clicked();
    void on_btDoctor_clicked();
    void on_pushButton_clicked();

private:
    Ui::WelcomeView *ui;
};

#endif // WELCOMEVIEW_H
