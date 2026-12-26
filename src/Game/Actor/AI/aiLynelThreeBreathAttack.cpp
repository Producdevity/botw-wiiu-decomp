// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelThreeBreathAttack.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

bool LynelThreeBreathAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb84u, 0x1048cb80u, 0x1012470cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101246fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101246ecu>>(type);
}

bool LynelThreeBreathAttack::init_(sead::Heap* heap) { return true; }

void LynelThreeBreathAttack::leave_() {}

void LynelThreeBreathAttack::loadParams_() {
    getStaticParam(&mNearRange_s, "NearRange");
    getStaticParam(&mFarRange_s, "FarRange");
    getStaticParam(&mIsCheckXZ_s, "IsCheckXZ");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LynelThreeBreathAttack::isFinished() const {
    constexpr s32 kGetCurrentChild = 0xd4;
    constexpr s32 kIsFailed = 0x24;
    constexpr s32 kIsFinished = 0x2c;
    constexpr u32 kGetTargetDistance = 0x027549e4u;
    constexpr u32 kIsOutOfRange = 0x02754aecu;
    constexpr u32 kIsLastBreath = 0x02754b38u;
    if (mFlags.isOn(Flag_Finished))
        return true;
    const auto* child = detail::vcallAt<const void*>(this, 0x0c, kGetCurrentChild);
    if (detail::vcallAt<u32>(child, 0x0c, kIsFinished) == 0u &&
        detail::vcallAt<u32>(child, 0x0c, kIsFailed) == 0u) {
        return false;
    }
    const f32 distance = botw::abi::call<f32>(kGetTargetDistance, this);
    return botw::abi::call<u32>(kIsOutOfRange, this, distance) != 0u ||
           botw::abi::call<u32>(kIsLastBreath, this) != 0u;
}

BOTW_EXPORT(0x02755b50, &LynelThreeBreathAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027548dc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02754930, &LynelThreeBreathAttack::init_);
BOTW_EXPORT(0x027550d8, &LynelThreeBreathAttack::leave_);
BOTW_EXPORT(0x027550dc, &LynelThreeBreathAttack::loadParams_);
BOTW_EXPORT(0x027552a0, &LynelThreeBreathAttack::isFinished);

} // namespace uking::ai
