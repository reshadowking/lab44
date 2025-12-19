#include "loginview.h"
#include "ui_loginview.h"
#include "databasemanager.h"
#include "masterview.h"
#include "registerview.h"
#include <QMessageBox>
#include <QDebug>
#include <QTimer>

LoginView::LoginView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LoginView)
    , m_masterView(nullptr)
{
    ui->setupUi(this);

    // 设置窗口属性
    setWindowTitle("医院诊疗系统 - 登录");
    setFixedSize(581, 275);

    // 设置密码显示为圆点
    ui->lineEditPassword->setEchoMode(QLineEdit::Password);

    // 连接信号槽
    connect(ui->pushButtonLogin, &QPushButton::clicked,
            this, &LoginView::on_pushButtonLogin_clicked);
    connect(ui->pushButtonRegister, &QPushButton::clicked,
            this, &LoginView::on_pushButtonRegister_clicked);
    connect(ui->lineEditPassword, &QLineEdit::returnPressed,
            this, &LoginView::on_pushButtonLogin_clicked);

    // 连接登录成功信号
    connect(this, &LoginView::loginSuccessful, this, &LoginView::onLoginSuccess);

    qDebug() << "登录界面初始化完成";
}

LoginView::~LoginView()
{
    if (m_masterView) {
        delete m_masterView;
        m_masterView = nullptr;
    }
    delete ui;
}

void LoginView::on_pushButtonLogin_clicked()
{
    QString username = ui->lineEditUsername->text().trimmed();
    QString password = ui->lineEditPassword->text();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "登录失败", "请输入用户名和密码！");
        return;
    }

    // 验证用户
    if (DatabaseManager::instance().validateUser(username, password)) {
        qDebug() << "用户登录成功:" << username;
        emit loginSuccessful(username);
    } else {
        QMessageBox::warning(this, "登录失败", "用户名或密码错误！");
        ui->lineEditPassword->clear();
        ui->lineEditPassword->setFocus();
    }
}

void LoginView::on_pushButtonRegister_clicked()
{
    // 创建注册界面
    RegisterView *registerView = new RegisterView(this);
    registerView->setAttribute(Qt::WA_DeleteOnClose);

    // 连接注册成功信号
    connect(registerView, &RegisterView::registrationSuccess, this, [this]() {
        // 注册成功后清空输入框，让用户手动输入
        ui->lineEditUsername->clear();
        ui->lineEditPassword->clear();
        ui->lineEditUsername->setFocus();

        QMessageBox::information(this, "注册成功",
                                 "注册成功！\n\n请使用新账号登录。");

        qDebug() << "用户注册成功，返回登录界面";
    });

    // 模态显示注册窗口
    registerView->exec();
}

void LoginView::onLoginSuccess(const QString& username)
{
    // 创建或显示主界面
    if (!m_masterView) {
        m_masterView = new MasterView();
    }

    m_masterView->setCurrentUser(username);
    m_masterView->show();

    // 隐藏登录界面
    this->hide();

    qDebug() << "用户登录成功，进入主界面:" << username;
}

void LoginView::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);

    // 显示时清空输入框并获得焦点
    ui->lineEditUsername->clear();
    ui->lineEditPassword->clear();
    ui->lineEditUsername->setFocus();
}
