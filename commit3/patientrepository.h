#ifndef PATIENTREPOSITORY_H
#define PATIENTREPOSITORY_H

#include <QString>
#include <QSqlDatabase>
#include <QSqlQueryModel>

// 数据访问层（Model）：封装数据库连接与患者记录的查询、新增、修改、删除。
// 界面层（MainWindow/View）只调用这里的方法，不直接拼 SQL。
class PatientRepository
{
public:
    PatientRepository();
    ~PatientRepository();

    // 连接数据库，成功返回 true，失败时 error 带出错误信息
    bool open(QString &error);
    void close();
    bool isOpen() const;
    QString lastError() const;

    // 用户登录校验：凭据正确返回 true
    bool checkLogin(const QString &username, const QString &password);
    // 注册：用户名是否已存在
    bool usernameExists(const QString &username);
    // 新增用户，成功返回 true，失败时 error 带出原因
    bool registerUser(const QString &username, const QString &password, QString &error);

    // 患者数据模型，供 QTableView 绑定（View 不直接写 SQL）
    QSqlQueryModel* model();

    // 全量 / 按关键字查询（姓名、身份证），刷新 model
    void refreshAll();
    void search(const QString &keyword);

    // 单条记录读取，供编辑回填；record 各字段以 out 参数返回
    bool findById(const QString &id, QString &name, QString &idCard,
                  QString &gender, QString &birth, double &height,
                  double &weight, QString &phone);

    // 新增 / 修改 / 删除，成功返回 true，失败时 error 带出原因
    bool add(const QString &id, const QString &name, const QString &idCard,
             const QString &gender, const QString &birth, double height,
             double weight, const QString &phone, QString &error);

    bool update(const QString &editId, const QString &name, const QString &idCard,
                const QString &gender, const QString &birth, double height,
                double weight, const QString &phone, QString &error);

    bool remove(const QString &id, QString &error);

private:
    QSqlDatabase m_db;
    QSqlQueryModel *m_model;
    QString m_lastError;
};

#endif // PATIENTREPOSITORY_H
