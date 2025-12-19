#ifndef PATIENTVIEW_H
#define PATIENTVIEW_H

#include <QWidget>
#include <QSqlTableModel>
#include <QTableView>
#include <QLineEdit>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>

namespace Ui {
class PatientView;
}

class PatientView : public QWidget
{
    Q_OBJECT

public:
    explicit PatientView(QWidget *parent = nullptr);
    ~PatientView();

    void refreshData();

public slots:
    void on_pushButtonSearch_clicked();
    void on_pushButtonAdd_clicked();
    void on_pushButtonEdit_clicked();
    void on_pushButtonDelete_clicked();
    void on_pushButtonRefresh_clicked();
    void updateButtonStates();

private:
    void setupModel();
    void setupTableView();

    Ui::PatientView *ui;
    QSqlTableModel *m_model;
    int m_currentRow;
};

#endif // PATIENTVIEW_H
