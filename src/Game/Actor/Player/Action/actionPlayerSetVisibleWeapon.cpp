// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSetVisibleWeapon.h"

namespace uking::action {

void PlayerSetVisibleWeapon::loadParams_() { getDynamicParam(&mSetVisible_d, "SetVisible"); }

bool PlayerSetVisibleWeapon::init_(sead::Heap* heap) { return true; }

bool PlayerSetVisibleWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fff4u, 0x10491094u, 0x101d716cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d715cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d713cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d712cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d711cu>>(type);
}

BOTW_EXPORT(0x02ccb3a8, &PlayerSetVisibleWeapon::loadParams_);

BOTW_EXPORT(0x02ccb3a0, &PlayerSetVisibleWeapon::init_);
BOTW_EXPORT(0x02ccb9ac, &PlayerSetVisibleWeapon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
