// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkEmitExpandField.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkEmitExpandField::loadParams_() {
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
    getStaticParam(&mAttackType_s, "AttackType");
    getStaticParam(&mCutGrassType_s, "CutGrassType");
    getStaticParam(&mAtTarget_s, "AtTarget");
    getStaticParam(&mScale_s, "Scale");
    getStaticParam(&mActorPowerScale_s, "ActorPowerScale");
    getStaticParam(&mIsUseAtCollision_s, "IsUseAtCollision");
    getStaticParam(&mPartsKey_s, "PartsKey");
    getStaticParam(&mXLinkKey_s, "XLinkKey");
    getStaticParam(&mAtDirType_s, "AtDirType");
}

bool ForkEmitExpandField::init_(sead::Heap* heap) { return true; }

void ForkEmitExpandField::leave_() {}

bool ForkEmitExpandField::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104888ccu, 0x104888d0u, 0x100516b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10051698u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10051688u>>(type);
}

void ForkEmitExpandField::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x0220002c, &ForkEmitExpandField::enter_);
BOTW_EXPORT(0x02200044, &ForkEmitExpandField::loadParams_);

BOTW_EXPORT(0x021fffd0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02200024, &ForkEmitExpandField::init_);
BOTW_EXPORT(0x02200040, &ForkEmitExpandField::leave_);
BOTW_EXPORT(0x02200830, &ForkEmitExpandField::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
