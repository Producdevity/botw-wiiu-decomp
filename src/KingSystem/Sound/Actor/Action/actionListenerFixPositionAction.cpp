// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class ListenerFixPositionAction : public act::ai::ActionBase {
  public:
    static void destroy(ListenerFixPositionAction* self, s32 flags);
    bool init_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const void* type_info) const;

    sead::SafeString mFixType;
};
BOTW_CHECK_OFFSET(ListenerFixPositionAction, mFixType, 0x10);

void ListenerFixPositionAction::destroy(ListenerFixPositionAction* self, s32 flags) {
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

bool ListenerFixPositionAction::init_() { return true; }

bool ListenerFixPositionAction::checkDerivedRuntimeTypeInfo(const void* type_info) const {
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
    if (check_rtti(0x1048fe10u, 0x10494054u, 0x102d2138u))
        return true;
    if (check_rtti(0x10485ed4u, 0x10486d3cu, 0x102d2128u))
        return true;
    return check_rtti(0x10485ed0u, 0x10486d38u, 0x102d2118u);
#else
    (void)type_info;
    return false;
#endif
}

void ListenerFixPositionAction::loadParams_() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102d214cu));
    const auto* default_val = botw::abi::call<const sead::SafeString*>(kGetDefaultString);
    botw::GuestLocal<act::ai::GhsPmf> pmf;
    pmf->delta = 0;
    pmf->index = -1;
    pmf->fn_or_vptr_off = act::ai::ParamPack::kGetString;
    getDynamicParamImpl<0x03503d74u, true>(&mFixType, key.ptr(), pmf.ptr(), default_val);
#endif
}

BOTW_EXPORT(0x03503984, &ListenerFixPositionAction::destroy);
BOTW_EXPORT(0x03503ae4, &ListenerFixPositionAction::init_);
BOTW_EXPORT(0x03503aec, &ListenerFixPositionAction::loadParams_);
BOTW_EXPORT(0x03503f30, &ListenerFixPositionAction::checkDerivedRuntimeTypeInfo);

} // namespace ksys::snd
