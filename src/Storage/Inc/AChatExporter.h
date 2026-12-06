#pragma once

#include <QString>

namespace AITalk
{

class AChatSession;

// 세션 전체를 마크다운 파일로 내보낸다.
class AChatExporter final
{
public:
    AChatExporter() = delete;

    static bool ExportMarkdown(const AChatSession& session, const QString& userName, const QString& filePath, QString* error = nullptr);
    static QString GetSuggestedFileName(const AChatSession& session);
};

}
