// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTurnAndChargeAndShoot.h"

namespace uking::action {

bool TurnAndChargeAndShoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad40u, 0x1048ad3cu, 0x100b3f68u>,
        sead::RuntimeTypeInfo::TypeNode<0x104872bcu, 0x104872c0u, 0x100b3f58u>,
        sead::RuntimeTypeInfo::TypeNode<0x104872b4u, 0x104872b8u, 0x100b3f48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b3f38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b3f28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b3f18u>>(type);
}

BOTW_EXPORT(0x02430d9c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020e0cd4u>);
BOTW_EXPORT(0x024314d8, &TurnAndChargeAndShoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
