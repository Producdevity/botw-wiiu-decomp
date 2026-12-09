// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/AI/aiPlayerLadder.h"

namespace uking::ai {

bool PlayerLadder::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049020cu, 0x104911b4u, 0x101df838u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101df828u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101df818u>>(type);
}

bool PlayerLadder::init_(sead::Heap* heap) { return true; }

void PlayerLadder::loadParams_() { getStaticParam(&mLadderToClimbTime_s, "LadderToClimbTime"); }

BOTW_EXPORT(0x02d08db4, &PlayerLadder::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d08e70, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02d08ec4, &PlayerLadder::init_);
BOTW_EXPORT(0x02d089b8, &PlayerLadder::loadParams_);

} // namespace uking::ai
