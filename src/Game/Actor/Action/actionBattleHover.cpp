// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBattleHover.h"

namespace uking::action {

bool BattleHover::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487938u, 0x10487934u, 0x10023d30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487930u, 0x1048792cu, 0x10023d20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487928u, 0x10487924u, 0x10023d10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487920u, 0x1048791cu, 0x10023d00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10023cf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10023ce0u>>(type);
}

BOTW_EXPORT(0x0210eee4, &BattleHover::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
