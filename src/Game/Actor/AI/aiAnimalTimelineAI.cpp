#include "Game/Actor/AI/aiAnimalTimelineAI.h"

namespace uking::ai {

void AnimalTimelineAI::leave_() { botw::abi::call<void>(0x03277200u, this); }

bool AnimalTimelineAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b30cu, 0x1048b310u, 0x100cb4a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b304u, 0x1048b308u, 0x100cb498u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cb488u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cb478u>>(type);
}

BOTW_EXPORT(0x024de950, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024deb1c, &AnimalTimelineAI::leave_);
BOTW_EXPORT(0x024dee80, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024deebc, &aiPostLeave);
BOTW_EXPORT(0x024deed0, &AnimalTimelineAI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
