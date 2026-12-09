// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackWalkBase.h"

namespace uking::action {

void BackWalkBase::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mRotAddRatio_s, "RotAddRatio");
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mFinishDist_s, "FinishDist");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mDecelRatio_s, "DecelRatio");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mIsCliffCheck_s, "IsCliffCheck");
}

bool BackWalkBase::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487578u, 0x1048757cu, 0x10020ea8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10020e98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10020e88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10020e78u>>(type);
}

bool BackWalkBase::isChangeable() const { return true; }

void BackWalkBase::leave_() {}

BOTW_EXPORT(0x02100304, &BackWalkBase::loadParams_);

BOTW_EXPORT(0x02100814, &BackWalkBase::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02100910, &BackWalkBase::isChangeable);
BOTW_EXPORT(0x02100918, &BackWalkBase::leave_);
BOTW_EXPORT(0x0210091c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
