// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class PlayerEmitEquipmentNoise : public act::ai::ActionBase {
  public:
    static void destroy(PlayerEmitEquipmentNoise* self, s32 flags);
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
BOTW_EXPORT(0x03504fdc, &PlayerEmitEquipmentNoise::init_);
BOTW_EXPORT(0x03504fe4, &PlayerEmitEquipmentNoise::loadParams_);
BOTW_EXPORT(0x0350551c, &PlayerEmitEquipmentNoise::checkDerivedRuntimeTypeInfo);

} // namespace ksys::snd
