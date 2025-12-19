#include "loginview.h"
#include "databasemanager.h"
#include <QApplication>
#include <QDebug>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 设置应用程序信息
    a.setApplicationName("诊疗测试系统");
    a.setApplicationVersion("1.0.0");

    // 调试信息
    qDebug() << "应用程序启动，初始化数据库连接...";

    // 显示登录界面
    LoginView loginView;
    loginView.show();

    return a.exec();
}
