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
    static constexpr u32 kOperatorNew = 0x0308e578u;
    static constexpr u32 kOperatorDelete = 0x0308e6d0u;
    static constexpr u32 kHeapAlloc = 0x0308e5a0u;
    static constexpr u32 kActionBaseCtor = 0x0379468cu;
    static constexpr u32 kActionBaseDtor = 0x030eb73cu;
    static constexpr u32 kOSGetTime = 0x040050a8u;
    static constexpr u32 kXLinkUserInstanceLog1 = 0x03b9f470u;
    static constexpr u32 kXLinkUserInstanceLog2 = 0x03ba12a8u;
    static constexpr u32 kXLinkEventFade = 0x03b95ad8u;

    static EnvSeEmitPointInsectPlayAction* construct(EnvSeEmitPointInsectPlayAction* self,
                                                     const void* param);
    static void destroy(EnvSeEmitPointInsectPlayAction* self, s32 flags);
    bool init_(void* heap);
    void enter_();
    void leave_();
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

EnvSeEmitPointInsectPlayAction*
EnvSeEmitPointInsectPlayAction::construct(EnvSeEmitPointInsectPlayAction* self, const void* param) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<EnvSeEmitPointInsectPlayAction*>(kOperatorNew, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kActionBaseCtor, self, param);
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(self) + 0x0c) = 0x102d1550u;
    self->mState = -1;
    self->mTimer = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102d1504u));
    self->mField18 = 0u;
    self->mHandle = nullptr;
    self->mStartTick = botw::abi::call<u64>(kOSGetTime);
    self->mFlag28 = 0;
    return self;
#else
    (void)param;
    return self;
#endif
}

void EnvSeEmitPointInsectPlayAction::destroy(EnvSeEmitPointInsectPlayAction* self, s32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(self) + 0x0c) = 0x102d1550u;
    if (EnvSeInsectHandle* h = self->mHandle.get()) {
        if (auto* ev = botw::guest_to_host<u8>(static_cast<u32>(h->mEvent))) {
            if (static_cast<u32>(*reinterpret_cast<const be<u32>*>(ev + 0x0c)) ==
                static_cast<u32>(h->mEventId)) {
                void* user_inst = reinterpret_cast<gptr<void>*>(ev + 0x10)->get();
                auto* key_holder = reinterpret_cast<gptr<const u8>*>(ev + 0x14)->get();
                const char* key_name = reinterpret_cast<const gptr<const char>*>(key_holder)->get();
                botw::abi::call<void>(kXLinkUserInstanceLog1, user_inst,
                                      botw::guest_to_host<const char>(0x102d14ecu), key_name);
                auto* ev2 = botw::guest_to_host<u8>(static_cast<u32>(h->mEvent));
                auto* key_holder2 = reinterpret_cast<gptr<const u8>*>(ev2 + 0x14)->get();
                const char* key_name2 =
                    reinterpret_cast<const gptr<const char>*>(key_holder2)->get();
                botw::abi::call<void>(kXLinkUserInstanceLog2, user_inst, ev2,
                                      botw::guest_to_host<const char>(0x102d14ecu), key_name2);
                auto* ev3 = botw::guest_to_host<u8>(static_cast<u32>(h->mEvent));
                botw::abi::call<void>(kXLinkEventFade, ev3, -1);
            }
        }
        botw::abi::call<void>(kOperatorDelete, self->mHandle.get());
        self->mHandle = nullptr;
    }
    botw::abi::call<void>(kActionBaseDtor, reinterpret_cast<u8*>(self) + 4, 2);
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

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

void EnvSeEmitPointInsectPlayAction::leave_() {
#if BOTW_GUEST_LAYOUT
    if (EnvSeInsectHandle* h = mHandle.get()) {
        if (auto* ev = botw::guest_to_host<u8>(static_cast<u32>(h->mEvent))) {
            if (static_cast<u32>(*reinterpret_cast<const be<u32>*>(ev + 0x0c)) ==
                static_cast<u32>(h->mEventId)) {
                void* user_inst = reinterpret_cast<gptr<void>*>(ev + 0x10)->get();
                auto* key_holder = reinterpret_cast<gptr<const u8>*>(ev + 0x14)->get();
                const char* key_name = reinterpret_cast<const gptr<const char>*>(key_holder)->get();
                botw::abi::call<void>(kXLinkUserInstanceLog1, user_inst,
                                      botw::guest_to_host<const char>(0x102d14ecu), key_name);
                auto* ev2 = botw::guest_to_host<u8>(static_cast<u32>(h->mEvent));
                auto* key_holder2 = reinterpret_cast<gptr<const u8>*>(ev2 + 0x14)->get();
                const char* key_name2 =
                    reinterpret_cast<const gptr<const char>*>(key_holder2)->get();
                botw::abi::call<void>(kXLinkUserInstanceLog2, user_inst, ev2,
                                      botw::guest_to_host<const char>(0x102d14ecu), key_name2);
                auto* ev3 = botw::guest_to_host<u8>(static_cast<u32>(h->mEvent));
                botw::abi::call<void>(kXLinkEventFade, ev3, -1);
            }
        }
    }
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

BOTW_EXPORT(0x034ff690, &EnvSeEmitPointInsectPlayAction::construct);
BOTW_EXPORT(0x034ff724, &EnvSeEmitPointInsectPlayAction::destroy);
BOTW_EXPORT(0x034ff800, &EnvSeEmitPointInsectPlayAction::init_);
BOTW_EXPORT(0x034ff850, &EnvSeEmitPointInsectPlayAction::enter_);
BOTW_EXPORT(0x035001d8, &EnvSeEmitPointInsectPlayAction::checkDerivedRuntimeTypeInfo);

} // namespace ksys::snd
