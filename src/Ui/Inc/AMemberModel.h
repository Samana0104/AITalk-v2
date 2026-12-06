#pragma once

#include <QAbstractListModel>
#include <QtQml/qqmlregistration.h>

namespace AITalk
{

class AAgentHub;
class ARoomEngine;

// 방 멤버(AI) 목록과 지금 상태. 헤더 칩, 입력 중 표시, 오른쪽 멤버 카드, @멘션 후보가 함께 쓴다.
class AMemberModel final : public QAbstractListModel
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("AApplication.members 를 사용한다")

public:
    enum class ARole
    {
        MEMBER_ID = Qt::UserRole + 1,
        NAME,
        AVATAR_SOURCE,
        AVATAR_COLOR,
        STATUS, // idle | reading | typing | offline | disabled | missing
        STATUS_TEXT,
        ACTIVITY_TEXT, // 읽거나 입력하는 중일 때만 채운다
        MODEL_NAME,
        STATS_TEXT,
        LAST_ERROR,
        CLI_PATH,
        IS_BOOSTING
    };

    AMemberModel(const ARoomEngine* engine, const AAgentHub* hub, QObject* parent = nullptr);

    [[nodiscard]] int rowCount(const QModelIndex& parent = {}) const override;
    [[nodiscard]] QVariant data(const QModelIndex& index, int role) const override;
    [[nodiscard]] QHash<int, QByteArray> roleNames() const override;

    void Refresh();

    // "@" 뒤에 친 글자로 시작하는 멤버: [{ name, avatarSource, avatarColor }]
    Q_INVOKABLE QVariantList FindMentions(const QString& prefix) const;

private:
    void OnMemberChanged(const QString& memberId);

    const ARoomEngine* engine;
    const AAgentHub* hub;
};

}
