#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cstdint>
#include <utility>

namespace {

namespace detail_ksysUnit0317fa4c {

constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;
constexpr u32 kEmptyCharAddr = 0x10263a00u;
constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kPerceptionMgrAddr = 0x1046ce60u;

inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

inline u8 readU8(const u8* p) { return *p; }

inline u32 readU32(const u8* p) { return static_cast<u32>(*reinterpret_cast<const be<u32>*>(p)); }

inline s32 readS32(const u8* p) { return static_cast<s32>(*reinterpret_cast<const be<s32>*>(p)); }

inline u8* readPtr(const u8* p) { return static_cast<u8*>(*reinterpret_cast<const gptr<u8>*>(p)); }

inline void writeU8(u8* p, u8 val) { *p = val; }

inline void writeU16(u8* p, u16 val) { *reinterpret_cast<be<u16>*>(p) = val; }

inline void writeU32(u8* p, u32 val) { *reinterpret_cast<be<u32>*>(p) = val; }

inline void writeF32(u8* p, f32 val) { *reinterpret_cast<be<f32>*>(p) = val; }

inline f32 bitsToF32(u32 bits) { return std::bit_cast<f32>(bits); }

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline s32 callS32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0;
#endif
}

template <typename... Args> inline f32 callF32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0f;
#endif
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

inline bool compareSafeStringLiteral(u8* strObj, u32 literalAddr) {
    botw::GuestLocal<std::array<u8, 8>> cmpBuf;
    u8* cmp = cmpBuf.ptr()->data();
    writeU32(cmp + 0x00u, literalAddr);
    writeU32(cmp + 0x04u, kSafeStringVtblAddr);

    callVoid(readGuestU32(readU32(strObj + 0x04u) + 0x1cu), strObj);
    callVoid(readGuestU32(readU32(strObj + 0x04u) + 0x1cu), strObj);
    u8* sA = readPtr(strObj + 0x00u);
    callVoid(readGuestU32(readU32(cmp + 0x04u) + 0x1cu), cmp);
    u8* sB = readPtr(cmp + 0x00u);
    if (sA == sB) {
        return true;
    }

    const u8 emptyChar = readGuestU8(kEmptyCharAddr);
    sA = readPtr(strObj + 0x00u);
    sB = readPtr(cmp + 0x00u);
    for (u32 i = 0u; i < 0x80001u; ++i) {
        const u8 ca = readU8(sA + i);
        const u8 cb = readU8(sB + i);
        if (ca != cb) {
            return false;
        }
        if (ca == emptyChar) {
            return true;
        }
    }
    return false;
}

} // namespace detail_ksysUnit0317fa4c

} // namespace

namespace ksys {

u32 initPerceptionConfig_0317c674(u8* self, u8* cfg) {
    using namespace detail_ksysUnit0317fa4c;

    if (readPtr(self + 0x220u) == nullptr) {
        return 0u;
    }

    callVoid(0x03178908u, self + 0x04u);

    u8* actor = readPtr(self + 0x220u);
    u8* model = readPtr(actor + 0x330u);
    const bool hasModel = (model != nullptr);
    const u8 emptyChar = readGuestU8(kEmptyCharAddr);

    u8* mainBoneStr = hasModel ? readPtr(cfg + 0x1cu) : nullptr;
    if (!hasModel || mainBoneStr == nullptr || readU8(readPtr(mainBoneStr + 0x00u)) == emptyChar) {
        writeU16(self + 0x174u, 0xffffu);
        writeU16(self + 0x176u, 0xffffu);
    } else {
        callVoid(0x0398863cu, self + 0x178u, model, mainBoneStr);
    }

    u8* slotsBase = self + 0x24u;
    for (u32 i = 0u; i < 4u; ++i) {
        u8* slot = slotsBase + i * 0x54u;
        if (!hasModel) {
            writeU16(slot + 0x30u, 0xffffu);
            writeU16(slot + 0x32u, 0xffffu);
            writeU8(slot + 0x50u, 0u);
            continue;
        }
        u8* boneStr = readPtr(cfg + i * 4u);
        if (boneStr == nullptr || readU8(readPtr(boneStr + 0x00u)) == emptyChar) {
            writeU16(slot + 0x30u, 0xffffu);
            writeU16(slot + 0x32u, 0xffffu);
            writeU8(slot + 0x50u, 0u);
        } else {
            callVoid(0x0398863cu, slot + 0x34u, readPtr(readPtr(self + 0x220u) + 0x330u), boneStr);
            writeU8(slot + 0x50u, 1u);
        }
    }

    writeU32(self + 0x244u, readU32(cfg + 0xa8u));
    writeU32(self + 0x248u, readU32(cfg + 0xacu));

    const u32 defaultScalarBits = readGuestU32(0x1028b4b4u);

    u8* s0 = readPtr(self + 0x1c4u);
    if (readGuestU32(0x10486c58u) == 0u) {
        writeGuestU32(0x10486c58u, 1u);
        writeGuestU32(0x104927ccu, 0x1028b440u);
    }
    if (s0 != nullptr &&
        callS32(readGuestU32(readU32(s0 + 0x38u) + 0x0cu), s0, guestPtr(0x104927ccu)) != 0) {
        callVoid(0x03181450u, s0, readU32(cfg + 0x98u));
        const u8 bB3 = readU8(cfg + 0xb3u);
        const u32 v34 = readU32(cfg + 0x34u);
        const u32 v38 = readU32(cfg + 0x38u);
        const u32 v3c = readU32(cfg + 0x3cu);
        const u32 v40 = readU32(cfg + 0x40u);
        const u32 v44 = readU32(cfg + 0x44u);
        const u32 v48 = readU32(cfg + 0x48u);
        const u32 v4c = readU32(cfg + 0x4cu);
        const u32 v50 = readU32(cfg + 0x50u);
        const u32 v54 = readU32(cfg + 0x54u);
        const u32 v58 = readU32(cfg + 0x58u);
        const u32 v5c = readU32(cfg + 0x5cu);
        const u32 v60 = readU32(cfg + 0x60u);
        const u32 v64 = readU32(cfg + 0x64u);
        const u32 v68 = readU32(cfg + 0x68u);
        const u32 v6c = readU32(cfg + 0x6cu);
        const u32 v70 = readU32(cfg + 0x70u);

        writeU32(s0 + 0x5cu, v34);
        writeU32(s0 + 0x60u, v38);
        writeU32(s0 + 0x64u, v3c);
        writeU32(s0 + 0x68u, v40);
        writeU32(s0 + 0x6cu, v44);
        writeU32(s0 + 0x70u, v48);
        writeF32(s0 + 0x74u, callF32(0x04210d48u, bitsToF32(v38)));

        writeU32(s0 + 0x78u, v4c);
        writeU32(s0 + 0x7cu, v50);
        writeU32(s0 + 0x80u, v54);
        writeU32(s0 + 0x84u, v58);
        writeU32(s0 + 0x88u, v5c);
        writeU32(s0 + 0x8cu, v60);
        writeF32(s0 + 0x90u, callF32(0x04210d48u, bitsToF32(v50)));

        writeU32(s0 + 0x94u, v64);
        writeU32(s0 + 0x98u, v68);
        writeU8(s0 + 0x9cu, bB3);
        writeU32(s0 + 0xa0u, v6c);
        writeU32(s0 + 0xa4u, v70);
        writeF32(s0 + 0xa8u, callF32(0x04210d48u, bitsToF32(v70)));

        writeU32(s0 + 0x30u, defaultScalarBits);
        writeU32(s0 + 0x48u, readU32(self + 0x220u));
        if (readU8(cfg + 0xb2u) != 0u) {
            writeU8(s0 + 0x35u, 1u);
        }
    }

    u8* s1 = readPtr(self + 0x1c8u);
    if (readGuestU32(0x1048ba58u) == 0u) {
        writeGuestU32(0x1048ba58u, 1u);
        writeGuestU32(0x104927d0u, 0x1028b440u);
    }
    if (s1 != nullptr &&
        callS32(readGuestU32(readU32(s1 + 0x38u) + 0x0cu), s1, guestPtr(0x104927d0u)) != 0) {
        callVoid(0x03181450u, s1, readU32(cfg + 0x9cu));
        writeU32(s1 + 0x3cu, readU32(cfg + 0x74u));
        writeU32(s1 + 0x40u, readU32(cfg + 0x78u));
        writeU32(s1 + 0x44u, readU32(cfg + 0x7cu));
        writeU32(s1 + 0x48u, readU32(cfg + 0x80u));
        writeU32(s1 + 0x4cu, readU32(cfg + 0x88u));
        writeU32(s1 + 0x50u, readU32(cfg + 0x84u));
        writeU32(s1 + 0x30u, defaultScalarBits);
        if (readU8(cfg + 0xb2u) != 0u) {
            writeU8(s1 + 0x35u, 1u);
        }
    }

    u8* s2 = readPtr(self + 0x1ccu);
    if (readGuestU32(0x1048cd80u) == 0u) {
        writeGuestU32(0x1048cd80u, 1u);
        writeGuestU32(0x104927d4u, 0x1028b440u);
    }
    if (s2 != nullptr &&
        callS32(readGuestU32(readU32(s2 + 0x38u) + 0x0cu), s2, guestPtr(0x104927d4u)) != 0) {
        callVoid(0x03181450u, s2, readU32(cfg + 0xa0u));
        const u32 v8c = readU32(cfg + 0x8cu);
        const u32 v90 = readU32(cfg + 0x90u);
        writeU32(s2 + 0x3cu, v8c);
        writeU32(s2 + 0x40u, v90);
        writeF32(s2 + 0x44u, callF32(0x04210d48u, bitsToF32(v90)));
        writeU32(s2 + 0x30u, defaultScalarBits);
        if (readU8(cfg + 0xb2u) != 0u) {
            writeU8(s2 + 0x35u, 1u);
        }
    }

    u8* s3 = readPtr(self + 0x1d0u);
    if (readGuestU32(0x1048ba5cu) == 0u) {
        writeGuestU32(0x104927d8u, 0x1028b440u);
        writeGuestU32(0x1048ba5cu, 1u);
    }
    if (s3 != nullptr &&
        callS32(readGuestU32(readU32(s3 + 0x38u) + 0x0cu), s3, guestPtr(0x104927d8u)) != 0) {
        callVoid(0x03181450u, s3, readU32(cfg + 0xa4u));
        writeU32(s3 + 0x30u, defaultScalarBits);
        writeU32(s3 + 0x3cu, readU32(cfg + 0x94u));
        if (readU8(cfg + 0xb2u) != 0u) {
            writeU8(s3 + 0x35u, 1u);
        }
    }

    writeU32(self + 0x22cu, readU32(cfg + 0x2cu));
    callVoid(0x0317c440u, self);

    writeU8(self + 0x26eu, readU8(cfg + 0xb0u));
    writeU8(self + 0x26du, readU8(cfg + 0xb1u));
    writeU32(self + 0x214u, readU32(cfg + 0x20u));
    writeU32(self + 0x218u, readU32(cfg + 0x24u));
    writeU32(self + 0x21cu, readU32(cfg + 0x28u));

    if (u8* curActor = readPtr(self + 0x220u); curActor != nullptr) {
        callVoid(0x03c6fe5cu, curActor + 0x1f8u, self + 0x194u);
        writeU32(self + 0x210u, readU32(self + 0x1c0u));
        writeU32(self + 0x20cu, readU32(self + 0x1b0u));
        writeU32(self + 0x208u, readU32(self + 0x1a0u));
    }

    u8* srcStrObj = readPtr(cfg + 0x18u);
    u8* dstStr = readPtr(self + 0x1dcu);
    if (srcStrObj == nullptr) {
        writeU8(dstStr, emptyChar);
    } else {
        callVoid(readGuestU32(readU32(srcStrObj + 0x04u) + 0x1cu), srcStrObj);
        u8* srcStr = readPtr(srcStrObj + 0x00u);
        if (dstStr != srcStr) {
            callVoid(readGuestU32(readU32(srcStrObj + 0x04u) + 0x1cu), srcStrObj);
            u8* scan = readPtr(srcStrObj + 0x00u);
            s32 len = 0;
            while (readU8(scan) != emptyChar) {
                len += 1;
                scan += 1;
                if (len > 0x80000) {
                    len = 0;
                    break;
                }
            }
            const s32 cap = readS32(self + 0x1e4u);
            if (len >= cap) {
                len = cap - 1;
            }
            callVoid(kOSBlockMoveAddr, dstStr, srcStr, static_cast<u32>(len), 0u);
            writeU8(dstStr + len, emptyChar);
        }
    }

    writeU32(self + 0x228u, readU32(cfg + 0x30u));

    u8* key5 = readPtr(cfg + 0x14u);
    u8* mgr = readGuestPtr(kPerceptionMgrAddr);
    if (key5 == nullptr || mgr == nullptr) {
        writeU32(self + 0x250u, 0u);
        writeU32(self + 0x254u, 0u);
    } else {
        callVoid(readGuestU32(readU32(key5 + 0x04u) + 0x1cu), key5);
        const u32 entryVal = callU32(0x0317a5ccu, mgr, readPtr(key5 + 0x00u));
        writeU32(self + 0x254u, entryVal);
        writeU32(self + 0x250u, entryVal);
    }

    mgr = readGuestPtr(kPerceptionMgrAddr);
    u8* key4 = readPtr(cfg + 0x10u);
    if (mgr != nullptr) {
        writeU32(self + 0x25cu, 0u);
    }
    callVoid(readGuestU32(readU32(key4 + 0x04u) + 0x1cu), key4);
    const u32 mapVal = callU32(0x0317a664u, mgr, readPtr(key4 + 0x00u));
    writeU32(self + 0x25cu, mapVal);
    writeU32(self + 0x258u, mapVal);

    if (compareSafeStringLiteral(self + 0x1dcu, 0x1028b384u)) {
        writeU32(self + 0x268u, readU32(self + 0x268u) | 1u);
    } else {
        writeU32(self + 0x268u, 0u);
    }
    writeU8(self + 0x26fu, 0u);
    writeU32(self + 0x234u, readGuestU32(0x1028b380u));
    callVoid(0x0317c528u, self);
    return 1u;
}

} // namespace ksys

BOTW_EXPORT(0x0317c674, &ksys::initPerceptionConfig_0317c674);
