// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class PlayerEmitEquipmentNoise : public act::ai::ActionBase {
  public:
    static constexpr u32 kEmitNoiseType1 = 0x03572bfcu;
    static constexpr u32 kEmitNoiseType2 = 0x03572b88u;
    static constexpr u32 kEmitNoiseDefault = 0x03572c70u;

    static void destroy(PlayerEmitEquipmentNoise* self, s32 flags);
    bool oneShot_();
    bool init_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const void* type_info) const;

    sead::SafeString mNoiseType;
    sead::SafeString mEquipSlot;
};
BOTW_CHECK_OFFSET(PlayerEmitEquipmentNoise, mNoiseType, 0x10);
BOTW_CHECK_OFFSET(PlayerEmitEquipmentNoise, mEquipSlot, 0x18);

void PlayerEmitEquipmentNoise::destroy(PlayerEmitEquipmentNoise* self, s32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x030eb73cu, reinterpret_cast<u8*>(self) + 4, 2);
    if ((flags & 1) != 0)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)self;
    (void)flags;
#endif
}

bool PlayerEmitEquipmentNoise::oneShot_() {
#if BOTW_GUEST_LAYOUT
    const auto matches = [](const sead::SafeString& str, u32 literal_addr) -> bool {
        botw::GuestLocal<sead::SafeString> target(sead::SafeString::fromGuestAddr(literal_addr));
        str.callAssureTermination();
        str.callAssureTermination();
        const u32 lhs_raw = str.mStringTop.raw();
        target->callAssureTermination();
        const u32 rhs_raw = target->mStringTop.raw();
        if (lhs_raw == rhs_raw)
            return true;
        const char* lhs = str.cstr();
        const char* rhs = target->cstr();
        constexpr s32 kMaxLen = 0x80001;
        for (s32 i = 0; i < kMaxLen; ++i) {
            if (lhs[i] != rhs[i])
                return false;
            if (lhs[i] == '\0')
                return true;
        }
        return false;
    };

    botw::GuestLocal<be<s32>> equip_type;
    *equip_type = 1;
    f32 volume = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102d252cu));

    if (matches(mEquipSlot, 0x102d2544u)) {
        volume = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102d2530u));
        *equip_type = 3;
    } else if (matches(mEquipSlot, 0x102d254cu)) {
        volume = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102d2534u));
        *equip_type = 2;
    } else if (matches(mEquipSlot, 0x102d2554u)) {
        volume = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102d2538u));
        *equip_type = 2;
    }

    if (matches(mNoiseType, 0x102d253cu)) {
        void* mgr = botw::guest_to_host<gptr<void>>(0x10470628u)->get();
        botw::abi::call<void>(kEmitNoiseType1, mgr, volume);
        return true;
    }
    if (matches(mNoiseType, 0x102d255cu)) {
        void* mgr = botw::guest_to_host<gptr<void>>(0x10470628u)->get();
        botw::abi::call<void>(kEmitNoiseType2, mgr, volume);
        return true;
    }

    void* mgr = botw::guest_to_host<gptr<void>>(0x10470628u)->get();
    botw::abi::call<void>(kEmitNoiseDefault, mgr, equip_type.ptr());
    return true;
#else
    return true;
#endif
}

bool PlayerEmitEquipmentNoise::init_() { return true; }

bool PlayerEmitEquipmentNoise::checkDerivedRuntimeTypeInfo(const void* type_info) const {
#if BOTW_GUEST_LAYOUT
    const auto check_rtti = [type_info](u32 guard_addr, u32 info_addr, u32 vtbl_addr) -> bool {
        auto* guard = botw::guest_to_host<be<u32>>(guard_addr);
        auto* info = botw::guest_to_host<be<u32>>(info_addr);
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *info = vtbl_addr;
        }
        return botw::host_to_guest(type_info) == info_addr;
    };
    if (check_rtti(0x1048fef4u, 0x10494064u, 0x102d251cu))
        return true;
    if (check_rtti(0x10485ed4u, 0x10486d3cu, 0x102d250cu))
        return true;
    return check_rtti(0x10485ed0u, 0x10486d38u, 0x102d24fcu);
#else
    (void)type_info;
    return false;
#endif
}

void PlayerEmitEquipmentNoise::loadParams_() {
#if BOTW_GUEST_LAYOUT
    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102d256cu));
        const auto* default_val = botw::abi::call<const sead::SafeString*>(kGetDefaultString);
        botw::GuestLocal<act::ai::GhsPmf> pmf;
        pmf->delta = 0;
        pmf->index = -1;
        pmf->fn_or_vptr_off = act::ai::ParamPack::kGetString;
        getDynamicParamImpl<0x03505360u, true>(&mNoiseType, key.ptr(), pmf.ptr(), default_val);
    }
    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102d2564u));
        const auto* default_val = botw::abi::call<const sead::SafeString*>(kGetDefaultString);
        botw::GuestLocal<act::ai::GhsPmf> pmf;
        pmf->delta = 0;
        pmf->index = -1;
        pmf->fn_or_vptr_off = act::ai::ParamPack::kGetString;
        getDynamicParamImpl<0x03505360u, true>(&mEquipSlot, key.ptr(), pmf.ptr(), default_val);
    }
#endif
}

BOTW_EXPORT(0x03504bcc, &PlayerEmitEquipmentNoise::destroy);
BOTW_EXPORT(0x03504c20, &PlayerEmitEquipmentNoise::oneShot_);
BOTW_EXPORT(0x03504fdc, &PlayerEmitEquipmentNoise::init_);
BOTW_EXPORT(0x03504fe4, &PlayerEmitEquipmentNoise::loadParams_);
BOTW_EXPORT(0x0350551c, &PlayerEmitEquipmentNoise::checkDerivedRuntimeTypeInfo);

} // namespace ksys::snd
