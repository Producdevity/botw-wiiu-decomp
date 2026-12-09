// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBokoblinArrowAttack.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool BokoblinArrowAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b660u, 0x1048b65cu, 0x100d5204u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d51f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d51e4u>>(type);
}

void BokoblinArrowAttack::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mBackWalkStartDist_s, "BackWalkStartDist");
    getStaticParam(&mBackWalkEndDist_s, "BackWalkEndDist");
    getStaticParam(&mCliffCheckDist_s, "CliffCheckDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool BokoblinArrowAttack::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool BokoblinArrowAttack::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

BOTW_EXPORT(0x0251890c, &BokoblinArrowAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025189c8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02517044, &BokoblinArrowAttack::loadParams_);

BOTW_EXPORT(0x02517008, &BokoblinArrowAttack::isChangeable);

BOTW_EXPORT(0x02518a1c, &BokoblinArrowAttack::isFinished);

} // namespace uking::ai
