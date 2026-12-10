// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

struct EnvSeInsectHandle {
    be<u32> mEvent;
    be<u32> mEventId;
};
BOTW_CHECK_SIZE(EnvSeInsectHandle, 0x08);

class EnvSeEmitPointInsectPlayAction : public act::ai::ActionBase {
  public:
    static constexpr u32 kHeapAlloc = 0x0308e5a0u;
    static constexpr u32 kOSGetTime = 0x040050a8u;

    bool init_(void* heap);
    void enter_();
    bool checkDerivedRuntimeTypeInfo(const void* type_info) const;

    be<s32> mState;
    be<f32> mTimer;
    be<u32> mField18;
    gptr<EnvSeInsectHandle> mHandle;
    be<u64> mStartTick;
    u8 mFlag28;
    BOTW_PAD(0x29, 0x03);
};
BOTW_CHECK_OFFSET(EnvSeEmitPointInsectPlayAction, mState, 0x10);
BOTW_CHECK_OFFSET(EnvSeEmitPointInsectPlayAction, mTimer, 0x14);
BOTW_CHECK_OFFSET(EnvSeEmitPointInsectPlayAction, mHandle, 0x1c);
BOTW_CHECK_OFFSET(EnvSeEmitPointInsectPlayAction, mStartTick, 0x20);
BOTW_CHECK_OFFSET(EnvSeEmitPointInsectPlayAction, mFlag28, 0x28);

bool EnvSeEmitPointInsectPlayAction::init_(void* heap) {
#if BOTW_GUEST_LAYOUT
    auto* handle = botw::abi::call<EnvSeInsectHandle*>(kHeapAlloc, 8, heap, 4);
    if (handle) {
        handle->mEventId = 0u;
        handle->mEvent = 0u;
    }
    mHandle = handle;
    return true;
#else
    (void)heap;
    return true;
#endif
}

void EnvSeEmitPointInsectPlayAction::enter_() {
#if BOTW_GUEST_LAYOUT
    mState = -1;
    mField18 = 0u;
    mTimer = -1.0f;
    const u64 tick = botw::abi::call<u64>(kOSGetTime);
    mFlag28 = 0;
    mStartTick = tick;
#endif
}

bool EnvSeEmitPointInsectPlayAction::checkDerivedRuntimeTypeInfo(const void* type_info) const {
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
    if (check_rtti(0x1048fd38u, 0x10493fecu, 0x102d14bcu))
        return true;
    if (check_rtti(0x10485ed4u, 0x10486d3cu, 0x102d14acu))
        return true;
    return check_rtti(0x10485ed0u, 0x10486d38u, 0x102d149cu);
#else
    (void)type_info;
    return false;
#endif
}

BOTW_EXPORT(0x034ff800, &EnvSeEmitPointInsectPlayAction::init_);
BOTW_EXPORT(0x034ff850, &EnvSeEmitPointInsectPlayAction::enter_);
BOTW_EXPORT(0x035001d8, &EnvSeEmitPointInsectPlayAction::checkDerivedRuntimeTypeInfo);

} // namespace ksys::snd
