#include "doctorview.h"
#include "ui_doctorview.h"
#include "databasemanager.h"

#include <QDebug>
#include <QSqlQuery>
#include <QSqlTableModel>

DoctorView::DoctorView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DoctorView)
    , m_model(nullptr)
{
    ui->setupUi(this);

    // 设置窗口标题
    setWindowTitle("医生管理");

    // 设置表格属性
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->setAlternatingRowColors(true);

    // 初始化模型
    m_model = new QSqlTableModel(this, DatabaseManager::instance().getDatabase());
    m_model->setTable("doctors");
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);

    // 设置列名
    m_model->setHeaderData(1, Qt::Horizontal, "姓名");
    m_model->setHeaderData(2, Qt::Horizontal, "性别");
    m_model->setHeaderData(3, Qt::Horizontal, "出生日期");
    m_model->setHeaderData(4, Qt::Horizontal, "手机号");
    m_model->setHeaderData(5, Qt::Horizontal, "邮箱");
    m_model->setHeaderData(6, Qt::Horizontal, "科室ID");
    m_model->setHeaderData(7, Qt::Horizontal, "职称");
    m_model->setHeaderData(8, Qt::Horizontal, "专业");
    m_model->setHeaderData(9, Qt::Horizontal, "工作年限");

    ui->tableView->setModel(m_model);
    ui->tableView->hideColumn(0); // 隐藏ID列
    ui->tableView->horizontalHeader()->setStretchLastSection(true);

    // 刷新数据
    refreshData();

    // 连接刷新按钮
    connect(ui->pushButtonRefresh, &QPushButton::clicked, this, &DoctorView::refreshData);
}

DoctorView::~DoctorView()
{
    delete ui;
    if (m_model) {
        delete m_model;
    }
}

void DoctorView::refreshData()
{
    if (m_model) {
        m_model->select();
        m_model->sort(0, Qt::DescendingOrder);
    }
}
