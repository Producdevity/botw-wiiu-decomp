// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actBaseProc.h"

namespace ksys::act {

void BaseProc::wakeUp(u32 reason) {
#if BOTW_GUEST_LAYOUT
    if (mState == 3)
        return;
    if ((static_cast<u32>(mFlags2) & 1u) != 0u)
        return;

    const u32 mgr_addr = botw::guest_to_host<be<u32>>(kBaseProcMgrPtr)->get();
    void* cs = botw::guest_to_host<void>(mgr_addr + 0x80u);
    botw::abi::call<void>(kCriticalSectionLock, cs);

    const u32 bit = botw::abi::call<u32>(kGetSleepReasonBit, reason);
    const u32 shift = bit & 0x3fu;
    const u32 mask = (shift < 32u) ? (1u << shift) : 0u;
    const u32 prev_flags = static_cast<u32>(mFlags);
    mFlags = prev_flags & ~mask;
    const bool was_set = (shift < 32u) && (((prev_flags & mask) >> shift) != 0u);

    bool should_notify = was_set;
    if ((static_cast<u32>(mFlags) & 0x00003c00u) == 0u) {
        if (mState == 2 || mState == 0) {
            mFlags2 = static_cast<u32>(mFlags2) & ~4u;
            if (botw::abi::call<u32>(kRequestStateChange, this, 3u) != 0u)
                should_notify = true;
        } else {
            const u32 prev_flags2 = static_cast<u32>(mFlags2);
            mFlags2 = prev_flags2 & ~4u;
            if (((prev_flags2 >> 2) & 1u) != 0u)
                should_notify = true;
        }
    }
    if (should_notify) {
        const u32 on_wake_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x6cu);
        botw::abi::call<void>(on_wake_fn, this, reason);
    }

    if (mUnit && !botw::abi::call<bool>(kCheckUnitWakeWarning, mUnit.get())) {
        botw::GuestLocal<sead::FixedSafeString<256>> message(sead::SafeString::NoInitTag{});
        message->mStringTop = message->mBuffer;
        message->mBufferSize = 256;
        message->mVtable = gptr<const void>::from_raw(0x10263950u);
        botw::abi::call<void>(kBufferedAssureTerm, message.ptr());
        const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
        *const_cast<char*>(message->cstr()) = static_cast<char>(nul);
        message->mVtable = gptr<const void>::from_raw(0x103197c0u);
        mName.callAssureTermination();
        botw::abi::call<void>(kBufferedFormat, message.ptr(),
                              botw::guest_to_host<const char>(0x10319880u), mUnit.get(),
                              mName.cstr(), this);
    }

    botw::abi::call<void>(kCriticalSectionUnlock, cs);
#else
    (void)reason;
#endif
}

BOTW_EXPORT(0x0378a540, &BaseProc::wakeUp);

} // namespace ksys::act
