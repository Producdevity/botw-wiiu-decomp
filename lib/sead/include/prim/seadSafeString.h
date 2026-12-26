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

    // Returns 0 if the string is longer than kMaxLength.
    s32 calcLength() const {
        callAssureTermination();
        const char* const str = mStringTop;
        for (s32 i = 0; i <= kMaxLength; ++i) {
            if (str[i] == '\0')
                return i;
        }
        return 0;
    }

    // Returns whether the first n characters are the same.
    bool isEqual(const SafeString& other, s32 n) const;
    // Returns whether the string ends with the suffix.
    bool endsWith(const SafeString& suffix) const;
    // Returns the index of the first occurrence of the string, or -1.
    s32 findIndex(const SafeString& str) const;
    // Returns the index of the last occurrence of the string, or -1.
    s32 rfindIndex(const SafeString& str) const;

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
    // Copies the first length characters, or as many as fit.
    void copy(const SafeString& src, s32 length);
    // Cuts the suffix off if the string ends with it.
    void removeSuffix(const SafeString& suffix);

    be<s32> mBufferSize;
};

BOTW_CHECK_SIZE(BufferedSafeString, 12);

template <s32 N> class FixedSafeString : public BufferedSafeString {
  public:
    FixedSafeString() = default;
    explicit FixedSafeString(NoInitTag) : BufferedSafeString(NoInitTag{}) {}

    // The vtable is duplicated in every translation unit that uses the class.
    FixedSafeString(const SafeString& str, u32 vtable) : BufferedSafeString(NoInitTag{}) {
        mStringTop = mBuffer;
        mBufferSize = N;
#if BOTW_GUEST_LAYOUT
        mVtable = gptr<const void>::from_raw(vtable);
#else
        (void)vtable;
#endif
        assureTerminationImpl_();
        assignCopy(str);
    }

    explicit FixedSafeString(u32 vtable) : BufferedSafeString(NoInitTag{}) {
        mStringTop = mBuffer;
        mBufferSize = N;
#if BOTW_GUEST_LAYOUT
        mVtable = gptr<const void>::from_raw(vtable);
#else
        (void)vtable;
#endif
        assureTerminationImpl_();
        mBuffer[0] = '\0';
    }

    char mBuffer[N];
};

} // namespace sead
