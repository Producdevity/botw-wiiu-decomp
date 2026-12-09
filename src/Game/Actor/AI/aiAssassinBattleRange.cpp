// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinBattleRange.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void AssassinBattleRange::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mScapeGoatCheckInterval_s, "ScapeGoatCheckInterval");
    getStaticParam(&mServiceCheckInterval_s, "ServiceCheckInterval");
    getStaticParam(&mServicePer_s, "ServicePer");
    getStaticParam(&mScapeGoatPer_s, "ScapeGoatPer");
    getStaticParam(&mServiceDist_s, "ServiceDist");
}

bool AssassinBattleRange::init_(sead::Heap* heap) { return true; }

void AssassinBattleRange::leave_() { botw::abi::call<void>(0x02596e60u, this); }

bool AssassinBattleRange::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b3f0u, 0x1048b3f4u, 0x100cd260u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x100cd250u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cd240u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cd230u>>(type);
}

BOTW_EXPORT(0x024e9c7c, &AssassinBattleRange::loadParams_);

BOTW_EXPORT(0x024e9280, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024e92d4, &AssassinBattleRange::init_);
BOTW_EXPORT(0x024e9c78, &AssassinBattleRange::leave_);
BOTW_EXPORT(0x024ea0b8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024ea140, &AssassinBattleRange::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
