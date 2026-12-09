#include "Game/Actor/AI/aiRemainsFireBattleMove.h"

namespace uking::ai {

bool RemainsFireBattleMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d738u, 0x1048d73cu, 0x10148050u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10148040u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10148030u>>(type);
}

BOTW_EXPORT(0x0285d8dc, &aiPostLeave);
BOTW_EXPORT(0x0285d940, &RemainsFireBattleMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
