// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkOnEnterCharCtrlInvalid.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkOnEnterCharCtrlInvalid::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ce8u, 0x10488cecu, 0x100578ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100578dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100578ccu>>(type);
}

BOTW_EXPORT(0x02219470, &constructAction<ForkOnEnterCharCtrlInvalid, 0x10057904u>);
BOTW_EXPORT(0x022194d4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02219688, &ForkOnEnterCharCtrlInvalid::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
