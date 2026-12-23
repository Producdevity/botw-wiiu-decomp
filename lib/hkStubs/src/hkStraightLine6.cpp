#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kCafeOsCoreIdAddr = 0x04005070u;
[[maybe_unused]] constexpr u32 kCafeOsTlsGetAddr = 0x04005288u;
[[maybe_unused]] constexpr u32 kHkTlsKeyAddr = 0x1045cc14u;

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u32 guestAddr(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
#else
    return static_cast<u32>(reinterpret_cast<std::uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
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

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    be<u16> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u16>(val);
}

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
    const be<u16> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
    const be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

[[maybe_unused]] inline u64 readU64(const u8* ptr) {
    const u64 hi = readU32(ptr);
    const u64 lo = readU32(ptr + 4u);
    return (hi << 32u) | lo;
}

[[maybe_unused]] inline void writeU64(u8* ptr, u64 val) {
    writeU32(ptr, static_cast<u32>(val >> 32u));
    writeU32(ptr + 4u, static_cast<u32>(val));
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
    be<f32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<f32>(val);
}

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) {
    const be<f32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    const u32 addr = readU32(ptr);
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    u8* val = nullptr;
    std::memcpy(&val, ptr, sizeof(val));
    return val;
#endif
}

[[maybe_unused]] inline void writePtr(u8* ptr, const u8* val) {
#if BOTW_GUEST_LAYOUT
    writeU32(ptr, val != nullptr ? botw::host_to_guest(val) : 0u);
#else
    std::memcpy(ptr, &val, sizeof(val));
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

[[maybe_unused]] inline s32 ppcFctiwz(f64 val) {
    if (std::isnan(val)) {
        return static_cast<s32>(0x80000000u);
    }
    if (val >= 2147483647.0) {
        return 0x7fffffff;
    }
    if (val <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(val);
}

struct [[maybe_unused]] AgentDispatchDesc {
    u32 createFn;
    u32 fn1;
    u32 fn2;
    u32 fn3;
    u8 flag0;
    u8 flag1;
    u32 typeA;
    u32 typeB;
};

[[maybe_unused]] inline void registerAgentPair(u32 registerFn, u8* dispatchTbl,
                                               const AgentDispatchDesc& primary,
                                               const AgentDispatchDesc& swapped) {
    botw::GuestLocal<std::array<u8, 40>> buf{};
    u8* first = buf.ptr()->data();
    writeU32(first + 0x00u, primary.createFn);
    writeU32(first + 0x04u, primary.fn1);
    writeU32(first + 0x08u, primary.fn2);
    writeU32(first + 0x0cu, primary.fn3);
    first[0x10] = primary.flag0;
    first[0x11] = primary.flag1;
    callVoid(registerFn, dispatchTbl, first, primary.typeA, primary.typeB);

    u8* second = buf.ptr()->data() + 20u;
    writeU32(second + 0x00u, swapped.createFn);
    writeU32(second + 0x04u, swapped.fn1);
    writeU32(second + 0x08u, swapped.fn2);
    writeU32(second + 0x0cu, swapped.fn3);
    second[0x10] = swapped.flag0;
    second[0x11] = swapped.flag1;
    callVoid(registerFn, dispatchTbl, second, swapped.typeA, swapped.typeB);
}

[[maybe_unused]] inline void dispatchCoreTaskCommon(u8* obj, u32 a1, u32 a2, u32 a3, u32 mode,
                                                    u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9,
                                                    u8 a10, u8 a11) {
    const u32 coreId = callU32(kCafeOsCoreIdAddr);
    const u32 slot = readGuestU32(0x1054aba0u + coreId * 4u);
    u8* slotPtr = obj + 0x18u + slot * 0x38u;
    callVoid(0x03ac42d8u, obj, a1, slotPtr, a2, a3, mode, a4, a5, a6, 0u, a7, a8, 1u, a9, a10, a11);
}

} // namespace

namespace hk {

void registerCollisionAgent_04009044(u8* dispatchTbl) {
    botw::GuestLocal<std::array<u8, 48>> buf{};
    u8* entry = buf.ptr()->data();
    writeU32(entry + 0x00u, 0x04034b18u);
    writeU32(entry + 0x04u, 0x04035048u);
    writeU32(entry + 0x08u, 0u);
    writeU32(entry + 0x0cu, 0u);
    writeU32(entry + 0x10u, 0u);
    writeU32(entry + 0x14u, 0u);
    writeU32(entry + 0x18u, 0x04008fb8u);
    writeU32(entry + 0x1cu, 0x0400902cu);
    writeU32(entry + 0x20u, 0x04009038u);
    writeU32(entry + 0x24u, 0u);
    writeU32(entry + 0x28u, 0x040087d8u);
    entry[0x2c] = 1u;
    entry[0x2d] = 0u;
    entry[0x2e] = 0u;
    callVoid(0x0401a800u, dispatchTbl, entry, 0xffffffffu, 0x16u);
}

void registerCollisionAgents_0400ea24(u8* dispatchTbl) {
    registerAgentPair(0x040190f0u, dispatchTbl,
                      {0x0400e8ecu, 0x0400f558u, 0x0400f918u, 0x0400fe10u, 1u, 0u, 2u, 4u},
                      {0x0400df68u, 0x0400e068u, 0x0400e410u, 0x04032a84u, 0u, 0u, 4u, 2u});
}

void registerCollisionAgents_0403a1c4(u8* dispatchTbl) {
    registerAgentPair(0x040190f0u, dispatchTbl,
                      {0x04039330u, 0x0403b2ccu, 0x0403b8d0u, 0x0403bf2cu, 1u, 0u, 2u, 0x19u},
                      {0x0403a0b0u, 0x0403947cu, 0x04039a6cu, 0x04032a84u, 0u, 0u, 0x19u, 2u});
}

void registerCollisionAgents_04047534(u8* dispatchTbl) {
    registerAgentPair(0x040190f0u, dispatchTbl,
                      {0x04046958u, 0x04048184u, 0x04048518u, 0x04048b68u, 1u, 0u, 3u, 0u},
                      {0x04047438u, 0x04046a74u, 0x04046dfcu, 0x04032a84u, 0u, 0u, 0u, 3u});
}

void registerCollisionAgents_0404a088(u8* dispatchTbl) {
    registerAgentPair(0x040190f0u, dispatchTbl,
                      {0x040497ccu, 0x0404a92cu, 0x0404ab54u, 0x0404b000u, 1u, 0u, 4u, 0u},
                      {0x04049f8cu, 0x040498e8u, 0x04049afcu, 0x04032a84u, 0u, 0u, 0u, 4u});
}

void registerCollisionAgents_0404d5c8(u8* dispatchTbl) {
    registerAgentPair(0x0401a014u, dispatchTbl,
                      {0x0404d498u, 0x0404dd80u, 0x0404df40u, 0x0404e370u, 1u, 0u, 2u, 0u},
                      {0x0404cddcu, 0x0404ced4u, 0x0404d080u, 0x04032a84u, 0u, 0u, 0u, 2u});
}

void reportInvalidStreamState_03fca83c(u8* obj) {
    if (obj[0x1ae] == 0u) {
        botw::GuestLocal<std::array<u8, 24>> streamHdr{};
        botw::GuestLocal<std::array<u8, 512>> streamBuf{};
        u8* hdr = streamHdr.ptr()->data();
        u8* textBuf = streamBuf.ptr()->data();
        callVoid(0x03f7bae0u, hdr, textBuf, 0x200u);
        u8* s1 = callPtr(0x03f94c18u, hdr, guestPtr(0x103fffe0u));
        u8* s2 = callPtr(0x03f94d34u, s1, readU32(obj + 0x1a8u));
        callVoid(0x03f94c18u, s2, guestPtr(0x10400100u));
        const s32 reportRes = static_cast<s32>(
            callU32(0x03f7bebcu, 0x79f9d886u, textBuf, guestPtr(0x103fff70u), 0x166u));
        if (reportRes != 0) {
#if BOTW_GUEST_LAYOUT
            *botw::guest_to_host<volatile u8>(0u) = 0u;
#endif
        }
        callVoid(0x03f7bc1cu, hdr, 2u);
    }
}

void registerCollisionAgents_04001010(u8* dispatchTbl) {
    registerAgentPair(
        0x040190f0u, dispatchTbl,
        {0x040006b4u, 0x0400191cu, 0x04001b10u, 0x04001d04u, 1u, 1u, 0xffffffffu, 0x1eu},
        {0x04000e6cu, 0x04000890u, 0x04000a6cu, 0x04000c48u, 0u, 1u, 0x1eu, 0xffffffffu});
}

void registerCollisionAgents_04033db0(u8* dispatchTbl) {
    registerAgentPair(
        0x040190f0u, dispatchTbl,
        {0x04033ac8u, 0x0404342cu, 0x04043618u, 0x040437f8u, 1u, 1u, 8u, 0xffffffffu},
        {0x04033c58u, 0x0401e84cu, 0x0401ea0cu, 0x0401ed6cu, 0u, 1u, 0xffffffffu, 8u});
}

void registerCollisionAgents_04037f8c(u8* dispatchTbl) {
    registerAgentPair(
        0x040190f0u, dispatchTbl,
        {0x040373bcu, 0x04038710u, 0x040388b0u, 0x04038a48u, 1u, 1u, 0xffffffffu, 0x19u},
        {0x04037c0cu, 0x04037778u, 0x04037904u, 0x04037a84u, 0u, 1u, 0x19u, 0xffffffffu});
}

void registerCollisionAgents_0404fb30(u8* dispatchTbl) {
    registerAgentPair(
        0x040190f0u, dispatchTbl,
        {0x0404f4f0u, 0x040501a8u, 0x04050278u, 0x04050350u, 1u, 1u, 0xffffffffu, 0x0eu},
        {0x0404f950u, 0x0404f708u, 0x0404f7c8u, 0x0404f888u, 0u, 1u, 0x0eu, 0xffffffffu});
}

void setAxisAlignedBounds2D_042806dc(f64 x0, f64 y0, f64 x1, f64 y1, u8* outBox) {
    const u8 flags = outBox[0x18];
    const s32 axis = static_cast<s32>(flags) >> 1;
    if ((flags & 1u) == 0u) {
        writeF32(outBox + static_cast<u32>((axis + 1) % 3) * 4u, static_cast<f32>(x0));
        writeF32(outBox + static_cast<u32>((axis + 2) % 3) * 4u, static_cast<f32>(y0));
        writeF32(outBox + 0x14u, static_cast<f32>(y1 - y0));
        writeF32(outBox + 0x10u, static_cast<f32>(x1 - x0));
        return;
    }
    writeF32(outBox + static_cast<u32>((axis + 2) % 3) * 4u, static_cast<f32>(x0));
    writeF32(outBox + static_cast<u32>((axis + 1) % 3) * 4u, static_cast<f32>(y0));
    writeF32(outBox + 0x10u, static_cast<f32>(x1 - x0));
    writeF32(outBox + 0x14u, static_cast<f32>(y1 - y0));
}

u8* initZeroedTransformBlock_04216164(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x48u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, readGuestU32(0x10549ddcu));
    writeU32(self + 0x04u, readGuestU32(0x10549de0u));
    writeU32(self + 0x08u, readGuestU32(0x10549de4u));
    writeU32(self + 0x0cu, readGuestU32(0x10549de8u));
    writeU32(self + 0x10u, readGuestU32(0x10549decu));
    writeU32(self + 0x14u, readGuestU32(0x10549df0u));
    writeU32(self + 0x18u, readGuestU32(0x10549df4u));
    writeU32(self + 0x1cu, readGuestU32(0x10549df8u));
    writeU32(self + 0x20u, readGuestU32(0x10549dfcu));
    writeU32(self + 0x24u, readGuestU32(0x10549dd0u));
    writeU32(self + 0x28u, readGuestU32(0x10549dd4u));
    writeU32(self + 0x2cu, readGuestU32(0x10549dd8u));
    const f32 initScalar = readGuestF32(0x10418710u);
    writeF32(self + 0x44u, initScalar);
    writeF32(self + 0x3cu, initScalar);
    writeF32(self + 0x30u, initScalar);
    writeF32(self + 0x34u, initScalar);
    writeF32(self + 0x40u, initScalar);
    writeF32(self + 0x38u, initScalar);
    return self;
}

u8* initBlockPool_03f7bf24(u8* pool, u32 elemSize, u32 align, u32 blockSize, u8* allocator,
                           u32 flags) {
    if (allocator == nullptr) {
        const u32 tls = callU32(kCafeOsTlsGetAddr, kHkTlsKeyAddr);
        u8* tlsObj = readPtr(guestPtr(tls));
        allocator = readPtr(tlsObj + 0x2cu);
    }
    writeU32(pool + 0x18u, align);
    writePtr(pool + 0x28u, allocator);
    writeU32(pool + 0x34u, 0u);
    writeU32(pool + 0x30u, 0u);
    writeU32(pool + 0x20u, 0u);
    writeU32(pool + 0x2cu, flags);
    writeU32(pool + 0x24u, 0u);
    writeU32(pool + 0x14u, blockSize);
    writeU32(pool + 0x00u, 0u);
    writeU32(pool + 0x10u, 0u);
    writeU32(pool + 0x0cu, 0u);
    writeU32(pool + 0x08u, 0u);
    if (elemSize < align) {
        writeU32(pool + 0x04u, align);
        writeU32(pool + 0x1cu, align != 0u ? (blockSize / align) : 0u);
    } else {
        const u32 alignedSize = (elemSize + align - 1u) & ~(align - 1u);
        writeU32(pool + 0x04u, alignedSize);
        writeU32(pool + 0x1cu, alignedSize != 0u ? (blockSize / alignedSize) : 0u);
    }
    return pool;
}

bool compareCollidableKeys_040d7e90(const u8* bodyA, const u8* bodyB) {
    const u8* collA = readPtr(bodyA + 0x30u);
    const u8* collB = readPtr(bodyB + 0x30u);
    const u32 keyA = readU32(readPtr(collA + 0x04u + static_cast<u32>(collA[0x20]) * 4u) + 0xd0u);
    const u32 keyB = readU32(readPtr(collB + 0x04u + static_cast<u32>(collB[0x20]) * 4u) + 0xd0u);
    if (keyA < keyB) {
        return true;
    }
    if (keyA == keyB) {
        return guestAddr(collA) < guestAddr(collB);
    }
    return false;
}

void registerTypeHandlers_042e83d4(u8* registrar) {
    writeGuestU32(0x105d5d98u, 0x042f6bd0u);
    writeGuestU32(0x105d5d9cu, 0x042f6dd4u);
    writeGuestU32(0x105d5da0u, 0x042f7e08u);
    writeGuestU32(0x105d5da4u, 0x042f71f8u);
    writeGuestU32(0x105d5da8u, 0x042f81bcu);

    botw::GuestLocal<std::array<u8, 16>> descBuf{};
    u8* desc = descBuf.ptr()->data();
    writeU32(desc + 0x00u, 0x105d5d98u);
    writeU32(desc + 0x04u, 5u);
    writeU32(desc + 0x08u, 0x042f4fc0u);
    writeU32(desc + 0x0cu, 0x042f5228u);
    callVoid(0x03f853b0u, registrar, 2u, desc);
}

f64 convertS64ToF64_04211484(s64 val) { return static_cast<f64>(val); }

bool setupAudioBuffer_04218100(u8* obj, const u8* params) {
    const u32 p0 = readU32(params + 0x00u);
    const u32 p1 = readU32(params + 0x04u);
    const u32 p2 = readU32(params + 0x08u);
    const u32 p3 = readU32(params + 0x0cu);
    const u32 p4 = readU32(params + 0x10u);
    writeU32(obj + 0x6bcu, p0);
    writeU32(obj + 0x6c0u, p1);
    writeU32(obj + 0x6c4u, p2);
    writeU32(obj + 0x6c8u, p3);
    writeU32(obj + 0x6ccu, p4);

    const u32 res = callU32(0x04005008u, readU32(obj + 0x6a8u), 0x042180ccu, 0u, obj, p1 + p2, p2,
                            p0, static_cast<u32>(readU16(params + 0x0eu)));
    if (res != 0u && readU32(params + 0x10u) != 0u) {
        callVoid(0x040051a8u, readU32(obj + 0x6a8u));
    }
    return res != 0u;
}

void jumpSharedBody_0431cdb0() {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(0x0431ba70u);
#endif
}

void initTableGlobals_03bb98a4() {
    writeGuestU32(0x10598134u, readGuestU32(0x103cc954u));
    writeGuestU32(0x1059812cu, readGuestU32(0x103cc95cu));
    writeGuestU32(0x10598130u, readGuestU32(0x103cc960u));
    writeGuestU32(0x10598150u, readGuestU32(0x1054a560u));
    writeGuestU32(0x10598144u, readGuestU32(0x1054a534u));
    writeGuestU32(0x10598154u, readGuestU32(0x1054a564u));
    writeGuestU32(0x1059813cu, readGuestU32(0x1054a52cu));
    writeGuestU32(0x10598158u, readGuestU32(0x1054a568u));
    writeGuestU32(0x10598138u, readGuestU32(0x103cc958u));
    writeGuestU32(0x1059814cu, readGuestU32(0x1054a55cu));
    writeGuestU32(0x1059815cu, readGuestU32(0x103cc8ecu));
    writeGuestU32(0x10598160u, readGuestU32(0x103cc8d4u));
    writeGuestU32(0x10598164u, readGuestU32(0x103cc8d4u));
    writeGuestU32(0x10598140u, readGuestU32(0x1054a530u));
    writeGuestU32(0x10598148u, readGuestU32(0x1054a538u));
    writeGuestU32(0x10598168u, readGuestU32(0x103cc8a0u));
}

void initTableGlobals_03bbaf6c() {
    writeGuestU32(0x10598174u, readGuestU32(0x103ccc60u));
    writeGuestU32(0x10598178u, readGuestU32(0x103ccc54u));
    writeGuestU32(0x105981a4u, readGuestU32(0x103ccc64u));
    writeGuestU32(0x1059817cu, readGuestU32(0x103ccc64u));
    writeGuestU32(0x105981a0u, readGuestU32(0x103ccc70u));
    writeGuestU32(0x10598180u, readGuestU32(0x103ccc68u));
    writeGuestU32(0x10598188u, readGuestU32(0x103ccc6cu));
    writeGuestU32(0x10598194u, readGuestU32(0x103ccc74u));
    writeGuestU32(0x105981a8u, readGuestU32(0x103ccc6cu));
    writeGuestU32(0x10598184u, readGuestU32(0x103ccc6cu));
    writeGuestU32(0x10598190u, readGuestU32(0x103ccc64u));
    writeGuestU32(0x105981acu, readGuestU32(0x103ccc78u));
    writeGuestU32(0x105981b0u, readGuestU32(0x103ccc7cu));
    writeGuestU32(0x1059818cu, readGuestU32(0x103ccc70u));
    writeGuestU32(0x1059816cu, readGuestU32(0x103ccc58u));
    writeGuestU32(0x10598198u, readGuestU32(0x103ccc50u));
    writeGuestU32(0x1059819cu, readGuestU32(0x103ccc70u));
    writeGuestU32(0x10598170u, readGuestU32(0x103ccc5cu));
}

u8* allocManagedNode_03ba8a18(u8* mgr) {
    u8* mutex = mgr + 0x84u;
    callVoid(0x030bb668u, mutex);
    u8* node = callPtr(0x03ba8928u, mgr);
    if (node == nullptr) {
        callVoid(0x030bb69cu, mutex);
        return nullptr;
    }
    const u32 seq = readU32(mgr + 0x1cu);
    writeU32(node + 0x08u, seq);
    u32 nextSeq = seq + 1u;
    if (nextSeq == 0u) {
        nextSeq = 1u;
    }
    writeU32(mgr + 0x1cu, nextSeq);
    callVoid(0x04004ff0u);
    callVoid(0x0308e7e8u, mgr + 0x30u, node + readS32(mgr + 0x3cu));
    writeU32(mgr + 0x38u, readU32(mgr + 0x38u) + 1u);
    callVoid(0x030bb69cu, mutex);
    return node;
}

void initTableGlobals_03bb7ff4() {
    writeGuestU32(0x105980e4u, readGuestU32(0x103cc59cu));
    writeGuestU32(0x105980e8u, readGuestU32(0x103cc590u));
    writeGuestU32(0x105980f4u, readGuestU32(0x103cc5a4u));
    writeGuestU32(0x105980f8u, readGuestU32(0x103cc5a4u));
    writeGuestU32(0x105980fcu, readGuestU32(0x103cc5a8u));
    writeGuestU32(0x10598100u, readGuestU32(0x103cc5a0u));
    writeGuestU32(0x10598114u, readGuestU32(0x103cc5a0u));
    writeGuestU32(0x105980ecu, readGuestU32(0x103cc5a0u));
    writeGuestU32(0x10598118u, readGuestU32(0x103cc5a4u));
    writeGuestU32(0x10598104u, readGuestU32(0x103cc5acu));
    writeGuestU32(0x10598108u, readGuestU32(0x103cc580u));
    writeGuestU32(0x1059810cu, readGuestU32(0x103cc5a8u));
    writeGuestU32(0x1059811cu, readGuestU32(0x103cc5b0u));
    writeGuestU32(0x105980f0u, readGuestU32(0x103cc58cu));
    writeGuestU32(0x10598124u, readGuestU32(0x103cc5b8u));
    writeGuestU32(0x10598120u, readGuestU32(0x103cc5b4u));
    writeGuestU32(0x10598128u, readGuestU32(0x103cc578u));
    writeGuestU32(0x10598110u, readGuestU32(0x103cc5a8u));
}

void initStaticObject_03be00d4() {
    writeGuestU32(0x105982e8u, 0u);
    writeGuestU32(0x105982ecu, 0u);
    writeGuestU32(0x105982f0u, 0x105982e8u);
    writeGuestU32(0x105982f4u, 0u);
    callVoid(0x030a594cu, guestPtr(0x105982f8u));
    writeGuestU32(0x10598334u, 0x1027a5dcu);
    writeGuestU32(0x10598304u, 0x1027a614u);
    writeGuestU32(0x10598308u, 0x10598314u);
    writeGuestU32(0x1059830cu, 0x10263950u);
    writeGuestU32(0x10598310u, 0x20u);
    callVoid(0x030b0fbcu, guestPtr(0x10598308u));
    writeGuestU8(readGuestU32(0x10598308u), readGuestU8(0x10263a00u));
    writeGuestU32(0x1059830cu, 0x103cf170u);
    writeGuestU32(0x10598334u, 0x103cf1e8u);
    writeGuestU32(0x10598304u, 0x103cf228u);
    callVoid(0x0420ce6cu, guestPtr(0x1047f0d8u));
}

u32 attachNodeToManager_03ba9024(u8* mgr, u8* node) {
    if (node == nullptr) {
        return 0u;
    }
    u8* mutex = mgr + 0x48u;
    callVoid(0x030bb668u, mutex);
    u8* list = readPtr(mgr + 0x44u);
    if (list != nullptr) {
        callVoid(0x0308e7e8u, list, node + readS32(list + 0x0cu));
        writeU32(list + 0x08u, readU32(list + 0x08u) + 1u);
    }
    writePtr(node + 0xd0u, mgr);
    u8* mgrList = callPtr(0x03bb14f0u);
    callVoid(0x03ba8c68u, mgrList, mgr);
    callVoid(0x030bb69cu, mutex);
    return 1u;
}

void serializeStreamFields_03becb10(u8* dst, u8* src) {
    if (readU32(src) != 0u) {
        const u32 fieldVal = callU32(0x03be132cu, src);
        botw::GuestLocal<std::array<u8, 8>> fieldBuf{};
        u8* fieldPtr = fieldBuf.ptr()->data();
        writeU32(fieldPtr + 0x00u, fieldVal);
        writeU32(fieldPtr + 0x04u, fieldVal);
        callVoid(0x03beca44u, dst, fieldPtr);
        callVoid(0x03be1348u, src);
        callVoid(0x03beca50u, dst);
        callVoid(0x03be1368u, src);
        callVoid(0x03beca78u, dst);
        callVoid(0x03be1388u, src);
        callVoid(0x03becaa0u, dst);
        callVoid(0x03be13a8u, src);
        callVoid(0x03becab8u, dst);
        callVoid(0x03be13c8u, src);
        callVoid(0x03becad0u, dst);
        callVoid(0x03be13e8u, src);
        callVoid(0x03becaf8u, dst);
    }
}

u32 initRenderSlot_03b7bce8(u8* obj) {
    u8* slot = callPtr(0x03b7bb94u, readGuestU32(0x1047f00cu));
    writePtr(obj + 0x04u, slot);
    if (slot != nullptr) {
        const u8* srcBlock =
            readPtr(readPtr(obj + 0x08u) + 0x15cu) +
            static_cast<std::ptrdiff_t>(static_cast<s32>(readU32(obj + 0x14u) * 0xb0u));
        writeU32(slot + 0x4034u, readU32(srcBlock + 0x10u));
        writeU32(slot + 0x4038u, readU32(srcBlock + 0x14u));
        writeU32(slot + 0x403cu, readU32(srcBlock + 0x18u));
        writeU32(slot + 0x4040u, readU32(srcBlock + 0x1cu));
        const u32 defaultScalar = readGuestU32(0x103c522cu);
        writeU32(slot + 0x406cu, defaultScalar);
        writeU32(slot + 0x4068u, defaultScalar);
    }
    return 1u;
}

u32 applyParamToTarget_03bc353c(const u8* obj, u8* target, const u8* inPtr) {
    const u32 val = readU32(inPtr);
    if (callU32(0x03badb2cu, target) == 0u) {
        return 0u;
    }
    if (obj[0x04] == 0u) {
        botw::GuestLocal<std::array<u8, 8>> pairBuf{};
        u8* pair = pairBuf.ptr()->data();
        writeU32(pair + 0x00u, readU32(obj + 0x08u));
        writeU32(pair + 0x04u, val);
        callVoid(0x03badc6cu, target, pair + 0x00u, pair + 0x04u);
    } else {
        const f32 scalar = readGuestF32(0x103cd880u);
        callVoid(0x03bac0c0u, target, static_cast<f64>(scalar), static_cast<f64>(scalar));
    }
    return 1u;
}

u8* createWidgetObj_03bc5220(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x70u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    self[0x04] = 0u;
    writeU32(self + 0x00u, 0x103cd9f4u);
    callVoid(0x03bd17b4u, self + 0x08u);
    const f32 c0 = readGuestF32(0x103cd9e0u);
    const f32 c1 = readGuestF32(0x103cd9d8u);
    const f32 c2 = readGuestF32(0x103cd9dcu);
    self[0x6c] = 1u;
    writeF32(self + 0x60u, c0);
    writeF32(self + 0x58u, c2);
    writeF32(self + 0x64u, c1);
    writeF32(self + 0x54u, c1);
    writeF32(self + 0x68u, static_cast<f32>(static_cast<f64>(c1) - static_cast<f64>(c0)));
    writeF32(self + 0x5cu, static_cast<f32>(static_cast<f64>(c2) - static_cast<f64>(c1)));
    callVoid(0x03bd194cu, self + 0x08u, static_cast<f64>(readGuestF32(0x1059823cu)),
             static_cast<f64>(readGuestF32(0x10598240u)));
    return self;
}

void dispatchCoreTask5_03ac487c(u8* obj, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7,
                                u32 a8, u32 a9, u8 a10, u8 a11) {
    dispatchCoreTaskCommon(obj, a1, a2, a3, 5u, a4, a5, a7, a6, a8, a9, a10, a11);
}

void dispatchCoreTask2_03ac4940(u8* obj, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7,
                                u32 a8, u32 a9, u8 a10, u8 a11) {
    dispatchCoreTaskCommon(obj, a1, a2, a3, 2u, a4, a5, a7, a6, a8, a9, a10, a11);
}

void updateRandomGain_03b57e2c(u8* obj) {
    const u32 seed = readU32(obj + 0x138u);
    u8* params = readPtr(obj + 0x10cu);
    const s32 range = readS32(params + 0x80cu);
    writeU32(obj + 0x138u, seed * 0x41c64e6du + 0x3039u);

    const s32 baseOffset = readS32(params + 0x808u);
    const s32 randPart =
        static_cast<s32>((static_cast<u64>(seed) * static_cast<s64>(range)) >> 32u);
    const f32 baseF32 = static_cast<f32>(static_cast<f64>(baseOffset));
    const f32 biasF32 = readGuestF32(0x103a5518u);
    const f32 randF32 = static_cast<f32>(static_cast<f64>(randPart));
    const f32 sum0 = static_cast<f32>(static_cast<f64>(baseF32) + static_cast<f64>(biasF32));
    const f32 sum1 = static_cast<f32>(static_cast<f64>(sum0) + static_cast<f64>(randF32));
    const f32 scaled =
        static_cast<f32>(static_cast<f64>(sum1) * static_cast<f64>(readF32(obj + 0x60u)));
    writeF32(obj + 0x58u, scaled);
    writeF32(obj + 0x58u,
             static_cast<f32>(static_cast<f64>(scaled) *
                              static_cast<f64>(readF32(readPtr(obj + 0x74u) + 0x40u))));
    if (params[0x758] != 0u) {
        callVoid(0x03b56a60u, obj);
    }
}

void submitFlaggedDraw_03b25d30(u8* obj, u8* mat, u8* extra) {
    const u32 flags = readU32(obj + 0x04u);
    if ((flags & 1u) != 0u && ((flags >> 1u) & 1u) == 1u) {
        botw::GuestLocal<std::array<u8, 152>> stateBuf{};
        u8* state = stateBuf.ptr()->data();
        callVoid(0x030c0928u, state);
        writeU32(state + 0x6cu, 0u);
        state[0x94] = 1u;
        writeU32(state + 0x04u, (readU32(state + 0x04u) & 0xfffffffbu) | 2u);
        writeU32(state + 0x18u, (readU32(state + 0x18u) & 0xffff008fu) | 0x10u);
        callVoid(0x030c0a80u, state, mat);
        callVoid(0x03b25b04u, obj, mat, extra, 1u);
    }
}

void dispatchCoreTask1_03ac47c0(u8* obj, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7,
                                u32 a8, u8 a9, u8 a10) {
    dispatchCoreTaskCommon(obj, a1, a2, a3, 1u, a4, a5, a6, 1u, a7, a8, a9, a10);
}

void dispatchCoreTask3_03ac4a04(u8* obj, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7,
                                u8 a8, u8 a9) {
    dispatchCoreTaskCommon(obj, a1, a2, a3, 3u, a4, a4, a5, 1u, a6, a7, a8, a9);
}

void dispatchModeDraws_03acbd60(u8* obj, u8* a1, u8* a2) {
    const u32 mode = readU32(obj + 0xb4u);
    if (mode == 4u) {
        callVoid(0x03acb924u, obj, a1, a2, 2u);
        callVoid(0x03acb924u, obj, a1, a2, 2u);
    } else if (mode == 3u) {
        callVoid(0x03acb924u, obj, a1, a2, 1u);
        callVoid(0x03acb924u, obj, a1, a2, 2u);
    } else {
        callVoid(0x03acb924u, obj, a1, a2, mode);
    }
}

void drawUnitCube_03b1447c(u8* obj) {
    botw::GuestLocal<std::array<u8, 64>> mtxBuf{};
    botw::GuestLocal<std::array<u8, 24>> boxBuf{};
    botw::GuestLocal<std::array<u8, 1>> colorFlagBuf{};

    u8* mtx = mtxBuf.ptr()->data();
    callVoid(0x030c2fdcu, mtx);

    const f32 hx = readGuestF32(0x10549e00u);
    const f32 hy = readGuestF32(0x10549e04u);
    const f32 hz = readGuestF32(0x10549e08u);
    u8* box = boxBuf.ptr()->data();
    writeF32(box + 0x00u, -hx);
    writeF32(box + 0x04u, -hy);
    writeF32(box + 0x08u, -hz);
    writeF32(box + 0x0cu, hx);
    writeF32(box + 0x10u, hy);
    writeF32(box + 0x14u, hz);

    u8* colorFlag = colorFlagBuf.ptr()->data();
    colorFlag[0] = 0xffu;
    callVoid(0x03b1418cu, obj, box, mtx, colorFlag);
}

BOTW_EXPORT(0x04009044, &hk::registerCollisionAgent_04009044);
BOTW_EXPORT(0x0400ea24, &hk::registerCollisionAgents_0400ea24);
BOTW_EXPORT(0x0403a1c4, &hk::registerCollisionAgents_0403a1c4);
BOTW_EXPORT(0x04047534, &hk::registerCollisionAgents_04047534);
BOTW_EXPORT(0x0404a088, &hk::registerCollisionAgents_0404a088);
BOTW_EXPORT(0x0404d5c8, &hk::registerCollisionAgents_0404d5c8);
BOTW_EXPORT(0x03fca83c, &hk::reportInvalidStreamState_03fca83c);
BOTW_EXPORT(0x04001010, &hk::registerCollisionAgents_04001010);
BOTW_EXPORT(0x04033db0, &hk::registerCollisionAgents_04033db0);
BOTW_EXPORT(0x04037f8c, &hk::registerCollisionAgents_04037f8c);
BOTW_EXPORT(0x0404fb30, &hk::registerCollisionAgents_0404fb30);
BOTW_EXPORT(0x042806dc, &hk::setAxisAlignedBounds2D_042806dc);
BOTW_EXPORT(0x04216164, &hk::initZeroedTransformBlock_04216164);
BOTW_EXPORT(0x03f7bf24, &hk::initBlockPool_03f7bf24);
BOTW_EXPORT(0x040d7e90, &hk::compareCollidableKeys_040d7e90);
BOTW_EXPORT(0x042e83d4, &hk::registerTypeHandlers_042e83d4);
BOTW_EXPORT(0x04211484, &hk::convertS64ToF64_04211484);
BOTW_EXPORT(0x04218100, &hk::setupAudioBuffer_04218100);
BOTW_EXPORT(0x0431cdb0, &hk::jumpSharedBody_0431cdb0);
BOTW_EXPORT(0x03bb98a4, &hk::initTableGlobals_03bb98a4);
BOTW_EXPORT(0x03bbaf6c, &hk::initTableGlobals_03bbaf6c);
BOTW_EXPORT(0x03ba8a18, &hk::allocManagedNode_03ba8a18);
BOTW_EXPORT(0x03bb7ff4, &hk::initTableGlobals_03bb7ff4);
BOTW_EXPORT(0x03be00d4, &hk::initStaticObject_03be00d4);
BOTW_EXPORT(0x03ba9024, &hk::attachNodeToManager_03ba9024);
BOTW_EXPORT(0x03becb10, &hk::serializeStreamFields_03becb10);
BOTW_EXPORT(0x03b7bce8, &hk::initRenderSlot_03b7bce8);
BOTW_EXPORT(0x03bc353c, &hk::applyParamToTarget_03bc353c);
BOTW_EXPORT(0x03bc5220, &hk::createWidgetObj_03bc5220);
BOTW_EXPORT(0x03ac487c, &hk::dispatchCoreTask5_03ac487c);
BOTW_EXPORT(0x03ac4940, &hk::dispatchCoreTask2_03ac4940);
BOTW_EXPORT(0x03b57e2c, &hk::updateRandomGain_03b57e2c);
BOTW_EXPORT(0x03b25d30, &hk::submitFlaggedDraw_03b25d30);
BOTW_EXPORT(0x03ac47c0, &hk::dispatchCoreTask1_03ac47c0);
BOTW_EXPORT(0x03ac4a04, &hk::dispatchCoreTask3_03ac4a04);
BOTW_EXPORT(0x03acbd60, &hk::dispatchModeDraws_03acbd60);
BOTW_EXPORT(0x03b1447c, &hk::drawUnitCube_03b1447c);

} // namespace hk
