// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinBossFirstRangeKeepMove.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void AssassinBossFirstRangeKeepMove::loadParams_() {
    botw::abi::call<void>(0x025daeccu, this); // uking::ai::EnemyRangeKeepMove::loadParams_
    getStaticParam(&mNoMoveAnchorDist_s, "NoMoveAnchorDist");
    getStaticParam(&mAnchorName_s, "AnchorName");
}

void AssassinBossFirstRangeKeepMove::leave_() { botw::abi::call<void>(0x025daec8u, this); }

bool AssassinBossFirstRangeKeepMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b434u, 0x1048b430u, 0x100ce1dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b3d8u, 0x1048b3dcu, 0x100ce1ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ce1bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ce1acu>>(type);
}

BOTW_EXPORT(0x024f0a28, &AssassinBossFirstRangeKeepMove::loadParams_);

BOTW_EXPORT(0x024f0a24, &AssassinBossFirstRangeKeepMove::leave_);
BOTW_EXPORT(0x024f0cf8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024f0da8, &AssassinBossFirstRangeKeepMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
