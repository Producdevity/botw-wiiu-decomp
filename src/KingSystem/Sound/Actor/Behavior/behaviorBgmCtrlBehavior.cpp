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
    static constexpr u32 kSetBgmCtrlMode = 0x0351a71cu;
    static constexpr u32 kGetBgmCtrlA = 0x0351a430u;
    static constexpr u32 kGetBgmCtrlB = 0x0351a5b0u;

    static BgmCtrlBehavior* construct(BgmCtrlBehavior* self, const void* param);
    static void destroy(BgmCtrlBehavior* self, s32 flags);
    void enter();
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

struct BgmCtrlStateA {
    BOTW_PAD(0x00, 0x18C);
    u8 flags;
};
BOTW_CHECK_OFFSET(BgmCtrlStateA, flags, 0x18C);

struct BgmCtrlStateB {
    BOTW_PAD(0x00, 0x168);
    u8 flags;
};
BOTW_CHECK_OFFSET(BgmCtrlStateB, flags, 0x168);

void BgmCtrlBehavior::enter() {
#if BOTW_GUEST_LAYOUT
    auto match_mode = [&](u32 str_addr, s32 mode) -> bool {
        botw::GuestLocal<sead::SafeString> target(sead::SafeString::fromGuestAddr(str_addr));
        mParamStr1.callAssureTermination();
        mParamStr1.callAssureTermination();
        target->callAssureTermination();
        const char* lhs = mParamStr1.cstr();
        const char* rhs = target->cstr();
        bool equal = (lhs == rhs);
        if (!equal) {
            constexpr u32 kMaxLen = 0x80001u;
            for (u32 i = 0; i != kMaxLen; ++i) {
                if (lhs[i] != rhs[i])
                    break;
                if (lhs[i] == '\0') {
                    equal = true;
                    break;
                }
            }
        }
        if (!equal)
            return false;
        botw::GuestLocal<be<s32>> mode_val;
        *mode_val = mode;
        botw::abi::call<void>(kSetBgmCtrlMode, mode_val.ptr());
        return true;
    };

    if (match_mode(0x102d4544u, 0) || match_mode(0x102d4558u, 1) || match_mode(0x102d4530u, 3) ||
        match_mode(0x102d456cu, 2)) {
        if (auto* ctrl_a = botw::abi::call<BgmCtrlStateA*>(kGetBgmCtrlA))
            ctrl_a->flags |= 2u;
        if (auto* ctrl_b = botw::abi::call<BgmCtrlStateB*>(kGetBgmCtrlB))
            ctrl_b->flags |= 2u;
    }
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
BOTW_EXPORT(0x0350ffe4, &BgmCtrlBehavior::enter);
BOTW_EXPORT(0x035102f8, &BgmCtrlBehavior::loadParams);

} // namespace ksys::snd
