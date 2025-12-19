#include "departmentview.h"
#include "ui_departmentview.h"
#include "databasemanager.h"

DepartmentView::DepartmentView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DepartmentView)
    , m_model(nullptr)
{
    ui->setupUi(this);

    // 设置窗口标题
    setWindowTitle("科室管理");

    // 设置表格属性
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->setAlternatingRowColors(true);

    // 初始化模型
    m_model = new QSqlTableModel(this, DatabaseManager::instance().getDatabase());
    m_model->setTable("departments");
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);

    // 设置列名
    m_model->setHeaderData(1, Qt::Horizontal, "科室名称");
    m_model->setHeaderData(2, Qt::Horizontal, "描述");
    m_model->setHeaderData(3, Qt::Horizontal, "电话");
    m_model->setHeaderData(4, Qt::Horizontal, "位置");
    m_model->setHeaderData(5, Qt::Horizontal, "主任ID");

    ui->tableView->setModel(m_model);
    ui->tableView->hideColumn(0); // 隐藏ID列
    ui->tableView->horizontalHeader()->setStretchLastSection(true);

    // 刷新数据
    refreshData();

    // 连接刷新按钮
    connect(ui->pushButtonRefresh, &QPushButton::clicked, this, &DepartmentView::refreshData);
}

DepartmentView::~DepartmentView()
{
    delete ui;
    if (m_model) {
        delete m_model;
    }
}

void DepartmentView::refreshData()
{
    if (m_model) {
        m_model->select();
        m_model->sort(0, Qt::AscendingOrder);
    }
}
