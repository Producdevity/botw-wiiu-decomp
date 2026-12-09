// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWithoutWeaponArrow.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void WithoutWeaponArrow::loadParams_() {
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mStickTime_s, "StickTime");
    getStaticParam(&mAccel_s, "Accel");
    getStaticParam(&mAimSpeed_s, "AimSpeed");
    getStaticParam(&mFallAccel_s, "FallAccel");
    getStaticParam(&mFallAimSpeed_s, "FallAimSpeed");
    getStaticParam(&mGravity_s, "Gravity");
    getStaticParam(&mAtRange_s, "AtRange");
    getStaticParam(&mAtImpulse_s, "AtImpulse");
    getStaticParam(&mAtImpact_s, "AtImpact");
    getStaticParam(&mReflectDamageRate_s, "ReflectDamageRate");
    getStaticParam(&mCanReflect_s, "CanReflect");
    getStaticParam(&mIsReflectToParent_s, "IsReflectToParent");
    getStaticParam(&mIsDelete_s, "IsDelete");
    getStaticParam(&mIsBreakIceBlock_s, "IsBreakIceBlock");
    getStaticParam(&mIsAtHitPlayerIgnore_s, "IsAtHitPlayerIgnore");
    getStaticParam(&mIsDeleteAtHit_s, "IsDeleteAtHit");
    getStaticParam(&mBindNodeName_s, "BindNodeName");
    getStaticParam(&mCallHitSEKey_s, "CallHitSEKey");
    getStaticParam(&mReflectOffset_s, "ReflectOffset");
    getStaticParam(&mRotOffset_s, "RotOffset");
    getStaticParam(&mTransOffset_s, "TransOffset");
    getMapUnitParam(&mAtMinDamage_m, "AtMinDamage");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
}

bool WithoutWeaponArrow::init_(sead::Heap* heap) { return true; }

void WithoutWeaponArrow::leave_() {}

bool WithoutWeaponArrow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a784u, 0x1048b7c8u, 0x101732a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10173290u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10173280u>>(type);
}

BOTW_EXPORT(0x0297d4a4, &WithoutWeaponArrow::loadParams_);

BOTW_EXPORT(0x0297c644, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0297c698, &WithoutWeaponArrow::init_);
BOTW_EXPORT(0x0297d4a0, &WithoutWeaponArrow::leave_);
BOTW_EXPORT(0x0297e444, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0297e48c, &WithoutWeaponArrow::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
