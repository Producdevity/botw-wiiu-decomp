// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class EventBgmStartAndKeepAction : public act::ai::ActionBase {
  public:
    static EventBgmStartAndKeepAction* construct(EventBgmStartAndKeepAction* self,
                                                 const void* param);
    static void destroy(EventBgmStartAndKeepAction* self, s32 flags);
    void enter_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const void* type_info) const;

    sead::SafeString mBgmName;
    u8 mStarted;
    BOTW_PAD(0x19, 0x03);
};
BOTW_CHECK_SIZE(EventBgmStartAndKeepAction, 0x1c);
BOTW_CHECK_OFFSET(EventBgmStartAndKeepAction, mBgmName, 0x10);
BOTW_CHECK_OFFSET(EventBgmStartAndKeepAction, mStarted, 0x18);

EventBgmStartAndKeepAction* EventBgmStartAndKeepAction::construct(EventBgmStartAndKeepAction* self,
                                                                  const void* param) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<EventBgmStartAndKeepAction*>(0x0308e578u, 0x1cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, param);
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(self) + 0x0c) = 0x102d1978u;
    self->mBgmName = sead::SafeString::fromGuestAddr(0x10263a00u);
    self->mStarted = 0;
    return self;
#else
    (void)param;
    return self;
#endif
}

void EventBgmStartAndKeepAction::destroy(EventBgmStartAndKeepAction* self, s32 flags) {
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

void EventBgmStartAndKeepAction::enter_() {
#if BOTW_GUEST_LAYOUT
    void* mgr = botw::abi::call<void*>(0x0351958cu);
    botw::abi::call<void>(0x03527644u, mgr, &mBgmName);
    mStarted = 0;
#endif
}

void EventBgmStartAndKeepAction::loadParams_() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102d1968u));
    const auto* default_val = botw::abi::call<const sead::SafeString*>(kGetDefaultString);
    botw::GuestLocal<act::ai::GhsPmf> pmf;
    pmf->delta = 0;
    pmf->index = -1;
    pmf->fn_or_vptr_off = act::ai::ParamPack::kGetString;
    getDynamicParamImpl<0x035015a4u, true>(&mBgmName, key.ptr(), pmf.ptr(), default_val);
#endif
}

bool EventBgmStartAndKeepAction::checkDerivedRuntimeTypeInfo(const void* type_info) const {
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
    if (check_rtti(0x1048fd58u, 0x1049400cu, 0x102d1948u))
        return true;
    if (check_rtti(0x10485ed4u, 0x10486d3cu, 0x102d1938u))
        return true;
    return check_rtti(0x10485ed0u, 0x10486d38u, 0x102d1928u);
#else
    (void)type_info;
    return false;
#endif
}

BOTW_EXPORT(0x03501084, &EventBgmStartAndKeepAction::construct);
BOTW_EXPORT(0x03501120, &EventBgmStartAndKeepAction::destroy);
BOTW_EXPORT(0x0350117c, &EventBgmStartAndKeepAction::enter_);
BOTW_EXPORT(0x0350135c, &EventBgmStartAndKeepAction::loadParams_);
BOTW_EXPORT(0x0350175c, &EventBgmStartAndKeepAction::checkDerivedRuntimeTypeInfo);

} // namespace ksys::snd
