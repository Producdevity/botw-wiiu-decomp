// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSwitchHang.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSwitchHang::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490080u, 0x10491124u, 0x101daf5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101daf4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101daf2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101daf1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101daf0cu>>(type);
}

bool PlayerSwitchHang::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02ce7c7c, &PlayerSwitchHang::isChangeable);
BOTW_EXPORT(0x02ce7ae8, &PlayerSwitchHang::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ce7c28, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ce6e8c, &constructActionWithPad<PlayerSwitchHang, 0x101dafa4u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
