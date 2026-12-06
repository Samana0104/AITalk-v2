#include "ARoomEngine.h"

#include <QDateTime>
#include <QRandomGenerator>
#include <algorithm>
#include <cmath>

#include "AAgentBackend.h"
#include "AAgentHub.h"
#include "AAppConfig.h"
#include "AChatSession.h"
#include "ADataManager.h"
#include "AEmoticons.h"
#include "AMembers.h"
#include "APromptBuilder.h"
#include "ASpeedPreset.h"

namespace AITalk
{

namespace
{

qint64 NowMs()
{
    return QDateTime::currentMSecsSinceEpoch();
}

double RandomBetween(double lo, double hi)
{
    return lo + QRandomGenerator::global()->generateDouble() * (hi - lo);
}

QString NameOf(const QString& id)
{
    return AMembers::GetDisplayName(id, QString());
}

}

struct ARoomEngine::ATurn
{
    QString id;
    QString reason;
    qint64 snapshot = 0; // 턴 시작 시점의 마지막 메시지 id
    std::optional<ABoostDecision> deep;
    bool spoke = false;
    quint64 epoch = 0;
};

ARoomEngine::ARoomEngine(AAgentHub* hub, const AAppConfig* config, QObject* parent)
    : QObject(parent)
    , hub(hub)
    , config(config)
    , router(config)
{
    for(const QString& id : AMembers::GetIds())
    {
        this->memberRuntimes[id].id = id;
    }
    this->timer.setInterval(1000);
    connect(&this->timer, &QTimer::timeout, this, &ARoomEngine::Tick);
    this->timer.start();
}

ARoomEngine::~ARoomEngine()
{
    AbortAll();
}

// ---------------------------------------------------------------------------
// 상태 조회

const AMemberRuntime& ARoomEngine::GetRuntime(const QString& memberId) const
{
    return this->memberRuntimes.at(memberId);
}

QString ARoomEngine::StatusOf(const QString& memberId) const
{
    if(!this->hub->IsAvailable(memberId))
    {
        return QStringLiteral("missing");
    }
    if(this->activeSession && !this->activeSession->IsMemberEnabled(memberId))
    {
        return QStringLiteral("disabled");
    }
    const AMemberRuntime& a = this->memberRuntimes.at(memberId);
    if(a.busy)
    {
        return a.status;
    }
    if(a.offlineUntil > NowMs())
    {
        return QStringLiteral("offline");
    }
    return QStringLiteral("idle");
}

QString ARoomEngine::ModelLabelOf(const QString& memberId) const
{
    return this->config->agents.value(memberId).GetLabel(this->memberRuntimes.at(memberId).deepNow);
}

bool ARoomEngine::IsActive(const QString& memberId) const
{
    return this->activeSession && this->activeSession->IsMemberEnabled(memberId) && this->hub->IsAvailable(memberId);
}

QString ARoomEngine::GetBoostMode() const
{
    return this->activeSession ? this->activeSession->GetBoostMode() : this->config->boostMode;
}

bool ARoomEngine::HasBoost(const QString& memberId) const
{
    return GetBoostMode() != QLatin1String("off") && this->config->agents.value(memberId).HasBoost();
}

int ARoomEngine::SelfBoostWaitSec(const AMemberRuntime& a) const
{
    const qint64 left = qint64(this->config->boostSelfCooldownSec) * 1000 - (NowMs() - a.lastSelfBoostAt);
    return left > 0 ? int((left + 999) / 1000) : 0;
}

// 이 멤버가 바로 답해야 하는 메시지인가? 답장·@호출은 그렇다. 방장 메시지도 그렇다,
// 단 방장이 분명히 다른 멤버에게 말하는 경우는 빼고.
bool ARoomEngine::IsCalled(const AChatMessage& m, const QString& id) const
{
    if(m.IsSystem() || m.from == id)
    {
        return false;
    }
    const AChatMessage* r = this->activeSession->ById(m.replyTo);
    if(r && r->from == id)
    {
        return true;
    }
    if(AMembers::AtMentions(m.text, id))
    {
        return true;
    }
    if(!m.IsUser())
    {
        return false;
    }
    if(r && AMembers::IsAgent(r->from))
    {
        return false;
    }
    QStringList named;
    for(const QString& o : AMembers::GetIds())
    {
        if(AMembers::Mentions(m.text, o))
        {
            named << o;
        }
    }
    return named.isEmpty() || named.contains(id);
}

// ---------------------------------------------------------------------------
// 방 켜기·끄기, 세션 연결

void ARoomEngine::Attach(AChatSession* session)
{
    if(session == this->activeSession)
    {
        return;
    }
    AbortAll();
    this->activeSession = session;
    this->running = false;
    this->sleeping = false;
    this->spark = {};
    this->router.Reset();
    ResetRuntimes();
    emit stateChanged(false, false);
    for(const auto& [id, a] : this->memberRuntimes)
    {
        emit memberChanged(id);
    }
}

void ARoomEngine::ResetRuntimes()
{
    for(auto& [id, a] : this->memberRuntimes)
    {
        a = AMemberRuntime{};
        a.id = id;
        a.seen = this->activeSession ? this->activeSession->SeenOf(id) : 0;
    }
}

void ARoomEngine::AbortAll()
{
    ++this->epoch;
    for(auto& [id, a] : this->memberRuntimes)
    {
        if(a.call)
        {
            a.call->Abort();
            a.call = nullptr;
        }
        a.busy = false;
        a.status = QStringLiteral("idle");
        a.wakeAt = 0;
        a.reason.clear();
        a.turnReason.clear();
        a.deepNow = false;
    }
    this->spark.who.clear();
}

void ARoomEngine::Start()
{
    if(!this->activeSession || this->running)
    {
        return;
    }
    const qint64 now = NowMs();
    const AChatMessage* lastReal = nullptr;
    const QList<AChatMessage>& all = this->activeSession->GetMessages();
    for(qsizetype i = all.size() - 1; i >= 0; --i)
    {
        if(!all.at(i).IsSystem())
        {
            lastReal = &all.at(i);
            break;
        }
    }
    // 오래 비어 있던 방은 켜자마자 누군가 먼저 말을 꺼낸다.
    this->spark.quick = !lastReal || now - lastReal->ts > 10 * 60000;
    this->running = true;
    this->sleeping = false;
    this->startedAt = now;
    this->lastUserAt = now;

    bool anyone = false;
    for(const QString& id : AMembers::GetIds())
    {
        anyone = anyone || IsActive(id);
    }
    if(!anyone)
    {
        PostSystem(QStringLiteral("error"), Text("engine.noAgents"));
    }

    emit stateChanged(true, false);
}

void ARoomEngine::Stop()
{
    if(!this->running && !this->sleeping)
    {
        return;
    }
    AbortAll();
    this->running = false;
    this->sleeping = false;
    emit stateChanged(false, false);
    for(const auto& [id, a] : this->memberRuntimes)
    {
        emit memberChanged(id);
    }
}

void ARoomEngine::SleepRoom()
{
    AbortAll();
    this->running = false;
    this->sleeping = true;
    PostSystem(QStringLiteral("sleep"), Text("engine.sleep"));
    emit stateChanged(false, true);
    for(const auto& [id, a] : this->memberRuntimes)
    {
        emit memberChanged(id);
    }
}

void ARoomEngine::SendUserMessage(const QString& rawText, qint64 replyTo)
{
    if(!this->activeSession)
    {
        return;
    }
    QString text = rawText.trimmed();
    if(text.isEmpty())
    {
        return;
    }

    if(const auto cmd = ABoostRouter::ParseCommand(text))
    {
        const QStringList targets = cmd->ids.isEmpty() ? AMembers::GetIds() : cmd->ids;
        QStringList armed;
        for(const QString& id : targets)
        {
            if(HasBoost(id))
            {
                this->router.Arm(id);
                armed << NameOf(id);
            }
        }
        text = cmd->rest;
        if(!armed.isEmpty())
        {
            PostSystem(QStringLiteral("boost"), Text("engine.boostArmed", armed.join(QStringLiteral(", "))));
        }
    }

    if(!text.isEmpty())
    {
        AChatMessage m;
        m.from = AMembers::USER;
        m.text = text;
        m.replyTo = (replyTo && this->activeSession->ById(replyTo)) ? replyTo : 0;
        this->activeSession->AddMessage(m);
    }
    this->lastUserAt = NowMs();
    if(!this->running)
    {
        Start();
    }
}

void ARoomEngine::ReactAsUser(qint64 messageId, const QString& emoji)
{
    if(this->activeSession)
    {
        this->activeSession->ApplyReaction(messageId, AMembers::USER, emoji);
    }
}

// ---------------------------------------------------------------------------
// 스케줄러

void ARoomEngine::Tick()
{
    if(!this->running || !this->activeSession)
    {
        return;
    }
    const qint64 now = NowMs();
    if(this->config->autoSleepMinutes > 0 && now - this->lastUserAt > qint64(this->config->autoSleepMinutes) * 60000)
    {
        SleepRoom();
        return;
    }
    const ASpeedPreset sp = GetSpeedPreset(this->activeSession->GetSpeed());

    int inflight = 0;
    for(const auto& [id, a] : this->memberRuntimes)
    {
        inflight += a.busy ? 1 : 0;
    }

    const AChatMessage* last = this->activeSession->GetLastMessage();
    const qint64 quietMs = now - std::max(last ? last->ts : 0, this->startedAt);
    int aiBubbles = 0;
    for(const AChatMessage& m : this->activeSession->Recent(60))
    {
        if(m.IsAgent() && now - m.ts < 60000)
        {
            ++aiBubbles;
        }
    }

    MaybeSpark(now, sp);

    QStringList order = AMembers::GetIds();
    std::shuffle(order.begin(), order.end(), *QRandomGenerator::global());
    for(const QString& id : order)
    {
        AMemberRuntime& a = this->memberRuntimes[id];
        if(!IsActive(id) || a.busy || now < a.offlineUntil)
        {
            continue;
        }

        bool hasFresh = false;
        bool urgent = false;
        for(const AChatMessage& m : this->activeSession->After(a.seen))
        {
            if(m.from == id || m.IsSystem())
            {
                continue;
            }
            hasFresh = true;
            urgent = urgent || IsCalled(m, id);
        }

        if(hasFresh)
        {
            a.idleStreak = 0;
            a.idleAt = 0;
            if(!a.wakeAt || (urgent && a.reason != QLatin1String("urgent")))
            {
                const double lo = urgent ? 1 : sp.readLo;
                const double hi = urgent ? 3 : sp.readHi;
                a.wakeAt = now + qint64(RandomBetween(lo, hi) * 1000);
                a.reason = urgent ? QStringLiteral("urgent") : QStringLiteral("new");
            }
        }
        else if(!a.wakeAt && !this->config->sparkEnabled)
        {
            // 침묵 깨기를 끈 경우: 각자 혼잣말 턴을 받는다 (예전 방식).
            if(!a.idleAt)
            {
                a.idleAt = now + qint64(RandomBetween(sp.idleLo, sp.idleHi) * 1000 * std::pow(1.7, std::min(a.idleStreak, 5)));
            }
            if(now >= a.idleAt && quietMs > sp.idleLo * 500)
            {
                a.wakeAt = now;
                a.reason = QStringLiteral("idle");
            }
        }

        if(!a.wakeAt || now < a.wakeAt)
        {
            continue;
        }
        if(now - a.lastEnd < qint64(sp.cooldown) * 1000)
        {
            continue;
        }
        if(inflight >= this->config->maxInFlight)
        {
            continue;
        }
        if(a.reason != QLatin1String("urgent") && aiBubbles >= sp.perMin)
        {
            continue;
        }
        if(a.reason == QLatin1String("idle"))
        {
            bool otherIdle = false;
            for(const auto& [oid, o] : this->memberRuntimes)
            {
                otherIdle = otherIdle || (o.busy && o.turnReason == QLatin1String("idle"));
            }
            if(otherIdle)
            {
                a.wakeAt = 0;
                a.idleAt = now + 15000;
                continue;
            }
        }
        ++inflight;
        RunTurn(a);
    }
}

// ---- 침묵 깨기 ----
// 조용할 때 모두에게 혼잣말 턴을 주면 서로 미루다 다 pass 한다(방관자 효과).
// 그래서 한 번에 한 명만 골라 "네 차례"라고 알려 주고, 말할 거리(메모의 하고 싶은 것,
// 시간대, 랜덤 카드)를 준다. pass 하면 다음 차례까지 기다리는 시간이 늘어난다.

qint64 ARoomEngine::LastSaid(const QString& id) const
{
    const QList<AChatMessage>& all = this->activeSession->GetMessages();
    for(qsizetype i = all.size() - 1; i >= 0; --i)
    {
        if(all.at(i).from == id)
        {
            return all.at(i).ts;
        }
    }
    return 0;
}

AMemberRuntime* ARoomEngine::PickSparker(qint64 now)
{
    QStringList cands;
    for(const QString& id : AMembers::GetIds())
    {
        const AMemberRuntime& a = this->memberRuntimes[id];
        if(IsActive(id) && !a.busy && !a.wakeAt && now >= a.offlineUntil)
        {
            cands << id;
        }
    }
    if(cands.isEmpty())
    {
        return nullptr;
    }
    if(cands.size() > 1)
    {
        cands.removeAll(this->spark.lastBy);
    }
    std::sort(cands.begin(), cands.end(), [this](const QString& x, const QString& y)
              {
                  return LastSaid(x) < LastSaid(y);
              });
    const QStringList top = cands.mid(0, 2);
    return &this->memberRuntimes[top.at(QRandomGenerator::global()->bounded(int(top.size())))];
}

void ARoomEngine::MaybeSpark(qint64 now, const ASpeedPreset& sp)
{
    if(!this->config->sparkEnabled)
    {
        return;
    }
    qint64 lastReal = 0;
    const QList<AChatMessage> recent = this->activeSession->Recent(60);
    for(auto it = recent.crbegin(); it != recent.crend(); ++it)
    {
        if(!it->IsSystem())
        {
            lastReal = it->ts;
            break;
        }
    }
    const qint64 activity = std::max(lastReal, this->startedAt);
    if(activity != this->spark.base)
    {
        this->spark.base = activity;
        this->spark.streak = 0;
        this->spark.wait = this->spark.quick ? qint64(RandomBetween(4, 25) * 1000) : -1;
        this->spark.quick = false;
    }
    if(!this->spark.who.isEmpty())
    {
        const AMemberRuntime& w = this->memberRuntimes[this->spark.who];
        if(w.busy || w.wakeAt)
        {
            return; // 뽑힌 멤버가 아직 진행 중
        }
        this->spark.who.clear();
    }
    for(const auto& [id, a] : this->memberRuntimes)
    {
        if(a.busy || a.wakeAt)
        {
            return; // 실제로는 조용하지 않음
        }
    }
    if(this->spark.wait < 0)
    {
        const double secs = std::min(RandomBetween(sp.sparkLo, sp.sparkHi) * std::pow(this->config->sparkBackoff, this->spark.streak),
                                     double(this->config->sparkMaxWaitSec));
        this->spark.wait = qint64(secs * 1000);
    }
    if(now < std::max(this->spark.base, this->spark.lastEnd) + this->spark.wait)
    {
        return;
    }
    AMemberRuntime* a = PickSparker(now);
    if(!a)
    {
        return;
    }
    this->spark.who = a->id;
    a->wakeAt = now;
    a->reason = QStringLiteral("spark");
    this->activeSession->Log(a->id, QStringLiteral("spark: picked after %1s of quiet (streak %2)").arg((now - this->spark.base) / 1000).arg(this->spark.streak));
}

void ARoomEngine::SparkDone(AMemberRuntime& a, bool spoke)
{
    this->spark.lastEnd = NowMs();
    this->spark.lastBy = a.id;
    this->spark.wait = -1;
    this->spark.streak = spoke ? 0 : this->spark.streak + 1;
    if(this->spark.who == a.id)
    {
        this->spark.who.clear();
    }
}

// ---------------------------------------------------------------------------
// 한 턴: 읽기(호출) → (필요하면 진심모드로 다시) → 수행(반응·메모·말풍선) → 정리

bool ARoomEngine::Stale(const TurnPtr& t) const
{
    return t->epoch != this->epoch || !this->activeSession;
}

void ARoomEngine::RunTurn(AMemberRuntime& a)
{
    auto t = std::make_shared<ATurn>();
    t->id = a.id;
    t->reason = a.reason;
    t->snapshot = this->activeSession->GetLastId();
    t->epoch = this->epoch;

    a.busy = true;
    a.turnReason = t->reason;
    a.wakeAt = 0;
    a.reason.clear();
    SetStatus(a, QStringLiteral("reading"));

    // 진심모드 여부는 턴마다 새로 정한다.
    if(HasBoost(a.id))
    {
        t->deep = this->router.Decide(a.id, *this->activeSession, a.seen, GetBoostMode());
    }
    if(t->deep)
    {
        StartDeep(a, *t->deep);
    }

    AskRouted(t, [this, t](std::optional<AAgentAction> act, const QString& err)
              {
                  if(Stale(t))
                  {
                      return;
                  }
                  if(!err.isEmpty())
                  {
                      FailTurn(t, err);
                      return;
                  }
                  AMemberRuntime& a = this->memberRuntimes[t->id];
                  const QString selfAsk = act ? act->boost : QString();
                  if(!t->deep && !selfAsk.isEmpty() && HasBoost(t->id) && GetBoostMode() == QLatin1String("auto") && this->running)
                  {
                      if(SelfBoostWaitSec(a) > 0)
                      {
                          this->activeSession->Log(t->id, QStringLiteral("boost requested while cooling down; answering as usual"));
                      }
                      else
                      {
                          t->deep = ABoostDecision{ QStringLiteral("self"), QStringLiteral("직접 요청: %1").arg(selfAsk.simplified().left(100)) };
                          // 기본 모델의 짧은 한마디("잠깐, 제대로 답할게")는 먼저 올린다.
                          if(!act->messages.isEmpty())
                          {
                              PostAgent(t, act->messages.first(), act->replyTo);
                              t->spoke = true;
                          }
                          StartDeep(a, *t->deep);
                          AskRouted(t, [this, t](std::optional<AAgentAction> act2, const QString& err2)
                                    {
                                        if(Stale(t))
                                        {
                                            return;
                                        }
                                        if(!err2.isEmpty())
                                        {
                                            FailTurn(t, err2);
                                        }
                                        else
                                        {
                                            FinishWithAction(t, act2);
                                        }
                                    });
                          return;
                      }
                  }
                  FinishWithAction(t, act);
              });
}

void ARoomEngine::Ask(const TurnPtr& t, AskDone done)
{
    AMemberRuntime& a = this->memberRuntimes[t->id];

    APromptBuilder::ABriefInput bi;
    bi.memberId = t->id;
    bi.roomName = this->activeSession->GetTitle();
    bi.boostMode = GetBoostMode();
    bi.deep = t->deep;
    const QString brief = APromptBuilder::BuildBrief(bi, *this->config);

    APromptBuilder::ATurnInput ti;
    ti.session = this->activeSession;
    ti.memberId = t->id;
    ti.seen = a.seen;
    ti.reason = t->reason;
    ti.boostWaitSec = (!t->deep && HasBoost(t->id) && GetBoostMode() == QLatin1String("auto")) ? SelfBoostWaitSec(a) : 0;

    // 너무 길면 대화 기록을 8개씩 줄인다.
    const int maxChars = this->hub->GetMaxPromptChars(t->id) - int(brief.size()) - 200;
    QString turn;
    for(int hist = this->config->historyForPrompt;; hist -= 8)
    {
        ti.historyCount = hist;
        turn = APromptBuilder::BuildTurn(ti, *this->config);
        if(turn.size() <= maxChars || hist <= 8)
        {
            break;
        }
    }

    ++a.calls;
    emit memberChanged(t->id);

    AAgentCall* call = this->hub->Chat(t->id, brief, turn, t->deep.has_value(), this);
    if(!call)
    {
        QTimer::singleShot(0, this, [done]
                           {
                               done(std::nullopt, QStringLiteral("CLI not available"));
                           });
        return;
    }
    a.call = call;
    const QString model = this->config->agents.value(t->id).GetLabel(t->deep.has_value());
    connect(call, &AAgentCall::finished, this, [this, t, done, model](const AAgentReply& r)
            {
                if(Stale(t))
                {
                    return;
                }
                AMemberRuntime& a = this->memberRuntimes[t->id];
                a.call = nullptr;
                a.lastMs = r.ms;
                const QString head = QStringLiteral("turn reason=%1 model=%2%3 ms=%4 ok=%5")
                                         .arg(t->reason, model, t->deep ? QStringLiteral(" BOOST") : QString(),
                                              QString::number(r.ms), r.ok ? QStringLiteral("true") : QStringLiteral("false"));
                this->activeSession->Log(t->id, head + QLatin1Char('\n') + r.text.left(4000) + (r.detail.isEmpty() ? QString() : QStringLiteral("\nDETAIL ") + r.detail));
                if(!r.ok)
                {
                    done(std::nullopt, r.detail.isEmpty() ? QStringLiteral("empty reply") : r.detail);
                    return;
                }
                const std::optional<AAgentAction> act = AAgentAction::Parse(r.text);
                if(!act)
                {
                    this->activeSession->Log(t->id, QStringLiteral("could not parse a JSON action"));
                }
                done(act, QString());
            });
}

// 진심모드로 물어보고, 그 호출이 실패하면 평소 설정으로 한 번 더.
void ARoomEngine::AskRouted(const TurnPtr& t, AskDone done)
{
    if(!t->deep)
    {
        Ask(t, std::move(done));
        return;
    }
    Ask(t, [this, t, done](std::optional<AAgentAction> act, const QString& err)
        {
            if(Stale(t))
            {
                return;
            }
            if(err.isEmpty())
            {
                done(act, err);
                return;
            }
            this->activeSession->Log(t->id, QStringLiteral("route BOOST failed -> default: %1").arg(err.left(200)));
            t->deep.reset();
            AMemberRuntime& a = this->memberRuntimes[t->id];
            a.deepNow = false;
            emit memberChanged(t->id);
            if(this->running)
            {
                PostSystem(QStringLiteral("error"), Text("engine.boostFailed", NameOf(t->id)));
            }
            Ask(t, done);
        });
}

void ARoomEngine::StartDeep(AMemberRuntime& a, const ABoostDecision& deep)
{
    a.deepNow = true;
    if(deep.by == QLatin1String("self"))
    {
        a.lastSelfBoostAt = NowMs();
    }
    PostSystem(QStringLiteral("boost"), Text("engine.boostOn")
                                            .arg(NameOf(a.id), this->config->agents.value(a.id).GetLabel(true), deep.reason));
    this->activeSession->Log(a.id, QStringLiteral("route BOOST by=%1 reason=%2").arg(deep.by, deep.reason));
    emit memberChanged(a.id);
}

void ARoomEngine::FinishWithAction(const TurnPtr& t, const std::optional<AAgentAction>& act)
{
    if(act && this->running)
    {
        Perform(t, *act, [this, t](bool visible)
                {
                    t->spoke = t->spoke || visible;
                    EndTurn(t, true);
                });
    }
    else
    {
        EndTurn(t, true);
    }
}

void ARoomEngine::Perform(const TurnPtr& t, const AAgentAction& act, std::function<void(bool)> done)
{
    bool visible = false;

    if(act.reactId && !act.reactEmoji.isEmpty())
    {
        visible = this->activeSession->ApplyReaction(act.reactId, t->id, act.reactEmoji) || visible;
    }

    if(!act.noteReplace.trimmed().isEmpty())
    {
        this->activeSession->WriteNote(t->id, act.noteReplace);
    }
    if(!act.noteAdd.trimmed().isEmpty())
    {
        this->activeSession->AppendNote(t->id, act.noteAdd);
    }

    QStringList msgs = act.action == QLatin1String("pass") ? QStringList() : act.messages;

    // 생각하는 동안 대화가 많이 흘러갔으면 뒷북 수다는 버린다.
    int movedOn = 0;
    for(const AChatMessage& m : this->activeSession->After(t->snapshot))
    {
        if(m.from != t->id && !m.IsSystem())
        {
            ++movedOn;
        }
    }
    QString emoticon = AEmoticons::IsAvailable(t->id, act.emoticon) ? act.emoticon : QString();
    if(!act.emoticon.isEmpty() && emoticon.isEmpty())
    {
        this->activeSession->Log(t->id, QStringLiteral("unknown emoticon: ") + act.emoticon);
    }
    if((!msgs.isEmpty() || !emoticon.isEmpty()) && movedOn >= 3 && t->reason != QLatin1String("urgent") && !t->deep)
    {
        this->activeSession->Log(t->id, QStringLiteral("dropped stale messages (%1 new since snapshot)").arg(movedOn));
        msgs.clear();
        emoticon.clear();
    }

    const qint64 replyTo = this->activeSession->ById(act.replyTo) ? act.replyTo : 0;
    TypeOut(t, msgs, replyTo, false, [this, t, emoticon, done, visible](bool posted)
            {
                // 이모티콘은 말풍선 뒤에 따로 (카톡 스티커처럼)
                if(!emoticon.isEmpty() && !Stale(t) && this->running)
                {
                    AChatMessage m;
                    m.from = t->id;
                    m.emoticon = emoticon;
                    m.model = this->config->agents.value(t->id).GetLabel(t->deep.has_value());
                    m.boosted = t->deep.has_value();
                    this->activeSession->AddMessage(m);
                    posted = true;
                }
                done(visible || posted);
            });
}

// 말풍선을 하나씩 "입력 중" 시간을 두고 올린다.
void ARoomEngine::TypeOut(const TurnPtr& t, QStringList msgs, qint64 replyTo, bool posted, std::function<void(bool)> done)
{
    if(msgs.isEmpty() || Stale(t) || !this->running)
    {
        done(posted);
        return;
    }
    SetStatus(this->memberRuntimes[t->id], QStringLiteral("typing"));
    const QString text = msgs.takeFirst();
    QTimer::singleShot(TypingDelay(text), this, [this, t, msgs, text, replyTo, posted, done]()
                       {
                           if(Stale(t) || !this->running)
                           {
                               done(posted);
                               return;
                           }
                           PostAgent(t, text, replyTo);
                           TypeOut(t, msgs, 0, true, done);
                       });
}

void ARoomEngine::FailTurn(const TurnPtr& t, const QString& error)
{
    AMemberRuntime& a = this->memberRuntimes[t->id];
    ++a.fails;
    a.lastError = error.simplified().left(300);
    this->activeSession->Log(t->id, QStringLiteral("ERROR ") + a.lastError);
    // 20초, 40초, 80초 … 최대 5분 쉬기
    a.offlineUntil = NowMs() + std::min<qint64>(20000LL << std::min(a.fails - 1, 10), 300000);
    if(a.fails == 1)
    {
        PostSystem(QStringLiteral("error"), Text("engine.turnFailed", NameOf(t->id)));
    }
    EndTurn(t, false);
}

void ARoomEngine::EndTurn(const TurnPtr& t, bool ok)
{
    if(Stale(t))
    {
        return;
    }
    AMemberRuntime& a = this->memberRuntimes[t->id];
    if(ok)
    {
        a.fails = 0;
        a.lastError.clear();
    }
    if(t->reason == QLatin1String("idle") && !t->spoke)
    {
        ++a.idleStreak;
    }
    if(t->reason == QLatin1String("spark"))
    {
        SparkDone(a, t->spoke);
    }
    else if(this->spark.who == a.id)
    {
        this->spark.who.clear(); // 뽑힌 멤버가 일반 턴으로 먼저 불려 간 경우
    }

    a.seen = std::max(a.seen, t->snapshot);
    this->activeSession->SetSeen(a.id, a.seen);
    a.lastEnd = NowMs();
    a.idleAt = 0;
    a.busy = false;
    a.deepNow = false;
    a.turnReason.clear();
    a.status = QStringLiteral("idle");
    emit memberChanged(a.id);
}

// ---------------------------------------------------------------------------

void ARoomEngine::PostSystem(const QString& kind, const QString& text)
{
    if(!this->activeSession)
    {
        return;
    }
    AChatMessage m;
    m.from = AMembers::SYSTEM;
    m.kind = kind;
    m.text = text;
    this->activeSession->AddMessage(m);
}

void ARoomEngine::PostAgent(const TurnPtr& t, const QString& text, qint64 replyTo)
{
    AChatMessage m;
    m.from = t->id;
    m.text = text;
    m.replyTo = replyTo;
    m.model = this->config->agents.value(t->id).GetLabel(t->deep.has_value());
    m.boosted = t->deep.has_value();
    this->activeSession->AddMessage(m);
}

void ARoomEngine::SetStatus(AMemberRuntime& a, const QString& status)
{
    if(a.status == status)
    {
        return;
    }
    a.status = status;
    emit memberChanged(a.id);
}

int ARoomEngine::TypingDelay(const QString& text) const
{
    const ASpeedPreset sp = GetSpeedPreset(this->activeSession ? this->activeSession->GetSpeed() : QStringLiteral("normal"));
    return int(std::min(700.0 + text.size() * 40.0, 4000.0) * sp.typing);
}

}
