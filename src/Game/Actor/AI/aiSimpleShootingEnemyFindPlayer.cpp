// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSimpleShootingEnemyFindPlayer.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void SimpleShootingEnemyFindPlayer::loadParams_() {
    botw::abi::call<void>(0x02594ef8u, this); // uking::ai::EnemyBaseFindPlayer::loadParams_
    getStaticParam(&mShootBaseDist_s, "ShootBaseDist");
    getStaticParam(&mShootDistRatio_s, "ShootDistRatio");
}

bool SimpleShootingEnemyFindPlayer::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02591bd4u, this, heap);
}

void SimpleShootingEnemyFindPlayer::leave_() { botw::abi::call<void>(0x02592d54u, this); }

bool SimpleShootingEnemyFindPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c64cu, 0x1048c650u, 0x10154154u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b5e0u, 0x1048b5e4u, 0x10154134u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10154124u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10154114u>>(type);
}

BOTW_EXPORT(0x028a68b4, &SimpleShootingEnemyFindPlayer::loadParams_);

BOTW_EXPORT(0x028a6850, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028a68a4, &SimpleShootingEnemyFindPlayer::init_);
BOTW_EXPORT(0x028a68b0, &SimpleShootingEnemyFindPlayer::leave_);
BOTW_EXPORT(0x028a6ef8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028a6fac, &SimpleShootingEnemyFindPlayer::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
