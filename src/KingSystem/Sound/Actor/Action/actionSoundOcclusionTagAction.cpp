// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class SoundOcclusionTagAction {
  public:
    static constexpr u32 kGetMapUnitParamString = 0x030e9be0u;

    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const void* type_info) const;

    BOTW_PAD(0x00, 0x24);
    sead::SafeString mTagName;
};
BOTW_CHECK_OFFSET(SoundOcclusionTagAction, mTagName, 0x24);

void SoundOcclusionTagAction::loadParams_() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102d34fcu));
    botw::abi::call<void>(kGetMapUnitParamString, this, &mTagName, key.ptr());
#endif
}

bool SoundOcclusionTagAction::checkDerivedRuntimeTypeInfo(const void* type_info) const {
#if BOTW_GUEST_LAYOUT
    auto check_rtti = [type_info](u32 guard_addr, u32 info_addr, u32 vtable_addr) {
        auto* guard = botw::guest_to_host<be<u32>>(guard_addr);
        if (*guard == 0) {
            *guard = 1;
            *botw::guest_to_host<be<u32>>(info_addr) = vtable_addr;
        }
        return botw::host_to_guest(type_info) == info_addr;
    };
    if (check_rtti(0x10490118u, 0x10494098u, 0x102d34b4u))
        return true;
    if (check_rtti(0x10486d78u, 0x10486e2cu, 0x102d34a4u))
        return true;
    if (check_rtti(0x10485ed4u, 0x10486d3cu, 0x102d3494u))
        return true;
    return check_rtti(0x10485ed0u, 0x10486d38u, 0x102d3484u);
#else
    (void)type_info;
    return false;
#endif
}

BOTW_EXPORT(0x0350b168, &SoundOcclusionTagAction::loadParams_);
BOTW_EXPORT(0x0350b2d0, &SoundOcclusionTagAction::checkDerivedRuntimeTypeInfo);

} // namespace ksys::snd
