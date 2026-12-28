#include "Game/Actor/AI/aiSwitchElectric.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void SwitchElectric::calc_() {
    auto* child = vcallGetCurrentChild();
    void* sub_comp = virtualCall<void*>(rawPtr(mActor), 0xe8u, 96u);
    if (!aiIsChildChangeable(child) && !aiIsChildFinished(child) && !aiIsChildFailed(child))
        return;

    void* world_mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c258u>());
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
#if BOTW_GUEST_LAYOUT
    const u32 slot = static_cast<u32>(*botw::guest_to_host<be<u32>>(0x1054aba0u + (core_id << 2)));
#else
    const u32 slot =
        (core_id < 3u) ? static_cast<u32>(botw::global_at<be<u32>[3], 0x1054aba0u>()[core_id]) : 0u;
#endif
    const u32 offset = 0xc0u + (slot < 3u ? slot * 4u : 0u);
    void* frame_ptr = rawPtr(fieldAt<gptr<void>>(world_mgr, offset));
    const f32 dt = static_cast<f32>(fieldAt<be<f32>>(frame_ptr, 0u));

    const f32 p20 = static_cast<f32>(*rawPtr(fieldAt<gptr<be<f32>>>(this, 0x20u)));
    const f32 p24 = static_cast<f32>(*rawPtr(fieldAt<gptr<be<f32>>>(this, 0x24u)));
    const f32 val = botw::abi::call<f32>(0x03199260u, sub_comp, p20, p24, dt);

    botw::GuestLocal<sead::SafeString> on_key(sead::SafeString::fromGuestAddr(0x10162f18u));
    const s32 is_on = botw::abi::call<s32>(0x037b82e8u, this, on_key.ptr());
    const f32 thresh = static_cast<f32>(botw::global_at<be<f32>, 0x10162f14u>());
    if (is_on == 0 && !(val < thresh)) {
        botw::abi::call<void>(0x0291376cu, this);
        return;
    }

    botw::GuestLocal<sead::SafeString> off_key(sead::SafeString::fromGuestAddr(0x10162f20u));
    const s32 is_off = botw::abi::call<s32>(0x037b82e8u, this, off_key.ptr());
    if (is_off == 0 && val < thresh) {
        botw::abi::call<void>(0x02913758u, this);
    }
}

bool SwitchElectric::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd84u, 0x1048dd88u, 0x10162ef4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10162ee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10162ed4u>>(type);
}

BOTW_EXPORT(0x029136e0, (&constructAiZero<SwitchElectric, kAiCtor, 0x10162f40u>));
BOTW_EXPORT(0x0291377c, &SwitchElectric::calc_);
BOTW_EXPORT(0x02913a84, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02913ac0, &aiPostLeave);
BOTW_EXPORT(0x02913acc, &SwitchElectric::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02913b88, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
