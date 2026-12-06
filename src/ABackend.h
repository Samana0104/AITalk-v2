#pragma once

#include <QObject>
#include <QString>
#include <QtQml/qqmlregistration.h>

namespace AITalk
{

// Entry point from QML to C++.
class ABackend final : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON
    Q_PROPERTY(QString greeting READ GetGreeting WRITE SetGreeting NOTIFY greetingChanged)

public:
    explicit ABackend(QObject* parent = nullptr);
    ~ABackend() override = default;

    ABackend(const ABackend&) = delete;
    ABackend& operator=(const ABackend&) = delete;

    [[nodiscard]] QString GetGreeting() const;
    void SetGreeting(const QString& value);

signals:
    void greetingChanged();

private:
    QString greeting;
};

}
