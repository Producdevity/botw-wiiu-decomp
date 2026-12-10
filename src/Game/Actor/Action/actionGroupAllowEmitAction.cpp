#include "Game/Actor/Action/actionGroupAllowEmitAction.h"

namespace uking::action {

bool GroupAllowEmitAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdc0u, 0x10494048u, 0x102d1d58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d1d48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d1d38u>>(type);
}

void GroupAllowEmitAction::loadParams_() { getDynamicParam(&mGroupName_d, "GroupName"); }

BOTW_EXPORT(0x03502ac8, &GroupAllowEmitAction::loadParams_);
BOTW_EXPORT(0x035029ec, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03502ecc, &GroupAllowEmitAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
