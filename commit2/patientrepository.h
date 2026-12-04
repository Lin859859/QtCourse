#ifndef PATIENTREPOSITORY_H
#define PATIENTREPOSITORY_H

#include <QString>
#include <QSqlDatabase>
#include <QSqlQueryModel>

// 数据访问层（Model）：封装数据库连接、登录校验与患者记录的查询、删除。
class PatientRepository
{
public:
    PatientRepository();
    ~PatientRepository();

    bool open(QString &error);
    void close();
    bool isOpen() const;
    QString lastError() const;

    // 用户登录校验：凭据正确返回 true
    bool checkLogin(const QString &username, const QString &password);
    bool usernameExists(const QString &username);
    bool registerUser(const QString &username, const QString &password, QString &error);

    QSqlQueryModel* model();
    void refreshAll();
    void search(const QString &keyword);
    bool remove(const QString &id, QString &error);

private:
    QSqlDatabase m_db;
    QSqlQueryModel *m_model;
    QString m_lastError;
};

#endif // PATIENTREPOSITORY_H
