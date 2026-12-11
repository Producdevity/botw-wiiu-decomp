// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/AI/aiWizzrobeFindPlayer.h"

namespace uking::ai {

bool WizzrobeFindPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e300u, 0x1048e304u, 0x1017430cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101742fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101742ecu>>(type);
}

bool WizzrobeFindPlayer::init_(sead::Heap* heap) { return true; }

void WizzrobeFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    *rawPtr(mIsWizzrobeInBattleAreaFlag_a) = true;
    auto* actor = rawPtr(mActor);
    const u32 val = botw::abi::call<u32>(0x0294ecd8u, actor);
    botw::abi::call<void>(0x0294c4d4u, actor, val, 1u, 1u);
    if ((static_cast<u32>(actorView(actor)->mActorFlags2) & 0x02000000u) != 0u)
        botw::abi::call<void>(0x02985f28u, this);
    else
        botw::abi::call<void>(0x02986004u, this);
}

void WizzrobeFindPlayer::loadParams_() {
    getStaticParam(&mHomeTerritoryWidth_s, "HomeTerritoryWidth");
    getStaticParam(&mHomeTerritoryHeight_s, "HomeTerritoryHeight");
    getStaticParam(&mBattleTerritoryWidth_s, "BattleTerritoryWidth");
    getAITreeVariable(&mIsWizzrobeInBattleAreaFlag_a, "IsWizzrobeInBattleAreaFlag");
}

BOTW_EXPORT(0x02986bd8, &WizzrobeFindPlayer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02985ecc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02985f20, &WizzrobeFindPlayer::init_);
BOTW_EXPORT(0x029860d4, &WizzrobeFindPlayer::enter_);
BOTW_EXPORT(0x0298677c, &WizzrobeFindPlayer::loadParams_);

BOTW_EXPORT(0x02985e3c, (&constructAiZero<WizzrobeFindPlayer, kAiCtor, 0x101743d8u>));

} // namespace uking::ai
