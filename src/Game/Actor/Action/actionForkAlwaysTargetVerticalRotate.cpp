// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAlwaysTargetVerticalRotate.h"

namespace uking::action {

bool ForkAlwaysTargetVerticalRotate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488838u, 0x10488834u, 0x1004be18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004be08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004bdf8u>>(type);
}

bool ForkAlwaysTargetVerticalRotate::init_(sead::Heap* heap) { return true; }

void ForkAlwaysTargetVerticalRotate::leave_() {}

void ForkAlwaysTargetVerticalRotate::loadParams_() {
    getStaticParam(&mRotSpdMax_s, "RotSpdMax");
    getStaticParam(&mRotSpdRatio_s, "RotSpdRatio");
    getStaticParam(&mIsUpdateTargetPos_s, "IsUpdateTargetPos");
    getStaticParam(&mIsIgnoreY_s, "IsIgnoreY");
    getStaticParam(&mOtherAxis_s, "OtherAxis");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x021e6f14, &ForkAlwaysTargetVerticalRotate::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021e67bc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021e6810, &ForkAlwaysTargetVerticalRotate::init_);
BOTW_EXPORT(0x021e6a58, &ForkAlwaysTargetVerticalRotate::leave_);
BOTW_EXPORT(0x021e6a5c, &ForkAlwaysTargetVerticalRotate::loadParams_);

} // namespace uking::action
