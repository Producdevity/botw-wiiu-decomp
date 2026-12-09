// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionUpdateDataByGetDemoAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool UpdateDataByGetDemoAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490144u, 0x104925fcu, 0x10282b2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10282b1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10282b0cu>>(type);
}

BOTW_EXPORT(0x0311adf8, &constructAction<UpdateDataByGetDemoAction, 0x10282b54u>);
BOTW_EXPORT(0x0311ae5c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0311b074, &UpdateDataByGetDemoAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
