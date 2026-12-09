// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGolemFindPlayer.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void GolemFindPlayer::loadParams_() {
    botw::abi::call<void>(0x02653034u, this); // base::loadParams_
    getStaticParam(&mSearchExplosiveDist_s, "SearchExplosiveDist");
}

bool GolemFindPlayer::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02653024u, this, heap);
}

void GolemFindPlayer::leave_() { botw::abi::call<void>(0x02653030u, this); }

BOTW_EXPORT(0x0265a9d4, &GolemFindPlayer::loadParams_);

BOTW_EXPORT(0x0265a704, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02652fd0u>);
BOTW_EXPORT(0x0265a758, &GolemFindPlayer::init_);
BOTW_EXPORT(0x0265a9d0, &GolemFindPlayer::leave_);
BOTW_EXPORT(0x0265acd8, &aiHandlePendingChildChange);

} // namespace uking::ai
