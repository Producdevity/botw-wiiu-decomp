#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cstdint>
#include <utility>

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_02c3173c_part2 {

constexpr u32 kVtblSafeString = 0x10263910u;
constexpr u32 kVtblBufferedSafeString = 0x10263950u;
constexpr u32 kVtblStageNameBuf = 0x101c14c4u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kFnOSBlockMove = 0x04004fd0u; // relocated 0x0434bff8
constexpr u32 kFnDivI64 = 0x04211df0u;

inline u8* guestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* guestConstOffset(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline s32 readGuestS32(u32 addr) {
    return static_cast<s32>(*botw::guest_to_host<const botw::be<s32>>(addr));
}

inline u64 readGuestU64(u32 addr) {
    return static_cast<u64>(*botw::guest_to_host<const botw::be<u64>>(addr));
}

inline f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

inline u8* readGuestPtr(u32 addr) { return *botw::guest_to_host<const botw::gptr<u8>>(addr); }

inline void writeGuestU8(u32 addr, u8 val) { *botw::guest_to_host<u8>(addr) = val; }

inline void writeGuestU32(u32 addr, u32 val) { *botw::guest_to_host<botw::be<u32>>(addr) = val; }

inline void writeGuestS32(u32 addr, s32 val) { *botw::guest_to_host<botw::be<s32>>(addr) = val; }

inline u8 readU8(const u8* base, u32 off) { return *guestConstOffset(base, off); }

inline u16 readU16(const u8* base, u32 off) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(guestConstOffset(base, off)));
}

inline u32 readU32(const u8* base, u32 off) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(guestConstOffset(base, off)));
}

inline s32 readS32(const u8* base, u32 off) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(guestConstOffset(base, off)));
}

inline u8* readPtr(const u8* base, u32 off) {
    return *reinterpret_cast<const botw::gptr<u8>*>(guestConstOffset(base, off));
}

inline void writeU8(u8* base, u32 off, u8 val) { *guestOffset(base, off) = val; }

inline void writeU16(u8* base, u32 off, u16 val) {
    *reinterpret_cast<botw::be<u16>*>(guestOffset(base, off)) = val;
}

inline void writeU32(u8* base, u32 off, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(guestOffset(base, off)) = val;
}

inline void writeS32(u8* base, u32 off, s32 val) {
    *reinterpret_cast<botw::be<s32>*>(guestOffset(base, off)) = val;
}

inline void writePtr(u8* base, u32 off, u8* val) {
    *reinterpret_cast<botw::gptr<u8>*>(guestOffset(base, off)) = val;
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8 callU8(u32 target, Args&&... args) {
    return botw::abi::call<u8>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 target, Args&&... args) {
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u64 callU64(u32 target, Args&&... args) {
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
}

template <typename R, typename... Args>
inline R vcallAt(const u8* obj, u32 vptrOff, u32 slotOff, Args&&... args) {
    const u32 vtbl = readU32(obj, vptrOff);
    const u32 fnAddr = readGuestU32(vtbl + slotOff);
    return botw::abi::call<R>(fnAddr, const_cast<u8*>(obj), std::forward<Args>(args)...);
}

inline f32 f32MulStrict(f32 a, f32 b) {
    volatile f32 res = a * b;
    return res;
}

inline void vcallSafeStrTerm(u8* strObj) { vcallAt<void>(strObj, 0x04u, 0x1cu); }

inline s32 safeStrLen(const u8* str, u8 nullChar) {
    s32 len = 0;
    while (*str != nullChar) {
        ++len;
        ++str;
        if (len > 0x80000) {
            return 0;
        }
    }
    return len;
}

inline bool inlinedSafeStringEquals(u8* lhsObj, u32 literalAddr, u8 nullChar) {
    botw::GuestLocal<std::array<u8, 8>> rhsLocal{};
    u8* const rhs = rhsLocal.ptr()->data();
    writeU32(rhs, 0x00u, literalAddr);
    writeU32(rhs, 0x04u, kVtblSafeString);

    vcallSafeStrTerm(lhsObj);
    vcallSafeStrTerm(lhsObj);
    const u32 lhsTop = readU32(lhsObj, 0x00u);
    vcallSafeStrTerm(rhs);
    const u32 rhsTop = readU32(rhs, 0x00u);
    if (lhsTop == rhsTop) {
        return true;
    }
    const u8* pL = readPtr(lhsObj, 0x00u);
    const u8* pR = readPtr(rhs, 0x00u);
    for (s32 rem = 0x80001; rem != 0; --rem) {
        if (*pL != *pR) {
            return false;
        }
        if (*pL == nullChar) {
            return true;
        }
        ++pL;
        ++pR;
    }
    return false;
}

inline bool inlinedStartsWith(const u8* str, u32 prefixAddr, u8 nullChar) {
    const u8* pfx = guestPtr(prefixAddr);
    if (*pfx == nullChar) {
        return true;
    }
    if (*str != *pfx) {
        return false;
    }
    ++pfx;
    ++str;
    while (*pfx != nullChar) {
        if (*str != *pfx) {
            return false;
        }
        ++pfx;
        ++str;
    }
    return true;
}

inline bool inlinedEndsWith(u8* lhsObj, u32 suffixAddr, u8 nullChar) {
    botw::GuestLocal<std::array<u8, 8>> rhsLocal{};
    u8* const rhs = rhsLocal.ptr()->data();
    writeU32(rhs, 0x00u, suffixAddr);
    writeU32(rhs, 0x04u, kVtblSafeString);

    vcallSafeStrTerm(rhs);
    const u8* const suffix = readPtr(rhs, 0x00u);
    s32 suffixLen = 0;
    for (const u8* p = suffix; *p != nullChar; ++p) {
        ++suffixLen;
        if (suffixLen > 0x80000) {
            return true;
        }
    }
    if (suffixLen == 0) {
        return true;
    }
    const u8* const lhsBase = readPtr(lhsObj, 0x00u);
    vcallSafeStrTerm(lhsObj);
    const s32 lhsLen = safeStrLen(readPtr(lhsObj, 0x00u), nullChar);
    if (suffixLen > lhsLen) {
        return false;
    }
    const u8* const tail = guestConstOffset(lhsBase, static_cast<u32>(lhsLen - suffixLen));
    for (s32 i = 0; i < suffixLen; ++i) {
        if (tail[i] != suffix[i]) {
            return false;
        }
    }
    return true;
}

inline void copySafeStrToField(u32 dstAddr, s32 dstCap, u8* srcObj, u8 nullChar) {
    vcallSafeStrTerm(srcObj);
    const u32 srcAddr = readU32(srcObj, 0x00u);
    if (dstAddr == srcAddr) {
        return;
    }
    vcallSafeStrTerm(srcObj);
    s32 len = safeStrLen(readPtr(srcObj, 0x00u), nullChar);
    if (len >= dstCap) {
        len = dstCap - 1;
    }
    callVoid(kFnOSBlockMove, dstAddr, srcAddr, static_cast<u32>(len), 0u);
    writeU8(guestPtr(dstAddr + static_cast<u32>(len)), 0x00u, nullChar);
}

inline void copyLiteralToField(u32 dstAddr, s32 dstCap, u32 literalAddr, u8 nullChar) {
    botw::GuestLocal<std::array<u8, 8>> srcLocal{};
    u8* const srcObj = srcLocal.ptr()->data();
    writeU32(srcObj, 0x00u, literalAddr);
    writeU32(srcObj, 0x04u, kVtblSafeString);
    copySafeStrToField(dstAddr, dstCap, srcObj, nullChar);
}

inline void recordStageProgressTag(u8* self, u32 tagAddr) {
    botw::GuestLocal<std::array<u8, 8>> tagLocal{};
    u8* const tag = tagLocal.ptr()->data();
    writeU32(tag, 0x00u, tagAddr);
    writeU32(tag, 0x04u, kVtblSafeString);
    callVoid(0x03622b7cu, guestOffset(self, 0x360u), tag);
}

} // namespace detail_02c3173c_part2
#endif

void processGameSceneStageRequest_02c23ef4(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02c3173c_part2;

    writeGuestU8(0x10463e68u, 0u);

    u8* const stateA = callPtr(0x03625f14u, guestOffset(self, 0x190u));
    const u32 vtblA = readGuestU32(0x1051279cu);
    const u32 curIdA = vcallAt<u32>(stateA, 0x08u, 0x14u);
    const u32 targetIdA = botw::abi::call<u32>(readGuestU32(vtblA + 0x14u), guestPtr(0x10512794u));
    const bool isStateA = (curIdA == targetIdA);

    u8* const stateB = callPtr(0x03625f14u, guestOffset(self, 0x190u));
    const u32 vtblB = readGuestU32(0x105127ccu);
    const u32 curIdB = vcallAt<u32>(stateB, 0x08u, 0x14u);
    const u32 targetIdB = botw::abi::call<u32>(readGuestU32(vtblB + 0x14u), guestPtr(0x105127c4u));
    const bool isNotStateB = (curIdB != targetIdB);

    const u8 nullChar = readGuestU8(kNullCharAddr);
    if (!isStateA && isNotStateB) {
        return;
    }

    if (readU8(readPtr(self, 0x04u), 0x00u) != nullChar) {
        u8* const reqNameObj = guestOffset(self, 0x04u);
        u8 hasPendingPause = 0u;
        if (readU8(self, 0x111u) == 0u) {
            if (isStateA) {
                if (inlinedSafeStringEquals(reqNameObj, 0x101c1f64u, nullChar)) {
                    writeGuestU8(0x10463e68u, 1u);
                } else if (inlinedSafeStringEquals(reqNameObj, 0x101c1f5cu, nullChar)) {
                    callVoid(0x02c36454u);
                } else {
                    botw::GuestLocal<std::array<u8, 0x10c>> nameBufLocal{};
                    u8* const nameBuf = nameBufLocal.ptr()->data();
                    writePtr(nameBuf, 0x00u, guestOffset(nameBuf, 0x0cu));
                    writeU32(nameBuf, 0x04u, kVtblBufferedSafeString);
                    writeS32(nameBuf, 0x08u, 0x100);
                    callVoid(0x030b0fbcu, nameBuf);
                    writeU8(readPtr(nameBuf, 0x00u), 0x00u, nullChar);
                    writeU32(nameBuf, 0x04u, kVtblStageNameBuf);
                    callVoid(0x02c23bf4u, self, reqNameObj, nameBuf);
                    callVoid(0x02c36948u, nameBuf);
                }
                hasPendingPause = readU8(self, 0x110u);
            } else {
                if (inlinedSafeStringEquals(reqNameObj, 0x101c1f5cu, nullChar)) {
                    u8* const sub = readPtr(self, 0x55cu);
                    copyLiteralToField(readU32(sub, 0x364u), readS32(sub, 0x36cu), 0x101c1f5cu,
                                       nullChar);
                } else if (inlinedSafeStringEquals(reqNameObj, 0x101c1f70u, nullChar)) {
                    u8* const sub = readPtr(self, 0x55cu);
                    copyLiteralToField(readU32(sub, 0x364u), readS32(sub, 0x36cu), 0x101c1f70u,
                                       nullChar);
                } else if (inlinedSafeStringEquals(reqNameObj, 0x101c1f8cu, nullChar)) {
                    u8* const sub = readPtr(self, 0x55cu);
                    copyLiteralToField(readU32(sub, 0x364u), readS32(sub, 0x36cu), 0x101c1f8cu,
                                       nullChar);
                } else {
                    botw::GuestLocal<std::array<u8, 0x10c>> nameBufLocal{};
                    u8* const nameBuf = nameBufLocal.ptr()->data();
                    writePtr(nameBuf, 0x00u, guestOffset(nameBuf, 0x0cu));
                    writeU32(nameBuf, 0x04u, kVtblBufferedSafeString);
                    writeS32(nameBuf, 0x08u, 0x100);
                    callVoid(0x030b0fbcu, nameBuf);
                    writeU8(readPtr(nameBuf, 0x00u), 0x00u, nullChar);
                    writeU32(nameBuf, 0x04u, kVtblStageNameBuf);
                    callVoid(0x02c23bf4u, self, reqNameObj, nameBuf);
                    u8* const sub = readPtr(self, 0x55cu);
                    copySafeStrToField(readU32(sub, 0x364u), readS32(sub, 0x36cu), nameBuf,
                                       nullChar);
                }
                hasPendingPause = readU8(self, 0x110u);
            }
        } else {
            if (inlinedSafeStringEquals(reqNameObj, 0x101c1f64u, nullChar)) {
                writeGuestU8(0x10463e68u, 1u);
                hasPendingPause = readU8(self, 0x110u);
            } else {
                botw::GuestLocal<std::array<u8, 0x10c>> nameBufLocal{};
                u8* const nameBuf = nameBufLocal.ptr()->data();
                writePtr(nameBuf, 0x00u, guestOffset(nameBuf, 0x0cu));
                writeU32(nameBuf, 0x04u, kVtblBufferedSafeString);
                writeS32(nameBuf, 0x08u, 0x100);
                callVoid(0x030b0fbcu, nameBuf);
                writeU8(readPtr(nameBuf, 0x00u), 0x00u, nullChar);
                writeU32(nameBuf, 0x04u, kVtblStageNameBuf);
                callVoid(0x02c23bf4u, self, reqNameObj, nameBuf);

                if (!isNotStateB) {
                    if (inlinedSafeStringEquals(reqNameObj, 0x101c1f5cu, nullChar)) {
                        u8* const sub = readPtr(self, 0x55cu);
                        copyLiteralToField(readU32(sub, 0x364u), readS32(sub, 0x36cu), 0x101c1f5cu,
                                           nullChar);
                    } else if (inlinedSafeStringEquals(reqNameObj, 0x101c1f70u, nullChar)) {
                        u8* const sub = readPtr(self, 0x55cu);
                        copyLiteralToField(readU32(sub, 0x364u), readS32(sub, 0x36cu), 0x101c1f70u,
                                           nullChar);
                    } else if (inlinedSafeStringEquals(reqNameObj, 0x101c1f8cu, nullChar)) {
                        u8* const sub = readPtr(self, 0x55cu);
                        copyLiteralToField(readU32(sub, 0x364u), readS32(sub, 0x36cu), 0x101c1f8cu,
                                           nullChar);
                    } else {
                        u8* const sub = readPtr(self, 0x55cu);
                        copySafeStrToField(readU32(sub, 0x364u), readS32(sub, 0x36cu), nameBuf,
                                           nullChar);
                    }
                    writeGuestU8(0x10463e6au, callU8(0x02c2289cu, 1u));
                }

                if (readU8(readPtr(self, 0x120u), 0x00u) == nullChar) {
                    callVoid(0x02c39f58u, nameBuf, guestOffset(self, 0x114u));
                } else {
                    callVoid(0x02c3bdb0u, reqNameObj, guestOffset(self, 0x120u), 0xffffffffu, 1u);
                }
                hasPendingPause = readU8(self, 0x110u);
            }
        }

        if (hasPendingPause != 0u) {
            u8* const pauseMgr = readGuestPtr(0x10467c80u);
            if (pauseMgr != nullptr) {
                callVoid(0x02e3c99cu, pauseMgr, 1u);
                u8* const timeMgr = readGuestPtr(0x1046ff38u);
                if (timeMgr != nullptr) {
                    writeU8(timeMgr, 0x45u, 1u);
                }
            }
            writeU8(self, 0x110u, 0u);
        }
        writeU8(readPtr(self, 0x04u), 0x00u, nullChar);
        if (!isStateA && isNotStateB) {
            return;
        }
    }

    if (readGuestU8(0x10510adcu) == 0u) {
        return;
    }
    writeGuestU8(0x10510adcu, 0u);
    writeU8(self, 0x684u, 1u);

    copySafeStrToField(readU32(self, 0x6b4u), readS32(self, 0x6bcu), guestPtr(0x10510a94u),
                       nullChar);
    copySafeStrToField(readU32(self, 0x688u), readS32(self, 0x690u), guestPtr(0x10510a68u),
                       nullChar);

    callVoid(0x02c1d158u, guestOffset(self, 0x6e0u));
    const u32 zeroBits = readGuestU32(0x101c1dc8u);
    writeU32(self, 0x6ecu, zeroBits);

    if (isStateA) {
        botw::GuestLocal<std::array<u8, 0x24>> paramLocal{};
        u8* const param = paramLocal.ptr()->data();
        writeU32(param, 0x00u, kNullCharAddr);
        writeU32(param, 0x04u, kVtblSafeString);
        writeU32(param, 0x08u, kNullCharAddr);
        writeU32(param, 0x0cu, kVtblSafeString);
        writeU32(param, 0x10u, zeroBits);
        writeU32(param, 0x14u, zeroBits);
        writeU32(param, 0x18u, zeroBits);
        writeU32(param, 0x1cu, zeroBits);
        writeU8(param, 0x20u, 0u);

        callVoid(0x030b0cb8u, guestOffset(param, 0x08u), guestOffset(self, 0x6b4u));
        callVoid(0x030b0cb8u, param, guestOffset(self, 0x688u));

        writeU32(param, 0x10u, readU32(self, 0x6e0u));
        writeU32(param, 0x14u, readU32(self, 0x6e4u));
        writeU32(param, 0x18u, readU32(self, 0x6e8u));
        writeU32(param, 0x1cu, readU32(self, 0x6ecu));
        writeU8(param, 0x20u, 1u);

        callVoid(0x02c3867cu, param);
        writeU8(self, 0x684u, 0u);
    }
#else
    (void)self;
#endif
}

void stepGameSceneLoadState_02c2a30c(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02c3173c_part2;

    if (u8* const terrainMgr = readGuestPtr(0x1047bf14u); terrainMgr != nullptr) {
        writeU32(terrainMgr, 0x944u, readU32(terrainMgr, 0x944u) | 0x180u);
    }

    const s32 state = readGuestS32(0x10463e5cu);
    if (state == 0) {
        if (readPtr(self, 0x204u) == nullptr) {
            writeU8(self, 0x6f2u, 0u);
            callVoid(0x02c3e684u, 0u);
            writeU32(self, 0x264u, 0x105127c4u);
            callVoid(0x02c28614u, self);
            if (u8* const pauseMgr = readGuestPtr(0x10467c80u); pauseMgr != nullptr) {
                callVoid(0x02e3c99cu, pauseMgr, 1u);
                if (u8* const timeMgr = readGuestPtr(0x1046ff38u); timeMgr != nullptr) {
                    writeU8(timeMgr, 0x45u, 1u);
                }
            }
            writeU32(self, 0x550u, 0u);
            writeGuestS32(0x10463e5cu, 0);
            writeGuestU8(0x10463e6cu, 0u);
            return;
        }

        if (u8* const resMgr = readGuestPtr(0x1046bdd8u); resMgr != nullptr) {
            if (readU8(resMgr, 0x40d55u) == 0u) {
                return;
            }
            if (readGuestU8(0x10463e77u) != 0u && readGuestU8(0x10463e78u) == 0u) {
                callVoid(0x0307deccu);
                botw::GuestLocal<botw::be<u32>> argALocal(2u);
                botw::GuestLocal<botw::be<u32>> argBLocal(2u);
                writeGuestU8(0x10463e78u, 1u);
                callVoid(0x02de355cu, readGuestPtr(0x104640d8u), argALocal.ptr(), 1u,
                         argBLocal.ptr());
            }
        }

        callVoid(0x03411304u, 1u);
        if (readGuestU8(0x10463e77u) != 0u) {
            if (readGuestU8(0x10463e78u) == 0u) {
                return;
            }
            if (callS32(0x0307df30u) == 0) {
                return;
            }
            writeGuestU8(0x10463e77u, 0u);
        }

        u8* const screenMgr = readGuestPtr(0x1047e650u);
        u8* screenSlot = readPtr(screenMgr, 0x18u);
        if (readU32(screenMgr, 0x14u) > 0x4eu) {
            screenSlot = guestOffset(screenSlot, 0x138u);
        }
        if (callS32(0x03a3e880u, readPtr(screenSlot, 0x00u)) != 0) {
            callVoid(0x03622c4cu, guestOffset(self, 0x360u));
            callVoid(0x03622c90u, guestOffset(self, 0x360u));
            if (u8* const profMgr = readGuestPtr(0x1047b9f0u); profMgr != nullptr) {
                callVoid(0x0362305cu, profMgr, guestOffset(self, 0x360u));
            }
            if (vcallAt<s32>(readPtr(self, 0x204u), 0x04u, 0x24u) == 3 &&
                callS32(0x033910c0u, readGuestPtr(0x1046e12cu)) == 0) {
                callVoid(0x03390158u, readGuestPtr(0x1046e12cu), 1u);
                callVoid(0x033907acu, readGuestPtr(0x1046e12cu));
            }
            writeGuestS32(0x10463e5cu, readGuestS32(0x10463e5cu) + 1);
        }
        if (callS32(0x037d36acu) != 0) {
            callVoid(0x037d36acu);
        }
        return;
    }

    if (state == 1) {
        recordStageProgressTag(self, 0x101c2570u);
        if (readGuestU8(0x10463e6au) == 0u &&
            callS32(0x02dbe248u, readGuestPtr(0x10464058u)) != 0) {
            if (callS32(0x02dbe1a0u, readGuestPtr(0x10464058u)) == 0) {
                return;
            }
            callVoid(0x02dbe0f8u, readGuestPtr(0x10464058u));
        }
        writeGuestS32(0x10463e5cu, readGuestS32(0x10463e5cu) + 1);
        return;
    }

    if (state == 2) {
        if (vcallAt<s32>(readPtr(self, 0x204u), 0x04u, 0x24u) == 3) {
            recordStageProgressTag(self, 0x101c2500u);
            if (callS32(0x033910c0u, readGuestPtr(0x1046e12cu)) != 0 &&
                callS32(0x03390eb0u, readGuestPtr(0x1046e12cu)) == 0) {
                if (callS32(0x03390e8cu, readGuestPtr(0x1046e12cu)) == 0) {
                    return;
                }
                callVoid(0x03390ed4u, readGuestPtr(0x1046e12cu));
            }
        }
        writeGuestS32(0x10463e5cu, readGuestS32(0x10463e5cu) + 1);
        return;
    }

    if (state == 3) {
        recordStageProgressTag(self, 0x101c25f4u);
        if (u8* const actMgr = readGuestPtr(0x1047c318u); actMgr != nullptr) {
            if (u8* const sub = readPtr(actMgr, 0x63cu); sub != nullptr) {
                writeU32(sub, 0x1a0u, readU32(sub, 0x1a0u) & 0xfffffffbu);
            }
        }
        writeU8(readGuestPtr(0x1046cd00u), 0xeeu, 0u);

        if (u8* const stage = readPtr(self, 0x204u); stage != nullptr) {
            const u32 vtbl = readU32(stage, 0x04u);
            const u32 stageParamB =
                botw::abi::call<u32>(readGuestU32(vtbl + 0x4cu), readPtr(self, 0x204u));
            const u32 stageParamC =
                botw::abi::call<u32>(readGuestU32(vtbl + 0x54u), readPtr(self, 0x204u));
            const u32 stageParamA = botw::abi::call<u32>(readGuestU32(vtbl + 0x44u), stage);
            callVoid(0x02c4fe94u, stageParamA, stageParamB, stageParamC);
        }

        callVoid(0x0378fd40u, readGuestPtr(0x1047c244u));
        callVoid(0x0378fcf0u, readGuestPtr(0x1047c244u));
        const s32 stageType = vcallAt<s32>(readPtr(self, 0x204u), 0x04u, 0x24u);
        callVoid(0x02c28654u, self);
        writeU8(readGuestPtr(0x1046cd00u), 0xedu, 0u);

        const u8 nullChar = readGuestU8(kNullCharAddr);
        bool shouldCheckMapList = true;
        if (readGuestU8(0x10463e6au) == 0u) {
            shouldCheckMapList = inlinedStartsWith(readPtr(self, 0x574u), 0x101c2590u, nullChar);
        }
        if (shouldCheckMapList) {
            static constexpr std::array<u32, 16> kMapPrefixes = {
                0x101c25a8u, 0x101c25b4u, 0x101c2610u, 0x101c2620u, 0x101c262cu, 0x101c2590u,
                0x101c25c4u, 0x101c24f0u, 0x101c251cu, 0x101c2638u, 0x101c2648u, 0x101c25dcu,
                0x101c25e8u, 0x101c2660u, 0x101c2678u, 0x101c2530u,
            };
            const u8* const mapName = readPtr(self, 0x574u);
            bool matchedPrefix = false;
            for (const u32 prefixAddr : kMapPrefixes) {
                if (inlinedStartsWith(mapName, prefixAddr, nullChar)) {
                    matchedPrefix = true;
                    break;
                }
            }
            if (matchedPrefix) {
                callVoid(0x02c28700u, self);
            }
        }

        if (readU8(self, 0x6f1u) != 0u) {
            callVoid(0x02c34d94u, guestOffset(self, 0x20cu));
        }
        callVoid(0x02c35374u, guestOffset(self, 0x20cu), readPtr(self, 0x1f0u), stageType);

        if (readU8(self, 0x6f1u) != 0u && readGuestU8(0x10512cd4u) == 0u) {
            botw::GuestLocal<std::array<u8, 0x11c>> eventReqLocal{};
            u8* const eventReq = eventReqLocal.ptr()->data();
            callVoid(0x031cf5fcu, eventReq, guestPtr(0x101c1868u), guestPtr(0x101c1368u),
                     guestPtr(0x101c189cu));
            writeU8(eventReq, 0x05u, 1u);
            writeU8(eventReq, 0x07u, 1u);
            callVoid(0x031c85e8u, readGuestPtr(0x1046d3acu), eventReq, 0u, 0u);
            writeGuestU8(0x10512cd4u, 1u);
            callVoid(0x031cf8d0u, eventReq, 2u);
        }

        if (stageType == 3) {
            u8* const flagMgr = readGuestPtr(0x1046dd70u);
            writeU32(flagMgr, 0x60u, readU32(flagMgr, 0x60u) & 0xfffffdffu);
        }

        const f32 minVal = (stageType == 0) ? readGuestF32(0x101c24e4u) : readGuestF32(0x101c24e0u);
        const f32 maxVal = readGuestF32(0x101c24e8u);
        callVoid(0x037ff7f8u, readGuestPtr(0x1047c3d8u), static_cast<f64>(minVal),
                 static_cast<f64>(maxVal));
        writeGuestS32(0x10463e5cu, readGuestS32(0x10463e5cu) + 1);
        return;
    }

    if (state == 4) {
        recordStageProgressTag(self, 0x101c2688u);
        const f32 progress = f32MulStrict(readGuestF32(0x101c2050u), readGuestF32(0x10463e44u));
        callVoid(0x02c4f8a0u, readGuestPtr(0x10463eb0u), static_cast<f64>(progress));
        if (callS32(0x02c25984u, self) != 0) {
            if (u8* const resMgr = readGuestPtr(0x1046bdd8u); resMgr != nullptr) {
                const u32 stType = vcallAt<u32>(readPtr(self, 0x204u), 0x04u, 0x24u);
                callVoid(0x030502b8u, resMgr, stType);
            }
            const u32 val = callU32(0x02c4fe8cu);
            callVoid(0x03296304u, readGuestPtr(0x1046d688u), val);
            writeGuestS32(0x10463e5cu, readGuestS32(0x10463e5cu) + 1);
        }
        if (u8* const infoMgr = readGuestPtr(0x1046ce34u); infoMgr != nullptr) {
            u8* const strA = vcallAt<u8*>(readPtr(self, 0x204u), 0x04u, 0x44u);
            vcallSafeStrTerm(strA);
            const u32 cstrA = readU32(strA, 0x00u);
            u8* const strB = vcallAt<u8*>(readPtr(self, 0x204u), 0x04u, 0x4cu);
            vcallSafeStrTerm(strB);
            const u32 cstrB = readU32(strB, 0x00u);
            callVoid(0x030b0e10u, guestOffset(infoMgr, 0xe0u), cstrA);
            callVoid(0x030b0e10u, guestOffset(infoMgr, 0x1ecu), cstrB);
        }
        return;
    }

    if (state == 5) {
        callVoid(0x037ffec0u, readGuestPtr(0x1047c3d8u), 0u, 0u);
        callVoid(0x037ffd08u, readGuestPtr(0x1047c3d8u));
        callVoid(0x037ffec0u, readGuestPtr(0x1047c3d8u), 1u, 0u);
        u8* const soundMgr = readGuestPtr(0x1047c244u);
        callVoid(0x0378eb10u, soundMgr);
        callVoid(0x0378ef88u, soundMgr);
        if (callS32(0x0378f824u, readGuestPtr(0x1047c244u)) != 0) {
            if (readGuestU8(0x10463e6au) != 0u &&
                callS32(0x02dbe248u, readGuestPtr(0x10464058u)) != 0) {
                callVoid(0x02dbe168u, readGuestPtr(0x10464058u));
            }
            writeGuestS32(0x10463e5cu, readGuestS32(0x10463e5cu) + 1);
        }

        u8* const sysArr = readGuestPtr(0x1047ec78u);
        u8* slot = readPtr(sysArr, 0x24u);
        if (readU32(sysArr, 0x20u) > 1u) {
            slot = guestOffset(slot, 0x04u);
        }
        u8* obj = readPtr(slot, 0x00u);
        if (readGuestU32(0x10490b3cu) == 0u) {
            writeGuestU32(0x10490b3cu, 1u);
            writeGuestU32(0x10490b40u, 0x101c1694u);
        }
        if (obj == nullptr || vcallAt<s32>(obj, 0x0cu, 0x14u, guestPtr(0x10490b40u)) == 0) {
            obj = nullptr;
        }
        callVoid(0x0340a28cu, readGuestPtr(0x1046f428u), obj, 1u);
        return;
    }

    if (state == 6) {
        u8* stage = readPtr(self, 0x204u);
        if (stage != nullptr) {
            const u32 vtbl = readU32(stage, 0x04u);
            const u32 paramA = callU32(0x02c28a88u, self);
            const u32 stType =
                botw::abi::call<u32>(readGuestU32(vtbl + 0x24u), readPtr(self, 0x204u));
            callVoid(0x02c28810u, readPtr(self, 0x1f0u), paramA, stType);
            stage = readPtr(self, 0x204u);
        }
        const s32 stType = vcallAt<s32>(stage, 0x04u, 0x24u);
        if (stType != 5 && stType != 3 && stType != 4) {
            callVoid(0x02c4f8a0u, readGuestPtr(0x10463eb0u),
                     static_cast<f64>(readGuestF32(0x101c242cu)));
            const u32 curType = vcallAt<u32>(readPtr(self, 0x204u), 0x04u, 0x24u);
            callVoid(0x02c34f38u, guestOffset(self, 0x20cu), curType);

            botw::GuestLocal<std::array<u8, 8>> fnPairLocal{};
            u8* const fnPair = fnPairLocal.ptr()->data();
            writeU32(fnPair, 0x00u, readGuestU32(0x101c1318u));
            writeU32(fnPair, 0x04u, readGuestU32(0x101c131cu));

            botw::GuestLocal<std::array<u8, 0x11c>> taskObjLocal{};
            u8* const taskObj = taskObjLocal.ptr()->data();
            u8* const builtDesc = callPtr(0x02c339c4u, taskObj, self, fnPair);
            const u32 handle = callU32(0x02c4f4e8u, guestOffset(self, 0x6f8u), builtDesc);
            writeU32(self, 0x6f4u, handle);

            botw::GuestLocal<botw::be<u32>> handleCopyLocal(handle);
            callVoid(0x02c4f04cu, handleCopyLocal.ptr(), 2u);
            callVoid(0x02c4f0dcu, taskObj, 2u);
        }
        writeGuestS32(0x10463e5cu, readGuestS32(0x10463e5cu) + 1);
        return;
    }

    if (state == 7) {
        recordStageProgressTag(self, 0x101c26c0u);
        const s32 stType = vcallAt<s32>(readPtr(self, 0x204u), 0x04u, 0x24u);
        if (stType != 5 && stType != 3 && stType != 4) {
            if (callS32(0x02c4f060u, guestOffset(self, 0x6f4u)) == 0) {
                return;
            }
            writeGuestS32(0x10463e5cu, readGuestS32(0x10463e5cu) + 1);
            if (callS32(0x02c51318u) == 0) {
                return;
            }
        }
        writeGuestS32(0x10463e5cu, readGuestS32(0x10463e5cu) + 1);
        return;
    }

    if (state == 8) {
        const s32 stType = vcallAt<s32>(readPtr(self, 0x204u), 0x04u, 0x24u);
        if (stType == 5 || stType == 3 || stType == 4 || stType == 1) {
            recordStageProgressTag(self, 0x101c24ecu);
            writeGuestS32(0x10463e5cu, readGuestS32(0x10463e5cu) + 1);
            return;
        }
        recordStageProgressTag(self, 0x101c26d8u);
        u8* const terrainScene = callPtr(0x02c5abf4u, readGuestPtr(0x10463ef0u));
        if (callS32(0x036af378u, terrainScene, 0u, 0xffffffffu) == 0) {
            callVoid(0x03417e5cu);
            return;
        }
        recordStageProgressTag(self, 0x101c24ecu);
        writeGuestS32(0x10463e5cu, readGuestS32(0x10463e5cu) + 1);
        return;
    }

    if (state == 9) {
        writeU8(readGuestPtr(0x1047c244u), 0x115u, 1u);
        callVoid(0x034e2b88u, readGuestPtr(0x1046ff38u));
        if (readU32(readGuestPtr(0x1046ff38u), 0x30u) == 0u) {
            return;
        }
        writeU8(readGuestPtr(0x1047c244u), 0x115u, 0u);
        writeGuestS32(0x10463e5cu, readGuestS32(0x10463e5cu) + 1);
        callVoid(0x02c4f8a0u, readGuestPtr(0x10463eb0u),
                 static_cast<f64>(readGuestF32(0x101c2430u)));
        return;
    }

    if (state == 10) {
        recordStageProgressTag(self, 0x101c253cu);
        const u32 stType = vcallAt<u32>(readPtr(self, 0x204u), 0x04u, 0x24u);
        if (callS32(0x02c35388u, guestOffset(self, 0x20cu), stType) != 0) {
            recordStageProgressTag(self, 0x101c24ecu);
            writeGuestS32(0x10463e5cu, readGuestS32(0x10463e5cu) + 1);
        }
        writeGuestU8(0x10463e50u, 0u);
        return;
    }

    if (state == 11) {
        if (callS32(0x02c299b4u, self, static_cast<u32>(readU8(self, 0x6f1u))) == 0) {
            return;
        }
        const u32 subArg = vcallAt<u32>(readPtr(self, 0x200u), 0x04u, 0x5cu);
        callVoid(0x02c29e1cu, self, subArg);
        callVoid(0x02c28614u, self);
        callVoid(0x036f3670u, readGuestPtr(0x1047bf14u));
        if (callS32(0x02dbe248u, readGuestPtr(0x10464058u)) != 0) {
            callVoid(0x02dbe1a8u, readGuestPtr(0x10464058u));
            callVoid(0x02dbe1f8u, readGuestPtr(0x10464058u));
        }
        callVoid(0x02dbdf50u, readGuestPtr(0x10464058u));
        callVoid(0x036f360cu, readGuestPtr(0x1047bf14u));
        callVoid(0x02c29ea4u);
        callVoid(0x037fbcccu, 1u);
        if (u8* const curStage = readPtr(self, 0x200u); curStage != nullptr) {
            if (vcallAt<s32>(curStage, 0x04u, 0x24u) != 3) {
                callVoid(0x037fbce8u, 1u);
            }
        }
        writeGuestS32(0x10463e5cu, readGuestS32(0x10463e5cu) + 1);
        return;
    }

    if (state == 12) {
        u8 fadeFlag = readU8(self, 0x6f1u);
        const s32 stType = vcallAt<s32>(readPtr(self, 0x204u), 0x04u, 0x24u);
        if (stType == 1 || stType == 3 || stType == 5 || callS32(0x02c51318u) != 0) {
            fadeFlag = 1u;
        }
        if (u8* const infoMgr = readGuestPtr(0x1046ce34u); infoMgr != nullptr) {
            if (fadeFlag == 0u) {
                writeU32(infoMgr, 0x18u, readU32(infoMgr, 0x18u) & 0xfffffffbu);
            } else {
                writeU32(infoMgr, 0x18u, readU32(infoMgr, 0x18u) | 4u);
            }
        }
        if (callS32(0x02c25074u, self, static_cast<u32>(fadeFlag), 1u, (stType == 3) ? 1u : 0u, 1u,
                    1u) == 0) {
            return;
        }
        if (callS32(0x0341d970u) != 0) {
            if (u8* const terrainMgr = readGuestPtr(0x1047bf14u); terrainMgr != nullptr) {
                if (((readU32(terrainMgr, 0x944u) >> 1u) & 1u) != 0u) {
                    callVoid(0x036f3cbcu, terrainMgr, 0u);
                }
            }
        }
        writeGuestS32(0x10463e5cu, readGuestS32(0x10463e5cu) + 1);
        return;
    }

    callVoid(0x02c2a030u, self);
    writeU8(readGuestPtr(0x1046cd00u), 0xedu, 1u);
    callVoid(0x02c3e684u, 0u);
    writeU32(self, 0x550u, 0u);
    writeU8(self, 0x558u, 0u);
    writeGuestS32(0x10463e5cu, 0);
    writeGuestU8(0x10463e6cu, 0u);
    writeU8(readPtr(self, 0x574u), 0x00u, readGuestU8(kNullCharAddr));
    callVoid(0x02c4f78cu, readGuestPtr(0x10463eb0u));
    callVoid(0x03622cccu, guestOffset(self, 0x360u));
    callVoid(0x03622c4cu, guestOffset(self, 0x360u));
    if (u8* const profMgr = readGuestPtr(0x1047b9f0u); profMgr != nullptr) {
        callVoid(0x03623184u, profMgr, guestOffset(self, 0x360u));
    }
    if (u8* const pauseMgr = readGuestPtr(0x10467c80u); pauseMgr != nullptr) {
        writeU8(pauseMgr, 0x1962u, 0u);
        writeU16(pauseMgr, 0x1970u, static_cast<u16>(readU16(pauseMgr, 0x1970u) & 0xffbfu));
    }
    writeGuestU8(0x10463e6eu, 0u);
    {
        u8* const flagMgr = readGuestPtr(0x1046dd70u);
        writeU32(flagMgr, 0x60u, readU32(flagMgr, 0x60u) | 0x200u);
    }
    if (u8* const infoMgr = readGuestPtr(0x1046ce34u); infoMgr != nullptr) {
        callVoid(0x03169be0u, infoMgr);
    } else {
        callVoid(0x03169d28u);
    }
    writeGuestU8(0x10463e7au, 1u);
#else
    (void)self;
#endif
}

void prepareGameSceneStageTransition_02c2dde8(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02c3173c_part2;

    bool showOpenWindow = true;
    writeGuestU8(0x10463e6eu, 1u);
    if (u8* const demoMgr = readGuestPtr(0x10464064u); demoMgr != nullptr) {
        callVoid(0x02dbef0cu, demoMgr, 0u);
    }
    writeU8(readGuestPtr(0x1047be88u), 0x64fu, 0u);

    const u8 nullChar = readGuestU8(kNullCharAddr);
    u8* const mapNameObj = guestOffset(self, 0x574u);
    const u8* const mapNameCStr = readPtr(self, 0x574u);

    const bool isSpecialMap = inlinedStartsWith(mapNameCStr, 0x101c28a0u, nullChar) ||
                              inlinedStartsWith(mapNameCStr, 0x101c28a4u, nullChar) ||
                              inlinedStartsWith(mapNameCStr, 0x101c292cu, nullChar);

    s32 uiFlag19 = 0;
    if (isSpecialMap) {
        showOpenWindow = false;
        callVoid(0x02de6580u, readGuestPtr(0x1046419cu), 1u);
        if (u8* const demoMgr = readGuestPtr(0x10464064u); demoMgr != nullptr) {
            callVoid(0x02dbef0cu, demoMgr, 1u);
            const u8* const curMap = readPtr(self, 0x574u);
            if (inlinedStartsWith(curMap, 0x101c28a0u, nullChar)) {
                botw::GuestLocal<botw::be<u32>> modeLocal(0u);
                callVoid(0x02dbf1acu, readGuestPtr(0x10464064u), modeLocal.ptr());
            } else if (inlinedStartsWith(curMap, 0x101c28a4u, nullChar)) {
                botw::GuestLocal<botw::be<u32>> modeLocal(1u);
                callVoid(0x02dbf1acu, readGuestPtr(0x10464064u), modeLocal.ptr());
            } else {
                botw::GuestLocal<botw::be<u32>> modeLocal(2u);
                callVoid(0x02dbf1acu, readGuestPtr(0x10464064u), modeLocal.ptr());

                static constexpr std::array<u32, 9> kDemoSuffixes = {
                    0x101c28b8u, 0x101c293cu, 0x101c294cu, 0x101c28a8u, 0x101c2888u,
                    0x101c28c4u, 0x101c2890u, 0x101c2898u, 0x101c295cu,
                };
                u32 demoKind = 0u;
                for (u32 idx = 0u; idx < kDemoSuffixes.size(); ++idx) {
                    if (inlinedEndsWith(mapNameObj, kDemoSuffixes[idx], nullChar)) {
                        demoKind = idx;
                        break;
                    }
                }
                callVoid(0x02dbf1a4u, readGuestPtr(0x10464064u), demoKind);
            }

            {
                u8* const flagObj = readGuestPtr(0x1047e408u);
                writeU32(flagObj, 0x314u, readU32(flagObj, 0x314u) | 2u);
            }
            if (readGuestU32(0x10512790u) == 0u) {
                writeGuestU32(0x10512790u, 1u);
                writeGuestU32(0x1051278cu, 0u);
                writeGuestU32(0x10512788u, 0x101c174cu);
            }
            callVoid(0x03092248u, guestPtr(0x10512788u));
            if (u8* const ctrl = readGuestPtr(0x1047c210u); ctrl != nullptr) {
                writeU32(ctrl, 0x1353cu, readU32(ctrl, 0x1353cu) | 0x800000u);
            }
        }
        uiFlag19 = callS32(0x02de658cu, readGuestPtr(0x1046419cu));
    } else {
        const bool isDungeonLike = inlinedStartsWith(mapNameCStr, 0x101c28d8u, nullChar) ||
                                   inlinedSafeStringEquals(mapNameObj, 0x101c28e4u, nullChar) ||
                                   inlinedSafeStringEquals(mapNameObj, 0x101c28fcu, nullChar);
        if (isDungeonLike) {
            showOpenWindow = false;
            callVoid(0x02de6580u, readGuestPtr(0x1046419cu), 1u);
            callVoid(0x02e4e1d4u, readGuestPtr(0x10467cacu));
            uiFlag19 = callS32(0x02de658cu, readGuestPtr(0x1046419cu));
        } else {
            if (inlinedEndsWith(mapNameObj, 0x101c28b0u, nullChar)) {
                showOpenWindow = false;
            }
            writeU8(readGuestPtr(0x1047be88u), 0x64fu, 1u);
            callVoid(0x02de6580u, readGuestPtr(0x1046419cu), 0u);
            uiFlag19 = callS32(0x02de658cu, readGuestPtr(0x1046419cu));
        }
    }

    bool shouldResetWorld = true;
    if (uiFlag19 == 0) {
        shouldResetWorld = inlinedStartsWith(readPtr(self, 0x574u), 0x101c28d8u, nullChar) ||
                           inlinedSafeStringEquals(mapNameObj, 0x101c28e4u, nullChar);
    }
    if (shouldResetWorld) {
        callVoid(0x037fbc2cu);
    }

    callVoid(0x02de6584u, readGuestPtr(0x1046419cu), 1u);
    if (u8* const gfxMgr = readGuestPtr(0x1047b000u); gfxMgr != nullptr) {
        writeU32(gfxMgr, 0x14u, readU32(gfxMgr, 0x14u) | 0x20000u);
    }
    {
        u8* const evtMgr = readGuestPtr(0x1046d3acu);
        writeU32(evtMgr, 0x1752cu, readU32(evtMgr, 0x1752cu) & 0xfffffffeu);
    }
    callVoid(0x02daed68u, readGuestPtr(0x10463ffcu), 0u);
    callVoid(0x02daecf0u, readGuestPtr(0x10463ffcu), 1u);

    const bool isTitleOrDemo = inlinedSafeStringEquals(mapNameObj, 0x101c2968u, nullChar) ||
                               inlinedSafeStringEquals(mapNameObj, 0x101c28e4u, nullChar) ||
                               callS32(0x02dbeeb0u, readGuestPtr(0x10464064u)) != 0;
    if (isTitleOrDemo) {
        callVoid(0x02de6584u, readGuestPtr(0x1046419cu), 0u);
        callVoid(0x02de652cu, readGuestPtr(0x1046419cu), 1u);
        {
            u8* const gfxMgr = readGuestPtr(0x1047b000u);
            writeU32(gfxMgr, 0x14u, readU32(gfxMgr, 0x14u) & 0xfffdffffu);
        }
        {
            u8* const evtMgr = readGuestPtr(0x1046d3acu);
            writeU32(evtMgr, 0x1752cu, readU32(evtMgr, 0x1752cu) | 1u);
        }
        callVoid(0x02daed68u, readGuestPtr(0x10463ffcu), 1u);
    }

    if (u8* const envMgr = readGuestPtr(0x1046e138u); envMgr != nullptr) {
        writeU8(envMgr, 0x1f0u, static_cast<u8>(readU8(readGuestPtr(0x1046419cu), 0x12u) ^ 1u));
        if (callS32(0x02dbeeb0u, readGuestPtr(0x10464064u)) != 0) {
            writeU8(readGuestPtr(0x1046e138u), 0x1f0u, 0u);
        }
    }

    const u32 profMode = callU32(0x02de66a4u, readGuestPtr(0x1046419cu));
    callVoid(0x03623850u, readGuestPtr(0x1047b9f0u), profMode);
    if (u8* const profMgr2 = readGuestPtr(0x1047b9ecu); profMgr2 != nullptr) {
        callVoid(0x03622468u, profMgr2, profMode);
    }

    if (u8* const sub = readPtr(self, 0x55cu); sub != nullptr) {
        vcallAt<void>(sub, 0x64cu, 0x1cu, 3u);
        writePtr(self, 0x55cu, nullptr);
    }

    {
        const u8* const curMap = readPtr(self, 0x574u);
        if (inlinedStartsWith(curMap, 0x101c2980u, nullChar) ||
            inlinedStartsWith(curMap, 0x101c292cu, nullChar)) {
            callVoid(0x02dbf21cu, readGuestPtr(0x10464064u), 0xffffffffu);
        }
    }

    const u32 flagOne = (readU32(self, 0x74cu) == 1u) ? 1u : 0u;
    writeU32(self, 0x750u, flagOne);
    if (showOpenWindow) {
        callVoid(0x02c25afcu, 1u, flagOne);
    } else {
        callVoid(0x02c25bfcu, flagOne);
    }
    const s32 checkRes = callS32(0x02c2da04u, self);
    if (checkRes != 0) {
        if (u8* const screenMgr = readGuestPtr(0x1047e650u); screenMgr != nullptr) {
            u8* slot = readPtr(screenMgr, 0x18u);
            if (readU32(screenMgr, 0x14u) > 0x4eu) {
                slot = guestOffset(slot, 0x138u);
            }
            u8* const screenObj = readPtr(slot, 0x00u);
            if (readGuestU32(0x10486f70u) == 0u) {
                writeGuestU32(0x10486f70u, 1u);
                writeGuestU32(0x10486f74u, 0x101c1584u);
            }
            if (screenObj != nullptr &&
                vcallAt<s32>(screenObj, 0x0cu, 0x14u, guestPtr(0x10486f74u)) != 0) {
                vcallAt<void>(screenObj, 0x0cu, 0x2cu, 3u);
            }
        }
    }

    callVoid(0x037fbcccu, 0u);
    callVoid(0x037fbce8u, 0u);
    if (callS32(0x037fbc60u) != 0) {
        const u64 sleepTicks = callU64(kFnDivI64, readGuestU64(0x1054ab18u) * 10ull, 1000ull);
        s32 retries = 0;
        do {
            callVoid(0x037fbcdcu);
            botw::GuestLocal<botw::be<u64>> sleepLocal(sleepTicks);
            callVoid(0x030bc01cu, sleepLocal.ptr());
            ++retries;
            if (retries > 1000) {
                break;
            }
        } while (callS32(0x037fbc60u) != 0);
    }

    {
        const u8* const curMap = readPtr(self, 0x574u);
        if (inlinedStartsWith(curMap, 0x101c2998u, nullChar) ||
            inlinedStartsWith(curMap, 0x101c2914u, nullChar)) {
            callVoid(0x02dbddf8u, readGuestPtr(0x10464058u));
            botw::GuestLocal<std::array<u8, 8>> archiveNameLocal{};
            u8* const archiveName = archiveNameLocal.ptr()->data();
            callVoid(0x02c3657cu, archiveName, mapNameObj);
            callVoid(0x02dbdfc4u, readGuestPtr(0x10464058u), archiveName);
        }
    }

    writeU8(self, 0x556u, 1u);
    callVoid(0x0378fd30u, readGuestPtr(0x1047c244u));
    callVoid(0x02c4f78cu, readGuestPtr(0x10463eb0u));
    callVoid(0x02c4f8a0u, readGuestPtr(0x10463eb0u), static_cast<f64>(readGuestF32(0x101c1dc8u)));
    callVoid(0x02c4f8bcu, readGuestPtr(0x10463eb0u));
#else
    (void)self;
#endif
}

} // namespace uking

BOTW_EXPORT(0x02c23ef4, &uking::processGameSceneStageRequest_02c23ef4);
BOTW_EXPORT(0x02c2a30c, &uking::stepGameSceneLoadState_02c2a30c);
BOTW_EXPORT(0x02c2dde8, &uking::prepareGameSceneStageTransition_02c2dde8);
