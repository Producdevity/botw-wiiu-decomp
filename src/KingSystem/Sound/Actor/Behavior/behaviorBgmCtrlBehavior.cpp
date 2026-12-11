// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class BgmCtrlBehavior {
  public:
    static constexpr u32 kOperatorNew = 0x0308e578u;
    static constexpr u32 kBehaviorCtor = 0x030ff6a0u;
    static constexpr u32 kOperatorDelete = 0x0308e6d0u;
    static constexpr u32 kGetStaticParamInt = 0x030ff7a8u;
    static constexpr u32 kGetStaticParamStr = 0x030ff740u;

    static BgmCtrlBehavior* construct(BgmCtrlBehavior* self, const void* param);
    static void destroy(BgmCtrlBehavior* self, s32 flags);
    void loadParams();

    BOTW_PAD(0x00, 0x14);
    gptr<const be<s32>> mParamInt;
    sead::SafeString mParamStr0;
    sead::SafeString mParamStr1;
};
BOTW_CHECK_SIZE(BgmCtrlBehavior, 0x28);
BOTW_CHECK_OFFSET(BgmCtrlBehavior, mParamInt, 0x14);
BOTW_CHECK_OFFSET(BgmCtrlBehavior, mParamStr0, 0x18);
BOTW_CHECK_OFFSET(BgmCtrlBehavior, mParamStr1, 0x20);

BgmCtrlBehavior* BgmCtrlBehavior::construct(BgmCtrlBehavior* self, const void* param) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<BgmCtrlBehavior*>(kOperatorNew, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kBehaviorCtor, self, param);
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(self) + 0x10) = 0x102d45a8u;
    self->mParamInt = nullptr;
    self->mParamStr0 = sead::SafeString::fromGuestAddr(0x10263a00u);
    self->mParamStr1 = sead::SafeString::fromGuestAddr(0x10263a00u);
    return self;
#else
    (void)param;
    return self;
#endif
}

void BgmCtrlBehavior::destroy(BgmCtrlBehavior* self, s32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void BgmCtrlBehavior::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> key0(sead::SafeString::fromGuestAddr(0x102d4588u));
    botw::abi::call<void>(kGetStaticParamInt, this, &mParamInt, key0.ptr());
    botw::GuestLocal<sead::SafeString> key1(sead::SafeString::fromGuestAddr(0x102d4594u));
    botw::abi::call<void>(kGetStaticParamStr, this, &mParamStr0, key1.ptr());
    botw::GuestLocal<sead::SafeString> key2(sead::SafeString::fromGuestAddr(0x102d4580u));
    botw::abi::call<void>(kGetStaticParamStr, this, &mParamStr1, key2.ptr());
#endif
}

BOTW_EXPORT(0x0350fee4, &BgmCtrlBehavior::construct);
BOTW_EXPORT(0x0350ffc8, &BgmCtrlBehavior::destroy);
BOTW_EXPORT(0x035102f8, &BgmCtrlBehavior::loadParams);

} // namespace ksys::snd
