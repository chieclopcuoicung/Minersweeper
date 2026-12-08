#ifndef USERINFO_H
#define USERINFO_H

#include <QString>
#include <QList>

class UserInfo {
public:
    UserInfo(const QString &name, const QString &status = "online")
        : m_name(name), m_status(status) {}

    QString name() const { return m_name; }
    QString status() const { return m_status; }

    void setName(const QString &name) { m_name = name; }
    void setStatus(const QString &status) { m_status = status; }

private:
    QString m_name;
    QString m_status;
};

#endif // USERINFO_H
