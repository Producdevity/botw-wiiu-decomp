// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNoAtTackleMove.h"

namespace uking::action {

bool NoAtTackleMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489c38u, 0x10489c3cu, 0x10080dbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489c30u, 0x10489c34u, 0x10080dacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10080d9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10080d8cu>>(type);
}

BOTW_EXPORT(0x02309fdc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0241bce0u>);
BOTW_EXPORT(0x0230a1b4, &NoAtTackleMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
