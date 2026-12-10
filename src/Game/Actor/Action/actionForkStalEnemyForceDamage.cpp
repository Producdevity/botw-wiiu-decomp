// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkStalEnemyForceDamage.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkStalEnemyForceDamage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488dd4u, 0x10488dd8u, 0x10059920u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10059910u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10059900u>>(type);
}

bool ForkStalEnemyForceDamage::init_(sead::Heap* heap) { return true; }

void ForkStalEnemyForceDamage::leave_() {}

void ForkStalEnemyForceDamage::loadParams_() {
    getStaticParam(&mDamage_s, "Damage");
    getStaticParam(&mASTrigType_s, "ASTrigType");
    getStaticParam(&mDamageType_s, "DamageType");
    getStaticParam(&mDamageAttr_s, "DamageAttr");
    getStaticParam(&mLifeRate_s, "LifeRate");
}

void ForkStalEnemyForceDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

void ForkStalEnemyForceDamage::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x022203d4u, this);
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x022204c4u, this);
}

BOTW_EXPORT(0x02220394, &ForkStalEnemyForceDamage::enter_);
BOTW_EXPORT(0x022205d4, &ForkStalEnemyForceDamage::calc_);
BOTW_EXPORT(0x022207dc, &ForkStalEnemyForceDamage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02220338, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0222038c, &ForkStalEnemyForceDamage::init_);
BOTW_EXPORT(0x02220610, &ForkStalEnemyForceDamage::leave_);
BOTW_EXPORT(0x02220614, &ForkStalEnemyForceDamage::loadParams_);

BOTW_EXPORT(0x022202a4, &constructAction<ForkStalEnemyForceDamage, 0x10059978u>);

} // namespace uking::action
