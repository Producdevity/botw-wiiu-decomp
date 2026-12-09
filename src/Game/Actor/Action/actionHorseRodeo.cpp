// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRodeo.h"

namespace uking::action {

bool HorseRodeo::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489598u, 0x1048959cu, 0x1006f8e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006f8d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006f8c0u>>(type);
}

BOTW_EXPORT(0x0229d6f0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0229dd8c, &HorseRodeo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
