// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyLiftShootItem.h"

namespace uking::ai {

bool EnemyLiftShootItem::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd40u, 0x1048bd3cu, 0x100ec6d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ec6c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ec6b8u>>(type);
}

bool EnemyLiftShootItem::init_(sead::Heap* heap) { return true; }

void EnemyLiftShootItem::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x025b8df0u, this, params);
}

void EnemyLiftShootItem::loadParams_() {
    getStaticParam(&mShootAngle_s, "ShootAngle");
    getStaticParam(&mShootDist_s, "ShootDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mShootItem_d, "ShootItem");
}

BOTW_EXPORT(0x025ba4cc, &EnemyLiftShootItem::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025ba588, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025b8c20, &EnemyLiftShootItem::init_);
BOTW_EXPORT(0x025b9010, &EnemyLiftShootItem::enter_);
BOTW_EXPORT(0x025b9ad4, &EnemyLiftShootItem::loadParams_);

} // namespace uking::ai
