// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

struct SignalParamPackBuffer {
    u8 mEntries[32 * 52];
    be<u32> mCount;
};
BOTW_CHECK_SIZE(SignalParamPackBuffer, 0x684);
BOTW_CHECK_OFFSET(SignalParamPackBuffer, mCount, 0x680);

class SignaledSpotBgmTrigger : public act::ai::ActionBase {
  public:
    static constexpr u32 kOperatorNew = 0x0308e578u;
    static constexpr u32 kAiCtor = 0x037b7cf0u;
    static constexpr u32 kAiDtor = 0x037b7d90u;
    static constexpr u32 kOperatorDelete = 0x0308e6d0u;
    static constexpr u32 kChangeChild = 0x037b8284u;
    static constexpr u32 kChangeChildByIdx = 0x037b7e9cu;
    static constexpr u32 kClearChild = 0x037b7cd4u;
    static constexpr u32 kIsSignaled = 0x0339a0d0u;
    static constexpr u32 kVecNew = 0x0420cbd8u;
    static constexpr u32 kVecDelete = 0x0420cd64u;
    static constexpr u32 kParamPackAddInt = 0x030ec67cu;
    static constexpr u32 kParamPackAddString = 0x030ec604u;
    static constexpr u32 kGetMapUnitParamInt = 0x030ea0ccu;
    static constexpr u32 kGetMapUnitParamStr = 0x030e9facu;

    static SignaledSpotBgmTrigger* construct(SignaledSpotBgmTrigger* self, const void* param);
    static void destroy(SignaledSpotBgmTrigger* self, s32 flags);
    void enter_();
    void calc_();
    void loadParams_();
    void handlePendingChildChange_();
    void* getChild(u32 idx) const;
    void postLeave();
    bool checkDerivedRuntimeTypeInfo(const void* type_info) const;

    BOTW_PAD(0x10, 0x04);
    be<u16> mPendingChildIdx;
    BOTW_PAD(0x16, 0x02);
    be<u32> mNumChildren;
    gptr<gptr<void>> mChildren;
    gptr<const be<s32>> mParamInt;
    sead::SafeString mBgmName;
    u8 mPrevSignaled;
    BOTW_PAD(0x2d, 0x03);
};
BOTW_CHECK_SIZE(SignaledSpotBgmTrigger, 0x30);
BOTW_CHECK_OFFSET(SignaledSpotBgmTrigger, mPendingChildIdx, 0x14);
BOTW_CHECK_OFFSET(SignaledSpotBgmTrigger, mNumChildren, 0x18);
BOTW_CHECK_OFFSET(SignaledSpotBgmTrigger, mChildren, 0x1c);
BOTW_CHECK_OFFSET(SignaledSpotBgmTrigger, mParamInt, 0x20);
BOTW_CHECK_OFFSET(SignaledSpotBgmTrigger, mBgmName, 0x24);
BOTW_CHECK_OFFSET(SignaledSpotBgmTrigger, mPrevSignaled, 0x2c);

SignaledSpotBgmTrigger* SignaledSpotBgmTrigger::construct(SignaledSpotBgmTrigger* self,
                                                          const void* param) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<SignaledSpotBgmTrigger*>(kOperatorNew, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, param);
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(self) + 0x0c) = 0x102d4280u;
    self->mParamInt = nullptr;
    self->mBgmName = sead::SafeString::fromGuestAddr(0x10263a00u);
    self->mPrevSignaled = 0;
    return self;
#else
    (void)param;
    return self;
#endif
}

void SignaledSpotBgmTrigger::destroy(SignaledSpotBgmTrigger* self, s32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(kAiDtor, self, 0);
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void SignaledSpotBgmTrigger::enter_() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kChangeChild, this, botw::guest_to_host<const char>(0x102d4218u),
                          nullptr);
#endif
}

void SignaledSpotBgmTrigger::calc_() {
#if BOTW_GUEST_LAYOUT
    const u32 signaled = botw::abi::call<u32>(kIsSignaled, mActor.get());
    if (static_cast<u32>(mPrevSignaled) == signaled)
        return;

    if (signaled != 0u) {
        botw::GuestLocal<SignalParamPackBuffer> pack;
        botw::abi::call<void>(kVecNew, pack.ptr(), 32, 52, 0x0350f784u);
        pack->mCount = 0u;

        {
            botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102d424cu));
            botw::abi::call<void>(kParamPackAddInt, pack.ptr(), 0, key.ptr(), -1);
        }
        {
            botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102d4228u));
            const u32 fn = *botw::guest_to_host<be<u32>>(mBgmName.mVtable.raw() + 0x1cu);
            botw::abi::call<void>(fn, &mBgmName);
            botw::abi::call<void>(kParamPackAddString, pack.ptr(), mBgmName.mStringTop.get(),
                                  key.ptr(), 0, -1);
        }
        {
            botw::GuestLocal<sead::SafeString> val(sead::SafeString::fromGuestAddr(0x102d4220u));
            botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102d4240u));
            const u32 fn = *botw::guest_to_host<be<u32>>(val->mVtable.raw() + 0x1cu);
            botw::abi::call<void>(fn, val.ptr());
            botw::abi::call<void>(kParamPackAddString, pack.ptr(), val->mStringTop.get(), key.ptr(),
                                  0, -1);
        }

        botw::abi::call<void>(kChangeChild, this, botw::guest_to_host<const char>(0x102d4230u),
                              pack.ptr());
        botw::abi::call<void>(kVecDelete, pack.ptr(), 32, 52, 0x0350f820u, 0, 0);
    } else {
        botw::abi::call<void>(kChangeChild, this, botw::guest_to_host<const char>(0x102d4238u),
                              nullptr);
    }
    mPrevSignaled = static_cast<u8>(signaled);
#endif
}

void SignaledSpotBgmTrigger::loadParams_() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> key0(sead::SafeString::fromGuestAddr(0x102d4260u));
    botw::abi::call<void>(kGetMapUnitParamInt, this, &mParamInt, key0.ptr());
    botw::GuestLocal<sead::SafeString> key1(sead::SafeString::fromGuestAddr(0x102d4258u));
    botw::abi::call<void>(kGetMapUnitParamStr, this, &mBgmName, key1.ptr());
#endif
}

void SignaledSpotBgmTrigger::handlePendingChildChange_() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kChangeChildByIdx, this, static_cast<u32>(mPendingChildIdx), nullptr);
#endif
}

void* SignaledSpotBgmTrigger::getChild(u32 idx) const {
#if BOTW_GUEST_LAYOUT
    u32 addr = mChildren.raw();
    if (idx < static_cast<u32>(mNumChildren))
        addr += idx * sizeof(gptr<void>);
    return *botw::guest_to_host<gptr<void>>(addr);
#else
    if (idx < static_cast<u32>(mNumChildren))
        return mChildren[idx];
    return mChildren[0];
#endif
}

void SignaledSpotBgmTrigger::postLeave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kClearChild, this, 0xffffu);
#endif
}

bool SignaledSpotBgmTrigger::checkDerivedRuntimeTypeInfo(const void* type_info) const {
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
    if (check_rtti(0x10490248u, 0x104940e4u, 0x102d4208u))
        return true;
    if (check_rtti(0x10485ed8u, 0x10486e88u, 0x102d41f8u))
        return true;
    return check_rtti(0x10485ed0u, 0x10486d38u, 0x102d41e8u);
#else
    (void)type_info;
    return false;
#endif
}

BOTW_EXPORT(0x0350f440, &SignaledSpotBgmTrigger::construct);
BOTW_EXPORT(0x0350f4e4, &SignaledSpotBgmTrigger::destroy);
BOTW_EXPORT(0x0350f540, &SignaledSpotBgmTrigger::enter_);
BOTW_EXPORT(0x0350f550, &SignaledSpotBgmTrigger::calc_);
BOTW_EXPORT(0x0350f6d0, &SignaledSpotBgmTrigger::loadParams_);
BOTW_EXPORT(0x0350f8dc, &SignaledSpotBgmTrigger::handlePendingChildChange_);
BOTW_EXPORT(0x0350f8f0, &SignaledSpotBgmTrigger::getChild);
BOTW_EXPORT(0x0350f918, &SignaledSpotBgmTrigger::postLeave);
BOTW_EXPORT(0x0350f924, &SignaledSpotBgmTrigger::checkDerivedRuntimeTypeInfo);

} // namespace ksys::snd
