#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u32>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<f32>>(addr);
#else
    (void)addr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<f64>>(addr);
#else
    (void)addr;
    return 0.0;
#endif
}

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline u8 readU8(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *p;
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *reinterpret_cast<const be<u32>*>(p);
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *reinterpret_cast<const be<s32>*>(p);
#else
    (void)p;
    return 0;
#endif
}

[[maybe_unused]] inline u64 readU64(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *reinterpret_cast<const be<u64>*>(p);
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *reinterpret_cast<const be<f32>*>(p);
#else
    (void)p;
    return 0.0f;
#endif
}

[[maybe_unused]] inline u8* readPtr(const u8* p) { return guestPtr(readU32(p)); }

[[maybe_unused]] inline void writeU8(u8* p, u8 val) {
#if BOTW_GUEST_LAYOUT
    *p = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU16(u8* p, u16 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u16>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU32(u8* p, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeS32(u8* p, s32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<s32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeF32(u8* p, f32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<f32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writePtr(u8* p, const u8* val) {
#if BOTW_GUEST_LAYOUT
    writeU32(p, botw::host_to_guest(val));
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline u32 guestAddrOf(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(p);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(p));
#endif
}

template <typename... Args> [[maybe_unused]] inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> [[maybe_unused]] inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> [[maybe_unused]] inline u8* callPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> [[maybe_unused]] inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

struct GuestSafeString {
    be<u32> cstr;
    be<u32> vtable;
};

template <size_t N> struct GuestBufferedSafeString {
    be<u32> cstr;
    be<u32> vtable;
    be<u32> bufferSize;
    std::array<u8, N> buf;
};

struct GuestVector3f {
    be<f32> x;
    be<f32> y;
    be<f32> z;
};

template <size_t N>
inline void initBufferedString(botw::GuestLocal<GuestBufferedSafeString<N>>& str, u32 finalVtable) {
#if BOTW_GUEST_LAYOUT
    str->cstr = botw::host_to_guest(str->buf.data());
#else
    str->cstr = 0u;
#endif
    str->vtable = 0x10263950u;
    str->bufferSize = static_cast<u32>(N);
    callVoid(0x030b0fbcu, str.ptr());
    writeU8(guestPtr(static_cast<u32>(str->cstr)), readGuestU8(0x10263a00u));
    str->vtable = finalVtable;
}

inline void loadZeroVector(GuestVector3f* outVec) {
    outVec->x = readGuestF32(0x10549dd0u);
    outVec->y = readGuestF32(0x10549dd4u);
    outVec->z = readGuestF32(0x10549dd8u);
}

inline f32 uintToFloatViaBias(u32 val, u32 biasDoubleAddr) {
    const u64 bits = (0x43300000ULL << 32u) | static_cast<u64>(val);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
}

[[maybe_unused]] inline f32 sintToFloatViaBias(s32 val, u32 biasDoubleAddr) {
    return uintToFloatViaBias(static_cast<u32>(val) ^ 0x80000000u, biasDoubleAddr);
}

[[maybe_unused]] inline s32 fctiwz(f64 value) {
    if (std::isnan(value)) {
        return static_cast<s32>(0x80000000u);
    }
    if (value >= 2147483647.0) {
        return 0x7fffffff;
    }
    if (value <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(value);
}

inline void copyWords(u8* dst, const u8* src, size_t wordCount) {
    for (size_t i = 0; i < wordCount; ++i) {
        writeU32(dst + i * 4u, readU32(src + i * 4u));
    }
}

inline u32 bindDerivedActorTarget(u8* self, u8* provider, u8* target, u32 rttiStrAddr) {
    u8* bound = callPtr(0x0378de50u, target, 0u, 0u);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, rttiStrAddr);
    }
    if (bound == nullptr ||
        callU32(readGuestU32(readU32(bound + 0xe8u) + 0x0cu), bound, guestPtr(0x10485cdcu)) == 0u) {
        callVoid(0x0378dce8u, self, nullptr, 0u);
    } else {
        callVoid(0x0378dce8u, self, bound, 0u);
    }
    writeU8(self + 0x1cu, 1u);
    u8* vec = callPtr(readGuestU32(readU32(provider) + 0x14u), provider);
    copyWords(self + 0x0cu, vec, 4u);
    return 1u;
}

inline u8* resolveActorFromSlot(u8* slotInfo, u32 rttiStrAddr, u8* linkBuf, u8** outToken) {
    u8* token = callPtr(0x0378d87cu, readU32(slotInfo));
    *outToken = token;
    u8* actor =
        callPtr(0x0378d8dcu, readU32(slotInfo), readU32(slotInfo + 4u), readU8(slotInfo + 8u));
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, rttiStrAddr);
        }
        if (callU32(readGuestU32(readU32(actor + 0xe8u) + 0x0cu), actor, guestPtr(0x10485cdcu)) ==
            0u) {
            actor = nullptr;
        }
        callVoid(0x031f9dc0u, linkBuf, actor);
    }
    return actor;
}

} // namespace

namespace uking::ui {

void initCameraAimPose(u8* self, u8* targetActor) {
    if (callU32(0x02c0f17cu, self + 0xcb8u, 1u) != 0u) {
        return;
    }
    if (targetActor != nullptr) {
        callVoid(0x03793684u, targetActor, 4u, 1u);
    }
    callVoid(0x02c09d0cu, self);

    if (readU32(self + 0xfcu) == 0u) {
        u8* flagsPtr = readPtr(self + 0x4fcu);
        if (flagsPtr == nullptr || ((readU32(flagsPtr) >> 17u) & 1u) == 0u) {
            callVoid(0x02c0f2e0u, self + 0x550u);
        }
    }

    if (callU32(0x02c06470u, self + 0x101du, 1u) == 0u) {
        return;
    }

    callVoid(0x02c0b174u, self);

    botw::GuestLocal<GuestVector3f> vecA;
    botw::GuestLocal<GuestVector3f> vecB;
    loadZeroVector(vecA.ptr());
    loadZeroVector(vecB.ptr());
    callVoid(0x02c08fc8u, self, self + 0x78cu, vecA.ptr(), vecB.ptr());

    botw::GuestLocal<std::array<u8, 56>> matBuf;
    callVoid(
        0x02e53744u, static_cast<f64>(readGuestF32(0x101bf9bcu)),
        static_cast<f64>(readGuestF32(0x101bf8e0u)), static_cast<f64>(readGuestF32(0x101bf8e8u)),
        static_cast<f64>(readGuestF32(0x10216548u)), static_cast<f64>(readGuestF32(0x1021654cu)),
        matBuf.ptr()->data(), vecA.ptr(), vecB.ptr(), guestPtr(0x10549de8u));

    static constexpr std::array<u32, 5> kPoseOffsets = {
        0x550u, 0x588u, 0x5c0u, 0x5f8u, 0x630u,
    };
    for (const u32 baseOff : kPoseOffsets) {
        copyWords(self + baseOff, matBuf.ptr()->data(), 14u);
    }

    callVoid(0x02c06488u, self + 0x101du, 1u);
    callVoid(0x02e54614u);
}

void updateWeaponElementEffects(u8* self) {
    if (self == nullptr) {
        return;
    }

    const u32 mode = callU32(0x02b5d8d0u, self);

    botw::GuestLocal<GuestSafeString> key0;
    key0->cstr = callU32(0x02b5bb20u, 0u);
    key0->vtable = 0x10263910u;
    u8* elem0 = callPtr(0x031271f0u, self + 0xbf0u, key0.ptr());

    if (mode == 0u) {
        botw::GuestLocal<GuestSafeString> tagA;
        tagA->cstr = 0x101afb2cu;
        tagA->vtable = 0x10263910u;
        callVoid(0x02b5bf10u, self, tagA.ptr(), callU32(0x0378da88u, elem0));

        u8* actor = readPtr(self + 0x398u);
        if (actor != nullptr) {
            const u8 hasActor = static_cast<u8>(callU32(0x0378da88u, elem0));
            u32 flags = readU32(actor + 0x90u);
            if (hasActor == 1u) {
                flags &= 0xfdffffffu;
            } else {
                flags |= 0x02000000u;
            }
            writeU32(actor + 0x90u, flags);
        }
    }

    key0->cstr = 0x101afb3cu;
    key0->vtable = 0x10263910u;
    callVoid(0x02b5bf10u, self, key0.ptr(), callU32(0x0378da88u, elem0));

    botw::GuestLocal<GuestSafeString> key1;
    key1->cstr = callU32(0x02b5bb20u, 1u);
    key1->vtable = 0x10263910u;
    u8* elem1 = callPtr(0x031271f0u, self + 0xbf0u, key1.ptr());
    key1->cstr = 0x101afb44u;
    key1->vtable = 0x10263910u;
    callVoid(0x02b5bf10u, self, key1.ptr(), callU32(0x0378da88u, elem1));

    if (mode != 0u) {
        static constexpr std::array<u32, 5> kSlotNames = {
            0x101afb34u, 0x101afb50u, 0x101afb5cu, 0x101afb68u, 0x101afb74u,
        };
        for (u32 i = 0u; i < static_cast<u32>(kSlotNames.size()); ++i) {
            botw::GuestLocal<GuestSafeString> slotKey;
            slotKey->cstr = callU32(0x02b5bb20u, i + 2u);
            slotKey->vtable = 0x10263910u;
            u8* elem = callPtr(0x031271f0u, self + 0xbf0u, slotKey.ptr());
            slotKey->cstr = kSlotNames[i];
            slotKey->vtable = 0x10263910u;
            callVoid(0x02b5bf10u, self, slotKey.ptr(), callU32(0x0378da88u, elem));
        }
    }
}

void destroyUiManagerBlock(u8* self, u32 deleteFlags) {
    if (self == nullptr) {
        return;
    }

    u8* sub = readPtr(self + 0x30u);
    writeU32(self + 0x00u, 0x101e9938u);
    writeU32(self + 0x04u, 0x101e9950u);
    if (sub != nullptr) {
        callVoid(readGuestU32(readU32(sub + 8u) + 0x0cu), sub, 3u);
        writeU32(self + 0x30u, 0u);
    }

    callVoid(0x02dacbccu, self + 0x2db0u, 2u);
    callVoid(0x0420cd64u, self + 0x2d50u, 1u, 0x54u, 0x02daf95cu, 0u, 0u);

    for (u32 i = 0u; i < 17u; ++i) {
        callVoid(0x037d97f0u, self + (0x2d0cu - i * 0x64u), 2u);
    }

    callVoid(0x02c5d974u, self + 0x25f4u, 2u);
    callVoid(0x02de2068u, self + 0x25e8u, 2u);
    callVoid(0x02db092cu, self + 0x25e4u, 2u);
    callVoid(0x02db047cu, self + 0x25e0u, 2u);

    const u32 selfAddr = guestAddrOf(self);
    static constexpr std::array<u32, 3> kArrayOffsets = {0x1954u, 0x0cc8u, 0x003cu};
    for (const u32 off : kArrayOffsets) {
        if ((selfAddr + off) != 0u) {
            callVoid(0x0420cd64u, self + off + 0x0cu, 200u, 16u, 0x02daf9d0u, 0u, 0u);
            callVoid(0x03625fe0u, self + off, 0u);
        }
    }

    writeU32(self + 0x04u, 0x101e9414u);
    if ((deleteFlags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u32 spawnShopItemActor(u8* outPos, u8* outMtx, u8* itemInfo) {
    const s32 kind = static_cast<s32>(callU32(0x02b26218u, itemInfo));
    u8* itemName = callPtr(0x02b26254u, itemInfo);
    if (kind == 3) {
        return 0u;
    }

    botw::GuestLocal<GuestBufferedSafeString<64>> prefixBuf;
    initBufferedString(prefixBuf, 0x101ac0e4u);
    callVoid(0x02b25ed4u, prefixBuf.ptr(), kind);

    botw::GuestLocal<GuestBufferedSafeString<64>> keyBuf;
    initBufferedString(keyBuf, 0x101ac0e4u);
    callVoid(0x02b26158u, keyBuf.ptr(), prefixBuf.ptr());

    botw::GuestLocal<be<u32>> actorNamePtr;
    *actorNamePtr.ptr() = 0u;
    callVoid(0x02e1d794u, actorNamePtr.ptr(), keyBuf.ptr(), itemName, 0u);

    callVoid(0x02b261b8u, keyBuf.ptr(), prefixBuf.ptr());
    s32 itemCount = static_cast<s32>(callU32(0x02e1d68cu, keyBuf.ptr(), itemName, 0u));
    if (itemCount < 1) {
        itemCount = -1;
    }

    botw::GuestLocal<std::array<be<u32>, 2>> extraData;
    (*extraData.ptr())[0] = 0u;
    (*extraData.ptr())[1] = 0u;

    if (kind == 0) {
        callVoid(0x0249c9d4u, extraData.ptr()->data(), itemName);
    } else if (kind == 1) {
        callVoid(0x0249ca94u, extraData.ptr()->data(), itemName);
    } else if (kind == 2) {
        callVoid(0x0249ca34u, extraData.ptr()->data(), itemName);
    }

    const f32 scale = readGuestF32(0x101ac1a0u);
    u8* mgrParam = readPtr(readGuestPtr(0x10463f6cu) + 0x10u);
    u8* resolvedName = guestPtr(static_cast<u32>(*actorNamePtr.ptr()));
    callVoid(0x02b798acu, static_cast<f64>(scale), resolvedName, outMtx, mgrParam, outPos,
             itemCount, 0u, extraData.ptr()->data(), 1u, 1u);
    return 1u;
}

u32 applyLayoutPaneValues(u8* self, u8* argObj) {
    static constexpr std::array<u32, 6> kKeyAddrs = {
        0x101ebcb8u, 0x101ebcc4u, 0x101ebcd0u, 0x101ebca4u, 0x101ebca8u, 0x101ebcb0u,
    };
    botw::GuestLocal<std::array<GuestSafeString, 6>> resolvedStrs;
    for (size_t i = 0; i < kKeyAddrs.size(); ++i) {
        botw::GuestLocal<GuestSafeString> key;
        key->cstr = kKeyAddrs[i];
        key->vtable = 0x10263910u;
        (*resolvedStrs.ptr())[i].cstr = callU32(0x02dc726cu, self, argObj, key.ptr());
        (*resolvedStrs.ptr())[i].vtable = 0x10263910u;
    }

    u32 changed = 0u;
    if (callU32(0x02dc7e54u, self, &(*resolvedStrs.ptr())[0]) != 0u) {
        changed = 1u;
    }
    if (callU32(0x02dc7e54u, self, &(*resolvedStrs.ptr())[2]) != 0u) {
        changed = 1u;
    }
    if (callU32(0x02dc7e54u, self, &(*resolvedStrs.ptr())[1]) != 0u) {
        changed = 1u;
    }
    if (callU32(0x02dc7ec0u, self, &(*resolvedStrs.ptr())[4]) != 0u) {
        changed = 1u;
    }
    if (callU32(0x02dc8000u, self, &(*resolvedStrs.ptr())[3]) != 0u) {
        changed = 1u;
    }
    if (callU32(0x02dc8000u, self, &(*resolvedStrs.ptr())[5]) != 0u) {
        changed = 1u;
    }

    callVoid(0x02dc81d8u, self, argObj);
    return changed;
}

u32 tryBindPlayerTargetA(u8* self, u8* provider) {
    u8* typePtr = callPtr(readGuestU32(readU32(provider) + 0x24u), provider);
    if (readU32(typePtr) != 0x0800001bu) {
        return 0u;
    }
    u8* target = callPtr(readGuestU32(readU32(provider) + 0x2cu), provider);
    if (target == nullptr) {
        return 0u;
    }
    callVoid(0x02b39620u, target, self + 0x24u);
    return bindDerivedActorTarget(self, provider, target, 0x101ad610u);
}

void applyActorDialogOverrides(u8* self) {
    u8* actor = callPtr(0x03798754u);
    if (actor == nullptr) {
        return;
    }

    const u8 emptyChar = readGuestU8(0x10263a00u);
    botw::GuestLocal<GuestSafeString> strVal;
    strVal->cstr = 0x10263a00u;
    strVal->vtable = 0x10263910u;

    botw::GuestLocal<GuestSafeString> keyA;
    keyA->cstr = readGuestU32(0x101aa388u);
    keyA->vtable = readGuestU32(0x101aa38cu);

    if (callU32(0x0370f324u, actor, 0x3du, strVal.ptr(), 0u, 0u, keyA.ptr(), 1u) != 0u) {
        const f64 paramF = static_cast<f64>(readGuestF32(0x101aa450u));
        if (readGuestU8(static_cast<u32>(strVal->cstr)) == emptyChar) {
            botw::GuestLocal<GuestSafeString> fallbackStr;
            fallbackStr->cstr = 0x101aa454u;
            fallbackStr->vtable = 0x10263910u;
            callVoid(0x0370dcf8u, paramF, paramF, actor, fallbackStr.ptr(), 1u, 0u, 1u);
        } else {
            callVoid(readGuestU32(static_cast<u32>(strVal->vtable) + 0x1cu), strVal.ptr());
            botw::GuestLocal<GuestSafeString> copyStr;
            copyStr->cstr = strVal->cstr;
            copyStr->vtable = 0x10263910u;
            callVoid(0x0370dcf8u, paramF, paramF, actor, copyStr.ptr(), 1u, 0u, 1u);
        }
    }

    botw::GuestLocal<GuestSafeString> keyB;
    keyB->cstr = readGuestU32(0x101aa390u);
    keyB->vtable = readGuestU32(0x101aa394u);
    if (callU32(0x0370f4fcu, actor, 0x52u, strVal.ptr(), keyB.ptr(), 1u) != 0u) {
        callVoid(readGuestU32(static_cast<u32>(strVal->vtable) + 0x1cu), strVal.ptr());
        callVoid(0x0383e88cu, readPtr(self + 0x398u), guestPtr(static_cast<u32>(strVal->cstr)), 1u,
                 0u);
    }

    botw::GuestLocal<GuestSafeString> keyC;
    keyC->cstr = readGuestU32(0x101aa390u);
    keyC->vtable = readGuestU32(0x101aa394u);
    if (callU32(0x0370f4fcu, actor, 0x55u, strVal.ptr(), keyC.ptr(), 1u) != 0u) {
        callVoid(0x03072620u);
    }
}

u32 tryBindPlayerTargetB(u8* self, u8* provider) {
    u8* typePtr = callPtr(readGuestU32(readU32(provider) + 0x24u), provider);
    if (readU32(typePtr) != 0x08000044u) {
        return 0u;
    }
    u8* target = callPtr(readGuestU32(readU32(provider) + 0x2cu), provider);
    if (target == nullptr) {
        return 0u;
    }
    return bindDerivedActorTarget(self, provider, target, 0x101ad050u);
}

void initUiSubScreenLayout(u8* self, u8* parentArg) {
    u8* layout = readPtr(self);
    if (layout != nullptr) {
        static constexpr std::array<u32, 7> kPaneNameAddrs = {
            0x102517d4u, 0x102517e4u, 0x10251810u, 0x1025181cu,
            0x102517ccu, 0x10251828u, 0x102517dcu,
        };
        for (size_t i = 0; i < kPaneNameAddrs.size(); ++i) {
            u8* pane = callPtr(0x03a2fe80u, layout, guestPtr(kPaneNameAddrs[i]), 1u);
            writePtr(self + 0x30u + static_cast<u32>(i) * 4u, pane);
        }
    }

    u8* obj4 = readPtr(self + 4u);
    if (obj4 != nullptr) {
        botw::GuestLocal<be<u32>> modeVal;
        *modeVal.ptr() = 4u;
        callVoid(0x03a2cae0u, obj4, modeVal.ptr());
    }

    botw::GuestLocal<GuestSafeString> listKey;
    listKey->cstr = 0x102517ecu;
    listKey->vtable = 0x10263910u;
    callVoid(0x0305da9cu, self + 0x4cu, parentArg, 0u, 1u, listKey.ptr());

    layout = readPtr(self);
    if (layout != nullptr) {
        u8* pane = callPtr(0x03a307b8u, layout, guestPtr(0x10251834u));
        if (pane != nullptr) {
            u8* paneMgr = readPtr(pane + 0x0cu);
            u8* group = callPtr(readGuestU32(readU32(paneMgr + 8u) + 0x5cu), paneMgr,
                                guestPtr(0x10251804u), 1u);
            if (group != nullptr) {
                u8* firstPane = callPtr(readGuestU32(readU32(group + 8u) + 0x4cu), group, 0u);
                callVoid(0x0305e0c4u, self + 0x4cu, 0u, firstPane, 1u);
            }
        }
    }
}

u32 applyShopInventoryItem(u8* self, u8* paramPack) {
    if (readU8(self + 0x94u) != 0u) {
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    u8* slotInfo = callPtr(0x02b13538u, self);
    if (readS32(slotInfo + 4u) == -1) {
        callVoid(0x031f9dc0u, linkBuf.ptr()->data(), 0u);
    } else {
        u8* token = nullptr;
        resolveActorFromSlot(slotInfo, 0x101ab57cu, linkBuf.ptr()->data(), &token);
        if (token != nullptr) {
            callVoid(0x030bb69cu, token);
        }
    }

    const u32 packed = callU32(0x030e08e8u, linkBuf.ptr()->data());
    const u32 res =
        callU32(0x03581c44u, readPtr(readGuestPtr(0x1047c390u) + 0x54u), paramPack, packed);
    writeU8(self + 0x94u, static_cast<u8>(res));
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return res;
}

void setChallengeResultLabels(u8* self, u8* labelA, u8* labelB) {
    botw::GuestLocal<std::array<u8, 76>> bufA;
    botw::GuestLocal<std::array<u8, 80>> bufB;
    callVoid(0x02f3c118u, bufA.ptr()->data(), guestPtr(0x1022b404u), labelA);
    callVoid(0x02f3c118u, bufB.ptr()->data(), guestPtr(0x1022b404u), labelB);

    botw::GuestLocal<std::array<u8, 8>> textA;
    botw::GuestLocal<std::array<u8, 8>> textB;
    callVoid(0x03a38bf4u, textA.ptr()->data());
    callVoid(0x03a38bf4u, textB.ptr()->data());
    callVoid(0x03082c70u, guestPtr(0x10531490u), bufA.ptr()->data(), textA.ptr()->data());
    callVoid(0x03082c70u, guestPtr(0x10531490u), bufB.ptr()->data(), textB.ptr()->data());

    if (readPtr(self + 0x1b70u) != nullptr) {
        botw::GuestLocal<GuestSafeString> paneA;
        paneA->cstr = 0x1022b40cu;
        paneA->vtable = 0x10263910u;
        callVoid(0x03082d88u, readPtr(self + 0x1b70u), paneA.ptr(), textA.ptr()->data());
    }
    if (readPtr(self + 0x1b74u) != nullptr) {
        botw::GuestLocal<GuestSafeString> paneB;
        paneB->cstr = 0x1022b418u;
        paneB->vtable = 0x10263910u;
        callVoid(0x03082d88u, readPtr(self + 0x1b74u), paneB.ptr(), textB.ptr()->data());
    }

    static constexpr std::array<std::pair<u32, u32>, 4> kAnimStates = {{
        {0x1b84u, 1u},
        {0x1b88u, 0u},
        {0x1b8cu, 0u},
        {0x1b90u, 0u},
    }};
    for (const auto& [off, val] : kAnimStates) {
        u8* anim = readPtr(self + off);
        if (anim != nullptr) {
            callVoid(readGuestU32(readU32(anim + 0x10u) + 0x64u), anim, val);
        }
    }
}

void showBossGaugeLabels(u8* self, u8* titleMsg, u8* subMsgA, u8* subMsgB) {
    writeU32(self + 0x1bc4u, 0x59u);
    writeU32(self + 0x1bc8u, 0x59u);
    u8* anim = readPtr(self + 0x1b68u);
    callVoid(readGuestU32(readU32(anim + 0x14u) + 0xbcu),
             static_cast<f64>(readGuestF32(0x10256d68u)), anim);

    if (readPtr(self + 0x1b7cu) != nullptr && readPtr(self + 0x1b84u) != nullptr &&
        readPtr(self + 0x1b88u) != nullptr) {
        botw::GuestLocal<GuestSafeString> paneKey;
        paneKey->vtable = 0x10263910u;

        paneKey->cstr = 0x10256d6cu;
        callVoid(0x03082d88u, readPtr(self + 0x1b7cu), paneKey.ptr(), titleMsg);
        paneKey->cstr = 0x10256d78u;
        callVoid(0x03082d88u, readPtr(self + 0x1b84u), paneKey.ptr(), subMsgA);
        paneKey->cstr = 0x10256d78u;
        callVoid(0x03082d88u, readPtr(self + 0x1b88u), paneKey.ptr(), subMsgB);
    }

    if (readPtr(self + 0x1ba0u) != nullptr && readPtr(self + 0x1ba4u) != nullptr &&
        readPtr(self + 0x1b9cu) != nullptr) {
        static constexpr std::array<std::pair<u32, u32>, 7> kAnims = {{
            {0x1ba0u, 1u},
            {0x1ba4u, 1u},
            {0x1b9cu, 0u},
            {0x1ba8u, 0u},
            {0x1bacu, 0u},
            {0x1bb0u, 0u},
            {0x1bb4u, 0u},
        }};
        for (const auto& [off, val] : kAnims) {
            u8* paneAnim = readPtr(self + off);
            callVoid(readGuestU32(readU32(paneAnim + 0x10u) + 0x64u), paneAnim, val);
        }
    }
}

u8* findChildActionActor(u8* self, u8* suffixName) {
    u8* owner = readPtr(self + 4u);
    u8* mgr = callPtr(readGuestU32(readU32(owner + 0xe8u) + 0x32cu), owner);
    if (mgr == nullptr) {
        return nullptr;
    }

    botw::GuestLocal<GuestBufferedSafeString<64>> nameBuf;
    initBufferedString(nameBuf, 0x101ac87cu);

    botw::GuestLocal<std::array<u8, 20>> pathBuf;
    u8* strObj = callPtr(0x030afd4cu, pathBuf.ptr()->data(), nameBuf.ptr());
    u8* splitObj = callPtr(0x030afc14u, strObj, guestPtr(0x101ac9ccu));

    botw::GuestLocal<std::array<u8, 4>> suffixHolder;
    writePtr(suffixHolder.ptr()->data(), suffixName);

    botw::GuestLocal<std::array<u8, 32>> prefixStr;
    if (callU32(0x030af5b4u, splitObj, prefixStr.ptr()->data()) != 0u) {
        u8* prefixArg = (readU8(prefixStr.ptr()->data()) == 0u) ? nullptr : prefixStr.ptr()->data();
        callVoid(0x030b06f8u, suffixHolder.ptr()->data(), prefixArg, readU32(splitObj + 4u));
    }
    callVoid(0x030af868u, splitObj);

    botw::GuestLocal<std::array<u8, 12>> tempObj;
    callVoid(0x030af204u, tempObj.ptr()->data(), 0u);

    u8* linkPtr = callPtr(0x031271f0u, mgr, nameBuf.ptr());
    u8* found = callPtr(0x0378de50u, linkPtr, 0u, readPtr(self + 4u));
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, 0x101ac8dcu);
    }
    if (found == nullptr ||
        callU32(readGuestU32(readU32(found + 0xe8u) + 0x0cu), found, guestPtr(0x10485cdcu)) == 0u) {
        return nullptr;
    }
    return found;
}

void readActorScaledOffset(u8* self, u8* outVec) {
    u8* slotInfo = callPtr(0x02b7da58u, readPtr(self + 0x40u), self + 0x48u);
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    if (readS32(slotInfo + 4u) == -1) {
        callVoid(0x031f9dc0u, linkBuf.ptr()->data(), 0u);
    } else {
        u8* token = nullptr;
        resolveActorFromSlot(slotInfo, 0x101b09c4u, linkBuf.ptr()->data(), &token);
        if (token != nullptr) {
            callVoid(0x030bb69cu, token);
        }
    }

    botw::GuestLocal<GuestVector3f> posVec;
    callVoid(0x02b6659cu, posVec.ptr(), readPtr(self + 0x40u));
    const f32 scale = readGuestF32(0x101b0ac0u);
    writeF32(outVec + 0u, static_cast<f32>(posVec->x) * scale);
    writeF32(outVec + 4u, static_cast<f32>(posVec->y) * scale);
    writeF32(outVec + 8u, static_cast<f32>(posVec->z) * scale);
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

void resolveNamedActorLink(u8* self) {
    callVoid(0x0378da14u, self + 0x20u);
    callVoid(0x0378da14u, self + 0x2cu);
    u8* actorHandle = callPtr(0x031f6990u, readPtr(self));
    callVoid(0x0378dc60u, self + 0x20u, actorHandle);
    if (callU32(0x0378da88u, self + 0x20u) == 0u) {
        return;
    }

    writeU32(self + 0x38u, 0u);
    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = 0x101cd1a8u;
    keyStr->vtable = 0x10263910u;
    u8* subObj = callPtr(0x0339a6f8u, self + 0x20u, keyStr.ptr(), self + 0x14u, self + 0x38u);
    u8* procMgr = readGuestPtr(0x1047c244u);

    if (subObj != nullptr) {
        botw::GuestLocal<std::array<u8, 12>> linkBuf;
        callVoid(0x03138570u, subObj, linkBuf.ptr()->data());
        if (readU32(linkBuf.ptr()->data() + 4u) != 0u) {
            callVoid(0x030e005cu, linkBuf.ptr()->data(), self + 0x2cu);
        }
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return;
    }

    if (readU8(readPtr(self + 0x14u)) != readGuestU8(0x10263a00u) && procMgr != nullptr) {
        botw::GuestLocal<std::array<u8, 140>> createArgBuf;
        callVoid(0x03392b9cu, createArgBuf.ptr()->data(), self + 0x14u);

        botw::GuestLocal<std::array<be<u32>, 9>> createParams;
        (*createParams.ptr())[0] = 0x0000ffffu;
        (*createParams.ptr())[1] = 0x03392d48u;
        (*createParams.ptr())[2] = 0x0000000du;
        (*createParams.ptr())[5] = 0x101cd190u;
        (*createParams.ptr())[6] = guestAddrOf(createArgBuf.ptr()->data());
        (*createParams.ptr())[7] = 0x0000ffffu;
        (*createParams.ptr())[8] = 0x03392d48u;

        callVoid(0x0378fac4u, procMgr, createParams.ptr()->data() + 5,
                 createParams.ptr()->data() + 2);

        botw::GuestLocal<std::array<u8, 12>> tempLink;
        if (callU32(0x0378da88u, tempLink.ptr()->data()) != 0u) {
            callVoid(0x0378dc60u, self + 0x2cu, tempLink.ptr()->data());
        }
        callVoid(0x0378da14u, tempLink.ptr()->data());
    }
}

u8* findUiResourceEntry(u8* keyStr, u8* paramB, u32 usePrimary) {
    u8* mgr = readGuestPtr(0x1046d5b0u);
    if (mgr == nullptr) {
        return nullptr;
    }

    if (usePrimary == 0u) {
        callVoid(readGuestU32(readU32(keyStr + 4u) + 0x1cu), keyStr);
        return callPtr(0x032042d0u, mgr, readPtr(keyStr), paramB);
    }

    botw::GuestLocal<GuestSafeString> tag;
    tag->cstr = 0x102126c4u;
    tag->vtable = 0x10263910u;
    callVoid(0x032002d4u, mgr, 1u, tag.ptr());
    writeU32(mgr + 0x730u, readU32(mgr + 0x730u) | 0x800u);
    callVoid(readGuestU32(readU32(keyStr + 4u) + 0x1cu), keyStr);

    u8* namePtr = readPtr(keyStr);
    if (readU8(mgr + 0x706u) != 0u) {
        return nullptr;
    }

    u8* res = callPtr(0x032165a8u, readPtr(readPtr(mgr + 0x6fcu)), namePtr, paramB,
                      readU8(mgr + 0x704u), 1u, 1u);
    if (res != nullptr && readU8(mgr + 0x705u) != 0u) {
        callVoid(0x032165a8u, readPtr(readPtr(mgr + 0x700u)), namePtr, paramB, readU8(mgr + 0x704u),
                 1u, 1u);
    }
    return res;
}

void setChallengeMedalVisibility(u8* self, s32 stage) {
    if (stage < 0 || stage > 3) {
        return;
    }

    callVoid(0x02ece608u, self + 0xb8u, stage >= 1 ? 1u : 0u);
    callVoid(0x02ece608u, self + 0xacu, stage >= 1 ? 1u : 0u);
    callVoid(0x02ece608u, self + 0xc4u, stage >= 2 ? 1u : 0u);
    u8* anim = readPtr(self + 0xd4u);
    callVoid(readGuestU32(readU32(anim + 0x10u) + 0x64u), anim, stage >= 3 ? 1u : 0u);
}

void initMinimapWidgets(u8* self, u8* rootPane) {
    if (rootPane == nullptr) {
        return;
    }
    writePtr(self, rootPane);

    static constexpr std::array<std::pair<u32, u32>, 3> kRootPanes = {{
        {0x10227eccu, 0x04u},
        {0x10227e88u, 0x08u},
        {0x10227ed8u, 0x10u},
    }};
    for (const auto& [nameAddr, fieldOff] : kRootPanes) {
        u8* pane = callPtr(0x03a2fe80u, readPtr(self), guestPtr(nameAddr), 0u);
        writePtr(self + fieldOff, pane);
        if (pane != nullptr) {
            callVoid(readGuestU32(readU32(pane + 0x14u) + 0xccu), pane);
        }
    }

    u8* subPane = callPtr(0x03a307b8u, readPtr(self), guestPtr(0x10227ebcu));
    callVoid(0x02f0974cu, self + 0x14u, subPane);
    if (subPane != nullptr) {
        u8* childPane = callPtr(0x03a2fe80u, subPane, guestPtr(0x10227ee8u), 1u);
        writePtr(self + 0x0cu, childPane);
        if (childPane != nullptr) {
            callVoid(readGuestU32(readU32(childPane + 0x14u) + 0xccu), childPane);
        }
    }

    callVoid(0x02ecfbf0u, self + 0x24u, callPtr(0x03a307b8u, readPtr(self), guestPtr(0x10227ef4u)));
    callVoid(0x02ed0df4u, self + 0x30u, callPtr(0x03a307b8u, readPtr(self), guestPtr(0x10227eb0u)));

    u8* paneA = callPtr(0x03a307b8u, readPtr(self), guestPtr(0x10227e90u));
    u8* paneB = callPtr(0x03a307b8u, readPtr(self), guestPtr(0x10227ea0u));
    callVoid(0x02e6b73cu, self + 0x44u, paneA, paneB);
}

void initUiFontResourceTable(u8* self) {
    static constexpr std::array<u32, 12> kFontNames = {
        0x10219814u, 0x1021981cu, 0x1021983cu, 0x10219848u, 0x10219884u, 0x1021982cu,
        0x10219894u, 0x102198b0u, 0x102198d8u, 0x10219854u, 0x10219900u, 0x10219938u,
    };
    botw::GuestLocal<GuestSafeString> key;
    key->vtable = 0x10263910u;
    for (u32 i = 0u; i < static_cast<u32>(kFontNames.size()); ++i) {
        key->cstr = kFontNames[i];
        callVoid(0x02e9d274u, self + 0x6e0u + i * 0x50u, key.ptr());
    }
}

BOTW_EXPORT(0x02c0b208, &initCameraAimPose);
BOTW_EXPORT(0x02b5dab8, &updateWeaponElementEffects);
BOTW_EXPORT(0x02dacc50, &destroyUiManagerBlock);
BOTW_EXPORT(0x02b26754, &spawnShopItemActor);
BOTW_EXPORT(0x02dc83b0, &applyLayoutPaneValues);
BOTW_EXPORT(0x02b373ec, &tryBindPlayerTargetA);
BOTW_EXPORT(0x02b07c98, &applyActorDialogOverrides);
BOTW_EXPORT(0x02b3464c, &tryBindPlayerTargetB);
BOTW_EXPORT(0x03013e48, &initUiSubScreenLayout);
BOTW_EXPORT(0x02b14744, &applyShopInventoryItem);
BOTW_EXPORT(0x02f3af3c, &setChallengeResultLabels);
BOTW_EXPORT(0x03032154, &showBossGaugeLabels);
BOTW_EXPORT(0x02b2f48c, &findChildActionActor);
BOTW_EXPORT(0x02b7eaa0, &readActorScaledOffset);
BOTW_EXPORT(0x02c82948, &resolveNamedActorLink);
BOTW_EXPORT(0x02e1d978, &findUiResourceEntry);
BOTW_EXPORT(0x02f1dad4, &setChallengeMedalVisibility);
BOTW_EXPORT(0x02f2785c, &initMinimapWidgets);
BOTW_EXPORT(0x02ea1110, &initUiFontResourceTable);

} // namespace uking::ui
