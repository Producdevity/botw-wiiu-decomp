// Dual-mode Wii U / native layout. Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"
#include "botw/types.h"

#include <array>
#include <cstdint>
#include <cstring>
#include <utility>

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_02d9ed94 {

constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;
constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kSafeStringMaxBytes = 0x80001u;

constexpr u32 kStatusMgrGlobalAddr = 0x10463f38u;

constexpr u32 kConstTimerZeroAddr = 0x101e80a0u;

constexpr u32 kStateKeyAAddr = 0x101e7e40u;
constexpr u32 kStateKeyBAddr = 0x101e7e4cu;
constexpr u32 kStateKeyCAddr = 0x101e7e58u;

constexpr u32 kGetRuneNameAddr = 0x02d331b4u;
constexpr u32 kGetControllerKeyAddr = 0x0370e458u;

constexpr u32 kPlayerCheckModeAAddr = 0x02d3369cu;

constexpr u32 kStatusGetValueAddr = 0x02d49994u;
constexpr u32 kStatusSetValueAddr = 0x02d498f4u;
constexpr u32 kStatusGetSecondaryAddr = 0x02d49a54u;
constexpr u32 kStatusGetLimitAddr = 0x02d49908u;
constexpr u32 kStatusSetSecondaryAddr = 0x02d49a0cu;

constexpr u32 kStatusUpdateAAddr = 0x02d90400u;
constexpr u32 kStatusUpdateBAddr = 0x02d9049cu;
constexpr u32 kStatusUpdateCAddr = 0x02d90628u;
constexpr u32 kStatusUpdateDAddr = 0x02d90708u;
constexpr u32 kStatusCalcBonusAddr = 0x02d901c4u;
constexpr u32 kStatusApplyBonusAddr = 0x0200995cu;
constexpr u32 kStatusExpireAAddr = 0x02d8fee4u;
constexpr u32 kStatusExpireBAddr = 0x02d8ff34u;
constexpr u32 kStatusExpireCAddr = 0x02d900f4u;
constexpr u32 kStatusExpireDAddr = 0x02d58c54u;

constexpr u32 kGameDataSetIntAddr = 0x02e1c9acu;
constexpr u32 kGameDataSetFloatAddr = 0x02e1d7e4u;

struct SafeStringLayout {
    botw::be<u32> mData{};
    botw::be<u32> mVtable{};
};
BOTW_CHECK_SIZE(SafeStringLayout, 0x08);
BOTW_CHECK_OFFSET(SafeStringLayout, mVtable, 0x04);

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readRawU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readS32(const u8* ptr) {
    botw::be<s32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<s32>(val);
}

inline f32 readF32(const u8* ptr) {
    botw::be<f32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<f32>(val);
}

inline u8* readPtr(const u8* ptr) {
    const u32 addr = readRawU32(ptr);
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeRawU32(u8* ptr, u32 val) {
    const botw::be<u32> beVal(val);
    std::memcpy(ptr, &beVal, sizeof(beVal));
}

inline void writeS32(u8* ptr, s32 val) {
    const botw::be<s32> beVal(val);
    std::memcpy(ptr, &beVal, sizeof(beVal));
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<const botw::be<f32>>(addr));
}

inline void writeGuestU8(u32 addr, u8 val) { *botw::guest_to_host<u8>(addr) = val; }

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 target, Args&&... args) {
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline f64 callF64(u32 target, Args&&... args) {
    return botw::abi::call<f64>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

template <typename R, typename... Args>
inline R vcallAt(const u8* obj, u32 vptrOffset, u32 slotOffset, Args&&... args) {
    const u32 vtable = readRawU32(obj + vptrOffset);
    const u32 fnAddr = readGuestU32(vtable + slotOffset);
    return botw::abi::call<R>(fnAddr, const_cast<u8*>(obj), std::forward<Args>(args)...);
}

inline u8* makeKeyCopy(botw::GuestLocal<std::array<u8, 8>>& buf, u32 srcAddr) {
    u8* const out = buf.ptr()->data();
    writeRawU32(out + 0x00u, readGuestU32(srcAddr));
    writeRawU32(out + 0x04u, readGuestU32(srcAddr + 0x04u));
    return out;
}

inline u8* makeLiteralSafeString(botw::GuestLocal<SafeStringLayout>& str, u32 literalAddr) {
    str->mData = literalAddr;
    str->mVtable = kSafeStringVtable;
    return reinterpret_cast<u8*>(str.ptr());
}

inline bool safeStringsEqual(const u8* lhs, const u8* rhs) {
    vcallAt<void>(lhs, 0x04u, 0x1cu);
    vcallAt<void>(lhs, 0x04u, 0x1cu);
    const u32 lhsAddr = readRawU32(lhs);
    vcallAt<void>(rhs, 0x04u, 0x1cu);
    const u32 rhsAddr = readRawU32(rhs);
    if (lhsAddr == rhsAddr) {
        return true;
    }
    const u8 nul = readGuestU8(kNullCharAddr);
    const u32 lhsScan = readRawU32(lhs);
    const u32 rhsScan = readRawU32(rhs);
    for (u32 idx = 0u; idx < kSafeStringMaxBytes; ++idx) {
        const u8 lhsCh = readGuestU8(lhsScan + idx);
        const u8 rhsCh = readGuestU8(rhsScan + idx);
        if (lhsCh != rhsCh) {
            return false;
        }
        if (lhsCh == nul) {
            return true;
        }
    }
    return false;
}

inline bool safeStringEqualsLiteral(const u8* lhs, u32 literalAddr) {
    botw::GuestLocal<SafeStringLayout> literal;
    return safeStringsEqual(lhs, makeLiteralSafeString(literal, literalAddr));
}

inline void copySafeString(u8* dst, const u8* src) {
    const u32 dstAddr = readRawU32(dst);
    vcallAt<void>(src, 0x04u, 0x1cu);
    const u32 srcAddr = readRawU32(src);
    if (dstAddr == srcAddr) {
        return;
    }
    vcallAt<void>(src, 0x04u, 0x1cu);
    const u8 nul = readGuestU8(kNullCharAddr);
    const u32 scanAddr = readRawU32(src);
    s32 len = 0;
    if (readGuestU8(scanAddr) != nul) {
        for (;;) {
            ++len;
            if (len > 0x80000) {
                len = 0;
                break;
            }
            if (readGuestU8(scanAddr + static_cast<u32>(len)) == nul) {
                break;
            }
        }
    }
    const s32 cap = readS32(dst + 0x08u);
    if (len >= cap) {
        len = cap - 1;
    }
    callVoid(kOSBlockMoveAddr, dstAddr, srcAddr, static_cast<u32>(len), 0u);
    writeGuestU8(dstAddr + static_cast<u32>(len), nul);
}

inline bool isRuneMatch(u8* player, u32 stringOffset, u32 runeIndex) {
    u8* const runeName = callPtr(kGetRuneNameAddr, player, runeIndex);
    return safeStringsEqual(player + stringOffset, runeName);
}

inline bool matchesActiveControllerStateKey(const u8* player) {
    static constexpr std::array<u32, 3> kStateKeys = {
        kStateKeyAAddr,
        kStateKeyBAddr,
        kStateKeyCAddr,
    };
    for (const u32 keyAddr : kStateKeys) {
        u8* const keyStr = callPtr(kGetControllerKeyAddr, readPtr(player + 0x394u), 1u, 1u);
        if (safeStringEqualsLiteral(keyStr, keyAddr)) {
            return true;
        }
    }
    return false;
}

inline u8* readPlayerParamEntry(const u8* player, u32 index) {
    const u8* const container = readPtr(readPtr(player + 0x39cu) + 0x78u);
    u8* slot = readPtr(container + 0x244u);
    if (index < readRawU32(container + 0x240u)) {
        slot += index * 4u;
    }
    return readPtr(slot);
}

inline void writeGameDataInt(u32 value, u32 keyAddr) {
    botw::GuestLocal<SafeStringLayout> key;
    callVoid(kGameDataSetIntAddr, value, makeLiteralSafeString(key, keyAddr), 0u);
}

inline void writeGameDataFloat(f32 value, u32 keyAddr) {
    botw::GuestLocal<SafeStringLayout> key;
    callVoid(kGameDataSetFloatAddr, makeLiteralSafeString(key, keyAddr), 0u,
             static_cast<f64>(value));
}

} // namespace detail_02d9ed94
#endif

void updatePlayerStatusTimers_02d9dd60(u8* player) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02d9ed94;

    const u32 mgr = readGuestU32(kStatusMgrGlobalAddr);
    u32 nextValue = 0u;
    if (readS32(player + 0x1a24u) > 0) {
        const u32 curBefore = callU32(kStatusGetValueAddr, mgr);
        const s32 total = static_cast<s32>(curBefore + readRawU32(player + 0x1a24u));
        if (total > 120) {
            const u32 curClamp = callU32(kStatusGetValueAddr, mgr);
            writeRawU32(player + 0x1a24u, 120u - curClamp);
        }
        const u32 curApply = callU32(kStatusGetValueAddr, mgr);
        nextValue = curApply + readRawU32(player + 0x1a24u);
    } else {
        nextValue = callU32(kStatusGetValueAddr, mgr);
    }
    callVoid(kStatusSetValueAddr, mgr, nextValue);

    const s32 secondary = callS32(kStatusGetSecondaryAddr, mgr);
    const s32 limit = callS32(kStatusGetLimitAddr, mgr);
    if (secondary > limit) {
        callVoid(kStatusSetSecondaryAddr, mgr, callU32(kStatusGetLimitAddr, mgr));
    }

    vcallAt<void>(player, 0xe8u, 0x30cu);
    const f32 zero = readGuestF32(kConstTimerZeroAddr);

    if (readF32(player + 0x1970u) > zero) {
        callVoid(kStatusUpdateAAddr, player);
    } else if (readS32(player + 0x1a3cu) != 0) {
        writeS32(player + 0x1a3cu, 0);
        callVoid(kStatusUpdateAAddr, player);
    }

    if (readF32(player + 0x197cu) > zero) {
        callVoid(kStatusUpdateBAddr, player);
    } else if (readS32(player + 0x1a40u) != 0) {
        writeS32(player + 0x1a40u, 0);
        callVoid(kStatusUpdateBAddr, player);
    }

    if (readF32(player + 0x1988u) > zero) {
        callVoid(kStatusUpdateCAddr, player);
    } else if (readS32(player + 0x1a44u) != 0) {
        writeS32(player + 0x1a44u, 0);
        callVoid(kStatusUpdateCAddr, player);
    }

    if (readF32(player + 0x1988u) > zero) {
        callVoid(kStatusUpdateDAddr, player);
    } else if (readS32(player + 0x1a44u) != 0) {
        writeS32(player + 0x1a44u, 0);
        callVoid(kStatusUpdateDAddr, player);
    }

    if (readF32(player + 0x194cu) > zero) {
        const u32 bonus = callU32(kStatusCalcBonusAddr, player);
        callVoid(kStatusApplyBonusAddr, player, readRawU32(player + 0x1a74u) + bonus);
    } else if (readS32(player + 0x1a30u) != 0) {
        writeS32(player + 0x1a30u, 0);
        callVoid(kStatusApplyBonusAddr, player, readRawU32(player + 0x1a74u));
    }

    if (!(readF32(player + 0x1958u) > zero) && readS32(player + 0x1a34u) != 0) {
        writeS32(player + 0x1a34u, 0);
        callVoid(kStatusExpireAAddr, player);
    }
    if (!(readF32(player + 0x1964u) > zero) && readS32(player + 0x1a38u) != 0) {
        writeS32(player + 0x1a38u, 0);
        callVoid(kStatusExpireBAddr, player);
    }
    if (!(readF32(player + 0x1904u) > zero) && readS32(player + 0x1a18u) != 0) {
        writeS32(player + 0x1a18u, 0);
    }
    if (!(readF32(player + 0x1910u) > zero) && readS32(player + 0x1a1cu) != 0) {
        writeS32(player + 0x1a1cu, 0);
    }
    if (!(readF32(player + 0x191cu) > zero) && readS32(player + 0x1a20u) != 0) {
        writeS32(player + 0x1a20u, 0);
    }
    if (!(readF32(player + 0x1940u) > zero) && readS32(player + 0x1a2cu) != 0) {
        writeS32(player + 0x1a2cu, 0);
        callVoid(kStatusExpireCAddr, player);
    }
    if (!(readF32(player + 0x19a0u) > zero) && readS32(player + 0x1a4cu) != 0) {
        writeS32(player + 0x1a4cu, 0);
        callVoid(kStatusExpireDAddr, player);
    }

    if (callS32(kPlayerCheckModeAAddr, player) == 0) {
        writeGameDataInt(readRawU32(player + 0x1a18u), 0x101e845cu);
        writeGameDataFloat(readF32(player + 0x1904u), 0x101e846cu);
        writeGameDataInt(readRawU32(player + 0x1a1cu), 0x101e847cu);
        writeGameDataFloat(readF32(player + 0x1910u), 0x101e8490u);
        writeGameDataInt(readRawU32(player + 0x1a20u), 0x101e8390u);
        writeGameDataFloat(readF32(player + 0x191cu), 0x101e83a4u);
        writeGameDataInt(readRawU32(player + 0x1a24u), 0x101e8308u);
        writeGameDataFloat(readF32(player + 0x1928u), 0x101e8368u);
        writeGameDataFloat(readF32(player + 0x1a28u), 0x101e83b8u);
        writeGameDataFloat(readF32(player + 0x1934u), 0x101e83ccu);
        writeGameDataInt(readRawU32(player + 0x1a2cu), 0x101e8318u);
        writeGameDataFloat(readF32(player + 0x1940u), 0x101e8328u);
        writeGameDataInt(readRawU32(player + 0x1a30u), 0x101e84a4u);
        writeGameDataFloat(readF32(player + 0x194cu), 0x101e84b8u);
        writeGameDataInt(readRawU32(player + 0x1a34u), 0x101e84ccu);
        writeGameDataFloat(readF32(player + 0x1958u), 0x101e84e0u);
        writeGameDataInt(readRawU32(player + 0x1a38u), 0x101e8338u);
        writeGameDataFloat(readF32(player + 0x1964u), 0x101e83e4u);
        writeGameDataInt(readRawU32(player + 0x1a3cu), 0x101e83fcu);
        writeGameDataFloat(readF32(player + 0x1970u), 0x101e8410u);
        writeGameDataInt(readRawU32(player + 0x1a40u), 0x101e837cu);
        writeGameDataFloat(readF32(player + 0x197cu), 0x101e8350u);
        writeGameDataInt(readRawU32(player + 0x1a44u), 0x101e8428u);
        writeGameDataFloat(readF32(player + 0x1988u), 0x101e8440u);
        writeGameDataInt(readRawU32(player + 0x1a48u), 0x101e84f8u);
        writeGameDataFloat(readF32(player + 0x1994u), 0x101e8510u);
        writeGameDataInt(readRawU32(player + 0x1a4cu), 0x101e852cu);
        writeGameDataFloat(readF32(player + 0x19a0u), 0x101e853cu);
    }
#else
    (void)player;
#endif
}

BOTW_EXPORT(0x02d9dd60, &updatePlayerStatusTimers_02d9dd60);

} // namespace uking
