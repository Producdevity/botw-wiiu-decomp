// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWizzrobeFindPlayer.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool WizzrobeFindPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e300u, 0x1048e304u, 0x1017430cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101742fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101742ecu>>(type);
}

bool WizzrobeFindPlayer::init_(sead::Heap* heap) { return true; }

void WizzrobeFindPlayer::loadParams_() {
    getStaticParam(&mHomeTerritoryWidth_s, "HomeTerritoryWidth");
    getStaticParam(&mHomeTerritoryHeight_s, "HomeTerritoryHeight");
    getStaticParam(&mBattleTerritoryWidth_s, "BattleTerritoryWidth");
    getAITreeVariable(&mIsWizzrobeInBattleAreaFlag_a, "IsWizzrobeInBattleAreaFlag");
}

BOTW_EXPORT(0x02986bd8, &WizzrobeFindPlayer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02985ecc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02985f20, &WizzrobeFindPlayer::init_);
BOTW_EXPORT(0x0298677c, &WizzrobeFindPlayer::loadParams_);

BOTW_EXPORT(0x02985e3c, (&constructAiZero<WizzrobeFindPlayer, kAiCtor, 0x101743d8u>));

} // namespace uking::ai
