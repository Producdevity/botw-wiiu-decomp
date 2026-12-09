// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace sead {

// Wii U GHS layout: string pointer at +0x00, vtable pointer at +0x04 (0x10263910 for plain
// SafeString).
class SafeString {
  public:
    static constexpr u32 kWiiUVtable = 0x10263910u;

    SafeString() : mStringTop(nullptr) {
#if BOTW_GUEST_LAYOUT
        mVtable = gptr<const void>::from_raw(kWiiUVtable);
#endif
    }

    explicit SafeString(const char* str) : mStringTop(str) {
#if BOTW_GUEST_LAYOUT
        mVtable = gptr<const void>::from_raw(kWiiUVtable);
#endif
    }

    static SafeString fromGuestAddr(u32 rodata_addr) {
        SafeString s;
#if BOTW_GUEST_LAYOUT
        s.mStringTop = gptr<const char>::from_raw(rodata_addr);
        s.mVtable = gptr<const void>::from_raw(kWiiUVtable);
#else
        (void)rodata_addr;
#endif
        return s;
    }

    const char* cstr() const { return mStringTop; }

    void assignVirtual(const SafeString& other) {
#if BOTW_GUEST_LAYOUT
        u32 fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x14u); // SafeString::operator=
        botw::abi::call<void>(fn, this, &other);
#else
        mStringTop = other.mStringTop;
#endif
    }

    gptr<const char> mStringTop;
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
};

BOTW_CHECK_SIZE(SafeString, 8);

class BufferedSafeString : public SafeString {
  public:
    be<s32> mBufferSize;
};

BOTW_CHECK_SIZE(BufferedSafeString, 12);

template <s32 N> class FixedSafeString : public BufferedSafeString {
  public:
    char mBuffer[N];
};

} // namespace sead
