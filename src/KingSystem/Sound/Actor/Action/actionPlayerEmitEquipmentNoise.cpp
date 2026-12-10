// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class PlayerEmitEquipmentNoise : public act::ai::ActionBase {
  public:
    void loadParams_();

    sead::SafeString mNoiseType;
    sead::SafeString mEquipSlot;
};
BOTW_CHECK_OFFSET(PlayerEmitEquipmentNoise, mNoiseType, 0x10);
BOTW_CHECK_OFFSET(PlayerEmitEquipmentNoise, mEquipSlot, 0x18);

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

BOTW_EXPORT(0x03504fe4, &PlayerEmitEquipmentNoise::loadParams_);

} // namespace ksys::snd
