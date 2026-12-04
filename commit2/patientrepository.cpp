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
    if(m_db.isOpen()) m_db.close();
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
    QSqlQuery q(m_db);
    q.prepare("SELECT id,name,id_card,gender,birth_date,height,weight,phone FROM patient "
              "WHERE name LIKE ? OR id_card LIKE ?");
    q.addBindValue("%" + keyword + "%");
    q.addBindValue("%" + keyword + "%");
    q.exec();
    m_model->setQuery(q);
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
