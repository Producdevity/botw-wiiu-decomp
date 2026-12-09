// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLevelFlyMove.h"

namespace uking::action {

bool LevelFlyMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104896a0u, 0x104896a4u, 0x1007911cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489698u, 0x1048969cu, 0x1007910cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100790fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100790ecu>>(type);
}

BOTW_EXPORT(0x022e1498, &LevelFlyMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022e1594, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022e176cu>);

} // namespace uking::action
