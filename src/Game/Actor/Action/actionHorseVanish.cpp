// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseVanish.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool HorseVanish::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104895b0u, 0x104895b4u, 0x1006fbb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006fba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006fb98u>>(type);
}

BOTW_EXPORT(0x0229e600, &constructAction<HorseVanish, 0x1006fc08u>);
BOTW_EXPORT(0x0229e664, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0229e994, &HorseVanish::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
