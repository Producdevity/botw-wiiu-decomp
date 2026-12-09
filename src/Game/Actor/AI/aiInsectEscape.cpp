// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiInsectEscape.h"

namespace uking::ai {

void InsectEscape::loadParams_() {
    getStaticParam(&mRunAwayDistanceMax_s, "RunAwayDistanceMax");
    getStaticParam(&mRunAwayDistanceMin_s, "RunAwayDistanceMin");
    getStaticParam(&mRunAwayHeightOffset_s, "RunAwayHeightOffset");
    getStaticParam(&mAllowRandAngleVertical_s, "AllowRandAngleVertical");
    getStaticParam(&mAllowRandAngleHorizontal_s, "AllowRandAngleHorizontal");
    getStaticParam(&mInWater_s, "InWater");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool InsectEscape::init_(sead::Heap* heap) { return true; }

void InsectEscape::leave_() {}

bool InsectEscape::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c6d0u, 0x1048c6ccu, 0x1011381cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011380cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101137fcu>>(type);
}

BOTW_EXPORT(0x026d2474, &InsectEscape::loadParams_);

BOTW_EXPORT(0x026d1ea0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026d1ef4, &InsectEscape::init_);
BOTW_EXPORT(0x026d2470, &InsectEscape::leave_);
BOTW_EXPORT(0x026d2a4c, &InsectEscape::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
