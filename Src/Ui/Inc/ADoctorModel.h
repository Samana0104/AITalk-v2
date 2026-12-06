#pragma once

#include <QAbstractListModel>
#include <QtQml/qqmlregistration.h>

namespace AITalk
{

class AAgentHub;
struct ACliResult;

// 환경 진단: 멤버별 CLI 를 찾고 --version 으로 실제 실행되는지 확인한다.
class ADoctorModel final : public QAbstractListModel
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("AApplication.doctor 를 사용한다")
    Q_PROPERTY(QString summary READ GetSummary NOTIFY checked)
    Q_PROPERTY(QString installText READ GetInstallText NOTIFY checked)

public:
    enum class ARole
    {
        NAME = Qt::UserRole + 1,
        CLI,
        STATUS_TEXT,
        VERSION,
        PATH
    };

    explicit ADoctorModel(AAgentHub* hub, QObject* parent = nullptr);

    [[nodiscard]] QString GetSummary() const;
    [[nodiscard]] QString GetInstallText() const;

    [[nodiscard]] int rowCount(const QModelIndex& parent = {}) const override;
    [[nodiscard]] QVariant data(const QModelIndex& index, int role) const override;
    [[nodiscard]] QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE void RunChecks();

signals:
    void checked();

private:
    struct ARow
    {
        QString name;
        QString cli;
        QString statusText;
        QString version;
        QString path;
    };

    void OnVersionReceived(int row, const ACliResult& result);

    AAgentHub* hub;
    QList<ARow> rows;
    QString summary;
    QString installText;
    int checkCount = 0; // 다시 진단하면 올라간다. 이전 진단의 늦은 결과는 버린다.
};

}
