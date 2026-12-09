// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoveToTargetDir.h"

namespace uking::action {

bool MoveToTargetDir::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104870b4u, 0x104870b0u, 0x10010158u>,
        sead::RuntimeTypeInfo::TypeNode<0x104870a8u, 0x104870a4u, 0x10010148u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10010138u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10010128u>>(type);
}

BOTW_EXPORT(0x02086f38, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022ffa0cu>);
BOTW_EXPORT(0x020878a0, &MoveToTargetDir::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
