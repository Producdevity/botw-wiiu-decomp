#include "Game/Actor/AI/aiEnemyTargetGearSelect.h"
#include "Game/Actor/AI/aiChildHelpers.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

bool EnemyTargetGearSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be6cu, 0x1048be70u, 0x100f30fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f30ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f30dcu>>(type);
}

bool EnemyTargetGearSelect::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool EnemyTargetGearSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

void EnemyTargetGearSelect::calc_() {
    constexpr u32 kHighGear = 0x100f3158u;
    constexpr u32 kLowGear = 0x100f3144u;
    const auto* child = vcallSelf<const ksys::act::ai::ActionBase*, 0xd4u>(this);
    if (vcallSelf<u32, 0x2cu>(child) != 0u || vcallSelf<u32, 0x24u>(child) != 0u ||
        vcallSelf<u32, 0x34u>(child) == 0u || !detail::readBool(*mIsSelectEveryFrame_s)) {
        return;
    }
    const auto gear = botw::abi::call<s32>(0x025f8d44u, this);
    if (gear < *mGearThreshold_s) {
        if (isCurrentChild(*this, kHighGear))
            botw::abi::call<void>(0x025f8e9cu, this, nullptr);
    } else if (isCurrentChild(*this, kLowGear)) {
        botw::abi::call<void>(0x025f8e8cu, this, nullptr);
    }
}

BOTW_EXPORT(0x025f8c78, (&constructAiZero<EnemyTargetGearSelect, kAiCtor, 0x100f3198u>));
BOTW_EXPORT(0x025f8ce8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025f9170, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025f91ac, &aiPostLeave);
BOTW_EXPORT(0x025f91b8, &EnemyTargetGearSelect::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x025f9274, &EnemyTargetGearSelect::isFinished);
BOTW_EXPORT(0x025f92d8, &EnemyTargetGearSelect::isFailed);
BOTW_EXPORT(0x025f8f28, &EnemyTargetGearSelect::calc_);

} // namespace uking::ai
