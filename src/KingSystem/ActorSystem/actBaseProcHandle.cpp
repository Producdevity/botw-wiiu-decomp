// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace ksys::act {

namespace {

template <s32 N> void initFixedString(sead::FixedSafeString<N>& str, u32 final_vtbl) {
    str.mStringTop = str.mBuffer;
    str.mBufferSize = N;
#if BOTW_GUEST_LAYOUT
    str.mVtable = gptr<const void>::from_raw(0x10263950u);
    botw::abi::call<void>(BaseProcUnit::kBufferedAssureTerm, &str);
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    *const_cast<char*>(str.cstr()) = static_cast<char>(nul);
    str.mVtable = gptr<const void>::from_raw(final_vtbl);
#else
    (void)final_vtbl;
    str.mBuffer[0] = '\0';
#endif
}

} // namespace

void BaseProcUnit::reset() {
#if BOTW_GUEST_LAYOUT
    const u32 handle = mHandle.raw();
    if (handle != kDummyHandleAddr) {
        botw::GuestLocal<sead::FixedSafeString<256>> message(sead::SafeString::NoInitTag{});
        initFixedString(*message, 0x10319a68u);
        botw::abi::call<void>(kBufferedFormat, message.ptr(),
                              botw::guest_to_host<const char>(0x10319b00u), this, handle);
    }
    mProc = nullptr;
    mStatus = static_cast<u32>(Status::Unused);
    mHandle = nullptr;
#else
    mProc = nullptr;
    mStatus = static_cast<u32>(Status::Unused);
    mHandle = nullptr;
#endif
}

void BaseProcUnit::cleanUp(BaseProc* proc, bool is_cancellation) {
    (void)proc;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kCriticalSectionLock, mCS);
    mProc = nullptr;

    if (mHandle.raw() == kDummyHandleAddr) {
        reset();
        botw::abi::call<void>(kCriticalSectionUnlock, mCS);
        return;
    }

    if (!mHandle) {
        botw::GuestLocal<sead::FixedSafeString<64>> message(sead::SafeString::NoInitTag{});
        initFixedString(*message, 0x10319a00u);
        botw::abi::call<void>(kBufferedFormat, message.ptr(),
                              botw::guest_to_host<const char>(0x10319b14u),
                              static_cast<u32>(mStatus), this, mHandle.raw());
        botw::abi::call<void>(kCriticalSectionUnlock, mCS);
        return;
    }

    const u32 status = static_cast<u32>(mStatus);
    if (status == static_cast<u32>(Status::Unused) ||
        (status > static_cast<u32>(Status::NoProc) &&
         status != static_cast<u32>(Status::Cancelled))) {
        botw::GuestLocal<sead::FixedSafeString<64>> message(sead::SafeString::NoInitTag{});
        initFixedString(*message, 0x10319a00u);
        botw::abi::call<void>(kBufferedFormat, message.ptr(),
                              botw::guest_to_host<const char>(0x10319b14u),
                              static_cast<u32>(mStatus), this, mHandle.raw());
    }

    mStatus =
        is_cancellation ? static_cast<u32>(Status::Cancelled) : static_cast<u32>(Status::NoProc);
    botw::abi::call<void>(kCriticalSectionUnlock, mCS);
#else
    mProc = nullptr;
    mStatus =
        is_cancellation ? static_cast<u32>(Status::Cancelled) : static_cast<u32>(Status::NoProc);
#endif
}

BOTW_EXPORT(0x0378cf00, &BaseProcUnit::reset);
BOTW_EXPORT(0x0378cfb0, &BaseProcUnit::cleanUp);

} // namespace ksys::act
