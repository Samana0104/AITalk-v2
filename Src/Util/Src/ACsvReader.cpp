#include "ACsvReader.h"

#include <QFile>

namespace AITalk
{

QList<QStringList> ACsvReader::Parse(const QString& text)
{
    QList<QStringList> rows;
    QStringList row;
    QString field;
    bool inQuotes = false;
    bool fieldWasQuoted = false;

    auto endField = [&]
    {
        row << field;
        field.clear();
        fieldWasQuoted = false;
    };
    auto endRow = [&]
    {
        endField();
        const bool blank = row.size() == 1 && row.first().trimmed().isEmpty();
        if(!blank)
        {
            rows << row;
        }
        row.clear();
    };

    const qsizetype n = text.size();
    for(qsizetype i = 0; i < n; ++i)
    {
        const QChar c = text.at(i);
        if(inQuotes)
        {
            if(c == QLatin1Char('"'))
            {
                if(i + 1 < n && text.at(i + 1) == QLatin1Char('"'))
                {
                    field += QLatin1Char('"');
                    ++i;
                }
                else
                {
                    inQuotes = false;
                }
            }
            else
            {
                field += c;
            }
            continue;
        }
        if(c == QLatin1Char('"') && field.isEmpty() && !fieldWasQuoted)
        {
            inQuotes = true;
            fieldWasQuoted = true;
        }
        else if(c == QLatin1Char(','))
        {
            endField();
        }
        else if(c == QLatin1Char('\n'))
        {
            endRow();
        }
        else if(c == QLatin1Char('\r'))
        {
            // \r\n 의 \r 은 무시
        }
        else if(c == QChar(0xFEFF) && i == 0)
        {
            // BOM
        }
        else
        {
            field += c;
        }
    }
    if(!field.isEmpty() || !row.isEmpty())
    {
        endRow();
    }
    return rows;
}

bool ACsvReader::ReadFile(const QString& path, QList<QStringList>* rows, QString* error)
{
    QFile f(path);
    if(!f.open(QIODevice::ReadOnly))
    {
        if(error)
        {
            *error = f.errorString();
        }
        return false;
    }
    *rows = Parse(QString::fromUtf8(f.readAll()));
    return true;
}

QString ACsvReader::Unescape(const QString& value)
{
    return QString(value).replace(QLatin1StringView("\\n"), QLatin1StringView("\n"));
}

}
