#include "Game/Actor/AI/aiTargetPosLostCheck.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct MemberFnPtr {
    be<s16> delta;
    be<s16> index;
    be<u32> fn;
};
BOTW_CHECK_SIZE(MemberFnPtr, 0x8);

} // namespace

void TargetPosLostCheck::calc_() {
    const f32 v_min = *rawPtr(mLostVMin_s);
    const f32 v_max = *rawPtr(mLostVMax_s);
    const f32 range = *rawPtr(mLostRange_s);
    if (botw::abi::call<u32>(0x02b69a40u, rawPtr(mActor), range, v_min, v_max) != 0u) {
        botw::abi::call<void>(0x0379241cu, &mLostTimerCur, -1.0f);
    } else {
        const s32 lo = mLostTimerMin;
        const s32 hi = mLostTimerMax;
        if (lo == hi)
            mLostTimerCur = static_cast<f32>(lo);
        else
            mLostTimerCur = static_cast<f32>(
                static_cast<s32>(randomU32(globalRandom(), static_cast<u32>(hi - lo))) + lo);
    }

    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0Cu, 25u);
    if (virtualCall<u32>(child, 0x0Cu, 5u) != 0u) {
        if (static_cast<f32>(mLostTimerCur) <= 0.0f)
            aiSetFailed(this);
    }

    auto* target_pos = rawPtr(mTargetPos_d);
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x101688bcu>("TargetPos"));
    while (child != nullptr) {
        if ((child->mFlags.getDirect() & 0x80u) != 0u) {
            const s32 count = virtualCall<s32>(child, 0x0Cu, 23u);
            for (s32 i = 0; i < count; ++i) {
                auto* sub = virtualCall<ksys::act::ai::ActionBase*>(child, 0x0Cu, 29u, i);
                botw::GuestLocal<MemberFnPtr> fn_ptr;
                fn_ptr->delta = 0;
                fn_ptr->index = -1;
                fn_ptr->fn = 0x0292cf0cu;
                botw::abi::call<void>(0x0292d244u, sub, target_pos, key.ptr(), fn_ptr.ptr());
            }
            return;
        }
        botw::abi::call<void>(0x0292cf0cu, &child->mParams, target_pos, key.ptr());
        if ((child->mFlags.getDirect() & 0x10u) == 0u)
            return;
        child = virtualCall<ksys::act::ai::ActionBase*>(child, 0x0Cu, 25u);
    }
}

bool TargetPosLostCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048df5cu, 0x1048df60u, 0x10168878u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10168868u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10168858u>>(type);
}

bool TargetPosLostCheck::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool TargetPosLostCheck::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetPosLostCheck::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

void TargetPosLostCheck::loadParams_() {
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getStaticParam(&mLostRange_s, "LostRange");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0292ca18, &TargetPosLostCheck::calc_);
BOTW_EXPORT(0x0292cc90, &TargetPosLostCheck::loadParams_);
BOTW_EXPORT(0x0292c744, (&constructAiZero<TargetPosLostCheck, kAiCtor, 0x1016890cu>));
BOTW_EXPORT(0x0292c804, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0292d390, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0292d3cc, &aiPostLeave);
BOTW_EXPORT(0x0292d3d8, &TargetPosLostCheck::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0292d494, &TargetPosLostCheck::isChangeable);
BOTW_EXPORT(0x0292d4d0, &TargetPosLostCheck::isFinished);

BOTW_EXPORT(0x0292d50c, &TargetPosLostCheck::isFailed);

} // namespace uking::ai
