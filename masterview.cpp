#include "masterview.h"
#include "ui_masterview.h"
#include "welcomeview.h"
#include "patientview.h"
#include "doctorview.h"
#include "departmentview.h"

MasterView::MasterView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MasterView)
    , m_welcomeView(nullptr)
    , m_patientView(nullptr)
    , m_doctorView(nullptr)
    , m_departmentView(nullptr)
{
    ui->setupUi(this);

    // 设置窗口属性
    setWindowTitle("医院诊疗系统");
    resize(800, 600);

    // 初始化子视图
    m_welcomeView = new WelcomeView();
    m_patientView = new PatientView();
    m_doctorView = new DoctorView();
    m_departmentView = new DepartmentView();

    // 添加到堆栈窗口
    ui->stackedWidget->addWidget(m_welcomeView);
    ui->stackedWidget->addWidget(m_patientView);
    ui->stackedWidget->addWidget(m_doctorView);
    ui->stackedWidget->addWidget(m_departmentView);

    // 显示欢迎界面
    ui->stackedWidget->setCurrentWidget(m_welcomeView);

    // 设置连接
    setupConnections();
}

MasterView::~MasterView()
{
    delete ui;
}

QStackedWidget* MasterView::getStackedWidget() const
{
    return ui->stackedWidget;
}

void MasterView::setCurrentUser(const QString& username)
{
    m_currentUser = username;
    ui->label->setText("当前用户: " + username);
}

void MasterView::setupConnections()
{
    // 连接欢迎界面的按钮信号
    if (m_welcomeView) {
        connect(m_welcomeView, &WelcomeView::patientManagementRequested,
                this, &MasterView::showPatientManagement);
        connect(m_welcomeView, &WelcomeView::doctorManagementRequested,
                this, &MasterView::showDoctorManagement);
        connect(m_welcomeView, &WelcomeView::departmentManagementRequested,
                this, &MasterView::showDepartmentManagement);
    }

    // 连接本界面的按钮
    connect(ui->pushButton, &QPushButton::clicked, this, &MasterView::on_pushButton_clicked);
    connect(ui->pushButton_2, &QPushButton::clicked, this, &MasterView::on_pushButton_2_clicked);
}

void MasterView::showWelcomeView()
{
    ui->stackedWidget->setCurrentWidget(m_welcomeView);
}

void MasterView::showPatientManagement()
{
    ui->stackedWidget->setCurrentWidget(m_patientView);
    if (m_patientView) {
        m_patientView->refreshData();
    }
}

void MasterView::showDoctorManagement()
{
    ui->stackedWidget->setCurrentWidget(m_doctorView);
    if (m_doctorView) {
        m_doctorView->refreshData();
    }
}

void MasterView::showDepartmentManagement()
{
    ui->stackedWidget->setCurrentWidget(m_departmentView);
    if (m_departmentView) {
        m_departmentView->refreshData();
    }
}

void MasterView::logout()
{
    emit logoutRequested();
    this->close();
}

void MasterView::on_pushButton_clicked()
{
    // 返回按钮逻辑
    int currentIndex = ui->stackedWidget->currentIndex();
    if (currentIndex > 0) {
        ui->stackedWidget->setCurrentWidget(m_welcomeView);
    }
}

void MasterView::on_pushButton_2_clicked()
{
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "注销", "确定要注销当前用户吗？",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        logout();
    }
}
