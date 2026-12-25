// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace sead {

// Wii U GHS layout: string pointer at +0x00, vtable pointer at +0x04 (0x10263910 for plain
// SafeString).
class SafeString {
  public:
    struct NoInitTag {};
    static constexpr u32 kWiiUVtable = 0x10263910u;
    static constexpr s32 kMaxLength = 0x80000;

    explicit SafeString(NoInitTag) {}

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

    void assureTerminationImpl_() const;
    SafeString& assign(const SafeString& other);
    void destroy(s32 flags);

    void callAssureTermination() const {
#if BOTW_GUEST_LAYOUT
        u32 fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x1cu);
        botw::abi::call<void>(fn, this);
#else
        assureTerminationImpl_();
#endif
    }

    // Compares at most kMaxLength + 1 characters, like the original.
    bool isEqual(const SafeString& other) const {
        callAssureTermination();
        callAssureTermination();
        const char* const lhs = mStringTop;
        other.callAssureTermination();
        const char* const rhs = other.mStringTop;
        if (lhs == rhs)
            return true;
        for (s32 i = 0; i <= kMaxLength; ++i) {
            if (lhs[i] != rhs[i])
                return false;
            if (lhs[i] == '\0')
                return true;
        }
        return false;
    }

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
    BufferedSafeString() = default;
    explicit BufferedSafeString(NoInitTag) : SafeString(NoInitTag{}) {}

    void assureTerminationImpl_() const;
    BufferedSafeString& assignCopy(const SafeString& other);

    be<s32> mBufferSize;
};

BOTW_CHECK_SIZE(BufferedSafeString, 12);

template <s32 N> class FixedSafeString : public BufferedSafeString {
  public:
    FixedSafeString() = default;
    explicit FixedSafeString(NoInitTag) : BufferedSafeString(NoInitTag{}) {}
    char mBuffer[N];
};

} // namespace sead
