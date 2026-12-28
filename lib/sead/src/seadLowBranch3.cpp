#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kCafeOsGx2InvalidateAddr = 0x040046d0u;
[[maybe_unused]] constexpr u32 kCafeOsFsCloseFileAddr = 0x04004e88u;
[[maybe_unused]] constexpr u32 kCafeOsFsGetStatFileAddr = 0x04004ec0u;
[[maybe_unused]] constexpr u32 kCafeOsFsInitCmdBlockAddr = 0x04004ed8u;
[[maybe_unused]] constexpr u32 kCafeOsFsOpenFileAddr = 0x04004ef0u;
[[maybe_unused]] constexpr u32 kCafeOsFsSetCmdPriorityAddr = 0x04004f10u;
[[maybe_unused]] constexpr u32 kCafeOsGetCoreIdAddr = 0x04005070u;
[[maybe_unused]] constexpr u32 kCafeOsIsDebuggerInitializedAddr = 0x04005110u;
[[maybe_unused]] constexpr u32 kCafeOsLockMutexAddr = 0x04005138u;
[[maybe_unused]] constexpr u32 kCafeOsUnlockMutexAddr = 0x040051e0u;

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

[[maybe_unused]] inline u64 readGuestU64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u64>(*botw::guest_to_host<botw::be<u64>>(addr));
#else
    (void)addr;
    return 0ull;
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

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 v) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = v;
#else
    (void)addr;
    (void)v;
#endif
}

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 v) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = v;
#else
    (void)addr;
    (void)v;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline s8 readS8(const u8* p) { return static_cast<s8>(*p); }

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline s16 readS16(const u8* p) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(p));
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

[[maybe_unused]] inline u8* readPtr(const u8* p) { return guestPtr(readU32(p)); }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<botw::be<u64>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writePtr(u8* p, const void* ptr) { writeU32(p, toGuestAddr(ptr)); }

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

[[maybe_unused]] inline f64 u32ToF64Sub(u32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(val);
    return std::bit_cast<f64>(bits) - bias;
}

[[maybe_unused]] inline f64 s32ToF64Sub(s32 val, f64 bias) {
    const u32 flipped = static_cast<u32>(val) ^ 0x80000000u;
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(flipped);
    return std::bit_cast<f64>(bits) - bias;
}

[[maybe_unused]] inline u32 floatToU32Ppc(f32 val, f32 twoPow31) {
    if (twoPow31 <= val) {
        return static_cast<u32>(static_cast<s32>(val - twoPow31)) + 0x80000000u;
    }
    return static_cast<u32>(static_cast<s32>(val));
}

[[maybe_unused]] inline void initFixedString(u8* buf, u32 strBufSize, u32 subVtableAddr,
                                             u32 outerVtableAddr) {
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, 0x10263910u);
    writeU32(buf + 0x08u, strBufSize);
    writeU32(buf + 0x04u, 0x10263950u);
    callVoid(0x030b0fbcu, buf);
    writeU32(buf + 0x04u, subVtableAddr);
    writeU8(readPtr(buf + 0x00u), readGuestU8(0x10263a00u));
    writeU32(buf + 0x04u, outerVtableAddr);
}

[[maybe_unused]] inline void initListHeaderZero(u8* node) {
    writeU32(node + 0x00u, 0u);
    writeU32(node + 0x04u, 0u);
    writeU32(node + 0x08u, 0u);
}

[[maybe_unused]] inline void initIntrusiveListNode(u8* listBase) {
    writeU32(listBase + 0x00u, 0u);
    writePtr(listBase + 0x08u, listBase + 0x04u);
    writePtr(listBase + 0x04u, listBase + 0x04u);
}

[[maybe_unused]] inline void initRingListWithTail(u8* node) {
    writePtr(node + 0x00u, node);
    writePtr(node + 0x04u, node);
    writeU32(node + 0x08u, 0u);
    writeU32(node + 0x0cu, 0xffffffffu);
}

[[maybe_unused]] inline u8* initQuadListObjCommon(u8* self, u32 vtableAddr) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x44u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x40u, vtableAddr);
    initListHeaderZero(self + 0x00u);
    initListHeaderZero(self + 0x0cu);
    initListHeaderZero(self + 0x18u);
    initListHeaderZero(self + 0x24u);
    writeU32(self + 0x34u, 0u);
    writeU32(self + 0x38u, 0u);
    writeU32(self + 0x30u, 0u);
    writeU32(self + 0x3cu, 0u);
    return self;
}

[[maybe_unused]] inline void parseAudioChunkHeaderCommon(u8* outInfo, const u8* data, u32 magic) {
    if (outInfo == nullptr) {
        outInfo = callPtr(0x0308e578u, 8u);
        if (outInfo == nullptr) {
            return;
        }
    }
    writeU32(outInfo + 0x00u, 0u);
    writeU8(outInfo + 0x04u, 0u);
    const u32 hdrMagic = (static_cast<u32>(readU8(data + 0u)) << 24u) |
                         (static_cast<u32>(readU8(data + 1u)) << 16u) |
                         (static_cast<u32>(readU8(data + 2u)) << 8u) |
                         static_cast<u32>(readU8(data + 3u));
    if (hdrMagic != magic) {
        return;
    }

    const u16 bom = readU16(data + 4u);
    const u8 bomHi = static_cast<u8>(bom >> 8u);
    const u8 bomLo = static_cast<u8>(bom & 0xffu);
    if (bomHi == 0xffu || bomHi != 0xfeu || bomLo != 0xffu) {
        if (readGuestU32(0x10549fe8u) != 1u) {
            return;
        }
    } else if (readGuestU32(0x10549fe8u) != 0u) {
        return;
    }

    const u16 version = readU16(data + 6u);
    if (version != 2u) {
        if (version != 1u) {
            return;
        }
        writeU8(outInfo + 0x04u, 1u);
    }
    writePtr(outInfo + 0x00u, data);
}

[[maybe_unused]] inline void resolveActorEntityToMsgBuf(u8* actorHandle, u8* msgBuf) {
    writeU8(msgBuf + 0x08u, 0u);
    writeU32(msgBuf + 0x04u, 0u);
    writeU8(msgBuf + 0x00u, 0u);
    const s32 actorId = readS32(actorHandle + 0x04u);
    if (actorId == -1) {
        callVoid(0x031f9dc0u, msgBuf, nullptr);
        return;
    }
    u8* const lockObj = callPtr(0x0378d87cu, readU32(actorHandle + 0x00u));
    u8* entity = callPtr(0x0378d8dcu, readU32(actorHandle + 0x00u), actorId,
                         static_cast<u32>(readU8(actorHandle + 0x08u)));
    if (entity != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, 0x101ade24u);
        }
        const u32 rttiVtbl = readU32(readPtr(entity + 0xe8u) + 0x0cu);
        if (callU32(rttiVtbl, entity, guestPtr(0x10485cdcu)) == 0u) {
            entity = nullptr;
        }
        callVoid(0x031f9dc0u, msgBuf, entity);
    }
    if (lockObj != nullptr) {
        callVoid(0x030bb69cu, lockObj);
    }
}

[[maybe_unused]] inline void initAudioMsgBuf(u8* msgBuf, u8* actorHandle, u32 rttiFallbackAddr) {
    writeU8(msgBuf + 0x08u, 0u);
    writeU32(msgBuf + 0x04u, 0u);
    writeU8(msgBuf + 0x00u, 0u);
    const s32 actorId = readS32(actorHandle + 0x04u);
    if (actorId == -1) {
        callVoid(0x031f9dc0u, msgBuf, nullptr);
        return;
    }
    u8* const lockObj = callPtr(0x0378d87cu, readU32(actorHandle + 0x00u));
    u8* entity = callPtr(0x0378d8dcu, readU32(actorHandle + 0x00u), actorId,
                         static_cast<u32>(readU8(actorHandle + 0x08u)));
    if (entity != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, rttiFallbackAddr);
        }
        const u32 rttiVtbl = readU32(readPtr(entity + 0xe8u) + 0x0cu);
        if (callU32(rttiVtbl, entity, guestPtr(0x10485cdcu)) == 0u) {
            entity = nullptr;
        }
        callVoid(0x031f9dc0u, msgBuf, entity);
    }
    if (lockObj != nullptr) {
        callVoid(0x030bb69cu, lockObj);
    }
}

} // namespace

namespace sead {

u8* initDisplaySubObj03a1dee8(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x30u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0x10359f68u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x10u, 0u);
    writeU32(self + 0x14u, 0u);

    const u32 fillVal = readGuestU32(0x10359e8cu);
    writeU32(self + 0x18u, readGuestU32(0x10359e88u));
    writeU32(self + 0x1cu, fillVal);
    writeU32(self + 0x20u, fillVal);
    writeU32(self + 0x24u, fillVal);
    writeU32(self + 0x28u, readGuestU32(0x10359e90u));
    writeU32(self + 0x2cu, readGuestU32(0x10359e94u));
    return self;
}

u8* initQuadListObjA039d23cc(u8* self) { return initQuadListObjCommon(self, 0x10352af8u); }

u8* initQuadListObjB039d2928(u8* self) { return initQuadListObjCommon(self, 0x10352b08u); }

u8* initAnimNode03a88f10(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xd8u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0xd4u, 0x10363aa4u);
    callVoid(0x03a7e38cu, self + 0x08u);
    writeU8(self + 0xa8u, 0u);
    initListHeaderZero(self + 0xacu);
    writeU32(self + 0xb8u, 0u);
    initListHeaderZero(self + 0xbcu);
    writeU32(self + 0xc8u, 0u);
    writeU32(self + 0xd0u, 0xffffffffu);
    writeU32(self + 0xccu, 0xffffffffu);
    return self;
}

u8* initResourceStringObj03a09168(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1484u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x00u, 0x10356ce0u);
    initFixedString(self + 0x34u, 0x400u, 0x10356ba8u, 0x10356bd8u);
    writeU8(self + 0x440u, 0u);
    writeU32(self + 0x1434u, 0u);
    writeU32(self + 0x1438u, 0u);
    writeU32(self + 0x143cu, 0u);
    callVoid(0x030bb49cu, self + 0x1440u);
    writeU32(self + 0x1480u, 0u);
    writeU32(self + 0x147cu, 0u);
    writeU32(self + 0x1038u, 0x10356c30u);
    writeU32(self + 0x103cu, 0x10356c38u);
    return self;
}

u8* initParamGroupA039bc954(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x90u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03acfe58u, self + 0x00u);
    writeU32(self + 0x08u, 0x1034d610u);
    callVoid(0x03acfe58u, self + 0x10u);
    writeU32(self + 0x18u, 0x1034d6a0u);
    callVoid(0x0420cbd8u, self + 0x20u, 4u, 0x10u, 0x039bb840u);
    callVoid(0x03acfe58u, self + 0x60u);
    writeU32(self + 0x68u, 0x1034d7c0u);
    callVoid(0x03acfe58u, self + 0x70u);
    writeU32(self + 0x78u, 0x1034d7c0u);
    callVoid(0x03acfe58u, self + 0x80u);
    writeU32(self + 0x88u, 0x1034d7c0u);
    return self;
}

u8* initParamGroupB03aa25f4(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x50u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x03acfe58u, self + 0x00u);
    writeU32(self + 0x08u, 0x103663ccu);
    callVoid(0x03acfe58u, self + 0x10u);
    writeU32(self + 0x18u, 0x103664ecu);
    callVoid(0x03acfe58u, self + 0x20u);
    writeU32(self + 0x28u, 0x103664ecu);
    callVoid(0x03acfe58u, self + 0x30u);
    writeU32(self + 0x38u, 0x103664ecu);
    callVoid(0x03acfe58u, self + 0x40u);
    writeU32(self + 0x48u, 0x103664ecu);
    return self;
}

u8* initShaderPipelineObj03a73108(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x458u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x454u, 0x10362430u);
    callVoid(0x03a82f34u, self + 0x00u);
    callVoid(0x03a82f34u, self + 0x17cu);
    callVoid(0x03a7e38cu, self + 0x2f8u);
    initListHeaderZero(self + 0x398u);
    writeU8(self + 0x3a4u, 0u);
    callVoid(0x03a7e38cu, self + 0x3a8u);
    initListHeaderZero(self + 0x448u);
    return self;
}

u8* initDualListObj03a27c40(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x28u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x24u, 0x1035b3e8u);
    initIntrusiveListNode(self + 0x00u);
    initIntrusiveListNode(self + 0x0cu);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x20u, 3u);
    return self;
}

u8* initSoundStreamObj03bd5944(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x90u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU8(self + 0x08u, 0u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x8cu, 0x103cec3cu);
    writeU32(self + 0x00u, 0u);

    u8* const sub = self + 0x0cu;
    writeU16(sub + 0x18u, 0u);
    writeU16(sub + 0x1au, 0u);
    callVoid(0x03bd48acu, sub);

    writeU32(self + 0x40u, 0u);
    writeU32(self + 0x34u, 0u);
    writeU32(self + 0x38u, 0u);
    writeU32(self + 0x2cu, 0u);
    writeU32(self + 0x3cu, 0u);
    writeU8(self + 0x30u, 0u);
    writeU32(self + 0x48u, 0u);
    writeU32(self + 0x44u, 0u);
    callVoid(0x030bb49cu, self + 0x4cu);
    writeU32(self + 0x88u, readGuestU32(0x10598354u));
    callVoid(0x03bd48ecu, self);
    return self;
}

u8* initAudioMixerObj03bd2ac4(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x80u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU8(self + 0x04u, 0u);
    writeU32(self + 0x00u, 0x103ceaf4u);

    for (const u32 off : {0x08u, 0x20u}) {
        u8* const slot = self + off;
        writePtr(slot + 0x00u, slot);
        writePtr(slot + 0x04u, slot);
        writeU32(slot + 0x08u, 0u);
        writeU32(slot + 0x0cu, 0u);
        writeU32(slot + 0x10u, 0u);
        writeU32(slot + 0x14u, 0u);
    }

    callVoid(0x030bb49cu, self + 0x38u);
    writeU8(self + 0x74u, 0u);
    writeU32(self + 0x78u, readGuestU32(0x105982b4u));
    writeU32(self + 0x7cu, readGuestU32(0x105982b8u));
    return self;
}

u8* initAudioBankObj03bc563c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x30u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU8(self + 0x04u, 0u);
    writeU32(self + 0x00u, 0x103cda30u);

    u8* const listA = self + 0x08u;
    writePtr(listA + 0x00u, listA);
    writePtr(listA + 0x04u, listA);
    writeU32(listA + 0x08u, 0u);
    writeU32(listA + 0x0cu, 0u);
    writeU32(listA + 0x10u, 0u);
    writeU32(listA + 0x14u, 0u);

    initRingListWithTail(self + 0x20u);
    return self;
}

void parseAudioArocHeader03be1024(u8* outInfo, const u8* data) {
    parseAudioChunkHeaderCommon(outInfo, data, 0x41524f43u);
}

u8* initAudioSystemObj03be5e20(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xaa4u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU8(self + 0x04u, 0u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x00u, 0x103cfa6cu);

    callVoid(0x03be5d94u, self + 0x0cu);
    callVoid(0x03c14ba0u, self + 0x3cu);
    callVoid(0x03c158c4u, self + 0x25cu);
    callVoid(0x03c17134u, self + 0x88cu);
    callVoid(0x03c28b4cu, self + 0x9d8u);

    writeU32(self + 0xa40u, 0u);
    writeU32(self + 0xa58u, 0u);
    writeU32(self + 0xa50u, 0u);
    writeU32(self + 0xa48u, 0u);
    writeU32(self + 0xa2cu, 0u);
    writeU32(self + 0xa34u, 0u);
    writeU32(self + 0xa24u, 0u);
    writeU32(self + 0xa20u, 0u);
    writeU32(self + 0xa1cu, 0u);
    writeU32(self + 0xa3cu, 0u);
    writeU32(self + 0xa4cu, 0u);
    writeU32(self + 0xa44u, 0u);
    writeU32(self + 0xa30u, 0u);
    writeU32(self + 0xa38u, 0u);
    writeU32(self + 0xa54u, 0u);
    writeU32(self + 0xa28u, 0u);

    u8* const strObj = self + 0xa5cu;
    initFixedString(strObj, 0x20u, 0x103cfa04u, 0x103cfa34u);
    writeU8(strObj + 0x34u, 0u);
    writeU32(strObj + 0x38u, 0u);
    writeU32(strObj + 0x3cu, 0u);
    writeU32(strObj + 0x2cu, 0u);
    writeU32(strObj + 0x30u, 0u);
    writeU8(readPtr(strObj + 0x00u), readGuestU8(0x10263a00u));

    writeU32(self + 0xaa0u, 0u);
    writeU32(self + 0xa9cu, 0u);
    return self;
}

void updateAudioStreamRange03baa890(u8* self, s32 posA, s32 posB) {
    if (readU32(self + 0x08u) == 0u) {
        return;
    }
    if (readS32(self + 0x14u) < 0) {
        writeS32(self + 0x14u, 0);
    }
    if (posA != 0 || posB != 0) {
        botw::GuestLocal<std::array<u8, 12>> infoA{};
        botw::GuestLocal<std::array<u8, 16>> infoB{};
        u8* const stream = callPtr(0x03bad768u, readU32(self + 0x00u));
        if (stream == nullptr) {
            return;
        }
        if (callU32(0x03bdd830u, stream, infoA.ptr()->data()) == 0u) {
            return;
        }
        callVoid(0x03bdd8dcu, stream, infoB.ptr()->data());

        s32 startIdx = 0;
        s32 endIdx = 0;
        if (readS32(self + 0x14u) == 0 && posB == 0) {
            const s32 preload = readS32(self + 0x18u);
            if (preload > 0) {
                callVoid(0x03baa6f8u, self, infoB.ptr()->data(), 0, preload, infoA.ptr()->data(),
                         1u);
                if (readU32(self + 0x04u) != 0u) {
                    callVoid(0x03baa6f8u, self, readU32(self + 0x04u), 0, preload,
                             infoA.ptr()->data(), 1u);
                }
                writeS32(self + 0x14u, preload);
            }
            endIdx = callS32(0x03bdd99cu, stream, posA, -readS32(self + 0x0cu), 0);
            startIdx = readS32(self + 0x14u);
            if (endIdx < startIdx) {
                callVoid(0x03baa6f8u, self, infoB.ptr()->data(), startIdx, startIdx,
                         infoA.ptr()->data(), 0u);
                if (readU32(self + 0x04u) != 0u) {
                    callVoid(0x03baa6f8u, self, readU32(self + 0x04u), startIdx, startIdx,
                             infoA.ptr()->data(), 0u);
                }
                writeS32(self + 0x14u, posA);
                return;
            }
        } else {
            endIdx = callS32(0x03bdd99cu, stream, posA, -readS32(self + 0x0cu), posB);
            startIdx =
                callS32(0x03bdd99cu, stream, readS32(self + 0x14u), -readS32(self + 0x0cu), posB);
        }

        callVoid(0x03baa6f8u, self, infoB.ptr()->data(), startIdx, endIdx, infoA.ptr()->data(), 0u);
        if (readU32(self + 0x04u) != 0u) {
            callVoid(0x03baa6f8u, self, readU32(self + 0x04u), startIdx, endIdx,
                     infoA.ptr()->data(), 0u);
        }
    }
    writeS32(self + 0x14u, posA);
}

u8* initAudioFileStreamObj03bdea2c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x60u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x00u, 0x103cf280u);
    writeU8(self + 0x11u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x08u, 0u);
    writeU8(self + 0x10u, 0u);
    writeU32(self + 0x14u, 0u);

    u8* const strObj = self + 0x18u;
    initFixedString(strObj, 0x20u, 0x103cf140u, 0x103cf170u);
    writeU8(strObj + 0x34u, 0u);
    writeU32(strObj + 0x38u, 0u);
    writeU32(strObj + 0x3cu, 0u);
    writeU32(strObj + 0x2cu, 0u);
    writeU32(strObj + 0x30u, 0u);
    writeU8(readPtr(strObj + 0x00u), readGuestU8(0x10263a00u));

    writeU32(self + 0x5cu, 0u);
    writeU8(self + 0x58u, 0u);
    return self;
}

u8* initAudioVoiceObj03b952b4(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x54u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x50u, 0x103c6550u);
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x24u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x20u, 0u);
    writeU32(self + 0x08u, 0u);
    initRingListWithTail(self + 0x28u);
    initRingListWithTail(self + 0x38u);
    writeU32(self + 0x34u, 0u);
    writeU8(self + 0x4cu, 0xffu);
    writeU32(self + 0x44u, 0u);
    return self;
}

u8* allocAudioFilter03bc6d8c(const u8* desc, u8* heap) {
    const u32 kind = readU32(desc + 0x00u);
    if (kind < 3u) {
        if (kind == 1u) {
            u8* const mem = callPtr(0x0308e5a0u, 0x38u, heap, 4u);
            return mem != nullptr ? callPtr(0x03bc6ab8u, mem) : nullptr;
        }
        if (kind == 2u) {
            u8* const mem = callPtr(0x0308e5a0u, 0x38u, heap, 4u);
            return mem != nullptr ? callPtr(0x03bc6b44u, mem) : nullptr;
        }
        return nullptr;
    }
    if (kind < 4u) {
        u8* const mem = callPtr(0x0308e5a0u, 0x38u, heap, 4u);
        return mem != nullptr ? callPtr(0x03bc6bd8u, mem) : nullptr;
    }
    if (kind == 4u) {
        u8* const mem = callPtr(0x0308e5a0u, 0x38u, heap, 4u);
        return mem != nullptr ? callPtr(0x03bc6c6cu, mem) : nullptr;
    }
    if (kind == 5u) {
        u8* const mem = callPtr(0x0308e5a0u, 0x38u, heap, 4u);
        return mem != nullptr ? callPtr(0x03bc6cf8u, mem) : nullptr;
    }
    return nullptr;
}

u8* createAudioHandle03b924a8([[maybe_unused]] u32 unused0, u8* heap) {
    u8* const obj = callPtr(0x0308e5a0u, 0x24u, heap, 4u);
    if (obj == nullptr) {
        return nullptr;
    }
    writeU32(obj + 0x04u, 0u);
    writeU32(obj + 0x00u, 0u);
    writeU32(obj + 0x0cu, 0u);
    writeU32(obj + 0x08u, 0u);
    writeU8(obj + 0x10u, 0u);
    writeU32(obj + 0x18u, 0u);
    writeU32(obj + 0x14u, 0u);
    writeU32(obj + 0x20u, 0u);
    writeU32(obj + 0x1cu, 0u);
    return obj;
}

void updateActorStateFlags02e277e4(u8* self) {
    const u8* const mgr = readGuestPtr(0x1046bdd8u);
    const s32 state = readS32(mgr + 0x40800u);
    if (state == 1 || state == 2 || state == 3 || state == 4 ||
        (readU32(mgr + 0x40814u) & 0x18u) != 0u || readS32(mgr + 0x40808u) == 1) {
        return;
    }

    if (readU8(self + 0x103eu) == 0u) {
        if (callS32(0x02e270f8u, self) != 0) {
            writeU8(self + 0x103cu, 1u);
            callVoid(0x02e272e4u, self);
        } else if (readU8(self + 0x103cu) != 0u) {
            callVoid(0x02e272e4u, self);
        }
    }

    if (callS32(0x02e27680u, self) != 0) {
        writeU8(self + 0x103du, 1u);
        callVoid(0x02e27780u, self);
    } else if (readU8(self + 0x103du) != 0u) {
        callVoid(0x02e27780u, self);
    }
}

void initPlayerViewState03025b5c(u8* self, u8* heap) {
    u8* owner = readPtr(self + 0x18u);
    if (owner != nullptr) {
        u8* const child = callPtr(0x03a2f710u, owner, guestPtr(0x102549b8u), 0u);
        writePtr(self + 0x1c04u, child);
        if (child != nullptr) {
            callVoid(readU32(readPtr(child + 0x14u) + 0xccu), child);
        }
        owner = readPtr(self + 0x18u);
    }

    callVoid(0x03024fa4u, self + 0x1c48u, heap, owner);

    const f32 halfExtent = readGuestF32(0x102549b4u);
    const f32 zeroVal = readGuestF32(0x10254860u);
    writeF32(self + 0x1bc0u, zeroVal);
    writeF32(self + 0x1bc8u, zeroVal);
    writeF32(self + 0x1bbcu, zeroVal);
    writeF32(self + 0x1bc4u, zeroVal);

    const f32 centerX = readGuestF32(0x10549db0u);
    const f32 centerY = readGuestF32(0x10549db4u);
    const f32 spanX = readGuestF32(0x1046b6c8u) * halfExtent;
    const f32 spanY = readGuestF32(0x1046b6ccu) * halfExtent;
    writeF32(self + 0x1bccu, centerX - spanX);
    writeF32(self + 0x1bd0u, centerY - spanY);
    writeF32(self + 0x1bd4u, centerX + spanX);
    writeF32(self + 0x1bd8u, centerY + spanY);

    callVoid(0x0308eaccu, self + 0x1bb0u, 1000u, heap, 4u);
    callVoid(0x030256b4u, self, heap);

    writeU32(self + 0x1c08u, callU32(0x03a3fd94u, self, guestPtr(0x102549c8u)));
    writeU32(self + 0x1c0cu, callU32(0x03a3fd94u, self, guestPtr(0x102549d8u)));
    u8* node = callPtr(0x03a3fd94u, self, guestPtr(0x102549e8u));
    writePtr(self + 0x1c10u, node);

    u8* const midNode = readPtr(self + 0x1c0cu);
    if (midNode != nullptr) {
        const u32 val = readU32(midNode + 0x44u);
        writeU32(self + 0x1c14u, val);
        if (val != 0u) {
            const u32 frameCount = callU32(0x03c457dcu, val);
            writeF32(self + 0x1c20u,
                     static_cast<f32>(u32ToF64Sub(frameCount, readGuestF64(0x10254910u))));
        }
        node = readPtr(self + 0x1c10u);
    }
    if (node != nullptr) {
        writeU32(self + 0x1c18u, readU32(node + 0x44u));
    }

    writeU32(self + 0x1e88u, readGuestU32(0x102548f4u));
    u8* const mgr = callPtr(0x035194bcu);
    if (mgr != nullptr) {
        const u8 flags = readU8(mgr + 0x50u);
        if ((flags & 1u) != 0u || ((flags >> 1u) & 1u) != 0u) {
            botw::GuestLocal<botw::be<u32>> flagA{};
            *flagA.ptr() = 1u;
            callVoid(0x03513008u, mgr, flagA.ptr());
            writeU8(self + 0x1e85u, 1u);
        }
        if (callS32(0x03527a6cu, readU32(mgr + 0x48u)) != 0 ||
            ((readU8(mgr + 0x50u) >> 2u) & 1u) != 0u) {
            botw::GuestLocal<botw::be<u32>> flagB{};
            *flagB.ptr() = 1u;
            callVoid(0x035134d8u, mgr, flagB.ptr());
            writeU8(self + 0x1e86u, 1u);
        }
    }
}

u32 checkActorMessageTimeout02b5831c(const u8* self) {
    const u8* const mgr = readGuestPtr(0x10463f38u);
    if (mgr == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12>> msgBuf{};
    u8* const msg = msgBuf.ptr()->data();
    writeU8(msg + 0x08u, 0u);
    writeU32(msg + 0x04u, 0u);
    writeU8(msg + 0x00u, 0u);

    const f64 bias = readGuestF64(0x101af7f8u);
    const f32 ratio = readGuestF32(0x101af800u);
    if (readS32(mgr + 0x38u) == -1) {
        callVoid(0x031f9dc0u, msg, nullptr);
    } else {
        u8* const lockObj = callPtr(0x0378d87cu, readU32(mgr + 0x34u));
        u8* entity = callPtr(0x0378d8dcu, readU32(mgr + 0x34u), readU32(mgr + 0x38u),
                             static_cast<u32>(readU8(mgr + 0x3cu)));
        if (entity != nullptr) {
            if (readGuestU32(0x10485cd8u) == 0u) {
                writeGuestU32(0x10485cd8u, 1u);
                writeGuestU32(0x10485cdcu, 0x101af784u);
            }
            const u32 rttiVtbl = readU32(readPtr(entity + 0xe8u) + 0x0cu);
            if (callU32(rttiVtbl, entity, guestPtr(0x10485cdcu)) == 0u) {
                entity = nullptr;
            }
            callVoid(0x031f9dc0u, msg, entity);
        }
        if (lockObj != nullptr) {
            callVoid(0x030bb69cu, lockObj);
            const s32 valA = callS32(0x030e7854u, msg);
            const s32 valB = callS32(0x030e7914u, msg);
            const f32 fA = static_cast<f32>(s32ToF64Sub(valA, bias));
            const f32 fB = static_cast<f32>(s32ToF64Sub(valB, bias)) * ratio;
            if (fA < fB) {
                const s32 limit = readS32(self + 0x228u);
                callVoid(0x031f9d70u, msg, 2u);
                return (valA <= limit) ? 1u : 0u;
            }
            callVoid(0x031f9d70u, msg, 2u);
            return 0u;
        }
    }

    const s32 valA = callS32(0x030e7854u, msg);
    const s32 valB = callS32(0x030e7914u, msg);
    const f32 fA = static_cast<f32>(s32ToF64Sub(valA, bias));
    const f32 fB = static_cast<f32>(s32ToF64Sub(valB, bias)) * ratio;
    if (fA < fB) {
        const s32 limit = readS32(self + 0x228u);
        callVoid(0x031f9d70u, msg, 2u);
        return (valA <= limit) ? 1u : 0u;
    }
    callVoid(0x031f9d70u, msg, 2u);
    return 0u;
}

void stepActorChannelTimer02b4d114(u8* self, u32 channelIdx) {
    u8* const slot = (channelIdx < 9u) ? (self + channelIdx * 0x10u) : self;
    if (readU8(slot + 0x0cu) != 0u) {
        return;
    }

    botw::GuestLocal<botw::be<u32>> slotKey{};
    *slotKey.ptr() = readU32(slot + 0x00u);
    callVoid(readU32(readPtr(self + 0x150u) + 0x5cu), self, slotKey.ptr());

    const u8* const mgr = readGuestPtr(0x1047c258u);
    const u32 coreId = callU32(kCafeOsGetCoreIdAddr);
    const u32 slotIdx = readGuestU32(0x1054aba0u + coreId * 4u);
    const u8* dtPtr = mgr + 0xd8u;
    if (slotIdx < 3u) {
        dtPtr += slotIdx * 4u;
    }
    const f32 newTime = readF32(slot + 0x08u) + readF32(readPtr(dtPtr));
    writeF32(slot + 0x08u, newTime);

    const u8* limitPtr = nullptr;
    if (channelIdx < readU32(self + 0xa0u)) {
        limitPtr = readPtr(readPtr(self + 0xa8u) + channelIdx * 4u);
    }
    const s32 limitCount = static_cast<s32>(readS16(limitPtr));
    const f32 limitFloat = static_cast<f32>(s32ToF64Sub(limitCount, readGuestF64(0x101aedd8u)));
    const f32 threshold = std::fmaf(readF32(self + 0x10cu), limitFloat, readF32(self + 0x108u));
    if (threshold <= newTime) {
        writeU8(slot + 0x0cu, 1u);
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> msgBuf{};
    u8* const msg = msgBuf.ptr()->data();
    writeU32(msg + 0x04u, 0u);
    writeU8(msg + 0x08u, 0u);
    writeU8(msg + 0x00u, 0u);
    if (callS32(0x02b481a0u, readU32(self + 0x94u), channelIdx + 2u, msg) == 0 ||
        callS32(0x030e0f04u, msg) != 0) {
        writeU8(slot + 0x0cu, 1u);
    }
    callVoid(0x031f9d70u, msg, 2u);
}

void updateActorEffectBlend02ba3000(u8* self) {
    if (callS32(0x02e54facu, self) != 0 || readU8(readPtr(self + 0xe8u)) == 0u) {
        return;
    }
    const u8* const globalMgr = readGuestPtr(0x1047be88u);
    if (globalMgr == nullptr) {
        return;
    }
    u8* target = nullptr;
    if (7u < readU32(globalMgr + 0x45cu)) {
        target = readPtr(readPtr(globalMgr + 0x464u) + 0x1cu);
    }
    if (target == nullptr) {
        return;
    }

    callVoid(0x02ba2ed8u, self);
    const f32 curTime = callF32(readU32(readPtr(self + 0x0cu) + 0x18cu), self);
    const f32 startTime = readF32(readPtr(self + 0xc0u));
    const f32 endTime = readF32(readPtr(self + 0xd0u));
    const f32 zeroVal = readGuestF32(0x101b42ccu);
    const f32 oneVal = readGuestF32(0x101b42e4u);

    f32 t = zeroVal;
    if (startTime == endTime) {
        t = ((curTime - startTime) >= 0.0f) ? oneVal : zeroVal;
    } else {
        t = (curTime - startTime) / (endTime - startTime);
        if (t < zeroVal) {
            t = zeroVal;
        } else if (oneVal < t) {
            t = oneVal;
        }
    }

    const f32 a0 = readF32(self + 0x88u);
    const f32 a1 = readF32(self + 0x8cu);
    const f32 b0 = readF32(readPtr(self + 0xc8u));
    const f32 b1 = readF32(readPtr(self + 0xd8u));
    const f32 c0 = readF32(readPtr(self + 0xccu));
    const f32 c1 = readF32(readPtr(self + 0xdcu));

    const f32 outA = std::fmaf(a1 - a0, t, a0);
    const f32 outB = std::fmaf(b1 - b0, t, b0);
    const f32 outC = std::fmaf(c1 - c0, t, c0);
    callVoid(0x0363c8a4u, outA, outB, outC, target);
}

void destroyActorMsgLink02b3e41c(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    if (callS32(0x0378da88u, self + 0x0cu) != 0) {
        botw::GuestLocal<std::array<u8, 12>> msgBuf{};
        u8* const msg = msgBuf.ptr()->data();
        initAudioMsgBuf(msg, self + 0x0cu, 0x101ade24u);

        botw::GuestLocal<botw::be<u32>> msgType{};
        *msgType.ptr() = 0x0300000fu;
        const u32 target = callU32(0x030e0414u, msg);
        callVoid(0x03799f3cu, readU32(self + 0x00u), target, msgType.ptr(), 0u, 0u);
        callVoid(0x031f9d70u, msg, 2u);
    }

    callVoid(0x0378da14u, self + 0xb0u);
    if ((toGuestAddr(self) + 0x60u) != 0u) {
        callVoid(0x0378da14u, self + 0x7cu);
        callVoid(0x0378da14u, self + 0x70u);
    }
    if ((toGuestAddr(self) + 0x1cu) != 0u) {
        callVoid(0x0378da14u, self + 0x38u);
        callVoid(0x0378da14u, self + 0x2cu);
    }
    callVoid(0x0378da14u, self + 0x0cu);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u8* initVideoTrackObj03c5f090(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x54u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0x103e02c4u);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x14u, 0u);
    initListHeaderZero(self + 0x1cu);
    writeU32(self + 0x28u, 0u);

    u8* const listNode = self + 0x2cu;
    writePtr(listNode + 0x00u, listNode);
    writePtr(listNode + 0x04u, listNode);

    writeU32(self + 0x38u, 0u);
    writeU32(self + 0x34u, 0u);
    writeU32(self + 0x4cu, 0xffffffffu);
    writeU8(self + 0x51u, 0u);
    writeU32(self + 0x48u, 0xffffffffu);
    writeU32(self + 0x40u, 0u);
    writeU8(self + 0x50u, 0u);
    writeU32(self + 0x44u, 0u);
    writeU32(self + 0x3cu, 0u);
    return self;
}

u8* initMediaBufferObj03c54110(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x3cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x38u, 0x103df99cu);
    initIntrusiveListNode(self + 0x00u);
    const u32 defaultVal = readGuestU32(0x103df978u);
    writeU32(self + 0x20u, 0u);
    writeU32(self + 0x10u, 0u);
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x14u, defaultVal);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x18u, defaultVal);
    initIntrusiveListNode(self + 0x24u);
    writeU32(self + 0x34u, 0u);
    writeU32(self + 0x30u, 0u);
    return self;
}

void validateAacSampleRate03cdee4c(u8* self, s32 sampleRate, u32 chanConfig, s32 freqIdx, u8* outA,
                                   u8* outB) {
    const s32 valA = callS32(0x03cded64u, sampleRate, chanConfig);
    writeS32(outA, valA);

    s32 valB = 0;
    if (freqIdx < 0xe) {
        valB = callS32(0x03cdedc4u, sampleRate, freqIdx);
        writeS32(outB, valB);
        if (valB == -1) {
            writeU32(self + 0x124bcu, 2u);
            return;
        }
    } else {
        const s32 factor = (freqIdx == 0xe) ? 2 : 3;
        valB = factor * valA;
        writeS32(outB, valB);
    }

    if (0x40 < valB) {
        valB = 0x40;
        writeS32(outB, 0x40);
    }

    if (sampleRate == 32000) {
        if (valB - readS32(outA) < 0x31) {
            return;
        }
    } else if (static_cast<u32>(sampleRate) == 0xac44u) {
        if (valB - readS32(outA) < 0x24) {
            return;
        }
    } else {
        if (sampleRate < 48000) {
            return;
        }
        if (valB - readS32(outA) < 0x21) {
            return;
        }
    }
    writeU32(self + 0x124bcu, 2u);
}

u32 parseAacPceHeader03cdd7e4(u8* self, u8* bitReader, [[maybe_unused]] u32 unused2, s32 mode) {
    botw::GuestLocal<std::array<u8, 0x38>> saved{};
    u8* const savedPtr = saved.ptr()->data();
    if (mode == 2) {
        callVoid(0x03ccc65cu, savedPtr, self, 0x38u);
    }

    writeU32(self + 0x08u, callU32(0x03ce12b8u, bitReader, 1u));
    writeU32(self + 0x0cu, callU32(0x03ce12b8u, bitReader, 4u));
    writeU32(self + 0x10u, callU32(0x03ce12b8u, bitReader, 4u));
    writeU32(self + 0x14u, callU32(0x03ce12b8u, bitReader, 3u));
    callVoid(0x03ce12b8u, bitReader, 2u);

    const s32 hasFlagA = callS32(0x03ce12b8u, bitReader, 1u);
    const s32 hasFlagB = callS32(0x03ce12b8u, bitReader, 1u);
    if (hasFlagA == 0) {
        writeU32(self + 0x20u, 2u);
        writeU32(self + 0x18u, 2u);
        writeU32(self + 0x1cu, 1u);
    } else {
        writeU32(self + 0x18u, callU32(0x03ce12b8u, bitReader, 2u));
        writeU32(self + 0x1cu, callU32(0x03ce12b8u, bitReader, 1u));
        writeU32(self + 0x20u, callU32(0x03ce12b8u, bitReader, 2u));
    }

    if (hasFlagB == 0) {
        writeU32(self + 0x28u, 2u);
        writeU32(self + 0x30u, 1u);
        writeU32(self + 0x34u, 1u);
        writeU32(self + 0x2cu, 2u);
    } else {
        writeU32(self + 0x28u, callU32(0x03ce12b8u, bitReader, 2u));
        writeU32(self + 0x2cu, callU32(0x03ce12b8u, bitReader, 2u));
        writeU32(self + 0x30u, callU32(0x03ce12b8u, bitReader, 1u));
        writeU32(self + 0x34u, callU32(0x03ce12b8u, bitReader, 1u));
    }

    if (mode == 2) {
        writeU32(self + 0x00u, 0u);
        if (readU32(savedPtr + 0x0cu) == readU32(self + 0x0cu) &&
            readU32(savedPtr + 0x10u) == readU32(self + 0x10u) &&
            readU32(savedPtr + 0x14u) == readU32(self + 0x14u) &&
            readU32(savedPtr + 0x18u) == readU32(self + 0x18u) &&
            readU32(savedPtr + 0x1cu) == readU32(self + 0x1cu) &&
            readU32(savedPtr + 0x20u) == readU32(self + 0x20u)) {
            return 0u;
        }
    }
    writeU32(self + 0x00u, 1u);
    return 1u;
}

void bindMediaTrackStreams03ca93d4(u8* self, u32 trackId) {
    const s32 trackIdx = callS32(0x03c936dcu, trackId);
    if (readU8(readPtr(self + 0x60u) + 0x43bu) != 0u) {
        return;
    }
    const s32 byteOff = trackIdx * 4;
    u8* const entry = readPtr(readPtr(readPtr(self + 0x4cu) + 0x50u) + byteOff);
    if (entry == nullptr) {
        return;
    }

    u8* const streamA = readPtr(entry + 0x1bcu);
    u8* const streamB = readPtr(entry + 0x1b8u);
    u8* const streamC = readPtr(entry + 0x120u);
    u8* const streamD = readPtr(entry + 0x124u);
    if (streamA == nullptr || streamB == nullptr || streamC == nullptr ||
        readU8(streamA + 0x10u) == 0u || readU8(streamB + 0x10u) == 0u ||
        readU8(entry + 0x1d0u) == 0u || readU8(entry + 0x138u) == 0u) {
        callVoid(0x03ca2aacu, readPtr(self + 0x60u), trackId, 0u);
        return;
    }

    u8* const outBase = readPtr(self + 0x50u);
    u8* const outSlot = outBase + byteOff;
    writePtr(outSlot + 0x3cu, streamA);
    writePtr(outSlot + 0x60u, streamC);
    writePtr(outSlot + 0x48u, streamB);
    writePtr(outSlot + 0x54u, entry + 0x1c0u);
    if (streamD != nullptr) {
        writePtr(outBase + byteOff + 0x6cu, streamD);
    }
    writePtr(outBase + byteOff + 0x84u, entry + 0x128u);
    writePtr(outBase + byteOff + 0x78u, entry + 0x248u);
}

u32 openAudioFileStream03c15b9c(u8* self, u8* fsClient, u8* path, u8* mode, u8* mgr) {
    if (readU8(self + 0x10u) != 0u) {
        callVoid(readU32(readPtr(self + 0x0cu) + 0x1cu), self);
    }
    u8* const mutex = mgr + 0x0cu;
    writePtr(self + 0x80u, mgr);
    callVoid(kCafeOsLockMutexAddr, mutex);

    u8* const cmdBlock = callPtr(0x03c15948u, mgr);
    if (cmdBlock == nullptr) {
        callVoid(kCafeOsFsInitCmdBlockAddr, nullptr);
        callVoid(kCafeOsUnlockMutexAddr, mutex);
        callVoid(kCafeOsFsSetCmdPriorityAddr, nullptr, readU32(self + 0x84u));
    } else {
        callVoid(0x04211384u, cmdBlock, 0xa80u);
        callVoid(kCafeOsFsInitCmdBlockAddr, cmdBlock);
        callVoid(kCafeOsUnlockMutexAddr, mutex);
        callVoid(kCafeOsFsSetCmdPriorityAddr, cmdBlock, readU32(self + 0x84u));
    }

    const s32 openErr =
        callS32(kCafeOsFsOpenFileAddr, fsClient, cmdBlock, path, mode, self + 0x18u, 8u);
    if (openErr != 0) {
        u8* const mgrAfter = readPtr(self + 0x80u);
        u8* const mutexAfter = mgrAfter + 0x0cu;
        callVoid(kCafeOsLockMutexAddr, mutexAfter);
        if (cmdBlock != nullptr) {
            callVoid(0x03c1596cu, mgrAfter, cmdBlock);
        }
        callVoid(kCafeOsUnlockMutexAddr, mutexAfter);
        return 0u;
    }

    const s32 statErr = callS32(kCafeOsFsGetStatFileAddr, fsClient, cmdBlock, readU32(self + 0x18u),
                                self + 0x1cu, 0u);
    if (statErr == 0) {
        u8* const mgrAfter = readPtr(self + 0x80u);
        u8* const mutexAfter = mgrAfter + 0x0cu;
        callVoid(kCafeOsLockMutexAddr, mutexAfter);
        if (cmdBlock != nullptr) {
            callVoid(0x03c1596cu, mgrAfter, cmdBlock);
        }
        callVoid(kCafeOsUnlockMutexAddr, mutexAfter);
        writePtr(self + 0x14u, fsClient);
        writeU32(self + 0x88u, 0u);
        writeU32(self + 0x8cu, readU32(self + 0x2cu));
        writeU8(self + 0x10u, 1u);
        return 1u;
    }

    callVoid(kCafeOsFsCloseFileAddr, fsClient, cmdBlock, readU32(self + 0x18u), 0u);
    u8* const mgrAfter = readPtr(self + 0x80u);
    u8* const mutexAfter = mgrAfter + 0x0cu;
    callVoid(kCafeOsLockMutexAddr, mutexAfter);
    if (cmdBlock != nullptr) {
        callVoid(0x03c1596cu, mgrAfter, cmdBlock);
    }
    callVoid(kCafeOsUnlockMutexAddr, mutexAfter);
    return 0u;
}

BOTW_EXPORT(0x03a1dee8, &sead::initDisplaySubObj03a1dee8);
BOTW_EXPORT(0x039d23cc, &sead::initQuadListObjA039d23cc);
BOTW_EXPORT(0x039d2928, &sead::initQuadListObjB039d2928);
BOTW_EXPORT(0x03a88f10, &sead::initAnimNode03a88f10);
BOTW_EXPORT(0x03a09168, &sead::initResourceStringObj03a09168);
BOTW_EXPORT(0x039bc954, &sead::initParamGroupA039bc954);
BOTW_EXPORT(0x03aa25f4, &sead::initParamGroupB03aa25f4);
BOTW_EXPORT(0x03a73108, &sead::initShaderPipelineObj03a73108);
BOTW_EXPORT(0x03a27c40, &sead::initDualListObj03a27c40);
BOTW_EXPORT(0x03bd5944, &sead::initSoundStreamObj03bd5944);
BOTW_EXPORT(0x03bd2ac4, &sead::initAudioMixerObj03bd2ac4);
BOTW_EXPORT(0x03bc563c, &sead::initAudioBankObj03bc563c);
BOTW_EXPORT(0x03be1024, &sead::parseAudioArocHeader03be1024);
BOTW_EXPORT(0x03be5e20, &sead::initAudioSystemObj03be5e20);
BOTW_EXPORT(0x03baa890, &sead::updateAudioStreamRange03baa890);
BOTW_EXPORT(0x03bdea2c, &sead::initAudioFileStreamObj03bdea2c);
BOTW_EXPORT(0x03b952b4, &sead::initAudioVoiceObj03b952b4);
BOTW_EXPORT(0x03bc6d8c, &sead::allocAudioFilter03bc6d8c);
BOTW_EXPORT(0x03b924a8, &sead::createAudioHandle03b924a8);
BOTW_EXPORT(0x02e277e4, &sead::updateActorStateFlags02e277e4);
BOTW_EXPORT(0x03025b5c, &sead::initPlayerViewState03025b5c);
BOTW_EXPORT(0x02b5831c, &sead::checkActorMessageTimeout02b5831c);
BOTW_EXPORT(0x02b4d114, &sead::stepActorChannelTimer02b4d114);
BOTW_EXPORT(0x02ba3000, &sead::updateActorEffectBlend02ba3000);
BOTW_EXPORT(0x02b3e41c, &sead::destroyActorMsgLink02b3e41c);
BOTW_EXPORT(0x03c5f090, &sead::initVideoTrackObj03c5f090);
BOTW_EXPORT(0x03c54110, &sead::initMediaBufferObj03c54110);
BOTW_EXPORT(0x03cdee4c, &sead::validateAacSampleRate03cdee4c);
BOTW_EXPORT(0x03cdd7e4, &sead::parseAacPceHeader03cdd7e4);
BOTW_EXPORT(0x03ca93d4, &sead::bindMediaTrackStreams03ca93d4);
BOTW_EXPORT(0x03c15b9c, &sead::openAudioFileStream03c15b9c);

} // namespace sead
