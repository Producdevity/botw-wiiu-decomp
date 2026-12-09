// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCDyeShopReception.h"

namespace uking::action {

bool NPCDyeShopReception::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489cd8u, 0x10489cdcu, 0x100829acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008299cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008298cu>>(type);
}

BOTW_EXPORT(0x0231132c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023118b4, &NPCDyeShopReception::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
