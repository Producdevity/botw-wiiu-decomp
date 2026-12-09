// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCloseClockTime.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool CloseClockTime::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487cc8u, 0x10487cccu, 0x1002c8a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002c898u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002c888u>>(type);
}

BOTW_EXPORT(0x02145ff0, &constructAction<CloseClockTime, 0x1002c8ccu>);
BOTW_EXPORT(0x02146054, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021463dc, &CloseClockTime::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
