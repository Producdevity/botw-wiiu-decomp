// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorActorFlagSetterAttensionNotice.h"
#include "Game/Actor/Behavior/behaviorCommon.h"

namespace uking::behavior {

namespace {

constexpr u32 kAttentionFlag = 0x01000000u;
constexpr u32 kNoticeFlag = 0x02000000u;

void setActorFlag(ActorView* actor, u32 flag, bool on) {
    const u32 flags = actor->mFlags;
    actor->mFlags = on ? (flags | flag) : (flags & ~flag);
}

} // namespace

void ActorFlagSetterAttensionNotice::enter() {
    enum class Mode : s32 { Attention, Notice, Both };

    switch (static_cast<Mode>(static_cast<s32>(*mMode_s))) {
    case Mode::Attention:
        setActorFlag(actorView(mActor), kAttentionFlag, detail::readBool(*mSetValue_s));
        break;
    case Mode::Notice:
        setActorFlag(actorView(mActor), kNoticeFlag, detail::readBool(*mSetValue_s));
        break;
    case Mode::Both:
        setActorFlag(actorView(mActor), kAttentionFlag, detail::readBool(*mSetValue_s));
        setActorFlag(actorView(mActor), kNoticeFlag, detail::readBool(*mSetValue_s));
        break;
    }
}

BOTW_EXPORT(0x029ad244, &ActorFlagSetterAttensionNotice::enter);

} // namespace uking::behavior
