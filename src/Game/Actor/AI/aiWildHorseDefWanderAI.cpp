#include "Game/Actor/AI/aiWildHorseDefWanderAI.h"
#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/AI/aiGuest.h"

#include <cmath>

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

/// Places of the horses that wander together.
struct WanderSlots {
    struct Slot {
        gptr<void> mHorse;
        BOTW_PAD(0x04, 0x01);
        u8 mIsMoving;
        BOTW_PAD(0x06, 0x02);
    };
    BOTW_CHECK_SIZE(Slot, 0x08);

    BOTW_PAD(0x00, 0x18);
    Slot mSlots[4];

    /// An index that is out of range gives the first slot.
    Slot& get(s8 index) { return mSlots[static_cast<u32>(index) < 4u ? index : 0]; }
};
BOTW_CHECK_OFFSET(WanderSlots, mSlots, 0x18);

} // namespace

void WildHorseDefWanderAI::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const f32 min_time = static_cast<f32>(*mMinWaitTime_s);
    const f32 diff = static_cast<f32>(*mMaxWaitTime_s) - min_time;
    const f32 t = randomF32(globalRandom());
    mFlag = 0u;
    mWaitTimer = std::fmaf(t, diff, min_time);
    aiChangeChildRaw(this, rodataStr<0x102aae24u>("\345\276\205\346\251\237"));
}

bool WildHorseDefWanderAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490258u, 0x10492d94u, 0x102aae54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102aae44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102aae34u>>(type);
}

void WildHorseDefWanderAI::leave_() {
    constexpr u32 kWanderSlots = 0x1046d788u;
    auto* slots = detail::readGlobalPtr<WanderSlots>(kWanderSlots);
    if (slots == nullptr || mSlotIndex < 0)
        return;
    if (detail::ptrOf(slots->get(mSlotIndex).mHorse) != &mSlotOwner) {
        mSlotIndex = -1;
        return;
    }
    slots->get(mSlotIndex).mHorse = nullptr;
    slots->get(mSlotIndex).mIsMoving = 0;
}

BOTW_EXPORT(0x032dded4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x032ddf30, &WildHorseDefWanderAI::enter_);
BOTW_EXPORT(0x032de960, &aiHandlePendingChildChange);
BOTW_EXPORT(0x032de99c, &aiPostLeave);
BOTW_EXPORT(0x032de9a8, &WildHorseDefWanderAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032de794, &WildHorseDefWanderAI::leave_);

} // namespace uking::ai
