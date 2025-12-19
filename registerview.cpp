#include "registerview.h"
#include "ui_registerview.h"
#include "databasemanager.h"
#include <QMessageBox>
#include <QTimer>

RegisterView::RegisterView(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::RegisterView)
{
    ui->setupUi(this);

    // 设置窗口属性
    setWindowTitle("用户注册");
    setFixedSize(400, 300);

    // 设置密码显示为圆点
    ui->lineEditPassword->setEchoMode(QLineEdit::Password);
    ui->lineEditConfirmPassword->setEchoMode(QLineEdit::Password);
}

RegisterView::~RegisterView()
{
    delete ui;
}

void RegisterView::on_pushButtonRegister_clicked()
{
    if (!validateForm()) {
        return;
    }

    QString username = ui->lineEditUsername->text().trimmed();
    QString password = ui->lineEditPassword->text();

    // 检查用户名是否已存在
    if (DatabaseManager::instance().isUsernameExists(username)) {
        QMessageBox::warning(this, "注册失败", "用户名已存在，请使用其他用户名！");
        ui->lineEditUsername->clear();
        ui->lineEditUsername->setFocus();
        return;
    }

    // 注册用户
    if (DatabaseManager::instance().registerUser(username, password)) {
        QMessageBox::information(this, "注册成功",
                                 QString("注册成功！\n\n用户名：%1").arg(username));

        // 发射注册成功信号（无参数）
        emit registrationSuccess();

        // 延迟关闭窗口，确保信号被处理
        QTimer::singleShot(100, this, [this]() {
            accept();
        });
    } else {
        QMessageBox::warning(this, "注册失败", "注册失败，请稍后重试！");
    }
}

void RegisterView::on_pushButtonCancel_clicked()
{
    reject();
}

bool RegisterView::validateForm()
{
    // 验证用户名
    QString username = ui->lineEditUsername->text().trimmed();
    if (username.isEmpty()) {
        QMessageBox::warning(this, "验证错误", "请输入用户名！");
        ui->lineEditUsername->setFocus();
        return false;
    }

    if (username.length() < 3 || username.length() > 20) {
        QMessageBox::warning(this, "验证错误", "用户名长度应为3-20位字符！");
        ui->lineEditUsername->setFocus();
        return false;
    }

    // 验证密码
    QString password = ui->lineEditPassword->text();
    if (password.isEmpty()) {
        QMessageBox::warning(this, "验证错误", "请输入密码！");
        ui->lineEditPassword->setFocus();
        return false;
    }

    if (password.length() < 6 || password.length() > 20) {
        QMessageBox::warning(this, "验证错误", "密码长度应为6-20位字符！");
        ui->lineEditPassword->setFocus();
        return false;
    }

    // 验证确认密码
    QString confirmPassword = ui->lineEditConfirmPassword->text();
    if (confirmPassword.isEmpty()) {
        QMessageBox::warning(this, "验证错误", "请确认密码！");
        ui->lineEditConfirmPassword->setFocus();
        return false;
    }

    if (password != confirmPassword) {
        QMessageBox::warning(this, "验证错误", "两次输入的密码不一致！");
        ui->lineEditConfirmPassword->clear();
        ui->lineEditConfirmPassword->setFocus();
        return false;
    }

    return true;
}
