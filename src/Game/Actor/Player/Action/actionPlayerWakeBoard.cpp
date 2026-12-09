// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWakeBoard.h"

namespace uking::action {

bool PlayerWakeBoard::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900a8u, 0x1049114cu, 0x101dc560u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dc550u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dc530u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dc520u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dc510u>>(type);
}

BOTW_EXPORT(0x02cf3888, &PlayerWakeBoard::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf39c8, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
