#pragma once

#include <QAbstractListModel>
#include <QTimer>
#include <QtQml/qqmlregistration.h>

namespace AITalk
{

class ASessionManager;

// 왼쪽 세션 목록. query 가 비어 있으면 최근 활동 순 세션, 아니면 메시지 검색 결과다.
class ASessionModel final : public QAbstractListModel
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("AApplication.sessions 를 사용한다")
    Q_PROPERTY(QString query READ GetQuery WRITE SetQuery NOTIFY queryChanged)

public:
    enum class ARole
    {
        SESSION_ID = Qt::UserRole + 1,
        TITLE,
        PREVIEW,
        TIME_TEXT,
        IS_CURRENT
    };

    explicit ASessionModel(ASessionManager* manager, QObject* parent = nullptr);

    [[nodiscard]] QString GetQuery() const;
    void SetQuery(const QString& text);

    [[nodiscard]] int rowCount(const QModelIndex& parent = {}) const override;
    [[nodiscard]] QVariant data(const QModelIndex& index, int role) const override;
    [[nodiscard]] QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE void CreateSession();
    Q_INVOKABLE void SelectSession(const QString& sessionId);
    Q_INVOKABLE void RenameSession(const QString& sessionId, const QString& title);
    Q_INVOKABLE void RemoveSession(const QString& sessionId); // 데이터 폴더의 trash 로 옮긴다

signals:
    void queryChanged();

private:
    struct ARow
    {
        QString sessionId;
        QString title;
        QString preview;
        QString timeText;
    };

    void Rebuild();

    ASessionManager* manager;
    QTimer rebuildTimer; // 메시지가 몰려도 목록은 한 번만 다시 만든다
    QString query;
    QList<ARow> rows;
};

}
