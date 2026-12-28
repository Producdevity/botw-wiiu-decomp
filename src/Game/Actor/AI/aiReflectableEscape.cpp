// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiReflectableEscape.h"

#include <cstring>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void ReflectableEscape::loadParams_() {
    getStaticParam(&mEscapeDist_s, "EscapeDist");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mEscapeTimer_s, "EscapeTimer");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool ReflectableEscape::init_(sead::Heap* heap) { return true; }

void ReflectableEscape::calc_() {
    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    const f32 c_zero = static_cast<f32>(botw::global_at<be<f32>, 0x10146f10u>());

    bool timer_active = false;
    if (static_cast<f32>(mEscapeTimer) > c_zero) {
        const void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047be88u>());
        if (fieldAt<be<s32>>(mgr, 0x530u) == 1 && fieldAt<be<s32>>(mgr, 0x638u) == 1 &&
            fieldAt<be<s32>>(mgr, 0x63cu) == 1) {
            timer_active = true;
        } else {
            botw::abi::call<void>(0x037924b4u, &mEscapeTimer);
            timer_active = static_cast<f32>(mEscapeTimer) > c_zero;
        }
    }

    if (!timer_active) {
        if (aiIsChildFinished(child) || aiIsChildFailed(child) || aiIsChildChangeable(child))
            setFinished();
        return;
    }

    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        botw::GuestLocal<sead::SafeString> primary_key(
            sead::SafeString::fromGuestAddr(0x10146f18u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, primary_key.ptr()) != 0u) {
            botw::abi::call<void>(0x028561d8u, this, &mEscapePos);
            return;
        }
        if (aiIsChildFinished(child)) {
            botw::GuestLocal<sead::Vector3f> local_pos;
            std::memcpy(local_pos.ptr(), &mEscapePos, sizeof(sead::Vector3f));
            const be<u32> init_val = botw::global_at<be<u32>, 0x10146ed4u>();
            botw::GuestLocal<sead::Vector3f> out_pos;
            fieldAt<be<u32>>(out_pos.ptr(), 0x0u) = init_val;
            fieldAt<be<u32>>(out_pos.ptr(), 0x4u) = init_val;
            fieldAt<be<u32>>(out_pos.ptr(), 0x8u) = init_val;
            if (botw::abi::call<u32>(0x02b66eecu, rawPtr(mActor), &mEscapePos, out_pos.ptr(), -1) ==
                0u) {
                std::memcpy(local_pos.ptr(), out_pos.ptr(), sizeof(sead::Vector3f));
            }
            botw::abi::call<void>(0x02855fd8u, this, &mEscapePos, local_pos.ptr(),
                                  static_cast<f32>(*mEscapeDist_s));
            botw::abi::call<void>(0x028562f0u, this, &mEscapePos);
            return;
        }
    } else {
        if (!aiIsChildChangeable(child))
            return;
        botw::GuestLocal<sead::SafeString> secondary_key(
            sead::SafeString::fromGuestAddr(0x10146f20u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, secondary_key.ptr()) == 0u)
            return;
        if (botw::abi::call<u32>(0x028563a4u, this) != 0u &&
            botw::abi::call<u32>(0x02856420u, this) != 0u) {
            botw::abi::call<void>(0x02855fd8u, this, &mEscapePos, rawPtr(mTargetPos_d),
                                  static_cast<f32>(*mEscapeDist_s));
            botw::abi::call<void>(0x028562f0u, this, &mEscapePos);
            return;
        }
    }

    if (botw::abi::call<u32>(0x02856788u, this) != 0u) {
        botw::abi::call<void>(0x02855fd8u, this, &mEscapePos, rawPtr(mTargetPos_d),
                              static_cast<f32>(*mEscapeDist_s));
        botw::abi::call<void>(0x028561d8u, this, &mEscapePos);
    }
}

void ReflectableEscape::leave_() {}

bool ReflectableEscape::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d6e4u, 0x1048d6e0u, 0x10146ec4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10146eb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10146ea4u>>(type);
}

BOTW_EXPORT(0x02856d70, &ReflectableEscape::loadParams_);

BOTW_EXPORT(0x02855f7c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02855fd0, &ReflectableEscape::init_);
BOTW_EXPORT(0x028569f0, &ReflectableEscape::calc_);
BOTW_EXPORT(0x02856d6c, &ReflectableEscape::leave_);
BOTW_EXPORT(0x0285731c, &ReflectableEscape::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
