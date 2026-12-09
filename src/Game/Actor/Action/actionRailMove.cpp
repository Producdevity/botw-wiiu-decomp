// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRailMove.h"

namespace uking::action {

bool RailMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a1bcu, 0x1048a1b8u, 0x10091424u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487ea4u, 0x10487ea0u, 0x10091414u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10091404u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100913f4u>>(type);
}

BOTW_EXPORT(0x0236d864, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0215d118u>);
BOTW_EXPORT(0x0236df74, &RailMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
