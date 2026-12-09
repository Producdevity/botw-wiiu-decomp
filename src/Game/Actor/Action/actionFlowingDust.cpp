// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlowingDust.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool FlowingDust::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488664u, 0x10488668u, 0x10047040u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10047030u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10047020u>>(type);
}

BOTW_EXPORT(0x021d5068, &constructAction<FlowingDust, 0x10047058u>);
BOTW_EXPORT(0x021d50cc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021d529c, &FlowingDust::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
