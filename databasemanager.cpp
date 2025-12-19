#include "databasemanager.h"
#include <QStandardPaths>
#include <QDir>
#include <QDebug>

DatabaseManager* DatabaseManager::instance_ptr = nullptr;

DatabaseManager& DatabaseManager::instance()
{
    if (instance_ptr == nullptr) {
        instance_ptr = new DatabaseManager();
    }
    return *instance_ptr;
}

DatabaseManager::DatabaseManager()
{
    // 设置数据库文件路径
    QString m_databasePath = "E:/QIMO/KU/Lab4.db";

    m_database = QSqlDatabase::addDatabase("QSQLITE", "hospital_connection");
    m_database.setDatabaseName(m_databasePath);

    connectToDatabase();
    initDatabase();
}

DatabaseManager::~DatabaseManager()
{
    if (m_database.isOpen()) {
        m_database.close();
    }
}

bool DatabaseManager::connectToDatabase()
{
    if (!m_database.open()) {
        qDebug() << "Database connection error:" << m_database.lastError().text();
        qDebug() << "Attempted path: E:/QIMO/KU/Lab4.db";
        return false;
    }
    qDebug() << "Database connected successfully!";
    return true;
}

QSqlDatabase DatabaseManager::getDatabase() const
{
    return m_database;
}

void DatabaseManager::initDatabase()
{
    createTables();
    insertTestData();
}

void DatabaseManager::createTables()
{
    QSqlQuery query(m_database);

    // 创建用户表
    query.exec("CREATE TABLE IF NOT EXISTS users ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
               "username VARCHAR(50) NOT NULL UNIQUE, "
               "password VARCHAR(100) NOT NULL, "
               "role VARCHAR(20) DEFAULT 'user')");

    // 创建患者表
    query.exec("CREATE TABLE IF NOT EXISTS patients ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
               "name VARCHAR(100) NOT NULL, "
               "id_card VARCHAR(18) UNIQUE, "
               "gender VARCHAR(10), "
               "birth_date DATE, "
               "height INTEGER, "
               "weight INTEGER, "
               "phone VARCHAR(11), "
               "created_time DATETIME DEFAULT CURRENT_TIMESTAMP)");

    // 创建医生表
    query.exec("CREATE TABLE IF NOT EXISTS doctors ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
               "name VARCHAR(100) NOT NULL, "
               "gender VARCHAR(10), "
               "birth_date DATE, "
               "phone VARCHAR(11), "
               "email VARCHAR(100), "
               "department_id INTEGER, "
               "title VARCHAR(50), "
               "specialty TEXT, "
               "work_years INTEGER, "
               "created_time DATETIME DEFAULT CURRENT_TIMESTAMP)");

    // 创建科室表
    query.exec("CREATE TABLE IF NOT EXISTS departments ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
               "name VARCHAR(100) NOT NULL, "
               "description TEXT, "
               "phone VARCHAR(11), "
               "location VARCHAR(200), "
               "director_id INTEGER, "
               "created_time DATETIME DEFAULT CURRENT_TIMESTAMP)");
}

void DatabaseManager::insertTestData()
{
    QSqlQuery query(m_database);

    // 插入测试用户（如果不存在）
    query.exec("INSERT OR IGNORE INTO users (username, password, role) VALUES "
               "('admin', '123456', 'admin'), "
               "('user1', '123456', 'user')");
}

bool DatabaseManager::validateUser(const QString& username, const QString& password)
{
    QSqlQuery query(m_database);
    query.prepare("SELECT id FROM users WHERE username = ? AND password = ?");
    query.addBindValue(username);
    query.addBindValue(password);

    if (query.exec() && query.next()) {
        return true;
    }
    return false;
}

bool DatabaseManager::registerUser(const QString& username, const QString& password)
{
    // 检查用户名是否已存在
    if (isUsernameExists(username)) {
        qDebug() << "用户名已存在：" << username;
        return false;
    }

    QSqlQuery query(m_database);
    query.prepare("INSERT INTO users (username, password, role) VALUES (?, ?, 'user')");
    query.addBindValue(username);
    query.addBindValue(password);

    bool result = query.exec();
    if (!result) {
        qDebug() << "注册用户失败：" << query.lastError().text();
    } else {
        qDebug() << "用户注册成功：" << username;
    }
    return result;
}

bool DatabaseManager::isUsernameExists(const QString& username)
{
    QSqlQuery query(m_database);
    query.prepare("SELECT COUNT(*) FROM users WHERE username = ?");
    query.addBindValue(username);

    if (query.exec() && query.next()) {
        return query.value(0).toInt() > 0;
    }
    return false;
}

bool DatabaseManager::addPatient(const QVariantMap& patientData)
{
    QSqlQuery query(m_database);
    query.prepare("INSERT INTO patients (name, id_card, gender, birth_date, height, weight, phone) "
                  "VALUES (?, ?, ?, ?, ?, ?, ?)");

    query.addBindValue(patientData.value("name").toString());
    query.addBindValue(patientData.value("id_card").toString());
    query.addBindValue(patientData.value("gender").toString());
    query.addBindValue(patientData.value("birth_date").toString());
    query.addBindValue(patientData.value("height").toInt());
    query.addBindValue(patientData.value("weight").toInt());
    query.addBindValue(patientData.value("phone").toString());

    return query.exec();
}

bool DatabaseManager::updatePatient(int id, const QVariantMap& patientData)
{
    QSqlQuery query(m_database);
    query.prepare("UPDATE patients SET name=?, id_card=?, gender=?, birth_date=?, height=?, weight=?, phone=? "
                  "WHERE id=?");

    query.addBindValue(patientData.value("name").toString());
    query.addBindValue(patientData.value("id_card").toString());
    query.addBindValue(patientData.value("gender").toString());
    query.addBindValue(patientData.value("birth_date").toString());
    query.addBindValue(patientData.value("height").toInt());
    query.addBindValue(patientData.value("weight").toInt());
    query.addBindValue(patientData.value("phone").toString());
    query.addBindValue(id);

    return query.exec();
}

bool DatabaseManager::deletePatient(int id)
{
    QSqlQuery query(m_database);
    query.prepare("DELETE FROM patients WHERE id = ?");
    query.addBindValue(id);
    return query.exec();
}

QList<QVariantMap> DatabaseManager::getAllPatients()
{
    QList<QVariantMap> patients;
    QSqlQuery query("SELECT * FROM patients ORDER BY created_time DESC", m_database);

    while (query.next()) {
        QVariantMap patient;
        patient["id"] = query.value("id");
        patient["name"] = query.value("name");
        patient["id_card"] = query.value("id_card");
        patient["gender"] = query.value("gender");
        patient["birth_date"] = query.value("birth_date");
        patient["height"] = query.value("height");
        patient["weight"] = query.value("weight");
        patient["phone"] = query.value("phone");
        patients.append(patient);
    }

    return patients;
}

QVariantMap DatabaseManager::getPatientById(int id)
{
    QVariantMap patient;
    QSqlQuery query(m_database);
    query.prepare("SELECT * FROM patients WHERE id = ?");
    query.addBindValue(id);

    if (query.exec() && query.next()) {
        patient["id"] = query.value("id");
        patient["name"] = query.value("name");
        patient["id_card"] = query.value("id_card");
        patient["gender"] = query.value("gender");
        patient["birth_date"] = query.value("birth_date");
        patient["height"] = query.value("height");
        patient["weight"] = query.value("weight");
        patient["phone"] = query.value("phone");
    }

    return patient;
}

QList<QVariantMap> DatabaseManager::searchPatients(const QString& keyword)
{
    QList<QVariantMap> patients;
    QSqlQuery query(m_database);

    QString sql = "SELECT * FROM patients WHERE name LIKE ? OR id_card LIKE ? OR phone LIKE ? "
                  "ORDER BY created_time DESC";
    query.prepare(sql);

    QString searchPattern = "%" + keyword + "%";
    query.addBindValue(searchPattern);
    query.addBindValue(searchPattern);
    query.addBindValue(searchPattern);

    if (query.exec()) {
        while (query.next()) {
            QVariantMap patient;
            patient["id"] = query.value("id");
            patient["name"] = query.value("name");
            patient["id_card"] = query.value("id_card");
            patient["gender"] = query.value("gender");
            patient["birth_date"] = query.value("birth_date");
            patient["height"] = query.value("height");
            patient["weight"] = query.value("weight");
            patient["phone"] = query.value("phone");
            patients.append(patient);
        }
    }

    return patients;
}

QList<QVariantMap> DatabaseManager::getAllDoctors()
{
    QList<QVariantMap> doctors;
    QSqlQuery query("SELECT * FROM doctors ORDER BY created_time DESC", m_database);

    while (query.next()) {
        QVariantMap doctor;
        doctor["id"] = query.value("id");
        doctor["name"] = query.value("name");
        doctor["gender"] = query.value("gender");
        doctor["birth_date"] = query.value("birth_date");
        doctor["phone"] = query.value("phone");
        doctor["email"] = query.value("email");
        doctor["department_id"] = query.value("department_id");
        doctor["title"] = query.value("title");
        doctor["specialty"] = query.value("specialty");
        doctor["work_years"] = query.value("work_years");
        doctors.append(doctor);
    }

    return doctors;
}

QList<QVariantMap> DatabaseManager::getAllDepartments()
{
    QList<QVariantMap> departments;
    QSqlQuery query("SELECT * FROM departments ORDER BY created_time DESC", m_database);

    while (query.next()) {
        QVariantMap department;
        department["id"] = query.value("id");
        department["name"] = query.value("name");
        department["description"] = query.value("description");
        department["phone"] = query.value("phone");
        department["location"] = query.value("location");
        department["director_id"] = query.value("director_id");
        departments.append(department);
    }

    return departments;
}
