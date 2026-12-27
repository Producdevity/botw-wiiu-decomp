#include "Game/Actor/AI/aiWildHorseDefWanderAI.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionCommon.h"

#include <bit>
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

    BOTW_PAD(0x00, 0x14);
    be<u32> mQueueCount;
    Slot mSlots[4];
    gptr<void> mQueue[32];

    /// An index that is out of range gives the first slot.
    Slot& get(s8 index) { return mSlots[static_cast<u32>(index) < 4u ? index : 0]; }
};
BOTW_CHECK_OFFSET(WanderSlots, mQueueCount, 0x14);
BOTW_CHECK_OFFSET(WanderSlots, mSlots, 0x18);
BOTW_CHECK_OFFSET(WanderSlots, mQueue, 0x38);

u32 fetchIncQueue(WanderSlots* slots) {
#if BOTW_GUEST_LAYOUT
    auto* atomic_word = reinterpret_cast<u32*>(&slots->mQueueCount);
    auto bswap = [](u32 v) -> u32 {
        return std::endian::native == std::endian::little ? __builtin_bswap32(v) : v;
    };
    u32 expected_raw = __atomic_load_n(atomic_word, __ATOMIC_RELAXED);
    while (true) {
        const u32 old_val = bswap(expected_raw);
        const u32 next_raw = bswap(old_val + 1u);
        if (__atomic_compare_exchange_n(atomic_word, &expected_raw, next_raw, false,
                                        __ATOMIC_SEQ_CST, __ATOMIC_RELAXED)) {
            return old_val;
        }
    }
#else
    return __atomic_fetch_add(&slots->mQueueCount, 1u, __ATOMIC_SEQ_CST);
#endif
}

bool requestSlot(WanderSlots* slots, u8* slot_owner, s8& slot_index) {
    *slot_owner = 0u;
    const u32 idx = fetchIncQueue(slots);
    if (idx >= 32u)
        return false;
    slots->mQueue[idx] = slot_owner;
    if (slot_index < 0)
        return false;
    if (detail::ptrOf(slots->get(slot_index).mHorse) == slot_owner)
        return true;
    slot_index = -1;
    return false;
}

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

void WildHorseDefWanderAI::calc_() {
    constexpr u32 kWanderSlots = 0x1046d788u;
    auto* slots = detail::readGlobalPtr<WanderSlots>(kWanderSlots);
    auto* child = vcallGetCurrentChild();
    botw::abi::call<void>(0x0379241cu, &mWaitTimer, -1.0f);

    const auto nextWaitTime = [this]() -> f32 {
        const f32 min_time = static_cast<f32>(*mMinWaitTime_s);
        const f32 diff = static_cast<f32>(*mMaxWaitTime_s) - min_time;
        const f32 t = randomF32(globalRandom());
        return std::fmaf(t, diff, min_time);
    };

    const auto finishToWait = [this, slots, &nextWaitTime]() {
        mFlag = 0u;
        mWaitTimer = nextWaitTime();
        if (slots != nullptr && mSlotIndex >= 0) {
            auto& slot = slots->get(mSlotIndex);
            if (detail::ptrOf(slot.mHorse) == &mSlotOwner) {
                slot.mHorse = nullptr;
                slot.mIsMoving = 0;
            } else {
                mSlotIndex = -1;
            }
        }
        aiChangeChildRaw(this, rodataStr<0x102aae24u>("\345\276\205\346\251\237"));
    };

    if (child == nullptr || aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (slots == nullptr || requestSlot(slots, &mSlotOwner, mSlotIndex)) {
            if (!(randomF32(globalRandom()) < static_cast<f32>(*mWanderRate_s))) {
                mFlag = 2u;
                aiChangeChildRaw(this, rodataStr<0x102aae2cu>(""));
                return;
            }
        }
        finishToWait();
        return;
    }

    if (!aiIsChildChangeable(child))
        return;

    const s8 flag = static_cast<s8>(static_cast<u8>(mFlag));
    if (flag == 0) {
        if (static_cast<f32>(mWaitTimer) > 0.0f)
            return;
        const f32 rate = static_cast<f32>(*mWanderRate_s) /
                         static_cast<f32>(botw::global_at<be<f32>, 0x102aae70u>());
        if (randomF32(globalRandom()) < rate) {
            mWaitTimer = nextWaitTime();
            return;
        }
        if (slots == nullptr)
            return;
        requestSlot(slots, &mSlotOwner, mSlotIndex);
        mFlag = 1u;
        return;
    }

    if (flag == 1) {
        if (slots == nullptr || requestSlot(slots, &mSlotOwner, mSlotIndex)) {
            mFlag = 2u;
            aiChangeChildRaw(this, rodataStr<0x102aae2cu>(""));
        }
        return;
    }

    if (flag == 2) {
        if (slots == nullptr)
            return;
        if (requestSlot(slots, &mSlotOwner, mSlotIndex))
            return;
        finishToWait();
    }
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
BOTW_EXPORT(0x032ddfe0, &WildHorseDefWanderAI::calc_);
BOTW_EXPORT(0x032de960, &aiHandlePendingChildChange);
BOTW_EXPORT(0x032de99c, &aiPostLeave);
BOTW_EXPORT(0x032de9a8, &WildHorseDefWanderAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032de794, &WildHorseDefWanderAI::leave_);

} // namespace uking::ai
