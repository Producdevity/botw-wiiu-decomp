// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDownSwingAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct DownSwingAttackActorView {
    BOTW_PAD(0x00, 0x39c);
    gptr<void> mAiParam{};
};
BOTW_CHECK_OFFSET(DownSwingAttackActorView, mAiParam, 0x39c);

} // namespace

void DownSwingAttack::loadParams_() {
    if (!reinterpret_cast<const DownSwingAttackActorView*>(detail::ptrOf(mActor))->mAiParam)
        return;
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mStopSpeedRatio_s, "StopSpeedRatio");
    getStaticParam(&mStopRotSpeedRatio_s, "StopRotSpeedRatio");
    getStaticParam(&mJustAvoidCheckLength_s, "JustAvoidCheckLength");
    getStaticParam(&mJustAvoidCheckAngle_s, "JustAvoidCheckAngle");
    getStaticParam(&mLoopTime_s, "LoopTime");
    getStaticParam(&mLoopTimeRand_s, "LoopTimeRand");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mIsSpecialAttack_s, "IsSpecialAttack");
    getStaticParam(&mSpecialAttackRadius_s, "SpecialAttackRadius");
    getStaticParam(&mSpineControlOffsetY_s, "SpineControlOffsetY");
}

bool DownSwingAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f80u, 0x10487f7cu, 0x10033788u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10033750u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10033740u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10033730u>>(type);
}

BOTW_EXPORT(0x0216667c, &DownSwingAttack::loadParams_);
BOTW_EXPORT(0x02168034, &DownSwingAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
