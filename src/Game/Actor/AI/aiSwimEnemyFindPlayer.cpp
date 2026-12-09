// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSwimEnemyFindPlayer.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void SwimEnemyFindPlayer::loadParams_() {
    botw::abi::call<void>(0x02594ef8u, this); // uking::ai::EnemyBaseFindPlayer::loadParams_
    getStaticParam(&mIsAbleToLand_s, "IsAbleToLand");
    getStaticParam(&mNearScaffoldDist_s, "NearScaffoldDist");
    getStaticParam(&mClimbVmin_s, "ClimbVmin");
    getStaticParam(&mClimbVmax_s, "ClimbVmax");
    getStaticParam(&mClimbHmax_s, "ClimbHmax");
}

bool SwimEnemyFindPlayer::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02591bd4u, this, heap);
}

void SwimEnemyFindPlayer::leave_() { botw::abi::call<void>(0x02592d54u, this); }

bool SwimEnemyFindPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd60u, 0x1048dd5cu, 0x101622c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b5e0u, 0x1048b5e4u, 0x101622a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10162298u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10162288u>>(type);
}

BOTW_EXPORT(0x0290fa5c, &SwimEnemyFindPlayer::loadParams_);

BOTW_EXPORT(0x0290f2c4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0290f318, &SwimEnemyFindPlayer::init_);
BOTW_EXPORT(0x0290fa58, &SwimEnemyFindPlayer::leave_);
BOTW_EXPORT(0x029106e0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02910774, &SwimEnemyFindPlayer::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
