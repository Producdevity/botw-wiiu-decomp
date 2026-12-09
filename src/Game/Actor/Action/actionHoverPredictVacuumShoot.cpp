// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHoverPredictVacuumShoot.h"

namespace uking::action {

bool HoverPredictVacuumShoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104895e8u, 0x104895ecu, 0x100704dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x104895e0u, 0x104895e4u, 0x100704ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100704bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100704acu>>(type);
}

BOTW_EXPORT(0x022a0be8, &HoverPredictVacuumShoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
