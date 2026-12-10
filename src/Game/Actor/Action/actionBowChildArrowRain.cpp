// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBowChildArrowRain.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool BowChildArrowRain::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487ab0u, 0x10487aacu, 0x10027764u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10027704u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100276f4u>>(type);
}

bool BowChildArrowRain::init_(sead::Heap* heap) { return true; }

void BowChildArrowRain::leave_() {}

void BowChildArrowRain::loadParams_() {
    getStaticParam(&mRainMax_s, "RainMax");
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mMoveHeight_s, "MoveHeight");
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mMoveCountNum_s, "MoveCountNum");
    getStaticParam(&mMoveRange_s, "MoveRange");
    getStaticParam(&mMoveOffsetBase_s, "MoveOffsetBase");
    getStaticParam(&mRotateRate_s, "RotateRate");
    getStaticParam(&mRotateStepMax_s, "RotateStepMax");
    getStaticParam(&mAngleToTarget_s, "AngleToTarget");
    getStaticParam(&mTargetOffsetBase_s, "TargetOffsetBase");
    getStaticParam(&mRainScale_s, "RainScale");
    getStaticParam(&mToTargetTime_s, "ToTargetTime");
    getDynamicParam(&mID_d, "ID");
    getDynamicParam(&mXRotateAngle_d, "XRotateAngle");
    getDynamicParam(&mIsIgnoreHightOffset_d, "IsIgnoreHightOffset");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mMoveTargetPos_d, "MoveTargetPos");
    getDynamicParam(&mParentActor_d, "ParentActor");
}

bool BowChildArrowRain::isChangeable() const {
    u32 val_1 = detail::readField<u32>(this, 0x5c);
    if (static_cast<s32>(val_1) == 2) {
        return ((0u & 0xffu)) != 0;
    }
    if (static_cast<s32>(val_1) == 1) {
        return ((0u & 0xffu)) != 0;
    }
    return ((1u & 0xffu)) != 0;
}

BOTW_EXPORT(0x02122f84, &BowChildArrowRain::isChangeable);
BOTW_EXPORT(0x02126884, &BowChildArrowRain::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02122f30, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02122fa8, &BowChildArrowRain::init_);
BOTW_EXPORT(0x02125264, &BowChildArrowRain::leave_);
BOTW_EXPORT(0x02125268, &BowChildArrowRain::loadParams_);

} // namespace uking::action
