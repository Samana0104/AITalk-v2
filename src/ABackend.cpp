#include "ABackend.h"

namespace AITalk
{

ABackend::ABackend(QObject* parent)
    : QObject(parent)
    , greeting(QStringLiteral("Hello from C++"))
{
}

QString ABackend::GetGreeting() const
{
    return greeting;
}

void ABackend::SetGreeting(const QString& value)
{
    if (greeting == value)
    {
        return;
    }

    greeting = value;
    emit greetingChanged();
}

}
