#include "patienteditview.h"
#include "ui_patienteditview.h"
#include "databasemanager.h"

#include <QDate>

PatientEditView::PatientEditView(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::PatientEditView)
    , m_patientId(-1)
{
    ui->setupUi(this);

    // 设置窗口属性
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    setFixedSize(616, 415);

    // 初始化性别下拉框
    ui->comboBox->addItem("男");
    ui->comboBox->addItem("女");

    // 初始化日期编辑器
    ui->dateEdit->setDate(QDate::currentDate().addYears(-20));
    ui->dateEdit->setCalendarPopup(true);
    ui->dateEdit->setDisplayFormat("yyyy-MM-dd");

    // 设置身高体重范围
    ui->spinBox->setRange(50, 250);
    ui->spinBox->setValue(170);
    ui->spinBox->setSuffix(" cm");

    ui->spinBox_2->setRange(20, 200);
    ui->spinBox_2->setValue(60);
    ui->spinBox_2->setSuffix(" kg");

    // 连接信号槽
    connect(ui->handleSave, &QPushButton::clicked, this, &PatientEditView::on_pushButtonSave_clicked);
    connect(ui->pushButtonCancel, &QPushButton::clicked, this, &PatientEditView::on_pushButtonCancel_clicked);
}

PatientEditView::~PatientEditView()
{
    delete ui;
}

void PatientEditView::loadPatientData(int patientId)
{
    m_patientId = patientId;

    QVariantMap patient = DatabaseManager::instance().getPatientById(patientId);
    if (!patient.isEmpty()) {
        ui->lineEdit->setText(patient["id"].toString());
        ui->lineEdit_2->setText(patient["name"].toString());
        ui->lineEdit_3->setText(patient["id_card"].toString());

        // 设置性别
        QString gender = patient["gender"].toString();
        int index = ui->comboBox->findText(gender);
        if (index >= 0) {
            ui->comboBox->setCurrentIndex(index);
        }

        // 设置出生日期
        QDate birthDate = QDate::fromString(patient["birth_date"].toString(), "yyyy-MM-dd");
        if (birthDate.isValid()) {
            ui->dateEdit->setDate(birthDate);
        }

        // 设置身高体重
        ui->spinBox->setValue(patient["height"].toInt());
        ui->spinBox_2->setValue(patient["weight"].toInt());

        // 设置手机号
        ui->lineEdit_4->setText(patient["phone"].toString());
    }
}

void PatientEditView::clearForm()
{
    m_patientId = -1;
    ui->lineEdit->clear();
    ui->lineEdit_2->clear();
    ui->lineEdit_3->clear();
    ui->comboBox->setCurrentIndex(0);
    ui->dateEdit->setDate(QDate::currentDate().addYears(-20));
    ui->spinBox->setValue(170);
    ui->spinBox_2->setValue(60);
    ui->lineEdit_4->clear();
}

void PatientEditView::on_pushButtonSave_clicked()
{
    if (!validateForm()) {
        return;
    }

    QVariantMap patientData;
    patientData["name"] = ui->lineEdit_2->text().trimmed();
    patientData["id_card"] = ui->lineEdit_3->text().trimmed();
    patientData["gender"] = ui->comboBox->currentText();
    patientData["birth_date"] = ui->dateEdit->date().toString("yyyy-MM-dd");
    patientData["height"] = ui->spinBox->value();
    patientData["weight"] = ui->spinBox_2->value();
    patientData["phone"] = ui->lineEdit_4->text().trimmed();

    bool success = false;
    if (m_patientId == -1) {
        // 新增
        success = DatabaseManager::instance().addPatient(patientData);
    } else {
        // 编辑
        success = DatabaseManager::instance().updatePatient(m_patientId, patientData);
    }

    if (success) {
        QMessageBox::information(this, "成功", "患者信息保存成功！");
        emit patientSaved();
        accept();
    } else {
        QMessageBox::warning(this, "错误", "保存失败，请检查数据格式！");
    }
}

void PatientEditView::on_pushButtonCancel_clicked()
{
    reject();
}

bool PatientEditView::validateForm()
{
    // 验证姓名
    QString name = ui->lineEdit_2->text().trimmed();
    if (name.isEmpty()) {
        QMessageBox::warning(this, "验证错误", "请输入患者姓名！");
        ui->lineEdit_2->setFocus();
        return false;
    }

    // 验证身份证号
    QString idCard = ui->lineEdit_3->text().trimmed();
    if (idCard.isEmpty()) {
        QMessageBox::warning(this, "验证错误", "请输入身份证号！");
        ui->lineEdit_3->setFocus();
        return false;
    }

    // 简单身份证号验证（18位）
    if (idCard.length() != 18) {
        QMessageBox::warning(this, "验证错误", "身份证号应为18位！");
        ui->lineEdit_3->setFocus();
        return false;
    }

    // 验证手机号
    QString phone = ui->lineEdit_4->text().trimmed();
    if (phone.isEmpty()) {
        QMessageBox::warning(this, "验证错误", "请输入手机号！");
        ui->lineEdit_4->setFocus();
        return false;
    }

    // 简单手机号验证（11位数字）
    if (phone.length() != 11 || !phone.toLongLong()) {
        QMessageBox::warning(this, "验证错误", "请输入有效的11位手机号！");
        ui->lineEdit_4->setFocus();
        return false;
    }

    // 验证出生日期
    QDate birthDate = ui->dateEdit->date();
    QDate currentDate = QDate::currentDate();
    if (birthDate > currentDate) {
        QMessageBox::warning(this, "验证错误", "出生日期不能晚于当前日期！");
        return false;
    }

    // 验证年龄（小于150岁）
    if (birthDate.addYears(150) < currentDate) {
        QMessageBox::warning(this, "验证错误", "年龄不能超过150岁！");
        return false;
    }

    return true;
}
