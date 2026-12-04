#include "patientrepository.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>

PatientRepository::PatientRepository()
    : m_model(new QSqlQueryModel())
{
}

PatientRepository::~PatientRepository()
{
    close();
    delete m_model;
}

bool PatientRepository::open(QString &error)
{
    m_db = QSqlDatabase::addDatabase("QODBC");
    QString connStr = "DRIVER={MySQL ODBC 26.10 Unicode Driver};SERVER=127.0.0.1;PORT=3306;DATABASE=hospital_db;UID=root;PWD=123456;CHARSET=utf8mb4;";
    m_db.setDatabaseName(connStr);

    if(m_db.open())
    {
        m_lastError.clear();
        return true;
    }
    m_lastError = m_db.lastError().text();
    error = m_lastError;
    return false;
}

void PatientRepository::close()
{
    if(m_db.isOpen())
        m_db.close();
}

bool PatientRepository::isOpen() const
{
    return m_db.isOpen();
}

QString PatientRepository::lastError() const
{
    return m_lastError;
}

bool PatientRepository::checkLogin(const QString &username, const QString &password)
{
    QSqlQuery q(m_db);
    q.prepare("SELECT COUNT(*) FROM user WHERE USERNAME = ? AND PASSWORD = ?");
    q.addBindValue(username);
    q.addBindValue(password);
    if(!q.exec() || !q.next())
    {
        m_lastError = q.lastError().text();
        return false;
    }
    return q.value(0).toInt() > 0;
}

bool PatientRepository::usernameExists(const QString &username)
{
    QSqlQuery q(m_db);
    q.prepare("SELECT COUNT(*) FROM user WHERE USERNAME = ?");
    q.addBindValue(username);
    if(!q.exec() || !q.next())
    {
        m_lastError = q.lastError().text();
        return false;
    }
    return q.value(0).toInt() > 0;
}

bool PatientRepository::registerUser(const QString &username, const QString &password, QString &error)
{
    QSqlQuery q(m_db);
    // user.ID 是 varchar 主键（如 u001），非自增，这里自动生成唯一 ID
    QString newId = "u" + QString::number(QDateTime::currentMSecsSinceEpoch() % 1000000000);
    q.prepare("INSERT INTO user(ID,FULLNAME,USERNAME,PASSWORD) VALUES(?,?,?,?)");
    q.addBindValue(newId);
    q.addBindValue(username);
    q.addBindValue(username);
    q.addBindValue(password);
    if(q.exec())
    {
        m_lastError.clear();
        return true;
    }
    m_lastError = q.lastError().text();
    error = m_lastError;
    return false;
}

QSqlQueryModel* PatientRepository::model()
{
    return m_model;
}

void PatientRepository::refreshAll()
{
    m_model->setQuery("SELECT id,name,id_card,gender,birth_date,height,weight,phone FROM patient");
}

void PatientRepository::search(const QString &keyword)
{
    if(keyword.isEmpty())
    {
        refreshAll();
        return;
    }
    // 用参数绑定避免关键字里的特殊字符破坏 SQL
    QSqlQuery q(m_db);
    q.prepare("SELECT id,name,id_card,gender,birth_date,height,weight,phone FROM patient "
              "WHERE name LIKE ? OR id_card LIKE ?");
    q.addBindValue("%" + keyword + "%");
    q.addBindValue("%" + keyword + "%");
    q.exec();
    m_model->setQuery(q);
}

bool PatientRepository::findById(const QString &id, QString &name, QString &idCard,
                                 QString &gender, QString &birth, double &height,
                                 double &weight, QString &phone)
{
    QSqlQuery q(m_db);
    q.prepare("SELECT name,id_card,gender,birth_date,height,weight,phone FROM patient WHERE id=?");
    q.addBindValue(id);
    if(!q.exec() || !q.next())
    {
        m_lastError = q.lastError().text();
        return false;
    }
    name    = q.value(0).toString();
    idCard  = q.value(1).toString();
    gender  = q.value(2).toString();
    birth   = q.value(3).toString();
    height  = q.value(4).toDouble();
    weight  = q.value(5).toDouble();
    phone   = q.value(6).toString();
    return true;
}

bool PatientRepository::add(const QString &id, const QString &name, const QString &idCard,
                            const QString &gender, const QString &birth, double height,
                            double weight, const QString &phone, QString &error)
{
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO patient(id,name,id_card,gender,birth_date,height,weight,phone) "
              "VALUES (?,?,?,?,?,?,?,?)");
    q.addBindValue(id);
    q.addBindValue(name);
    q.addBindValue(idCard);
    q.addBindValue(gender);
    q.addBindValue(birth);
    q.addBindValue(height);
    q.addBindValue(weight);
    q.addBindValue(phone);
    if(q.exec())
    {
        m_lastError.clear();
        return true;
    }
    m_lastError = q.lastError().text();
    error = m_lastError;
    return false;
}

bool PatientRepository::update(const QString &editId, const QString &name, const QString &idCard,
                               const QString &gender, const QString &birth, double height,
                               double weight, const QString &phone, QString &error)
{
    QSqlQuery q(m_db);
    q.prepare("UPDATE patient SET name=?,id_card=?,gender=?,birth_date=?,height=?,weight=?,phone=? WHERE id=?");
    q.addBindValue(name);
    q.addBindValue(idCard);
    q.addBindValue(gender);
    q.addBindValue(birth);
    q.addBindValue(height);
    q.addBindValue(weight);
    q.addBindValue(phone);
    q.addBindValue(editId);
    if(q.exec())
    {
        if(q.numRowsAffected() == 0)
        {
            m_lastError = "未找到要修改的患者记录！";
            error = m_lastError;
            return false;
        }
        m_lastError.clear();
        return true;
    }
    m_lastError = q.lastError().text();
    error = m_lastError;
    return false;
}

bool PatientRepository::remove(const QString &id, QString &error)
{
    QSqlQuery q(m_db);
    q.prepare("DELETE FROM patient WHERE id=?");
    q.addBindValue(id);
    if(q.exec())
    {
        m_lastError.clear();
        return true;
    }
    m_lastError = q.lastError().text();
    error = m_lastError;
    return false;
}
