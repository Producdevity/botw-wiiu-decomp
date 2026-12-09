// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAddNoiseToTargetPos.h"

namespace uking::ai {

bool AddNoiseToTargetPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b178u, 0x1048b174u, 0x100c73c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c73b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c73a0u>>(type);
}

bool AddNoiseToTargetPos::init_(sead::Heap* heap) { return true; }

void AddNoiseToTargetPos::leave_() {}

void AddNoiseToTargetPos::loadParams_() {
    getStaticParam(&mRandYMin_s, "RandYMin");
    getStaticParam(&mRandYMax_s, "RandYMax");
    getStaticParam(&mRandLeftMax_s, "RandLeftMax");
    getStaticParam(&mRandRightMax_s, "RandRightMax");
    getStaticParam(&mRandDistMin_s, "RandDistMin");
    getStaticParam(&mRandDistMax_s, "RandDistMax");
    getStaticParam(&mIsUpdateEveryFrame_s, "IsUpdateEveryFrame");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x024c16dc, &AddNoiseToTargetPos::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024c0740, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024c0794, &AddNoiseToTargetPos::init_);
BOTW_EXPORT(0x024c0f18, &AddNoiseToTargetPos::leave_);
BOTW_EXPORT(0x024c0f1c, &AddNoiseToTargetPos::loadParams_);

} // namespace uking::ai
