// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyRandomRepeatSideStep.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace detail = uking::action::detail;

bool EnemyRandomRepeatSideStep::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bde8u, 0x1048bde4u, 0x100efa68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100efa58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100efa48u>>(type);
}

void EnemyRandomRepeatSideStep::loadParams_() {
    getStaticParam(&mMinRepeatNum_s, "MinRepeatNum");
    getStaticParam(&mMaxRepeatNum_s, "MaxRepeatNum");
    getStaticParam(&mStepDist_s, "StepDist");
    getStaticParam(&mStepAngle_s, "StepAngle");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool EnemyRandomRepeatSideStep::isChangeable() const { return forwardChildBool<0x34u>(this); }

s8 EnemyRandomRepeatSideStep::getRandomRepeatNum() const {
    const s32 max = *mMaxRepeatNum_s;
    if (max <= 0)
        return 0;
    const s32 min = *mMinRepeatNum_s;
    if (max <= min)
        return 0;
    const u32 range = static_cast<u32>(max) + 1u - static_cast<u32>(min);
    return static_cast<s8>(actor::globalRandom()->getU32(range) + static_cast<u32>(min));
}

void EnemyRandomRepeatSideStep::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mStepTime = 5.0f;
    mPrevStepTime = 5.0f;
    mStepTimeRate = -1.0f;
    mRepeatNum = getRandomRepeatNum();
    if (mRepeatNum > 0) {
        botw::GuestLocal<sead::Vector3f> step_pos;
        if (botw::abi::call<u32>(0x025d6620u, this, step_pos.ptr()) != 0u) {
            botw::abi::call<void>(0x025d6eccu, this, step_pos.ptr());
            return;
        }
    }
    botw::abi::call<void>(0x025d6ebcu, this);
    detail::setFailed(this);
}

BOTW_EXPORT(0x025d7940, &EnemyRandomRepeatSideStep::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025d65cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025d7308, &EnemyRandomRepeatSideStep::loadParams_);

BOTW_EXPORT(0x025d79fc, &EnemyRandomRepeatSideStep::isChangeable);
BOTW_EXPORT(0x025d6f80, &EnemyRandomRepeatSideStep::enter_);

} // namespace uking::ai
