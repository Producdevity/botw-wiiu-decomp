#include <array>
#include <cstdint>

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_ksysUnit0367a35c {

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kNullCharAddr = 0x10263a00u;

struct SafeStringGuest {
    botw::be<u32> cstr;
    botw::be<u32> vtable;
};

inline u8* addGuestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 readGuestU32(const u8* ptr) {
    return reinterpret_cast<const botw::be<u32>*>(ptr)->get();
}

inline u32 readGuestU32(u32 addr) { return botw::guest_to_host<const botw::be<u32>>(addr)->get(); }

inline void writeGuestU32(u8* ptr, u32 val) { reinterpret_cast<botw::be<u32>*>(ptr)->set(val); }

inline void assureSafeStringTerminated(u8* strObj) {
    const u32 vtbl = readGuestU32(addGuestOffset(strObj, 0x04u));
    botw::abi::call<void>(readGuestU32(vtbl + 0x1cu), strObj);
}

inline s32 calcSafeStringLen(u32 cstrAddr, u8 nullChar) {
    const u8* bytes = botw::guest_to_host<const u8>(cstrAddr);
    s32 len = 0;
    while (bytes[len] != nullChar) {
        ++len;
        if (len > 0x80000)
            return 0;
    }
    return len;
}

inline bool stageNameContainsConst(u32 needleAddr) {
    botw::GuestLocal<SafeStringGuest> needle;
    needle.ptr()->cstr.set(needleAddr);
    needle.ptr()->vtable.set(kSafeStringVtable);

    u8* stageStr = botw::abi::call<u8*>(0x0338c614u);
    assureSafeStringTerminated(stageStr);

    const u8 nullChar = readGuestU8(kNullCharAddr);
    const s32 hayLen = calcSafeStringLen(readGuestU32(stageStr), nullChar);

    assureSafeStringTerminated(reinterpret_cast<u8*>(needle.ptr()));
    const s32 needleLen = calcSafeStringLen(needle.ptr()->cstr.get(), nullChar);

    const s32 maxOff = hayLen - needleLen;
    if (maxOff < 0)
        return false;

    const u32 baseAssureFn = readGuestU32(kSafeStringVtable + 0x1cu);
    for (s32 off = 0; off <= maxOff; ++off) {
        botw::GuestLocal<SafeStringGuest> slice;
        slice.ptr()->cstr.set(readGuestU32(stageStr) + static_cast<u32>(off));
        slice.ptr()->vtable.set(kSafeStringVtable);

        botw::abi::call<void>(baseAssureFn, slice.ptr());
        assureSafeStringTerminated(reinterpret_cast<u8*>(slice.ptr()));
        const u32 sliceCstr = slice.ptr()->cstr.get();
        assureSafeStringTerminated(reinterpret_cast<u8*>(needle.ptr()));
        const u32 needleCstr = needle.ptr()->cstr.get();

        if (sliceCstr == needleCstr || needleLen <= 0)
            return true;

        const u8* a = botw::guest_to_host<const u8>(slice.ptr()->cstr.get());
        const u8* b = botw::guest_to_host<const u8>(needle.ptr()->cstr.get());
        if (a[0] == b[0]) {
            s32 idx = 0;
            s32 rem = needleLen;
            while (true) {
                if (a[idx] == nullChar)
                    return true;
                --rem;
                if (rem == 0)
                    return true;
                ++idx;
                if (a[idx] != b[idx])
                    break;
            }
        }
    }
    return false;
}

} // namespace detail_ksysUnit0367a35c
#endif

void classifyStageName_03673300(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit0367a35c;

    constexpr std::array<u32, 5> kStageNeedles = {
        0x103033dcu, 0x103033ccu, 0x103033e8u, 0x103033f4u, 0x10303404u,
    };

    for (u32 idx = 0u; idx < kStageNeedles.size(); ++idx) {
        if (stageNameContainsConst(kStageNeedles[idx])) {
            writeGuestU32(addGuestOffset(self, 0x634u), idx);
            return;
        }
    }
#else
    (void)self;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x03673300, &ksys::classifyStageName_03673300);
