// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAdvanceTime.h"

namespace uking::action {

void AdvanceTime::loadParams_() {
    getDynamicParam(&mDestTime_d, "DestTime");
    getDynamicParam(&mDirectTime_d, "DirectTime");
    getDynamicParam(&mPassTime_d, "PassTime");
    getDynamicParam(&mActReset_d, "ActReset");
}

bool AdvanceTime::init_(sead::Heap* heap) { return true; }

void AdvanceTime::leave_() {}

bool AdvanceTime::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104872acu, 0x104872b0u, 0x10015400u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100153f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100153e0u>>(type);
}

BOTW_EXPORT(0x020b55b0, &AdvanceTime::loadParams_);

BOTW_EXPORT(0x020b50b8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020b510c, &AdvanceTime::init_);
BOTW_EXPORT(0x020b55ac, &AdvanceTime::leave_);
BOTW_EXPORT(0x020b5e8c, &AdvanceTime::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
