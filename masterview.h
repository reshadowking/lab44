#ifndef MASTERVIEW_H
#define MASTERVIEW_H

#include <QWidget>
#include <QStackedWidget>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>

namespace Ui {
class MasterView;
}

class WelcomeView;
class PatientView;
class DoctorView;
class DepartmentView;

class MasterView : public QWidget
{
    Q_OBJECT

public:
    explicit MasterView(QWidget *parent = nullptr);
    ~MasterView();

    void setCurrentUser(const QString& username);
    QStackedWidget* getStackedWidget() const;

public slots:
    void showWelcomeView();
    void showPatientManagement();
    void showDoctorManagement();
    void showDepartmentManagement();
    void logout();

signals:
    void logoutRequested();

private slots:
    void on_pushButton_clicked();  // 返回按钮
    void on_pushButton_2_clicked(); // 注销按钮

private:
    void setupConnections();

    Ui::MasterView *ui;
    WelcomeView* m_welcomeView;
    PatientView* m_patientView;
    DoctorView* m_doctorView;
    DepartmentView* m_departmentView;
    QString m_currentUser;
};

#endif // MASTERVIEW_H
