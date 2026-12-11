#include "Game/Actor/AI/aiRemainsFireBattleStepSelector.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using RemainsFireBattleStepSelectorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x1048d748u, 0x1048d74cu, 0x101482a0u>;

} // namespace

bool RemainsFireBattleStepSelector::reenter_(ksys::act::ai::ActionBase* other) {
    if (botw::abi::call<u32>(0x030ea334u, this, other, 1) == 0u)
        return false;
    if (auto* prev = reinterpret_cast<RemainsFireBattleStepSelector*>(
            dynamicCast<RemainsFireBattleStepSelectorTypeNode>(other, 0xcu))) {
        mField20 = prev->mField20;
        mField24 = prev->mField24;
        return true;
    }
    return false;
}

bool RemainsFireBattleStepSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d748u, 0x1048d74cu, 0x101482a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10148290u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10148280u>>(type);
}

bool RemainsFireBattleStepSelector::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool RemainsFireBattleStepSelector::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0285da44, (&constructAiZero<RemainsFireBattleStepSelector, kAiCtor, 0x101482ccu>));
BOTW_EXPORT(0x0285dab4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0285dc4c, &RemainsFireBattleStepSelector::reenter_);
BOTW_EXPORT(0x0285ddd0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0285de0c, &aiPostLeave);
BOTW_EXPORT(0x0285de18, &RemainsFireBattleStepSelector::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0285ded4, &RemainsFireBattleStepSelector::isFinished);
BOTW_EXPORT(0x0285df10, &RemainsFireBattleStepSelector::isFailed);

} // namespace uking::ai
