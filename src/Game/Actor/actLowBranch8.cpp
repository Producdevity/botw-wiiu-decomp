#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtable = 0x10263910u;
[[maybe_unused]] constexpr u32 kFixedSafeStringVtable = 0x10263950u;
[[maybe_unused]] constexpr u32 kEmptyStringAddr = 0x10263a00u;

struct RttiEntry {
    u32 guardAddr;
    u32 slotAddr;
    u32 vtblAddr;
};

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }
[[maybe_unused]] inline s8 readS8(const u8* p) { return static_cast<s8>(*p); }
[[maybe_unused]] inline s16 readS16(const u8* p) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(p));
}
[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}
[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}
[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}
[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}
[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return static_cast<u8*>(*reinterpret_cast<const botw::gptr<u8>*>(p));
}

[[maybe_unused]] inline void writeU8(u8* p, u8 val) { *p = val; }
[[maybe_unused]] inline void writeU16(u8* p, u16 val) {
    *reinterpret_cast<botw::be<u16>*>(p) = val;
}
[[maybe_unused]] inline void writeU32(u8* p, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(p) = val;
}
[[maybe_unused]] inline void writeS32(u8* p, s32 val) {
    *reinterpret_cast<botw::be<s32>*>(p) = val;
}
[[maybe_unused]] inline void writeF32(u8* p, f32 val) {
    *reinterpret_cast<botw::be<f32>*>(p) = val;
}
[[maybe_unused]] inline void writePtr(u8* p, u8* val) {
    *reinterpret_cast<botw::gptr<u8>*>(p) = val;
}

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
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<botw::be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr + 0x00u, cstrAddr);
    writeU32(ptr + 0x04u, kSafeStringVtable);
}

[[maybe_unused]] inline void copyVec3(u8* dst, const u8* src) {
    writeU32(dst + 0x00u, readU32(src + 0x00u));
    writeU32(dst + 0x04u, readU32(src + 0x04u));
    writeU32(dst + 0x08u, readU32(src + 0x08u));
}

[[maybe_unused]] inline s32 ppcFctiwz(f64 val) {
    if (std::isnan(val) || val <= -2147483648.0) {
        return std::numeric_limits<s32>::min();
    }
    if (val >= 2147483648.0) {
        return std::numeric_limits<s32>::max();
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] inline f64 ppcFsel(f64 cond, f64 pos, f64 neg) { return cond >= 0.0 ? pos : neg; }

[[maybe_unused]] inline f64 ppcU32ToDouble(u32 val, u32 magicDoubleAddr) {
    const u64 bits = (0x43300000ull << 32) | static_cast<u64>(val ^ 0x80000000u);
    return std::bit_cast<f64>(bits) - readGuestF64(magicDoubleAddr);
}

[[maybe_unused]] inline u32 ppcSlw(u32 val, u32 shift) {
    const u32 s = shift & 0x3fu;
    return s >= 32u ? 0u : (val << s);
}

[[maybe_unused]] inline f32 invSqrtNormLenSq(f32 lenSq, f32 threshold, f32 halfConst,
                                             f32 threeConst) {
    if (threshold < lenSq) {
        const f64 est = 1.0 / std::sqrt(static_cast<f64>(lenSq));
        const f32 estSq = static_cast<f32>(est * est);
        const f32 halfEst = static_cast<f32>(est * static_cast<f64>(halfConst));
        const f32 corr = static_cast<f32>(-std::fma(
            static_cast<f64>(estSq), static_cast<f64>(lenSq), -static_cast<f64>(threeConst)));
        return corr * halfEst;
    }
    return threshold;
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

template <typename... Args> [[maybe_unused]] inline s32 callS32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0;
#endif
}

template <typename... Args> [[maybe_unused]] inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0ull;
#endif
}

template <typename... Args> [[maybe_unused]] inline f32 callF32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0f;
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

[[maybe_unused]] inline const u8* getRttiSlot(const RttiEntry& entry) {
#if BOTW_GUEST_LAYOUT
    if (readGuestU32(entry.guardAddr) == 0u) {
        writeGuestU32(entry.guardAddr, 1u);
        writeGuestU32(entry.slotAddr, entry.vtblAddr);
    }
    return guestPtr(entry.slotAddr);
#else
    (void)entry;
    static u8 nativeSlot = 0u;
    return &nativeSlot;
#endif
}

[[maybe_unused]] inline void initActorBaseLink(u8* linkBuf) {
    writeU8(linkBuf + 0x00u, 0u);
    writeU32(linkBuf + 0x04u, 0u);
    writeU8(linkBuf + 0x08u, 0u);
}

[[maybe_unused]] inline u32 resolveActorBaseLink(u8* linkBuf, const u8* handleSlot,
                                                 const RttiEntry& rtti) {
    initActorBaseLink(linkBuf);
    if (readS32(handleSlot + 0x04u) == -1) {
        callVoid(0x031f9dc0u, linkBuf, 0u);
        return 0u;
    }
    u32 ok = 0u;
    const u32 mgrId = readU32(handleSlot + 0x00u);
    u8* lock = callPtr(0x0378d87cu, mgrId);
    u8* actor =
        callPtr(0x0378d8dcu, mgrId, readU32(handleSlot + 0x04u), readU8(handleSlot + 0x08u));
    if (actor != nullptr) {
        const u8* rttiSlot = getRttiSlot(rtti);
        if (callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) == 0u) {
            actor = nullptr;
        }
        ok = callU32(0x031f9dc0u, linkBuf, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    return ok;
}

[[maybe_unused]] inline void initBufferPool(u8* pool) {
    if (pool != nullptr) {
        writeU32(pool + 0x00u, 0u);
        writeU32(pool + 0x04u, 0u);
        writeU32(pool + 0x08u, 0u);
    }
    callVoid(0x0308ea24u, pool, 0x40u, pool + 0x0cu);
}

[[maybe_unused]] inline u32 initOptionalCallback(u8* self, u32 heap, u32 fieldOffset) {
    if (callU32(0x037966a8u, self) == 0u) {
        u8* sub = readPtr(self + 0x0f4u);
        if (sub == nullptr || readPtr(sub + 0x64u) == nullptr) {
            return 1u;
        }
    }
    u8* obj = callPtr(0x0308e5a0u, 0x24u, heap, 4u);
    if (obj == nullptr) {
        writeU32(self + fieldOffset, 0u);
        return 0u;
    }
    writeU32(obj + 0x04u, 0x101c0240u);
    writeU32(obj + 0x0cu, 0u);
    writeU32(obj + 0x08u, 0u);
    writeU32(obj + 0x10u, 0u);
    writePtr(obj + 0x00u, self);
    u8* pairA = obj + 0x14u;
    if (pairA == nullptr) {
        pairA = callPtr(0x0308e578u, 8u);
    }
    if (pairA != nullptr) {
        writeU32(pairA + 0x04u, 0u);
        writeU32(pairA + 0x00u, 0u);
    }
    u8* pairB = obj + 0x1cu;
    if (pairB == nullptr) {
        pairB = callPtr(0x0308e578u, 8u);
    }
    if (pairB != nullptr) {
        writeU32(pairB + 0x04u, 0u);
        writeU32(pairB + 0x00u, 0u);
    }
    writePtr(self + fieldOffset, obj);
    return 1u;
}

[[maybe_unused]] inline u8* constructStringHolder(u8* self, u32 floatAddr, u32 innerVtbl,
                                                  u32 outerVtbl) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x54u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    if (self == nullptr) {
        callPtr(0x0308e578u, 0x0cu);
    }
    if (self + 0x0cu == nullptr) {
        callPtr(0x0308e578u, 0x0cu);
    }
    u8* link = self + 0x18u;
    if (link == nullptr) {
        link = callPtr(0x0308e578u, 0x0cu);
    }
    if (link != nullptr) {
        callVoid(0x0378dca0u, link);
    }
    writeU32(self + 0x24u, readGuestU32(floatAddr));
    u8* outer = self + 0x28u;
    if (outer == nullptr) {
        outer = callPtr(0x0308e578u, 0x2cu);
        if (outer == nullptr) {
            return self;
        }
    }
    u8* strObj = outer;
    if (strObj == nullptr) {
        strObj = callPtr(0x0308e578u, 0x2cu);
    }
    if (strObj != nullptr) {
        u8* fixedStr = strObj;
        if (fixedStr == nullptr) {
            fixedStr = callPtr(0x0308e578u, 0x0cu);
        }
        if (fixedStr != nullptr) {
            u8* baseStr = fixedStr;
            if (baseStr == nullptr) {
                baseStr = callPtr(0x0308e578u, 8u);
            }
            if (baseStr != nullptr) {
                writePtr(baseStr + 0x00u, strObj + 0x0cu);
                writeU32(baseStr + 0x04u, kSafeStringVtable);
            }
            writeU32(fixedStr + 0x08u, 0x20u);
            writeU32(fixedStr + 0x04u, kFixedSafeStringVtable);
            callVoid(0x030b0fbcu, fixedStr);
        }
        writeU32(strObj + 0x04u, innerVtbl);
        writeU8(readPtr(strObj), readGuestU8(kEmptyStringAddr));
    }
    writeU32(outer + 0x04u, outerVtbl);
    return self;
}

[[maybe_unused]] inline u8* constructTargetTracker(u8* self, u32 vtblA, u32 vtblB) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x5cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    u8* header = self;
    if (header == nullptr) {
        header = callPtr(0x0308e578u, 0x10u);
    }
    if (header != nullptr) {
        writeU32(header + 0x00u, 0u);
        writeU8(header + 0x08u, 0u);
        writeU32(header + 0x04u, 0x08000037u);
        writeU32(header + 0x0cu, vtblA);
    }
    u8* body = self + 0x10u;
    writeU32(self + 0x0cu, vtblB);
    if (body == nullptr) {
        body = callPtr(0x0308e578u, 0x4cu);
        if (body == nullptr) {
            return self;
        }
    }
    if (body == nullptr) {
        u8* linkA = callPtr(0x0308e578u, 0x0cu);
        if (linkA != nullptr) {
            callVoid(0x0378dca0u, linkA);
        }
    } else {
        callVoid(0x0378dca0u, body);
    }
    u8* linkB = body + 0x0cu;
    if (linkB == nullptr) {
        linkB = callPtr(0x0308e578u, 0x0cu);
    }
    if (linkB != nullptr) {
        callVoid(0x0378dca0u, linkB);
    }
    writeU32(body + 0x18u, readGuestU32(0x10549dd0u));
    writeU32(body + 0x1cu, readGuestU32(0x10549dd4u));
    writeU32(body + 0x20u, readGuestU32(0x10549dd8u));
    if (body + 0x24u == nullptr) {
        callPtr(0x0308e578u, 0x0cu);
    }
    if (body + 0x30u == nullptr) {
        callPtr(0x0308e578u, 0x0cu);
    }
    writeU32(body + 0x40u, 0u);
    writeU32(body + 0x44u, 0u);
    writeU32(body + 0x3cu, 0u);
    u8* tail = body + 0x48u;
    if (tail == nullptr) {
        tail = callPtr(0x0308e578u, 4u);
    }
    if (tail != nullptr) {
        writeU32(tail, 0u);
    }
    return self;
}

[[maybe_unused]] inline void sendActorFlagByHandle(u8* actor) {
    botw::GuestLocal<std::array<u8, 4u>> handleOutBuf;
    writeU32(handleOutBuf.ptr()->data(), 0u);
    u8* tag = callPtr(0x033a42f4u);
    const u32 found =
        callU32(0x0315bd54u, readPtr(actor + 0x390u), handleOutBuf.ptr()->data(), tag);
    u8* globalMgr = readGuestPtr(0x1046d5b0u);
    if (found != 0u) {
        u8* handlePtr = readPtr(handleOutBuf.ptr()->data());
        if (handlePtr != nullptr) {
            const u32 handleVal = readU32(handlePtr);
            const u32 mgrFlags = readU32(globalMgr + 0x730u);
            if (((mgrFlags >> 0x12u) & 1u) == 0u) {
                if (handleVal == 0xffffffffu || ((mgrFlags >> 0x0fu) & 1u) == 1u) {
                    if ((handleVal >> 0x18u) == readU32(globalMgr + 0x740u) &&
                        readU8(globalMgr + 0x716u) == 0u &&
                        callU32(0x0321095cu, readU32(readPtr(globalMgr + 0x70cu)), 1u,
                                handleVal & 0x00ffffffu, readU8(globalMgr + 0x714u), 0u) != 0u &&
                        readU8(globalMgr + 0x715u) != 0u) {
                        callVoid(0x0321095cu, readU32(readPtr(globalMgr + 0x710u)), 1u,
                                 handleVal & 0x00ffffffu, readU8(globalMgr + 0x714u), 0u);
                    }
                } else if (readU8(globalMgr + 0x716u) == 0u &&
                           callU32(0x0321095cu, readU32(readPtr(globalMgr + 0x70cu)), 1u, handleVal,
                                   readU8(globalMgr + 0x714u), 0u) != 0u &&
                           readU8(globalMgr + 0x715u) != 0u) {
                    callVoid(0x0321095cu, readU32(readPtr(globalMgr + 0x710u)), 1u, handleVal,
                             readU8(globalMgr + 0x714u), 0u);
                }
            }
            callVoid(0x0307cbe8u);
        }
    }
}

[[maybe_unused]] inline u32 quantizeCoord(f32 val, f32 step, f32 offset, f32 scaleLimit,
                                          u32 magicDoubleAddr, f32* outSign) {
    const f32 posSign = readGuestF32(0x100c0968u);
    const f32 negSign = readGuestF32(0x100c097cu);
    *outSign = static_cast<f32>(ppcFsel(static_cast<f64>(val), posSign, negSign));
    const f32 divVal = static_cast<f32>(std::fabs(static_cast<f64>(val)) / static_cast<f64>(step));
    u32 idx = static_cast<u32>(ppcFctiwz(static_cast<f64>(divVal)));
    const f32 idxF = static_cast<f32>(ppcU32ToDouble(idx, magicDoubleAddr));
    if (idxF != divVal && divVal < scaleLimit) {
        idx -= 1u;
    }
    const f32 q = static_cast<f32>(ppcU32ToDouble(idx, magicDoubleAddr));
    return std::bit_cast<u32>(std::fma(q, step, offset) * (*outSign));
}

} // namespace

namespace uking {

u8* buildMessageParam_025c4fbc(u8* self, u8* paramB, s32 mode, u8* paramD, const u8* flagsPtr) {
    const u16 flags = readU16(flagsPtr);
    u8* actor = readPtr(self);
    if (((flags >> 4u) & 1u) != 0u || ((flags >> 5u) & 1u) != 0u) {
        if (mode == 2) {
            botw::GuestLocal<std::array<u8, 0x20u>> msgBuf;
            u8* msg = msgBuf.ptr()->data();
            writeU32(msg + 0x00u, 0xffffffffu);
            writeU32(msg + 0x04u, 0u);
            writeU32(msg + 0x08u, 0u);
            writeU32(msg + 0x0cu, 0u);
            writeU32(msg + 0x10u, 0x101b1664u);
            writeU8(msg + 0x14u, static_cast<u8>((flags >> 5u) & 1u));
            writeU8(msg + 0x15u, 0u);
            u8* res = callPtr(0x025c4e60u, self, paramB, msg, paramD,
                              static_cast<u32>((flags >> 6u) & 1u));
            callVoid(0x03180688u, msg, 0u);
            return res;
        }
        return nullptr;
    }

    botw::GuestLocal<std::array<u8, 0x28u>> localBuf;
    u8* strBuf = localBuf.ptr()->data();
    writeSafeString(strBuf, 0x100ed818u);
    if (callU32(0x037b82e8u, self, strBuf) != 0u) {
        u8* altMsg = localBuf.ptr()->data() + 0x08u;
        callVoid(0x02b89174u, altMsg, actor);
        u8* res = callPtr(0x025c4e60u, self, paramB, altMsg, paramD,
                          static_cast<u32>((readU16(flagsPtr) >> 6u) & 1u));
        callVoid(0x03180688u, altMsg, 0u);
        return res;
    }

    botw::GuestLocal<std::array<u8, 0x1cu>> msgBuf;
    u8* msg = msgBuf.ptr()->data();
    writeU32(msg + 0x00u, 0xffffffffu);
    writeU32(msg + 0x04u, 0u);
    writeU32(msg + 0x08u, 0u);
    writeU32(msg + 0x0cu, 0u);
    writeU32(msg + 0x10u, 0x101b1314u);
    writePtr(msg + 0x14u, actor);

    u8 byteFlag = 1u;
    writeU8(msg + 0x18u, 0u);
    if (mode != 1 && readS32(readPtr(self + 0x24u)) < 1) {
        byteFlag = 0u;
    }
    u8 stateByte = (byteFlag != 0u) ? 2u : 0u;
    const u32 curFlags = readU16(flagsPtr);
    if (mode == 2) {
        stateByte |= 1u;
    } else {
        stateByte &= 0xfeu;
        if (mode == 3) {
            writeU8(msg + 0x18u, static_cast<u8>(stateByte & 0xfbu));
            u8* res = callPtr(0x025c4e60u, self, paramB, msg, paramD, (curFlags >> 6u) & 1u);
            callVoid(0x03180688u, msg, 0u);
            return res;
        }
    }

    writeU8(msg + 0x18u, stateByte);
    if (((curFlags >> 3u) & 1u) != 1u && readU8(readPtr(self + 0x8cu)) != 0u &&
        (actor == nullptr || ((readU32(actor + 0xa0cu) >> 1u) & 1u) == 0u)) {
        writeU8(msg + 0x18u, static_cast<u8>(stateByte | 4u));
    } else {
        writeU8(msg + 0x18u, static_cast<u8>(stateByte & 0xfbu));
    }
    u8* res = callPtr(0x025c4e60u, self, paramB, msg, paramD, (curFlags >> 6u) & 1u);
    callVoid(0x03180688u, msg, 0u);
    return res;
}

void collectAnimKeys_02177010(u8* self) {
    const u32 keyId = callU32(0x0217608cu, self);
    u8* resNode = callPtr(0x03596a28u, readPtr(readGuestPtr(0x1047c390u) + 0x50u), keyId);

    botw::GuestLocal<std::array<u8, 0x38u>> localBuf;
    u8* pairBuf = localBuf.ptr()->data() + 0x00u;
    u8* strBuf = localBuf.ptr()->data() + 0x08u;

    if (resNode == nullptr) {
        writeU32(pairBuf + 0x00u, 0u);
        writeU32(pairBuf + 0x04u, 0u);
        u8* owner = readPtr(self);
        if (readU8(self + 0x6cu) == 0u) {
            callVoid(0x0359bb54u, owner, guestPtr(0x100362c8u), pairBuf);
            callVoid(0x0359bb54u, owner, guestPtr(0x100362b0u), readPtr(self + 0x60u));
        } else {
            callVoid(0x0359bb54u, owner, guestPtr(0x10036298u), pairBuf);
            callVoid(0x0359bb54u, owner, guestPtr(0x100362bcu), readPtr(self + 0x60u));
        }
        u8* headA = readPtr(pairBuf + 0x00u);
        if (headA == nullptr || readU32(headA + 0x0cu) != readU32(pairBuf + 0x04u)) {
            callVoid(0x0359bb54u, readPtr(self), guestPtr(0x100362a0u), pairBuf);
        }
        u8* outList = readPtr(self + 0x60u);
        u8* headB = readPtr(outList + 0x00u);
        if (headB == nullptr || readU32(headB + 0x0cu) != readU32(outList + 0x04u)) {
            callVoid(0x0359bb54u, readPtr(self), guestPtr(0x100362a8u));
        }
        return;
    }

    writeU32(pairBuf + 0x00u, 0u);
    writeU32(pairBuf + 0x04u, 0u);
    if (readU8(self + 0x6cu) == 0u) {
        writeSafeString(strBuf, 0x100362c8u);
        callVoid(0x03595f64u, resNode, strBuf, pairBuf);
        writeSafeString(strBuf, 0x100362b0u);
        callVoid(0x03595f64u, resNode, strBuf, readPtr(self + 0x60u));
    } else {
        writeSafeString(strBuf, 0x10036298u);
        callVoid(0x03595f64u, resNode, strBuf, pairBuf);
        writeSafeString(strBuf, 0x100362bcu);
        callVoid(0x03595f64u, resNode, strBuf, readPtr(self + 0x60u));
    }
    u8* headA = readPtr(pairBuf + 0x00u);
    if (headA == nullptr || readU32(headA + 0x0cu) != readU32(pairBuf + 0x04u)) {
        writeSafeString(strBuf, 0x100362a0u);
        callVoid(0x03595f64u, resNode, strBuf, pairBuf);
    }
    u8* outList = readPtr(self + 0x60u);
    u8* headB = readPtr(outList + 0x00u);
    if (headB == nullptr || readU32(headB + 0x0cu) != readU32(outList + 0x04u)) {
        writeSafeString(strBuf, 0x100362a8u);
        callVoid(0x03595f64u, resNode, strBuf);
    }
}

u32 initCallbackA_02024fa4(u8* self, u32 heap) { return initOptionalCallback(self, heap, 0x92cu); }

u8* constructActorMgr_02a3ba00(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x3210u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    u8* base = self;
    if (base == nullptr) {
        base = callPtr(0x0308e578u, 8u);
    }
    if (base != nullptr) {
        writeU32(base + 0x00u, 0x10188e48u);
        writeU32(base + 0x04u, 0x10188e60u);
    }
    const u32 valA = readGuestU32(0x1018908cu);
    const u32 valB = readGuestU32(0x10189090u);
    writeU32(self + 0x24u, valA);
    writeU32(self + 0x00u, 0x10189190u);
    writeU32(self + 0x28u, valA);
    writeU8(self + 0x22u, 0u);
    writeU32(self + 0x38u, valB);
    writeU8(self + 0x21u, 0u);
    writeU32(self + 0x2cu, 0u);
    writeU32(self + 0x04u, 0x10189138u);
    writeU32(self + 0x34u, valB);
    writeU32(self + 0x08u, 0x10189150u);
    writeU32(self + 0x0cu, 0x10189180u);
    writeU8(self + 0x23u, 0u);
    writeU8(self + 0x20u, 0u);

    callVoid(0x04211384u, self + 0x3cu, 0x2f00u);
    callVoid(0x0420cbd8u, self + 0x3cu, 0x10u, 0x2f0u, 0x02a3dd74u);
    callVoid(0x04211384u, self + 0x2f3cu, 0x80u);
    callVoid(0x0420cbd8u, self + 0x2f3cu, 0x10u, 8u, 0x02a3dcf4u);

    u8* link = self + 0x2fbcu;
    if (link == nullptr) {
        link = callPtr(0x0308e578u, 0x0cu);
    }
    if (link != nullptr) {
        callVoid(0x0378dca0u, link);
    }
    callVoid(0x03626654u, self + 0x2fc8u, self);

    u8* poolA = self + 0x2ff8u;
    if (poolA == nullptr) {
        poolA = callPtr(0x0308e578u, 0x10cu);
    }
    if (poolA != nullptr) {
        initBufferPool(poolA);
    }

    u8* poolB = self + 0x3104u;
    if (poolB == nullptr) {
        poolB = callPtr(0x0308e578u, 0x10cu);
    }
    if (poolB != nullptr) {
        initBufferPool(poolB);
    }

    writePtr(readGuestPtr(0x1046cd00u) + 0x94u, self + 0x08u);
    return self;
}

u32 initCallbackB_02af46ac(u8* self, u32 heap) { return initOptionalCallback(self, heap, 0x548u); }

u8* constructActorObj_025121a4(u8* self, u32 paramB) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xc0u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x037b7cf0u, self, paramB);
    writeU32(self + 0x0cu, 0x100d47e4u);

    u8* blockA = self + 0x20u;
    if (blockA == nullptr) {
        blockA = callPtr(0x0308e578u, 0x28u);
    }
    if (blockA != nullptr) {
        writeU32(blockA + 0x08u, 0u);
        writeU32(blockA + 0x00u, 0u);
        writeU32(blockA + 0x04u, 0u);
        writeU32(blockA + 0x10u, 0u);
        writeU32(blockA + 0x0cu, 0u);
        u8* strA = blockA + 0x14u;
        if (strA == nullptr) {
            strA = callPtr(0x0308e578u, 8u);
        }
        if (strA != nullptr) {
            writeSafeString(strA, kEmptyStringAddr);
        }
        u8* strB = blockA + 0x1cu;
        if (strB == nullptr) {
            strB = callPtr(0x0308e578u, 8u);
        }
        if (strB != nullptr) {
            writeSafeString(strB, kEmptyStringAddr);
        }
        writeU32(blockA + 0x24u, 0u);
    }

    u8* blockB = self + 0x48u;
    if (blockB == nullptr) {
        blockB = callPtr(0x0308e578u, 0x18u);
    }
    if (blockB != nullptr) {
        writeU32(blockB + 0x0cu, 0u);
        writeU32(blockB + 0x04u, 0u);
        writeU32(blockB + 0x08u, 0u);
        writeU32(blockB + 0x00u, 0u);
        u8* strC = blockB + 0x10u;
        if (strC == nullptr) {
            strC = callPtr(0x0308e578u, 8u);
        }
        if (strC != nullptr) {
            writeSafeString(strC, kEmptyStringAddr);
        }
    }

    callVoid(0x0378c550u, self + 0x60u);

    u8* blockC = self + 0x68u;
    if (blockC == nullptr) {
        blockC = callPtr(0x0308e578u, 0x10u);
    }
    if (blockC != nullptr) {
        writeU32(blockC + 0x04u, 0u);
        writeU32(blockC + 0x08u, 0u);
        writeU32(blockC + 0x00u, 0u);
        writeU32(blockC + 0x0cu, 0u);
    }

    writeU32(self + 0x78u, readGuestU32(0x10549de8u));
    const u32 fConst = readGuestU32(0x100d46b8u);
    writeU32(self + 0x7cu, readGuestU32(0x10549decu));
    writeU8(self + 0x99u, 0u);
    writeU32(self + 0x80u, readGuestU32(0x10549df0u));
    writeU32(self + 0x88u, fConst);
    writeU8(self + 0x9au, 0u);
    writeU32(self + 0x84u, 0xffffffffu);
    writeU32(self + 0x94u, fConst);
    writeU32(self + 0x90u, fConst);
    writeU32(self + 0x8cu, fConst);
    writeU8(self + 0x98u, 0u);
    writeU8(self + 0x9bu, 0u);
    const u32 zeroX = readGuestU32(0x10549dd0u);
    const u32 zeroY = readGuestU32(0x10549dd4u);
    const u32 zeroZ = readGuestU32(0x10549dd8u);
    writeU32(self + 0x9cu, zeroX);
    writeU32(self + 0xa0u, zeroY);
    writeU32(self + 0xa4u, zeroZ);
    writeU32(self + 0xa8u, zeroX);
    writeU32(self + 0xacu, zeroY);
    writeU8(self + 0xbdu, 0u);
    writeU32(self + 0xb0u, zeroZ);
    writeU8(self + 0xbcu, 0u);
    writeU32(self + 0xb4u, fConst);
    writeU32(self + 0xb8u, fConst);
    return self;
}

u32 checkRttiDerived_0239b850(u8* self, const u8* rtti) {
    (void)self;
    if (rtti == getRttiSlot({0x1048a43cu, 0x1048a440u, 0x10098fc8u})) {
        return 1u;
    }
    if (rtti == getRttiSlot({0x104877bcu, 0x104877c0u, 0x10098f88u})) {
        return 1u;
    }
    if (rtti == getRttiSlot({0x1048739cu, 0x104873a0u, 0x10098f78u})) {
        return 1u;
    }
    if (rtti == getRttiSlot({0x10487388u, 0x10487384u, 0x10098f68u})) {
        return 1u;
    }
    if (rtti == getRttiSlot({0x10487130u, 0x10487158u, 0x10098f58u})) {
        return 1u;
    }
    if (rtti == getRttiSlot({0x10485ed4u, 0x10486d3cu, 0x10098f48u})) {
        return 1u;
    }
    return rtti == getRttiSlot({0x10485ed0u, 0x10486d38u, 0x10098f38u}) ? 1u : 0u;
}

u8* constructActorObj_02474e30(u8* self, u32 paramB) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x162cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x02017870u, self, paramB);
    writeU32(self + 0x0e8u, 0x100bf8acu);
    writeU32(self + 0x000u, 0x100bf844u);
    writeU32(self + 0x0f0u, 0x100bf854u);
    writeU32(self + 0xe90u, 0u);
    writeU32(self + 0x0ecu, 0x100bf86cu);
    writeU32(self + 0xe8cu, 0u);

    if (self + 0xe94u == nullptr) {
        callPtr(0x0308e578u, 0x0cu);
    }
    writeU32(self + 0xea0u, 0u);
    u8* slotA = self + 0xea4u;
    if (slotA == nullptr) {
        slotA = callPtr(0x0308e578u, 4u);
    }
    if (slotA != nullptr) {
        writeU32(slotA, 0u);
    }

    callVoid(0x04211384u, self + 0xea8u, 4u);
    u8* slotB = self + 0xea8u;
    if (slotB == nullptr) {
        slotB = callPtr(0x0308e578u, 4u);
    }
    if (slotB != nullptr) {
        writeU32(slotB, 0u);
    }

    writeU32(self + 0xeacu, readGuestU32(0x100bf6c0u));
    u8* sub = self + 0xeb0u;
    if (sub == nullptr) {
        sub = callPtr(0x0308e578u, 0x38u);
    }
    if (sub != nullptr) {
        u8* inner = sub;
        if (inner == nullptr) {
            inner = callPtr(0x0308e578u, 0x14u);
        }
        if (inner != nullptr) {
            writeU32(inner + 0x0cu, 0u);
            writeU32(inner + 0x04u, 0u);
            writeU32(inner + 0x10u, 0x100bf3ecu);
            writeU32(inner + 0x08u, 0u);
            writeU32(inner + 0x00u, 0u);
        }
        writePtr(sub + 0x14u, self);
        writeU32(sub + 0x10u, 0x100bf884u);
        u8* halfSlot = sub + 0x18u;
        if (halfSlot == nullptr) {
            halfSlot = callPtr(0x0308e578u, 2u);
        }
        if (halfSlot != nullptr) {
            writeU16(halfSlot, 0u);
        }
        writeU32(sub + 0x1cu, 0u);
        writeU32(sub + 0x24u, 0u);
        writeU32(sub + 0x20u, 0u);
        writeU32(sub + 0x2cu, 0u);
        writeU32(sub + 0x28u, 0u);
        writeU32(sub + 0x34u, 0u);
        writeU32(sub + 0x30u, 0u);
    }

    callVoid(0x02b270bcu, self + 0x0ee8u);
    callVoid(0x02b270bcu, self + 0x105cu);
    callVoid(0x02b270bcu, self + 0x11d0u);
    callVoid(0x02b270bcu, self + 0x1344u);
    callVoid(0x02b270bcu, self + 0x14b8u);
    return self;
}

u8* constructActorObj_02263ed8(u8* self, u32 paramB) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x90u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x023455c0u, self, paramB);
    writeU32(self + 0x0cu, 0x10065f10u);

    u8* blockA = self + 0x18u;
    if (blockA == nullptr) {
        blockA = callPtr(0x0308e578u, 0x5cu);
    }
    if (blockA != nullptr) {
        u8* strA = blockA;
        if (strA == nullptr) {
            strA = callPtr(0x0308e578u, 8u);
        }
        if (strA != nullptr) {
            writeSafeString(strA, kEmptyStringAddr);
        }
        u8* strB = blockA + 0x08u;
        if (strB == nullptr) {
            strB = callPtr(0x0308e578u, 8u);
        }
        if (strB != nullptr) {
            writeSafeString(strB, kEmptyStringAddr);
        }
        u8* strC = blockA + 0x10u;
        if (strC == nullptr) {
            strC = callPtr(0x0308e578u, 8u);
        }
        if (strC != nullptr) {
            writeSafeString(strC, kEmptyStringAddr);
        }
        callVoid(0x0420cbd8u, blockA + 0x18u, 2u, 0x20u, 0x02264eb4u);
    }

    writeU32(self + 0x74u, 0u);
    u8* blockB = self + 0x78u;
    if (blockB == nullptr) {
        blockB = callPtr(0x0308e578u, 0x18u);
        if (blockB == nullptr) {
            return self;
        }
    }
    u8* inner = blockB;
    if (inner == nullptr) {
        inner = callPtr(0x0308e578u, 0x14u);
    }
    if (inner != nullptr) {
        writeU32(inner + 0x0cu, 0u);
        writeU32(inner + 0x04u, 0u);
        writeU32(inner + 0x10u, 0x10065e30u);
        writeU32(inner + 0x08u, 0u);
        writeU32(inner + 0x00u, 0u);
    }
    writeU8(blockB + 0x14u, 0u);
    writeU32(blockB + 0x10u, 0x101b21bcu);
    return self;
}

void changeActorActionState_020411fc(u8* self, u32 nextState) {
    const u32 curState = readU32(self + 0xe9cu);
    if ((curState == 3u && nextState == 2u) || curState == nextState) {
        return;
    }

    if (nextState == 5u) {
        u8* mgr = readGuestPtr(0x104637acu);
        if (mgr != nullptr) {
            u8* slot = readPtr(mgr + 0x1acu);
            if (slot != nullptr) {
                u8* entry = readPtr(slot);
                if (entry != nullptr && readU32(mgr + 0x1a0u) == readU32(entry + 0x00u) &&
                    readU32(mgr + 0x1a4u) == readU32(entry + 0x04u)) {
                    botw::GuestLocal<std::array<u8, 4u>> msgIdBuf;
                    writeU32(msgIdBuf.ptr()->data(), 0x0800000du);
                    callVoid(0x03799f3cu, self, mgr + 0x1a0u, msgIdBuf.ptr()->data(), 0u, 1u);
                }
            }
        }
    }

    if ((nextState == 0x0cu || nextState == 0x0du) && readPtr(self + 0x3d0u) != nullptr) {
        botw::GuestLocal<std::array<u8, 8u>> strBuf;
        writeSafeString(strBuf.ptr()->data(), 0x100085e8u);
        u8* comp = callPtr(0x03171cd8u, readPtr(self + 0x3d0u), strBuf.ptr()->data());
        if (comp != nullptr) {
            callVoid(0x031707e4u, comp, readU32(self + 0xe9cu) == 0x0cu ? 1u : 0u);
        }
    }

    writeU32(self + 0xea0u, readGuestU32(0x100085c0u));
    const u32 randVal = callU32(0x030c499cu, readGuestU32(0x1046c948u));
    const u32 signedBit = (randVal & 2u) - 1u;
    const f64 dVal = ppcU32ToDouble(signedBit, 0x100085d0u);
    writeU32(self + 0xe9cu, nextState);
    writeF32(self + 0xeb4u, static_cast<f32>(dVal));
}

u8* constructActorObj_027c031c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x48u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU8(self + 0x00u, 0u);
    u8* link = self + 0x04u;
    if (link == nullptr) {
        link = callPtr(0x0308e578u, 0x0cu);
    }
    if (link != nullptr) {
        callVoid(0x0378dca0u, link);
    }
    u8* vec = self + 0x10u;
    if (vec == nullptr) {
        vec = callPtr(0x0308e578u, 0x0cu);
    }
    if (vec != nullptr) {
        const u32 val = readGuestU32(0x10130f90u);
        writeU32(vec + 0x00u, val);
        writeU32(vec + 0x08u, val);
        writeU32(vec + 0x04u, val);
    }

    u8* outer = self + 0x1cu;
    if (outer == nullptr) {
        outer = callPtr(0x0308e578u, 0x2cu);
        if (outer == nullptr) {
            return self;
        }
    }
    u8* strObj = outer;
    if (strObj == nullptr) {
        strObj = callPtr(0x0308e578u, 0x2cu);
    }
    if (strObj != nullptr) {
        u8* fixedStr = strObj;
        if (fixedStr == nullptr) {
            fixedStr = callPtr(0x0308e578u, 0x0cu);
        }
        if (fixedStr != nullptr) {
            u8* baseStr = fixedStr;
            if (baseStr == nullptr) {
                baseStr = callPtr(0x0308e578u, 8u);
            }
            if (baseStr != nullptr) {
                writePtr(baseStr + 0x00u, strObj + 0x0cu);
                writeU32(baseStr + 0x04u, kSafeStringVtable);
            }
            writeU32(fixedStr + 0x08u, 0x20u);
            writeU32(fixedStr + 0x04u, kFixedSafeStringVtable);
            callVoid(0x030b0fbcu, fixedStr);
        }
        writeU32(strObj + 0x04u, 0x10130be4u);
        writeU8(readPtr(strObj), readGuestU8(kEmptyStringAddr));
    }
    writeU32(outer + 0x04u, 0x10130c14u);
    return self;
}

u8* constructActorObj_027c4a70(u8* self, u32 paramB) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x4cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x037b7cf0u, self, paramB);
    u8* owner = readPtr(self);
    writeU32(self + 0x0cu, 0x101319ecu);

    u8* sub = self + 0x20u;
    if (sub == nullptr) {
        sub = callPtr(0x0308e578u, 0x20u);
    }
    if (sub != nullptr) {
        u8* msgNode = sub;
        if (msgNode == nullptr) {
            msgNode = callPtr(0x0308e578u, 0x10u);
        }
        if (msgNode != nullptr) {
            writeU8(msgNode + 0x08u, 0u);
            writePtr(msgNode + 0x00u, owner + 0x3d4u);
            writeU32(msgNode + 0x0cu, 0x1013190cu);
            writeU32(msgNode + 0x04u, 0x08000009u);
        }
        writeU32(sub + 0x0cu, 0x10131924u);
        u8* inner = sub + 0x10u;
        if (inner == nullptr) {
            inner = callPtr(0x0308e578u, 0x10u);
        }
        if (inner != nullptr) {
            u8* link = inner;
            if (link == nullptr) {
                link = callPtr(0x0308e578u, 0x0cu);
            }
            if (link != nullptr) {
                callVoid(0x0378dca0u, link);
            }
            u8* tail = inner + 0x0cu;
            if (tail == nullptr) {
                tail = callPtr(0x0308e578u, 4u);
            }
            if (tail != nullptr) {
                writeU32(tail, 0u);
            }
        }
    }

    u8* vec = self + 0x40u;
    if (vec == nullptr) {
        vec = callPtr(0x0308e578u, 0x0cu);
    }
    if (vec != nullptr) {
        const u32 v0 = readGuestU32(0x1013195cu);
        const u32 v1 = readGuestU32(0x10131960u);
        writeU32(vec + 0x00u, v0);
        writeU32(vec + 0x08u, v1);
        writeU32(vec + 0x04u, v0);
    }
    return self;
}

u8* constructStringHolderA_023ccec0(u8* self) {
    return constructStringHolder(self, 0x100a2664u, 0x100a259cu, 0x100a25ccu);
}

u8* constructStringHolderB_023d4098(u8* self) {
    return constructStringHolder(self, 0x100a3754u, 0x100a3628u, 0x100a3658u);
}

u8* constructActorObj_0253130c(u8* self, u32 paramB) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x4cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x037b7cf0u, self, paramB);
    writeU32(self + 0x0cu, 0x100d78e8u);

    u8* vec = self + 0x20u;
    if (vec == nullptr) {
        vec = callPtr(0x0308e578u, 0x0cu);
    }
    if (vec != nullptr) {
        writeU32(vec + 0x04u, 0u);
        writeU32(vec + 0x00u, 0u);
        writeU32(vec + 0x08u, 0u);
    }

    u8* owner = readPtr(self);
    u8* sub = self + 0x2cu;
    if (sub == nullptr) {
        sub = callPtr(0x0308e578u, 0x20u);
        if (sub == nullptr) {
            return self;
        }
    }
    u8* msgNode = sub;
    if (msgNode == nullptr) {
        msgNode = callPtr(0x0308e578u, 0x10u);
    }
    if (msgNode != nullptr) {
        writeU8(msgNode + 0x08u, 0u);
        writePtr(msgNode + 0x00u, owner + 0x3d4u);
        writeU32(msgNode + 0x0cu, 0x100d7834u);
        writeU32(msgNode + 0x04u, 0x08000008u);
    }
    writeU32(sub + 0x0cu, 0x100d784cu);
    u8* inner = sub + 0x10u;
    if (inner == nullptr) {
        inner = callPtr(0x0308e578u, 0x10u);
        if (inner == nullptr) {
            return self;
        }
    }
    u8* link = inner;
    if (link == nullptr) {
        link = callPtr(0x0308e578u, 0x0cu);
    }
    if (link != nullptr) {
        callVoid(0x0378dca0u, link);
    }
    u8* tail = inner + 0x0cu;
    if (tail == nullptr) {
        tail = callPtr(0x0308e578u, 4u);
    }
    if (tail != nullptr) {
        writeU32(tail, 0u);
    }
    return self;
}

u8* constructTrackerA_02823db4(u8* self) {
    return constructTargetTracker(self, 0x1013f0f8u, 0x1013f110u);
}

u8* constructTrackerB_028272d8(u8* self) {
    return constructTargetTracker(self, 0x1013f650u, 0x1013f690u);
}

u8* constructActorStrings_0239fa44(u8* self, u32 paramB) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x3cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x0379468cu, self, paramB);
    writeU32(self + 0x0cu, 0x1009a19cu);

    u8* block = self + 0x10u;
    if (block == nullptr) {
        block = callPtr(0x0308e578u, 0x2cu);
        if (block == nullptr) {
            return self;
        }
    }
    writeU32(block + 0x00u, 0u);
    for (u32 offset = 0x04u; offset <= 0x24u; offset += 0x08u) {
        u8* str = block + offset;
        if (str == nullptr) {
            str = callPtr(0x0308e578u, 8u);
        }
        if (str != nullptr) {
            writeSafeString(str, kEmptyStringAddr);
        }
    }
    return self;
}

u8* constructActorTracker_0283eb04(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x40u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    u8* header = self;
    if (header == nullptr) {
        header = callPtr(0x0308e578u, 0x10u);
    }
    if (header != nullptr) {
        writeU32(header + 0x00u, 0u);
        writeU8(header + 0x08u, 0u);
        writeU32(header + 0x04u, 0x080000d4u);
        writeU32(header + 0x0cu, 0x10142fecu);
    }
    u8* body = self + 0x10u;
    writeU32(self + 0x0cu, 0x10143014u);
    if (body == nullptr) {
        body = callPtr(0x0308e578u, 0x30u);
        if (body == nullptr) {
            return self;
        }
    }
    writeU32(body + 0x00u, 0u);
    u8* linkA = body + 0x04u;
    if (linkA == nullptr) {
        linkA = callPtr(0x0308e578u, 0x0cu);
    }
    if (linkA != nullptr) {
        callVoid(0x0378dca0u, linkA);
    }
    u8* linkB = body + 0x10u;
    if (linkB == nullptr) {
        linkB = callPtr(0x0308e578u, 0x0cu);
    }
    if (linkB != nullptr) {
        callVoid(0x0378dca0u, linkB);
    }
    if (body + 0x1cu == nullptr) {
        callPtr(0x0308e578u, 0x0cu);
    }
    u8* tail = body + 0x28u;
    if (tail == nullptr) {
        tail = callPtr(0x0308e578u, 4u);
    }
    if (tail != nullptr) {
        writeU32(tail, 0u);
    }
    writeU32(body + 0x2cu, 0u);
    return self;
}

u32 checkConditionMode_02890c24(u8* self) {
    const u32 mode = readU32(readPtr(self + 0x20u));
    u8* actor = readPtr(self);
    switch (mode) {
    case 0u:
        return callU32(0x02c1b6c0u, actor, 0u);
    case 1u:
        if (callU32(0x02c1b38cu, actor, 1u) != 0u) {
            return 1u;
        }
        break;
    case 2u:
        return readU8(actor + 0x437u) != 0u ? 1u : 0u;
    case 3u:
        break;
    case 4u:
        if (callU32(0x02c1b6c0u, actor, 1u) != 0u) {
            return 1u;
        }
        return callU32(0x02c1b5c4u, actor, 1u) != 0u ? 1u : 0u;
    default:
        return 0u;
    }

    if (callU32(0x02c1b6c0u, actor, 1u) != 0u) {
        return 1u;
    }
    if (callU32(0x02c1b5c4u, actor, 1u) != 0u) {
        return 1u;
    }
    return readU8(actor + 0x437u) != 0u ? 1u : 0u;
}

u8* constructTrivialObj_0247fcf8(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x54u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    u8* partA = self;
    if (partA == nullptr) {
        partA = callPtr(0x0308e578u, 0x18u);
    }
    if (partA != nullptr) {
        if (partA == nullptr) {
            callPtr(0x0308e578u, 8u);
        }
        if (partA + 0x08u == nullptr) {
            callPtr(0x0308e578u, 8u);
        }
        if (partA + 0x10u == nullptr) {
            callPtr(0x0308e578u, 8u);
        }
    }
    u8* partB = self + 0x18u;
    if (partB == nullptr) {
        partB = callPtr(0x0308e578u, 0x18u);
    }
    if (partB != nullptr) {
        if (partB == nullptr) {
            callPtr(0x0308e578u, 8u);
        }
        if (partB + 0x08u == nullptr) {
            callPtr(0x0308e578u, 8u);
        }
        if (partB + 0x10u == nullptr) {
            callPtr(0x0308e578u, 8u);
        }
    }
    if (self + 0x34u == nullptr) {
        callPtr(0x0308e578u, 0x10u);
    }
    if (self + 0x44u == nullptr) {
        callPtr(0x0308e578u, 0x10u);
    }
    return self;
}

u32 raycastWorldQuery_024797cc(u8* self, const u8* startPos, const u8* endPos, u8* paramD,
                               u8* paramE, u8* outHitPos, u8* outActorUserData) {
    botw::GuestLocal<std::array<u8, 0xe0u>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeU32(buf + 0x00u, 0x0fu);
    copyVec3(buf + 0x24u, startPos);
    copyVec3(buf + 0x30u, endPos);

    u8* worldMgr = callPtr(0x02b6768cu, self, 0u);
    u8* query = buf + 0x3cu;
    callVoid(0x034cc1f8u, query, worldMgr, buf + 0x00u);

    u8* ignoreHandle = callPtr(0x02b74860u, self + 0x844u, 0u);
    if (ignoreHandle != nullptr) {
        callVoid(0x034c9f0cu, query, ignoreHandle);
    }

    static constexpr std::array<u32, 8> kLayerIds = {8u, 10u, 2u, 0u, 4u, 3u, 5u, 0x0cu};
    for (u32 i = 0u; i < kLayerIds.size(); ++i) {
        u8* layerSlot = buf + 0x04u + i * 4u;
        writeU32(layerSlot, kLayerIds[i]);
        callVoid(0x034c9b4cu, query, layerSlot);
    }

    callVoid(0x034c9df4u, query, buf + 0x24u, buf + 0x30u);
    writeU32(buf + 0x90u, 0u);

    if (callU32(0x034cc2ccu, query, 0u) == 0u) {
        callVoid(0x034cc278u, query, 2u);
        return 0u;
    }

    if (paramD != nullptr) {
        callVoid(0x034c9f68u, query, paramD);
    }
    if (paramE != nullptr) {
        callVoid(0x034ca034u, query, paramE);
    }
    if (outHitPos != nullptr) {
        writeU32(outHitPos + 0x04u, 0u);
        writeU32(outHitPos + 0x00u, readU32(buf + 0x94u));
    }

    if (outActorUserData != nullptr) {
        u8* hitObj = readPtr(buf + 0xd0u);
        if (hitObj != nullptr) {
            u8* hitActor = readPtr(hitObj + 0x60u);
            if (hitActor != nullptr) {
                const u8* rttiSlot = getRttiSlot({0x10485e9cu, 0x10486518u, 0x100bfe74u});
                if (callU32(readU32(readPtr(hitActor) + 0x0cu), hitActor, rttiSlot) != 0u) {
                    callVoid(0x0312a6e4u, hitActor, outActorUserData);
                }
            }
        }
    }

    callVoid(0x034cc278u, query, 2u);
    return 1u;
}

u32 checkTargetInRange_027f3bf4(u8* self) {
    if (callU32(0x027f3bbcu, self, readU32(self + 0x8cu)) != 0u) {
        return 0u;
    }

    u8* handleSlot = callPtr(0x027f0e4cu, self);
    u8* defaultTarget = callPtr(0x0339822cu, handleSlot);
    if (callU32(0x03396670u, handleSlot) == 0u) {
        if (defaultTarget == nullptr) {
            return 0u;
        }
    } else {
        botw::GuestLocal<std::array<u8, 0x10u>> linkBuf;
        u8* link = linkBuf.ptr()->data();
        const u32 ok =
            resolveActorBaseLink(link, handleSlot, {0x10485cd8u, 0x10485cdcu, 0x10138c50u});
        if (ok == 0u || callU32(0x0202d224u, link) != 0u) {
            callVoid(0x031f9d70u, link, 2u);
            return 0u;
        }
        callVoid(0x031f9d70u, link, 2u);
    }

    u8* actor = readPtr(self);
    botw::GuestLocal<std::array<u8, 0x0cu>> posBuf;
    u8* pos = posBuf.ptr()->data();
    writeU32(pos + 0x00u, readU32(actor + 0x204u));
    writeU32(pos + 0x04u, readU32(actor + 0x214u));
    writeU32(pos + 0x08u, readU32(actor + 0x224u));
    const f32 dist = callF32(0x03c6fd44u, pos, self + 0x74u);
    return dist <= readF32(readPtr(self + 0x40u)) ? 1u : 0u;
}

void updateTagBitflags_029efdc4(u8* self) {
    u8* tagSystem = readGuestPtr(0x1046ca84u);
    botw::GuestLocal<std::array<u8, 0x0cu>> tagBuf;
    u8* tagState = tagBuf.ptr()->data();
    callVoid(0x0396bd98u, tagState);
    writeU16(self + 0x0eu, 0u);
    if (tagSystem == nullptr) {
        return;
    }

    callVoid(readU32(readPtr(self + 0x04u) + 0x1cu), self);
    if (callU32(0x0310e564u, tagSystem, tagState, readPtr(self), 1u) == 0u) {
        return;
    }

    if (callU32(0x0310e678u, tagSystem, tagState, 0x2aab5f92u) != 0u) {
        writeU16(self + 0x0eu, static_cast<u16>(readU16(self + 0x0eu) | 1u));
    }
    if (callU32(0x0310e678u, tagSystem, tagState, 0x0f3fc1b8u) != 0u) {
        writeU16(self + 0x0eu, static_cast<u16>(readU16(self + 0x0eu) | 0x100u));
    }

    struct TagFlag {
        u32 hash;
        u16 bit;
    };
    static constexpr std::array<TagFlag, 7> kExclusiveTags = {{
        {0x09731e0du, 2u},
        {0x923a4962u, 4u},
        {0x60493fd1u, 8u},
        {0x7881f260u, 0x10u},
        {0x24903b32u, 0x20u},
        {0xba0fd800u, 0x40u},
        {0x38b880ebu, 0x80u},
    }};
    for (const auto& entry : kExclusiveTags) {
        if (callU32(0x0310e678u, tagSystem, tagState, entry.hash) != 0u) {
            writeU16(self + 0x0eu, static_cast<u16>(readU16(self + 0x0eu) | entry.bit));
            break;
        }
    }
}

void notifyLinkedActorOnce_024c7c68(u8* self) {
    if (((readU32(self + 0x1acu) >> 1u) & 1u) != 0u) {
        return;
    }

    u8* actor = readPtr(self);
    u8* slot = actor + 0x3a4u;
    if (slot != nullptr && readU32(slot) != 0u) {
        u8* sub = readPtr(readPtr(actor + 0x3a8u));
        if (sub != nullptr) {
            callVoid(0x03458474u, sub);
        }
    }

    botw::GuestLocal<std::array<u8, 0x10u>> localBuf;
    u8* link = localBuf.ptr()->data();
    u8* msgBuf = localBuf.ptr()->data() + 0x0cu;
    u8* handleSlot = callPtr(0x024c69b8u, self);
    const u32 ok =
        resolveActorBaseLink(link, handleSlot + 0x04u, {0x10485cd8u, 0x10485cdcu, 0x100c85ecu});

    if (ok != 0u) {
        u8* payload = callPtr(0x024c7bdcu, self);
        writeU32(payload, 1u);
        writeU32(msgBuf, 0x080000c8u);
        u8* receiver = callPtr(0x030e0414u, link);
        callVoid(0x03799f3cu, readPtr(self), receiver, msgBuf, payload, 0u);
    }

    writeU32(self + 0x1acu, readU32(self + 0x1acu) | 2u);
    u8* state = callPtr(0x024c69b8u, self);
    writeU32(state + 0xe4u, readU32(state + 0xe4u) | 2u);
    callVoid(0x031f9d70u, link, 2u);
}

void dispatchActorCarryAction_022e78e0(u8* self, u8* pos, u32 flag) {
    u8* actor = readPtr(self);
    const u8* rttiSlot = getRttiSlot({0x104868f4u, 0x104868f8u, 0x1007a244u});
    if (actor == nullptr ||
        callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) == 0u ||
        actor == nullptr) {
        callVoid(0x030ea2e0u, self);
        return;
    }

    const u32 action = readU32(self + 0x24u);
    const u32 modeByte = readU8(self + 0x39u);
    switch (action) {
    case 0u:
    case 4u:
        if (pos != nullptr) {
            callVoid(0x0202c208u, actor, modeByte, 2u, self + 0x4cu, pos);
        } else {
            callVoid(0x0202c208u, actor, modeByte, 3u, guestPtr(0x10549dd0u), 0u, flag);
        }
        return;
    case 1u:
        callVoid(0x0202c208u, actor, modeByte, 3u, guestPtr(0x10549dd0u), 0u, flag);
        return;
    case 2u:
        callVoid(0x0202c208u, actor, modeByte, 4u, guestPtr(0x10549dd0u), 0u, flag);
        return;
    case 3u:
        callVoid(0x0202c208u, actor, modeByte, 2u, self + 0x4cu, pos);
        return;
    case 0xffffffffu:
        callVoid(0x0202c208u, actor, modeByte, 1u, self + 0x4cu, 0u);
        return;
    default:
        return;
    }
}

u32 tryEquipAndAssign_02884c84(u8* self, u8* paramB, u8* paramC) {
    if (callU32(0x025caf24u, self, paramB, paramC) != 0u) {
        return 1u;
    }
    u8* owner = readPtr(self);
    if (callU32(0x0294e318u, owner) != 0u) {
        u8* handleSlot = callPtr(0x0294e3b8u, owner);
        if (handleSlot != nullptr) {
            botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
            u8* link = linkBuf.ptr()->data();
            const u32 ok =
                resolveActorBaseLink(link, handleSlot, {0x10485cd8u, 0x10485cdcu, 0x1014d4e0u});
            if (ok != 0u && callU32(0x030e01e4u, link) != 0u) {
                callVoid(0x025c492cu, paramB, handleSlot);
                writeU8(paramB + 0x40u, static_cast<u8>(readU8(paramB + 0x40u) | 1u));
                callVoid(0x031f9d70u, link, 2u);
                return 1u;
            }
            callVoid(0x031f9d70u, link, 2u);
        }
    }
    return 0u;
}

void updateSafePosition_02480da0(u8* self) {
    u8* sub = callPtr(0x037966a8u, self);
    if (sub == nullptr || callU32(0x0344a570u, sub) == 0u) {
        return;
    }
    u8* state = callPtr(readU32(readPtr(self + 0xe8u) + 0x16cu), self);
    if (state == nullptr) {
        return;
    }
    const u32 kind = readU32(state + 0x258u) & 0xffffu;
    if (kind == 0x17u || kind == 5u || kind == 0x0au) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x18u>> localBuf;
    u8* curPos = localBuf.ptr()->data() + 0x00u;
    u8* prevPos = localBuf.ptr()->data() + 0x0cu;

    const f32 prevX = readF32(self + 0xf9cu);
    const f32 prevY = readF32(self + 0xfa0u);
    const f32 prevZ = readF32(self + 0xfa4u);
    const f32 curX = readF32(self + 0x204u);
    const f32 curY = readF32(self + 0x214u);
    const f32 curZ = readF32(self + 0x224u);

    writeF32(curPos + 0x00u, curX);
    writeF32(curPos + 0x04u, curY);
    writeF32(curPos + 0x08u, curZ);
    writeF32(prevPos + 0x00u, prevX);
    writeF32(prevPos + 0x04u, prevY);
    writeF32(prevPos + 0x08u, prevZ);

    const f32 dx = prevX - curX;
    const f32 dz = prevZ - curZ;
    const f32 distSq = std::fma(dx, dx, dz * dz);
    const f32 minSq = readGuestF32(0x100c12ccu);
    const f32 inv =
        invSqrtNormLenSq(distSq, minSq, readGuestF32(0x100c12e4u), readGuestF32(0x100c12d4u));
    const f32 dist = inv * distSq;

    if (dist < readGuestF32(0x100c1364u) &&
        static_cast<f32>(std::fabs(static_cast<f64>(prevY - curY))) < readGuestF32(0x100c12dcu)) {
        if (dist < readGuestF32(0x100c1368u)) {
            return;
        }
        callVoid(0x02b683c4u, self, prevPos, curPos, curPos, -1, minSq, readGuestF32(0x100c136cu));
    }

    writeU32(self + 0xf9cu, readU32(curPos + 0x00u));
    writeU32(self + 0xfa0u, readU32(curPos + 0x04u));
    writeU32(self + 0xfa4u, readU32(curPos + 0x08u));
}

u32 findSlotByLink_024ba198(u8* self) {
    u8* handleSlot = self + 0x844u;
    if (callU32(0x0378da88u, handleSlot) == 0u) {
        return 0u;
    }
    botw::GuestLocal<std::array<u8, 0x0cu>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    const u32 ok = resolveActorBaseLink(link, handleSlot, {0x10485cd8u, 0x10485cdcu, 0x100c5f54u});
    if (ok != 0u) {
        u8* target = callPtr(0x030e08e8u, link);
        const u32 res = callU32(0x024b8510u, self, target, 0u, 0u);
        callVoid(0x031f9d70u, link, 2u);
        return res;
    }
    callVoid(0x031f9d70u, link, 2u);
    return 0u;
}

u32 getActorEntryValue_024ba380(u8* self, const u8* handleSlot) {
    botw::GuestLocal<std::array<u8, 0x10u>> localBuf;
    u8* link = localBuf.ptr()->data() + 0x00u;
    u8* targetPtrBuf = localBuf.ptr()->data() + 0x0cu;
    const u32 ok = resolveActorBaseLink(link, handleSlot, {0x10485cd8u, 0x10485cdcu, 0x100c5f54u});
    if (ok == 0u) {
        callVoid(0x031f9d70u, link, 2u);
        return 0u;
    }
    writePtr(targetPtrBuf, callPtr(0x030e08e8u, link));
    const u32 idx = callU32(0x024b844cu, self, targetPtrBuf);
    if (idx == 0xffffffffu) {
        callVoid(0x031f9d70u, link, 2u);
        return 0u;
    }
    u8* base = readPtr(self + 0xfb4u);
    if (idx < readU32(self + 0xfb0u)) {
        base += idx * 0x24u;
    }
    const u32 value = readU32(base + 0x1cu);
    callVoid(0x031f9d70u, link, 2u);
    return value;
}

void commitPendingHandle_029aa344(u8* self) {
    if (callU32(0x0378da88u, self + 0x3cu) != 0u) {
        botw::GuestLocal<std::array<u8, 0x18u>> localBuf;
        u8* link = localBuf.ptr()->data() + 0x00u;
        u8* pos = localBuf.ptr()->data() + 0x0cu;
        const u32 ok =
            resolveActorBaseLink(link, self + 0x3cu, {0x10485cd8u, 0x10485cdcu, 0x10177ef0u});
        if (ok != 0u) {
            u8* mtx = callPtr(0x030e3a9cu, link);
            writeU32(pos + 0x00u, readU32(mtx + 0x0cu));
            writeU32(pos + 0x04u, readU32(readPtr(self) + 0x214u));
            writeU32(pos + 0x08u, readU32(mtx + 0x2cu));
            if (callU32(0x029aa224u, self, pos) != 0u) {
                callVoid(0x0378dc60u, self + 0x30u, self + 0x3cu);
                callVoid(0x0378da14u, self + 0x3cu);
                callVoid(0x031f9d70u, link, 2u);
                return;
            }
        }
        callVoid(0x031f9d70u, link, 2u);
    }
    callVoid(0x0378da14u, self + 0x30u);
    callVoid(0x0378da14u, self + 0x3cu);
}

u32 setupModelResources_0203c12c(u8* self, u32 paramB, u8* resObj) {
    const u8* rttiSlot = getRttiSlot({0x10486b5cu, 0x10486ba8u, 0x10007bdcu});
    if (resObj == nullptr || callU32(readU32(readPtr(resObj) + 0x0cu), resObj, rttiSlot) == 0u ||
        resObj == nullptr) {
        return 0u;
    }

    u8* model = readPtr(self + 0x30u);
    if (model == nullptr) {
        model = callPtr(0x03464be4u, resObj + 0x04u, paramB);
        writePtr(self + 0x30u, model);
        if (model == nullptr) {
            return 0u;
        }
    }

    if (readPtr(self + 0x34u) == nullptr) {
        botw::GuestLocal<std::array<u8, 0x2cu>> descBuf;
        u8* desc = descBuf.ptr()->data();
        writePtr(desc + 0x00u, model);
        writeU32(desc + 0x04u, readU32(resObj + 0x54u));
        writeU32(desc + 0x08u, readU32(resObj + 0x58u));
        writeU32(desc + 0x0cu, readU32(resObj + 0x5cu));
        writeU32(desc + 0x10u, readU32(resObj + 0x60u));
        writeU32(desc + 0x14u, readU32(resObj + 0x64u));
        writeU32(desc + 0x18u, readU32(resObj + 0x68u));
        writeU32(desc + 0x1cu, readU32(resObj + 0x6cu));
        writeU32(desc + 0x20u, readGuestU32(0x10007c64u));
        writeU32(desc + 0x24u, readGuestU32(0x10007c68u));
        writeU32(desc + 0x28u, readGuestU32(0x10007c6cu));

        u8* anim = callPtr(0x0346312cu, desc, paramB);
        writePtr(self + 0x34u, anim);
        if (anim == nullptr) {
            return 0u;
        }
    }

    writeU32(self + 0x3cu, readU32(resObj + 0x50u));
    writeU32(self + 0x40u, readU32(resObj + 0x70u));
    return 1u;
}

} // namespace uking

BOTW_EXPORT(0x025c4fbc, &uking::buildMessageParam_025c4fbc);
BOTW_EXPORT(0x02177010, &uking::collectAnimKeys_02177010);
BOTW_EXPORT(0x02024fa4, &uking::initCallbackA_02024fa4);
BOTW_EXPORT(0x02a3ba00, &uking::constructActorMgr_02a3ba00);
BOTW_EXPORT(0x02af46ac, &uking::initCallbackB_02af46ac);
BOTW_EXPORT(0x025121a4, &uking::constructActorObj_025121a4);
BOTW_EXPORT(0x0239b850, &uking::checkRttiDerived_0239b850);
BOTW_EXPORT(0x02474e30, &uking::constructActorObj_02474e30);
BOTW_EXPORT(0x02263ed8, &uking::constructActorObj_02263ed8);
BOTW_EXPORT(0x020411fc, &uking::changeActorActionState_020411fc);
BOTW_EXPORT(0x027c031c, &uking::constructActorObj_027c031c);
BOTW_EXPORT(0x027c4a70, &uking::constructActorObj_027c4a70);
BOTW_EXPORT(0x023ccec0, &uking::constructStringHolderA_023ccec0);
BOTW_EXPORT(0x023d4098, &uking::constructStringHolderB_023d4098);
BOTW_EXPORT(0x0253130c, &uking::constructActorObj_0253130c);
BOTW_EXPORT(0x02823db4, &uking::constructTrackerA_02823db4);
BOTW_EXPORT(0x028272d8, &uking::constructTrackerB_028272d8);
BOTW_EXPORT(0x0239fa44, &uking::constructActorStrings_0239fa44);
BOTW_EXPORT(0x0283eb04, &uking::constructActorTracker_0283eb04);
BOTW_EXPORT(0x02890c24, &uking::checkConditionMode_02890c24);
BOTW_EXPORT(0x0247fcf8, &uking::constructTrivialObj_0247fcf8);
BOTW_EXPORT(0x024797cc, &uking::raycastWorldQuery_024797cc);
BOTW_EXPORT(0x027f3bf4, &uking::checkTargetInRange_027f3bf4);
BOTW_EXPORT(0x029efdc4, &uking::updateTagBitflags_029efdc4);
BOTW_EXPORT(0x024c7c68, &uking::notifyLinkedActorOnce_024c7c68);
BOTW_EXPORT(0x022e78e0, &uking::dispatchActorCarryAction_022e78e0);
BOTW_EXPORT(0x02884c84, &uking::tryEquipAndAssign_02884c84);
BOTW_EXPORT(0x02480da0, &uking::updateSafePosition_02480da0);
BOTW_EXPORT(0x024ba198, &uking::findSlotByLink_024ba198);
BOTW_EXPORT(0x024ba380, &uking::getActorEntryValue_024ba380);
BOTW_EXPORT(0x029aa344, &uking::commitPendingHandle_029aa344);
BOTW_EXPORT(0x0203c12c, &uking::setupModelResources_0203c12c);
