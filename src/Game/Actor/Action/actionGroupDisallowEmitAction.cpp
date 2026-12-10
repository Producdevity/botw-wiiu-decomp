#include "Game/Actor/Action/actionGroupDisallowEmitAction.h"

namespace uking::action {

bool GroupDisallowEmitAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdc4u, 0x1049404cu, 0x102d1e9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d1e8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d1e7cu>>(type);
}

void GroupDisallowEmitAction::loadParams_() { getDynamicParam(&mGroupName_d, "GroupName"); }

BOTW_EXPORT(0x035030f8, &GroupDisallowEmitAction::loadParams_);
BOTW_EXPORT(0x0350301c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x035034fc, &GroupDisallowEmitAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
