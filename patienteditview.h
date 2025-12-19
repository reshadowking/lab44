#ifndef PATIENTEDITVIEW_H
#define PATIENTEDITVIEW_H

#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QSpinBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>

namespace Ui {
class PatientEditView;
}

class PatientEditView : public QDialog
{
    Q_OBJECT

public:
    explicit PatientEditView(QWidget *parent = nullptr);
    ~PatientEditView();

    void loadPatientData(int patientId);
    void clearForm();

signals:
    void patientSaved();

private slots:
    void on_pushButtonSave_clicked();
    void on_pushButtonCancel_clicked();
    bool validateForm();

private:
    Ui::PatientEditView *ui;
    int m_patientId;
};

#endif // PATIENTEDITVIEW_H
