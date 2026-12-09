// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionInsectLevelFlyMove.h"

namespace uking::action {

bool InsectLevelFlyMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104896a8u, 0x104896acu, 0x1007242cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104896a0u, 0x104896a4u, 0x1007241cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489698u, 0x1048969cu, 0x1007240cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100723fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100723ecu>>(type);
}

BOTW_EXPORT(0x022ab5e4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022e176cu>);
BOTW_EXPORT(0x022ab974, &InsectLevelFlyMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
