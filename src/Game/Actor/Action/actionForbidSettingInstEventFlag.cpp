// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForbidSettingInstEventFlag.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForbidSettingInstEventFlag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488724u, 0x10488728u, 0x100495fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100495ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100495dcu>>(type);
}

BOTW_EXPORT(0x021dd16c, &constructAction<ForbidSettingInstEventFlag, 0x1004960cu>);
BOTW_EXPORT(0x021dd1d0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021dd2dc, &ForbidSettingInstEventFlag::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
