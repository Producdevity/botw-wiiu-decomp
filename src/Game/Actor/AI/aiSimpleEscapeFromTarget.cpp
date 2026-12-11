#include "Game/Actor/AI/aiSimpleEscapeFromTarget.h"
#include "botw/globals.h"

namespace uking::ai {

namespace {

void* globalRandom() { return static_cast<void*>(botw::global_at<gptr<void>, 0x1046c948u>()); }

u32 getRandomU32Range(u32 max) {
    const u32 r = botw::abi::call<u32>(0x030c499cu, globalRandom());
    return static_cast<u32>((static_cast<u64>(r) * static_cast<u64>(max)) >> 32);
}

} // namespace

void SimpleEscapeFromTarget::calc_() {
    auto* child = vcallSelf<ksys::act::ai::ActionBase*, 0xd4u>(this);
    if (child == nullptr) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }

    if (botw::abi::call<s32>(0x028a3188u, this) != 0) {
        botw::abi::call<void>(0x0379241cu, &mTimer, -1.0f);
    } else {
        const u32 minF = static_cast<u32>(static_cast<s32>(mMinFrames));
        const u32 maxF = static_cast<u32>(static_cast<s32>(mMaxFrames));
        if (minF == maxF) {
            mTimer = static_cast<f32>(static_cast<s32>(minF));
        } else {
            const u32 picked = getRandomU32Range(maxF - minF) + minF;
            mTimer = static_cast<f32>(static_cast<s32>(picked));
        }
    }

    if (vcallSelf<s32, 0x2cu>(child) != 0 || vcallSelf<s32, 0x24u>(child) != 0) {
        if (botw::abi::call<s32>(0x028a3188u, this) == 0) {
            botw::abi::call<void>(0x030ea2e0u, this);
            return;
        }
        const s32 finished = vcallSelf<s32, 0x2cu>(child);
        vcallSelf<void, 0x11cu>(this, finished);
        vcallSelf<void, 0x12cu>(this);
        return;
    }

    if (vcallSelf<s32, 0x34u>(child) != 0 && !(static_cast<f32>(mTimer) > 0.0f)) {
        vcallSelf<void, 0x11cu>(this, 1);
        return;
    }
    vcallSelf<void, 0x12cu>(this);
}

bool SimpleEscapeFromTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b414u, 0x1048b410u, 0x1015376cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015375cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015374cu>>(type);
}

void SimpleEscapeFromTarget::loadParams_() {
    getStaticParam(&mKeepTime_s, "KeepTime");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSpaceDist_s, "SpaceDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x028a2d28, (&constructAiZero<SimpleEscapeFromTarget, kAiCtor, 0x101537f8u>));
BOTW_EXPORT(0x028a2de4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028a31c4, &SimpleEscapeFromTarget::calc_);
BOTW_EXPORT(0x028a340c, &SimpleEscapeFromTarget::loadParams_);
BOTW_EXPORT(0x028a3f08, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028a3f44, &aiPostLeave);
BOTW_EXPORT(0x028a3f50, &SimpleEscapeFromTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
