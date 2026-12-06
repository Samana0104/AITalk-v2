#pragma once

#include <QAbstractListModel>
#include <QPointer>
#include <QtQml/qqmlregistration.h>

#include "AChatMessage.h"

namespace AITalk
{

class AChatSession;

// 현재 세션의 대화 목록. 화면이 아래에서 위로 쌓이므로 0번 행이 가장 최근 메시지다.
// 최근 PAGE_SIZE 개부터 보여 주고, 위로 스크롤하면 목록이 fetchMore 로 이전 대화를 더 불러온다.
class AMessageModel final : public QAbstractListModel
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("AApplication.messages 를 사용한다")

public:
    enum class ARole
    {
        MESSAGE_ID = Qt::UserRole + 1,
        IS_USER,
        IS_SYSTEM,
        KIND,
        BODY,
        AUTHOR_NAME,
        AUTHOR_COLOR,
        AVATAR_SOURCE,
        AVATAR_COLOR,
        META,
        IS_BOOSTED,
        EMOTICON_SOURCE,
        REPLY_TEXT,
        REACTIONS
    };

    explicit AMessageModel(QObject* parent = nullptr);

    void SetSession(AChatSession* newSession);
    void SetUserName(const QString& name);

    [[nodiscard]] int rowCount(const QModelIndex& parent = {}) const override;
    [[nodiscard]] QVariant data(const QModelIndex& index, int role) const override;
    [[nodiscard]] QHash<int, QByteArray> roleNames() const override;
    [[nodiscard]] bool canFetchMore(const QModelIndex& parent) const override;
    void fetchMore(const QModelIndex& parent) override;

    // 답장 미리보기: { author, excerpt }
    Q_INVOKABLE QVariantMap GetReplyPreview(qint64 messageId) const;
    Q_INVOKABLE void CopyMessage(qint64 messageId) const;

private:
    void OnMessageAdded();
    void OnMessageUpdated(const AChatMessage& message);
    [[nodiscard]] QString MakeReplyText(const AChatMessage& message) const;
    [[nodiscard]] QVariantList MakeReactions(const AChatMessage& message) const;

    QPointer<AChatSession> session;
    QString userName;
    int newestIndex = -1; // 0번 행에 해당하는 메시지 인덱스
    int shownCount = 0;
};

}
