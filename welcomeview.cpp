#include "welcomeview.h"
#include "ui_welcomeview.h"
#include <QDebug>

WelcomeView::WelcomeView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::WelcomeView)
{
    ui->setupUi(this);

    // 设置按钮连接
    connect(ui->btDepartment, &QPushButton::clicked, this, &WelcomeView::on_pushButton_clicked);
    connect(ui->btDoctor, &QPushButton::clicked, this, &WelcomeView::on_btDoctor_clicked);
    connect(ui->btPatient, &QPushButton::clicked, this, &WelcomeView::on_btPatient_clicked);
}

WelcomeView::~WelcomeView()
{
    delete ui;
}

void WelcomeView::on_btPatient_clicked()
{
    qDebug() << "患者管理按钮被点击";
    emit patientManagementRequested();
}

void WelcomeView::on_btDoctor_clicked()
{
    qDebug() << "医生管理按钮被点击";
    emit doctorManagementRequested();
}

void WelcomeView::on_pushButton_clicked()
{
    qDebug() << "科室管理按钮被点击";
    emit departmentManagementRequested();
}
