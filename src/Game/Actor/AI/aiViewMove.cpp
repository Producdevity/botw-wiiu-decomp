#include "Game/Actor/AI/aiViewMove.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void ViewMove::calc_() {
    botw::abi::call<void>(0x037924b4u, &mTimer[0]);
    ActionBase* child = vcallGetCurrentChild();
    if (child->callVirtual<u32>(0x2cu) != 0u || child->callVirtual<u32>(0x24u) != 0u) {
        botw::GuestLocal<sead::SafeString> turn_key(sead::SafeString::fromGuestAddr(0x1016e1c8u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, turn_key.ptr()) != 0u) {
            if (child->callVirtual<u32>(0x2cu) == 0u)
                aiSetFailed(this);
            else
                aiSetFinished(this);
        } else {
            botw::GuestLocal<sead::SafeString> look_key(
                sead::SafeString::fromGuestAddr(0x1016e1d0u));
            if (botw::abi::call<u32>(kAiIsCurrentChild, this, look_key.ptr()) != 0u) {
                callVirtual<void>(0x11cu);
                return;
            }
        }
    }

    if (*reinterpret_cast<const u8*>(rawPtr(mCheckOnce_s)) == 0u) {
        botw::GuestLocal<sead::SafeString> turn_key(sead::SafeString::fromGuestAddr(0x1016e1c8u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, turn_key.ptr()) != 0u) {
            u32 changeable = 0u;
            if (callVirtual<u32>(0x12cu) == 0u) {
                if (mTimerStarted == 0u) {
                    mTimerStarted = 1u;
                    const u32 r = botw::abi::call<u32>(0x030c499cu, globalRandom());
                    const s32 ticks = static_cast<s32>((static_cast<u64>(r) * 3u) >> 32) + 4;
                    const f32 timer_val = static_cast<f32>(ticks);
                    mTimer[0] = timer_val;
                    mTimer[1] = timer_val;
                    fieldAt<be<u32>>(this, 0x34u) =
                        static_cast<u32>(botw::global_at<be<u32>, 0x1016e1c0u>());
                    changeable = child->callVirtual<u32>(0x34u);
                } else {
                    botw::abi::call<void>(0x037924b4u, &mTimer[0]);
                    changeable = child->callVirtual<u32>(0x34u);
                }
            } else {
                mTimerStarted = 0u;
                changeable = child->callVirtual<u32>(0x34u);
            }
            if (changeable != 0u && mTimerStarted != 0u &&
                !(static_cast<f32>(mTimer[0]) > botw::global_at<be<f32>, 0x1016e1c4u>())) {
                callVirtual<void>(0x124u);
                return;
            }
        }
    }

    void* target_pos = callVirtual<void*>(0x114u);
    botw::GuestLocal<sead::SafeString> var_name(sead::SafeString::fromGuestAddr(0x1016e1d8u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter{};
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = 0x0295eed0u;
    child->setDynamicParamImpl<0x0295f208u>(target_pos, var_name.ptr(), setter.ptr());
}

bool ViewMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e15cu, 0x1048e158u, 0x1016e1a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016e190u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016e180u>>(type);
}

bool ViewMove::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

void ViewMove::loadParams_() {
    getStaticParam(&mTurnStartAngle_s, "TurnStartAngle");
    getStaticParam(&mCheckOnce_s, "CheckOnce");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0295e7cc, &ViewMove::loadParams_);
BOTW_EXPORT(0x0295e350, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0295e420, &ViewMove::calc_);
BOTW_EXPORT(0x0295f354, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0295f390, &aiPostLeave);
BOTW_EXPORT(0x0295f39c, &ViewMove::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0295f500, &ViewMove::isFailed);

} // namespace uking::ai
