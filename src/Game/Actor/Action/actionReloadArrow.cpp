// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionReloadArrow.h"

namespace uking::action {

bool ReloadArrow::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a214u, 0x1048a210u, 0x10092414u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10092404u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100923f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100923e4u>>(type);
}

BOTW_EXPORT(0x023729c4, &ReloadArrow::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02372ac0, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
