// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCapturedActFreeze.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct FreezeSub98View {
    BOTW_PAD(0x00, 0x18);
    be<s32> mCount18{};
};
BOTW_CHECK_OFFSET(FreezeSub98View, mCount18, 0x18);

struct FreezeSub394View {
    BOTW_PAD(0x00, 0x94);
    be<s32> mCount94{};
    gptr<FreezeSub98View> mSub98{};
};
BOTW_CHECK_OFFSET(FreezeSub394View, mCount94, 0x94);
BOTW_CHECK_OFFSET(FreezeSub394View, mSub98, 0x98);

struct FreezeActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<FreezeSub394View> mSub394{};
};
BOTW_CHECK_OFFSET(FreezeActorView, mSub394, 0x394);

} // namespace

bool CapturedActFreeze::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487b48u, 0x10487b4cu, 0x100290d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487b40u, 0x10487b44u, 0x100290c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100290b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100290a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10029090u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10029080u>>(type);
}

bool CapturedActFreeze::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02231b00u, this, heap);
}

void CapturedActFreeze::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02231d20u, this, params);

    const u8 empty_ch = detail::readGlobal<u8>(0x10263a00u);
    const f32 f31 = detail::readGlobal<f32>(0x100290e4u);
    if (static_cast<u8>(mASKeyName_s.cstr()[0]) != empty_ch) {
        detail::vcallAt<void>(&mASKeyName_s, 0x04, 0x1c);
        botw::abi::call<void>(0x037946f0u, this, mASKeyName_s.cstr(), 1, 0, 0, f31);
    }

    const f32 rate = detail::readGlobal<f32>(0x100290e8u);
    s32 idx = 0;
    for (;;) {
        auto* actor = reinterpret_cast<FreezeActorView*>(detail::ptrOf(mActor));
        auto* sub394 = detail::ptrOf(actor->mSub394);
        if (static_cast<s32>(sub394->mCount94) > 0) {
            if (idx >= static_cast<s32>(detail::ptrOf(sub394->mSub98)->mCount18)) {
                break;
            }
        } else if (idx >= 0) {
            break;
        }
        botw::GuestLocal<sead::SafeString> key;
        *key.ptr() = *detail::globalPtr<sead::SafeString>(0x10029078u);
        botw::abi::call<void>(0x0370e720u, sub394, 0, idx, key.ptr(), rate);
        ++idx;
    }

    const f32 delay = static_cast<f32>(*detail::ptrOf(mPauseDelayFrames_s));
    const f32 zero = detail::readGlobal<f32>(0x100290e0u);
    if (delay < zero) {
        mField54 = zero;
        mDelayTimer = rate;
        mDelayInit = rate;
    } else {
        mField54 = f31;
        mDelayInit = delay;
        mDelayTimer = delay;
    }
}

void CapturedActFreeze::calc_() {
    botw::abi::call<void>(0x037924b4u, &mDelayTimer);
    if (!(static_cast<f32>(mDelayTimer) > detail::readGlobal<f32>(0x100290ecu))) {
        const f32 rate = detail::readGlobal<f32>(0x100290e0u);
        s32 idx = 0;
        for (;;) {
            auto* actor = reinterpret_cast<FreezeActorView*>(detail::ptrOf(mActor));
            auto* sub394 = detail::ptrOf(actor->mSub394);
            if (static_cast<s32>(sub394->mCount94) > 0) {
                if (idx >= static_cast<s32>(detail::ptrOf(sub394->mSub98)->mCount18)) {
                    break;
                }
            } else if (idx >= 0) {
                break;
            }
            botw::GuestLocal<sead::SafeString> key;
            *key.ptr() = *detail::globalPtr<sead::SafeString>(0x10029078u);
            botw::abi::call<void>(0x0370e720u, sub394, 0, idx, key.ptr(), rate);
            ++idx;
        }
        const f32 reset_val = detail::readGlobal<f32>(0x100290e8u);
        mField54 = rate;
        mDelayInit = reset_val;
        mDelayTimer = reset_val;
    }
    botw::abi::call<void>(0x02232060u, this);
}

void CapturedActFreeze::loadParams_() {
    botw::abi::call<void>(0x02232514u, this);
    getStaticParam(&mPauseDelayFrames_s, "PauseDelayFrames");
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

BOTW_EXPORT(0x02132278, &CapturedActFreeze::loadParams_);
BOTW_EXPORT(0x02131f4c, &CapturedActFreeze::init_);
BOTW_EXPORT(0x02131f50, &CapturedActFreeze::enter_);
BOTW_EXPORT(0x021320b8, &CapturedActFreeze::calc_);
BOTW_EXPORT(0x02131ef8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022319d8u>);
BOTW_EXPORT(0x021323d4, &CapturedActFreeze::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
