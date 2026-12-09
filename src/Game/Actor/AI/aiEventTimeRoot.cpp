// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEventTimeRoot.h"

namespace uking::ai {

bool EventTimeRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf44u, 0x1048bf48u, 0x100f5e40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f5e30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f5e20u>>(type);
}

bool EventTimeRoot::init_(sead::Heap* heap) { return true; }

void EventTimeRoot::leave_() {}

void EventTimeRoot::loadParams_() {
    getStaticParam(&mTimeLimit_s, "TimeLimit");
    getStaticParam(&mIsCountDown_s, "IsCountDown");
}

BOTW_EXPORT(0x0260a1ac, &EventTimeRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02609e1c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02609e70, &EventTimeRoot::init_);
BOTW_EXPORT(0x02609e8c, &EventTimeRoot::leave_);
BOTW_EXPORT(0x02609e90, &EventTimeRoot::loadParams_);

} // namespace uking::ai
