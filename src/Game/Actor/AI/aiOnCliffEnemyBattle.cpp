// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiOnCliffEnemyBattle.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void OnCliffEnemyBattle::loadParams_() {
    getStaticParam(&mLostCounter_s, "LostCounter");
    getStaticParam(&mAttackDist_s, "AttackDist");
    getStaticParam(&mAttackAngleH_s, "AttackAngleH");
    getStaticParam(&mAttackAngleVMax_s, "AttackAngleVMax");
    getStaticParam(&mAttackAngleVMin_s, "AttackAngleVMin");
    getStaticParam(&mAttackIntervalIntensity_s, "AttackIntervalIntensity");
}

bool OnCliffEnemyBattle::init_(sead::Heap* heap) { return true; }

void OnCliffEnemyBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const s32 count = *mLostCounter_s;
    const s32 scaled = static_cast<s32>(static_cast<f32>(count) * 1.100000023841858f);
    mLostCounterMin = count < scaled ? count : scaled;
    mLostCounterMax = count > scaled ? count : scaled;
    botw::abi::call<void>(0x027e12bcu, this);
}

void OnCliffEnemyBattle::leave_() {}

bool OnCliffEnemyBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf70u, 0x1048cf6cu, 0x10135340u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10135330u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10135320u>>(type);
}

BOTW_EXPORT(0x027e19b4, &OnCliffEnemyBattle::loadParams_);

BOTW_EXPORT(0x027e1260, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027e12b4, &OnCliffEnemyBattle::init_);
BOTW_EXPORT(0x027e136c, &OnCliffEnemyBattle::enter_);
BOTW_EXPORT(0x027e19b0, &OnCliffEnemyBattle::leave_);
BOTW_EXPORT(0x027e2228, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027e2270, &OnCliffEnemyBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
