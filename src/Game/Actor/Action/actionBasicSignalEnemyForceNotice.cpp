// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBasicSignalEnemyForceNotice.h"

namespace uking::action {

bool BasicSignalEnemyForceNotice::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048788cu, 0x10487890u, 0x10021f48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487874u, 0x10487878u, 0x10021ef8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10021ee8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10021ed8u>>(type);
}

BOTW_EXPORT(0x02106e00, &BasicSignalEnemyForceNotice::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
