#include "patientview.h"
#include "ui_patientview.h"
#include "databasemanager.h"
#include "patienteditview.h"

#include <QDebug>
#include <QMessageBox>
#include <QSortFilterProxyModel>
#include <QAbstractItemView>

PatientView::PatientView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::PatientView)
    , m_model(nullptr)
    , m_currentRow(-1)
{
    ui->setupUi(this);

    // 初始化模型
    setupModel();

    // 设置表格视图
    setupTableView();

    // 连接信号槽
    connect(ui->pushButtonSearch, &QPushButton::clicked,
            this, &PatientView::on_pushButtonSearch_clicked);
    connect(ui->pushButtonAdd, &QPushButton::clicked,
            this, &PatientView::on_pushButtonAdd_clicked);
    connect(ui->pushButtonEdit, &QPushButton::clicked,
            this, &PatientView::on_pushButtonEdit_clicked);
    connect(ui->pushButtonDelete, &QPushButton::clicked,
            this, &PatientView::on_pushButtonDelete_clicked);
    connect(ui->pushButtonRefresh, &QPushButton::clicked,
            this, &PatientView::on_pushButtonRefresh_clicked);
    connect(ui->tableView->selectionModel(), &QItemSelectionModel::selectionChanged,
            this, &PatientView::updateButtonStates);

    // 初始时禁用编辑和删除按钮
    ui->pushButtonEdit->setEnabled(false);
    ui->pushButtonDelete->setEnabled(false);

    // 刷新数据
    refreshData();
}

PatientView::~PatientView()
{
    delete ui;
    if (m_model) {
        delete m_model;
    }
}

void PatientView::setupModel()
{
    m_model = new QSqlTableModel(this, DatabaseManager::instance().getDatabase());
    m_model->setTable("patients");
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);

    // 设置列名
    m_model->setHeaderData(1, Qt::Horizontal, "姓名");
    m_model->setHeaderData(2, Qt::Horizontal, "身份证号");
    m_model->setHeaderData(3, Qt::Horizontal, "性别");
    m_model->setHeaderData(4, Qt::Horizontal, "出生日期");
    m_model->setHeaderData(5, Qt::Horizontal, "身高(cm)");
    m_model->setHeaderData(6, Qt::Horizontal, "体重(kg)");
    m_model->setHeaderData(7, Qt::Horizontal, "手机号");
}

void PatientView::setupTableView()
{
    ui->tableView->setModel(m_model);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setAlternatingRowColors(true);

    // 隐藏ID列
    ui->tableView->hideColumn(0);

    // 设置列宽
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
    ui->tableView->setColumnWidth(1, 100);  // 姓名
    ui->tableView->setColumnWidth(2, 150);  // 身份证
    ui->tableView->setColumnWidth(3, 60);   // 性别
    ui->tableView->setColumnWidth(4, 100);  // 出生日期
    ui->tableView->setColumnWidth(5, 80);   // 身高
    ui->tableView->setColumnWidth(6, 80);   // 体重
    ui->tableView->setColumnWidth(7, 120);  // 手机号
}

void PatientView::refreshData()
{
    if (m_model) {
        m_model->select();
        m_model->sort(0, Qt::DescendingOrder);
        updateButtonStates();
    }
}

void PatientView::on_pushButtonSearch_clicked()
{
    QString keyword = ui->lineEditSearch->text().trimmed();

    if (keyword.isEmpty()) {
        m_model->setFilter("");
    } else {
        QString filter = QString("name LIKE '%%1%' OR id_card LIKE '%%1%' OR phone LIKE '%%1%'")
        .arg(keyword);
        m_model->setFilter(filter);
    }

    m_model->select();
}

void PatientView::on_pushButtonAdd_clicked()
{
    PatientEditView *editView = new PatientEditView(this);
    editView->setWindowTitle("添加患者");
    editView->setAttribute(Qt::WA_DeleteOnClose);

    connect(editView, &PatientEditView::patientSaved, this, [this]() {
        refreshData();
    });

    editView->show();
}

void PatientView::on_pushButtonEdit_clicked()
{
    QModelIndexList selected = ui->tableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        return;
    }

    int row = selected.first().row();
    int patientId = m_model->data(m_model->index(row, 0)).toInt();

    PatientEditView *editView = new PatientEditView(this);
    editView->setWindowTitle("编辑患者");
    editView->setAttribute(Qt::WA_DeleteOnClose);
    editView->loadPatientData(patientId);

    connect(editView, &PatientEditView::patientSaved, this, [this]() {
        refreshData();
    });

    editView->show();
}

void PatientView::on_pushButtonDelete_clicked()
{
    QModelIndexList selected = ui->tableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        return;
    }

    int row = selected.first().row();
    int patientId = m_model->data(m_model->index(row, 0)).toInt();
    QString patientName = m_model->data(m_model->index(row, 1)).toString();

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "确认删除",
                                  QString("确定要删除患者【%1】吗？").arg(patientName),
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        if (DatabaseManager::instance().deletePatient(patientId)) {
            QMessageBox::information(this, "成功", "患者删除成功！");
            refreshData();
        } else {
            QMessageBox::warning(this, "错误", "删除失败！");
        }
    }
}

void PatientView::on_pushButtonRefresh_clicked()
{
    refreshData();
}

void PatientView::updateButtonStates()
{
    bool hasSelection = !ui->tableView->selectionModel()->selectedRows().isEmpty();
    ui->pushButtonEdit->setEnabled(hasSelection);
    ui->pushButtonDelete->setEnabled(hasSelection);
}
