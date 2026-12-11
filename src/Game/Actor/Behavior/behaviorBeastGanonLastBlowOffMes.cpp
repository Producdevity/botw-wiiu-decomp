// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorBeastGanonLastBlowOffMes.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorEventLinkView {
    BOTW_PAD(0x00, 0x330);
    gptr<void> mEventLink;
};
BOTW_CHECK_OFFSET(ActorEventLinkView, mEventLink, 0x330);
#endif
} // namespace

void BeastGanonLastBlowOffMes::destroy(BeastGanonLastBlowOffMes* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, &self->mMessageObj, 2u);
    botw::abi::call<void>(0x029dc8e8u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

bool BeastGanonLastBlowOffMes::init_(sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    if (botw::abi::call<s32>(0x029dc93cu, this, heap) == 0)
        return false;
    const auto* actor =
        reinterpret_cast<const ActorEventLinkView*>(static_cast<const void*>(mActor));
    botw::abi::call<void>(0x0398863cu, &mMessageLink, static_cast<void*>(actor->mEventLink),
                          &mXZBaseNode);
#else
    (void)heap;
#endif
    return true;
}

void BeastGanonLastBlowOffMes::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029dc94cu, this);
    getStaticParam(&mDistXZ, "DistXZ");
    getStaticParam(&mSubsY, "SubsY");
    getStaticParam(&mFrontAngle, "FrontAngle");
    getStaticParam(&mXZBaseNode, "XZBaseNode");
#endif
}

BOTW_EXPORT(0x029b09bc, &BeastGanonLastBlowOffMes::destroy);
BOTW_EXPORT(0x029b0a1c, &BeastGanonLastBlowOffMes::init_);

BOTW_EXPORT(0x029b0bd0, &BeastGanonLastBlowOffMes::loadParams);

} // namespace uking::behavior
