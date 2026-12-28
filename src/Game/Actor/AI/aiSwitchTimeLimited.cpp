#include "Game/Actor/AI/aiSwitchTimeLimited.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void SwitchTimeLimited::calc_() {
    void* actor = rawPtr(mActor);
    const s32 state = botw::abi::call<s32>(0x0339a0d0u, actor);

    botw::GuestLocal<sead::SafeString> key_on(sead::SafeString::fromGuestAddr(0x10163a7cu));
    if (botw::abi::call<u32>(0x037b82e8u, this, key_on.ptr()) != 0u) {
        if (state != 0)
            botw::abi::call<void>(0x02915a6cu, this);
        return;
    }

    botw::GuestLocal<sead::SafeString> key_off(sead::SafeString::fromGuestAddr(0x10163a84u));
    if (botw::abi::call<u32>(0x037b82e8u, this, key_off.ptr()) != 0u) {
        if (state != 0) {
            fieldAt<be<f32>>(this, 0x24u) =
                static_cast<f32>(botw::global_at<be<f32>, 0x10163a68u>());
            return;
        }
        virtualCall<void>(actor, 0xe8u, 106u);
        void* world_mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c258u>());
        const u32 core_id = botw::abi::call<u32>(0x04005070u);
#if BOTW_GUEST_LAYOUT
        const u32 slot =
            static_cast<u32>(*botw::guest_to_host<be<u32>>(0x1054aba0u + (core_id << 2)));
#else
        const u32 slot = (core_id < 3u)
                             ? static_cast<u32>(botw::global_at<be<u32>[3], 0x1054aba0u>()[core_id])
                             : 0u;
#endif
        const u32 delta_off = 0xc0u + (slot < 3u ? slot * 4u : 0u);
        const f32 time_limit =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(this, 0x20u)), 0u));
        const f32 world_delta = static_cast<f32>(
            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(world_mgr, delta_off)), 0u));
        if (botw::abi::call<u32>(0x02034490u, reinterpret_cast<u8*>(this) + 0x24u, time_limit,
                                 world_delta) != 0u) {
            botw::abi::call<void>(0x02915a4cu, this);
        }
    }
}

bool SwitchTimeLimited::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ddbcu, 0x1048ddc0u, 0x10163a58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10163a48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10163a38u>>(type);
}

BOTW_EXPORT(0x029159f0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02915a88, &SwitchTimeLimited::calc_);
BOTW_EXPORT(0x02915cd0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02915d0c, &aiPostLeave);
BOTW_EXPORT(0x02915d18, &SwitchTimeLimited::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
