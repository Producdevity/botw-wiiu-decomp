// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKakarikoKokkoTimeline.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

KakarikoKokkoTimeline* KakarikoKokkoTimeline::construct(KakarikoKokkoTimeline* self,
                                                        const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<KakarikoKokkoTimeline*>(kOperatorNew, 0x7cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x024de81cu, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x10115b98u);
    for (u32 off = 0x54u; off <= 0x74u; off += 8u) {
        fieldAt<be<u32>>(self, off) = 0x10263a00u;
        fieldAt<be<u32>>(self, off + 4u) = 0x10263910u;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

void KakarikoKokkoTimeline::loadParams_() {
    botw::abi::call<void>(0x024deb20u, this); // base::loadParams_
    getStaticParam(&mForceChangeChildKeyName_s, "ForceChangeChildKeyName");
    getStaticParam(&mStartForceChangeFlagName_s, "StartForceChangeFlagName");
    getStaticParam(&mEndForceChangeFlagName_s, "EndForceChangeFlagName");
    getMapUnitParam(&mCheckGatheredFlagName_m, "CheckGatheredFlagName");
}

void KakarikoKokkoTimeline::leave_() { botw::abi::call<void>(0x024deb1cu, this); }

BOTW_EXPORT(0x026ddb48, &KakarikoKokkoTimeline::construct);
BOTW_EXPORT(0x026ddf84, &KakarikoKokkoTimeline::loadParams_);

BOTW_EXPORT(0x026ddc88, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024de950u>);
BOTW_EXPORT(0x026ddf80, &KakarikoKokkoTimeline::leave_);
BOTW_EXPORT(0x026de0d4, &aiHandlePendingChildChange);

} // namespace uking::ai
