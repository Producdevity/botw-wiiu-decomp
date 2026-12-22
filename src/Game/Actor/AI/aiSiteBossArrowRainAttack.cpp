#include "Game/Actor/AI/aiSiteBossArrowRainAttack.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool SiteBossArrowRainAttack::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028c3348u, this, heap);
}

void SiteBossArrowRainAttack::calc_() {
    botw::abi::call<void>(0x028c3bacu, this);
    botw::GuestLocal<sead::SafeString> child_name(sead::SafeString::fromGuestAddr(0x1015472cu));
    if (botw::abi::call<u32>(0x037b82e8u, this, child_name.ptr()) == 0u) {
        return;
    }

    botw::abi::call<void>(0x037924b4u, reinterpret_cast<u8*>(this) + 0x394u);
    const f32 timer = static_cast<f32>(fieldAt<be<f32>>(this, 0x394u));
    const f32 threshold = static_cast<f32>(botw::global_at<const be<f32>, 0x10154728u>());
    if (timer > threshold || fieldAt<u8>(this, 0x390u) != 0u) {
        return;
    }

    if (static_cast<s32>(botw::global_at<be<s32>, 0x10487aa4u>()) == 0) {
        botw::global_at<be<s32>, 0x10487aa4u>() = 1;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x101546ecu;
    }

    u8* actor = reinterpret_cast<u8*>(rawPtr(mActor));
    if (actor &&
        virtualCall<u32>(actor, 0xe8u, 0u, botw::global_ptr_at<be<u32>, 0x10487aa0u>()) != 0u) {
        if ((actor + 0xf04u) != nullptr) {
            for (s32 i = 0; i < 20; ++i) {
                botw::abi::call<void>(0x02a1e218u, actor + 0xf04u, 0u, i);
            }
            fieldAt<u8>(this, 0x390u) = 1u;
        }
    }
}

void SiteBossArrowRainAttack::loadParams_() { botw::abi::call<void>(0x028c3c90u, this); }

BOTW_EXPORT(0x028a9a40, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028c32d4u>);
BOTW_EXPORT(0x028a9a94, &SiteBossArrowRainAttack::init_);
BOTW_EXPORT(0x028a9ae8, &SiteBossArrowRainAttack::calc_);
BOTW_EXPORT(0x028aa18c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028aa1c8, &aiPostLeave);

BOTW_EXPORT(0x028a9c5c, &SiteBossArrowRainAttack::loadParams_);

} // namespace uking::ai
