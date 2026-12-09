// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenThanksE3.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool OpenThanksE3::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a054u, 0x1048a058u, 0x1008d2f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008d2e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008d2d4u>>(type);
}

BOTW_EXPORT(0x02355b60, &constructAction<OpenThanksE3, 0x1008d318u>);
BOTW_EXPORT(0x02355bc4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02355f2c, &OpenThanksE3::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
