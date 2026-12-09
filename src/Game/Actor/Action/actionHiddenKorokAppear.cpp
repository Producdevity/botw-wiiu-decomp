// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHiddenKorokAppear.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool HiddenKorokAppear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104893b4u, 0x104893b8u, 0x1006a98cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006a97cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006a96cu>>(type);
}

BOTW_EXPORT(0x0227a2a0, &constructAction<HiddenKorokAppear, 0x1006a9a4u>);
BOTW_EXPORT(0x0227a304, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0227a664, &HiddenKorokAppear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
