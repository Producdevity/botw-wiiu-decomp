// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelOnNoNavMeshPos.h"

namespace uking::ai {

f32 helper_ai_02749398(void* self);
u32 helper_ai_02749510(void* self, f32 fparam_1);
u32 helper_ai_02749580(void* self, f32 fparam_1);
void helperStack_LynelOnNoNavMeshPos_027496e8(void* self);
void helperStack_LynelOnNoNavMeshPos_02749798(void* self);
void helperStack_LynelOnNoNavMeshPos_02749848(void* self);

bool LynelOnNoNavMeshPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb30u, 0x1048cb2cu, 0x10123318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10123308u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101232f8u>>(type);
}

bool LynelOnNoNavMeshPos::init_(sead::Heap* heap) { return true; }

void LynelOnNoNavMeshPos::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const f32 timer = static_cast<f32>(static_cast<s32>(*mJumpTimer_s));
    mTimerMax = timer;
    mTimer = timer;
    mTimerState = -1.0f;

    const f32 dist = helper_ai_02749398(this);
    if (botw::abi::call<u32>(0x02749448u, this) == 0u || helper_ai_02749510(this, dist) != 0u) {
        helperStack_LynelOnNoNavMeshPos_02749848(this);
        return;
    }
    if (helper_ai_02749580(this, dist) != 0u) {
        helperStack_LynelOnNoNavMeshPos_02749798(this);
        return;
    }
    if (botw::abi::call<u32>(0x027495ecu, this) == 0u) {
        helperStack_LynelOnNoNavMeshPos_02749798(this);
        return;
    }
    helperStack_LynelOnNoNavMeshPos_027496e8(this);
}

void LynelOnNoNavMeshPos::leave_() {}

void LynelOnNoNavMeshPos::loadParams_() {
    getStaticParam(&mJumpTimer_s, "JumpTimer");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mHeavySlopeAngle_s, "HeavySlopeAngle");
    getStaticParam(&mNoJumpDist_s, "NoJumpDist");
    getStaticParam(&mHyperJumpDist_s, "HyperJumpDist");
}

BOTW_EXPORT(0x0274a2d8, &LynelOnNoNavMeshPos::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0274933c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02749390, &LynelOnNoNavMeshPos::init_);
BOTW_EXPORT(0x027498f8, &LynelOnNoNavMeshPos::enter_);
BOTW_EXPORT(0x02749e58, &LynelOnNoNavMeshPos::leave_);
BOTW_EXPORT(0x02749e5c, &LynelOnNoNavMeshPos::loadParams_);

} // namespace uking::ai
