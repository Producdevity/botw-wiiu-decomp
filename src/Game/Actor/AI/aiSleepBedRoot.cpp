#include "Game/Actor/AI/aiSleepBedRoot.h"

namespace uking::ai {

void SleepBedRoot::leave_() { botw::abi::call<void>(0x028e740cu, this); }

bool SleepBedRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dbc0u, 0x1048dbc4u, 0x1015b9a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015b994u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015b984u>>(type);
}

BOTW_EXPORT(0x028e7574, &SleepBedRoot::leave_);
BOTW_EXPORT(0x028e7d6c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028e7da8, &aiPostLeave);
BOTW_EXPORT(0x028e7e04, &SleepBedRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
