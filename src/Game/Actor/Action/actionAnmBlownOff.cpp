// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmBlownOff.h"

namespace uking::action {

void AnmBlownOff::loadParams_() {
    getStaticParam(&mOnGroundTime_s, "OnGroundTime");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mBlownHeight_s, "BlownHeight");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mWeaponDropSpeedXZ_s, "WeaponDropSpeedXZ");
    getStaticParam(&mWeaponDropSpeedY_s, "WeaponDropSpeedY");
    getStaticParam(&mIsFinishByAnm_s, "IsFinishByAnm");
    getStaticParam(&mIsWaitForAnmEnd_s, "IsWaitForAnmEnd");
    getStaticParam(&mIsItemDrop_s, "IsItemDrop");
    getStaticParam(&mIsFinishByWater_s, "IsFinishByWater");
    getStaticParam(&mUseKnockbackDir_s, "UseKnockbackDir");
    getStaticParam(&mAS_s, "AS");
}

bool AnmBlownOff::init_(sead::Heap* heap) { return true; }

void AnmBlownOff::leave_() {}

bool AnmBlownOff::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487514u, 0x10487510u, 0x10018ce8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10018cd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10018cc8u>>(type);
}

BOTW_EXPORT(0x020cdb04, &AnmBlownOff::loadParams_);

BOTW_EXPORT(0x020cd3d0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020cd424, &AnmBlownOff::init_);
BOTW_EXPORT(0x020cdb00, &AnmBlownOff::leave_);
BOTW_EXPORT(0x020cddf8, &AnmBlownOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
