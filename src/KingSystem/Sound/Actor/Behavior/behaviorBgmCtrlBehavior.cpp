// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class BgmCtrlBehavior {
  public:
    static constexpr u32 kOperatorDelete = 0x0308e6d0u;
    static constexpr u32 kGetStaticParamInt = 0x030ff7a8u;
    static constexpr u32 kGetStaticParamStr = 0x030ff740u;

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

BOTW_EXPORT(0x0350ffc8, &BgmCtrlBehavior::destroy);
BOTW_EXPORT(0x035102f8, &BgmCtrlBehavior::loadParams);

} // namespace ksys::snd
