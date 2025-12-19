#ifndef LOGINVIEW_H
#define LOGINVIEW_H

#include <QWidget>
#include <QShowEvent>

namespace Ui {
class LoginView;
}

class MasterView;
class RegisterView;

class LoginView : public QWidget
{
    Q_OBJECT

public:
    explicit LoginView(QWidget *parent = nullptr);
    ~LoginView();

signals:
    void loginSuccessful(const QString& username);

protected:
    void showEvent(QShowEvent *event) override;

private slots:
    void on_pushButtonLogin_clicked();
    void on_pushButtonRegister_clicked();
    void onLoginSuccess(const QString& username);

private:
    Ui::LoginView *ui;
    MasterView* m_masterView;
};

#endif // LOGINVIEW_H
