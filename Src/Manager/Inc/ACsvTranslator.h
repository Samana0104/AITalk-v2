#pragma once

#include <QTranslator>

namespace AITalk
{

// QML 의 qsTr("sessions.new") 를 Res/Locale 의 문자열 표(ADataManager)로 연결한다.
class ACsvTranslator final : public QTranslator
{
    Q_OBJECT
public:
    using QTranslator::QTranslator;

    [[nodiscard]] bool isEmpty() const override;
    [[nodiscard]] QString translate(const char* context, const char* sourceText, const char* disambiguation, int n) const override;
};

}
