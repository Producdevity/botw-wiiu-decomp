// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelArrowBattle.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void LynelArrowBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mAttackCount_s, "AttackCount");
    getStaticParam(&mFrontCheckBoneName_s, "FrontCheckBoneName");
    getStaticParam(&mFrontDirFromBone_s, "FrontDirFromBone");
}

bool LynelArrowBattle::init_(sead::Heap* heap) { return true; }

bool LynelArrowBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cab0u, 0x1048caacu, 0x10120fa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x10120f90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10120f80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10120f70u>>(type);
}

BOTW_EXPORT(0x02739b0c, &LynelArrowBattle::loadParams_);

BOTW_EXPORT(0x027399ec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02739a40, &LynelArrowBattle::init_);
BOTW_EXPORT(0x0273a164, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0273a220, &LynelArrowBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
