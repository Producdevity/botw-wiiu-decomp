#include "Game/Actor/AI/aiRemainsFireBattleMove.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using RemainsFireBattleMoveTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x1048d738u, 0x1048d73cu, 0x10148050u>;

} // namespace

bool RemainsFireBattleMove::reenter_(ksys::act::ai::ActionBase* other) {
    if (botw::abi::call<u32>(0x030ea334u, this, other, 1) == 0u)
        return false;
    if (dynamicCast<RemainsFireBattleMoveTypeNode>(other, 0xcu) == nullptr)
        return false;
    mFlag50 = 0u;
    botw::abi::call<void>(0x0285cb80u, this);
    return true;
}

bool RemainsFireBattleMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d738u, 0x1048d73cu, 0x10148050u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10148040u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10148030u>>(type);
}

BOTW_EXPORT(0x0285cd08, &RemainsFireBattleMove::reenter_);
BOTW_EXPORT(0x0285d8dc, &aiPostLeave);
BOTW_EXPORT(0x0285d940, &RemainsFireBattleMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
