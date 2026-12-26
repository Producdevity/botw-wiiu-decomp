#include "Game/Actor/AI/aiStoneOctarockWait.h"
#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace detail = uking::action::detail;

void StoneOctarockWait::calc_() {
    const bool is_guard_start = aiIsCurrentChildRaw(this, rodataStr<0x1015faa4u>("ガード開始")) ||
                                aiIsCurrentChildRaw(this, rodataStr<0x1015fad4u>("高速ガード開始"));

    if (is_guard_start) {
        bool allow_flag = false;
        if (!botw::abi::call<bool>(0x02b62774u) &&
            botw::abi::call<bool>(0x0378af4cu, rawPtr(mActor))) {
            allow_flag = true;
        }
        fieldAt<be<bool>>(this, 0x3C) = allow_flag;
    } else {
        fieldAt<be<bool>>(this, 0x3C) = true;
    }

    if (((botw::abi::call<u32>(0x029017acu, this) ^ 1u) & 0xFFu) != 0u) {
        botw::abi::call<void>(0x0379241cu, &fieldAt<u8>(this, 0x40), -1.0f);
    } else {
        const u32 lo = fieldAt<be<u32>>(this, 0x44);
        const u32 hi = fieldAt<be<u32>>(this, 0x48);
        s32 chosen = static_cast<s32>(lo);
        if (lo != hi) {
            const u32 range = hi - lo;
            const u32 rnd = botw::abi::call<u32>(0x030c499cu, globalRandom());
            const u32 off =
                static_cast<u32>((static_cast<u64>(rnd) * static_cast<u64>(range)) >> 32);
            chosen = static_cast<s32>(off + lo);
        }
        fieldAt<be<f32>>(this, 0x40) = static_cast<f32>(chosen);
    }

    auto* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x1015fad4u>("高速ガード開始"))) {
            botw::abi::call<void>(0x0290175cu, this, nullptr);
            return;
        }
        if (aiIsCurrentChildRaw(this, rodataStr<0x1015fab4u>("ガード待機"))) {
            botw::abi::call<void>(0x02901a44u, this, nullptr);
            return;
        }
        if (aiIsCurrentChildRaw(this, rodataStr<0x1015fac4u>("ガード終了"))) {
            botw::abi::call<void>(0x029018c0u, this, nullptr);
            return;
        }
        if (aiIsChildFinished(child))
            aiSetFinished(this);
        else
            aiSetFailed(this);
        return;
    }

    if (!aiIsChildChangeable(child))
        return;

    if (aiIsCurrentChildRaw(this, rodataStr<0x1015fa9cu>("通常")) ||
        aiIsCurrentChildRaw(this, rodataStr<0x1015fac4u>("ガード終了"))) {
        if (botw::abi::call<bool>(0x029017acu, this))
            botw::abi::call<void>(0x02901870u, this, nullptr);
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x1015fab4u>("ガード待機")) &&
        botw::abi::call<bool>(0x02901a94u, this)) {
        botw::abi::call<void>(0x02901a44u, this, nullptr);
    }
}

void StoneOctarockWait::leave_() { botw::abi::call<void>(0x029016bcu, this, 0); }

bool StoneOctarockWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dcc4u, 0x1048dcc8u, 0x1015fa38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015fa00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015f9f0u>>(type);
}

void StoneOctarockWait::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr s32 kRideInfo = 0x390;
    constexpr s32 kStateFlags = 0xd2;
    constexpr u32 kIsVacuumed = 2;
    const s32 time = *mGuardEndTime_s;
    mGuardTimeMin = time;
    mGuardTimeMax = time;
    mGuardTime = static_cast<f32>(time);
    const auto* state = detail::readPtr(detail::ptrOf(mActor), kRideInfo);
    if ((detail::readField<u16>(state, kStateFlags) & kIsVacuumed) != 0u)
        botw::abi::call<void>(0x0290175cu, this, params);
    else if (botw::abi::call<u32>(0x029017acu, this) != 0u)
        botw::abi::call<void>(0x02901870u, this, params);
    else
        botw::abi::call<void>(0x029018c0u, this, params);
}

BOTW_EXPORT(0x02901ab4, &StoneOctarockWait::calc_);
BOTW_EXPORT(0x02901e8c, &StoneOctarockWait::leave_);
BOTW_EXPORT(0x0290210c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02902148, &aiPostLeave);
BOTW_EXPORT(0x02902154, &StoneOctarockWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029018d0, &StoneOctarockWait::enter_);

} // namespace uking::ai
