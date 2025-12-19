#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QVariantMap>
#include <QList>
#include <QDebug>

class DatabaseManager
{
public:
    static DatabaseManager& instance();

    bool connectToDatabase();
    QSqlDatabase getDatabase() const;

    // 用户管理
    bool validateUser(const QString& username, const QString& password);
    bool registerUser(const QString& username, const QString& password);
    bool isUsernameExists(const QString& username);

    // 患者管理
    bool addPatient(const QVariantMap& patientData);
    bool updatePatient(int id, const QVariantMap& patientData);
    bool deletePatient(int id);
    QList<QVariantMap> getAllPatients();
    QVariantMap getPatientById(int id);
    QList<QVariantMap> searchPatients(const QString& keyword);

    // 医生管理
    QList<QVariantMap> getAllDoctors();

    // 科室管理
    QList<QVariantMap> getAllDepartments();

private:
    DatabaseManager();
    ~DatabaseManager();

    void initDatabase();
    void createTables();
    void insertTestData();

    QSqlDatabase m_database;
    static DatabaseManager* instance_ptr;
};

#endif // DATABASEMANAGER_H
