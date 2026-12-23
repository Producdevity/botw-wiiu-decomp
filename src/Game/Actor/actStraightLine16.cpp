#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtable = 0x10263910u;

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(ptr));
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(ptr));
}

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const be<u16>*>(ptr));
}

[[maybe_unused]] inline s16 readS16(const u8* ptr) {
    return static_cast<s16>(*reinterpret_cast<const be<s16>*>(ptr));
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(ptr));
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
    return *reinterpret_cast<const gptr<u8>*>(ptr);
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<be<u32>*>(ptr) = val; }

[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) { *reinterpret_cast<be<s32>*>(ptr) = val; }

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) { *reinterpret_cast<be<u16>*>(ptr) = val; }

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) { *reinterpret_cast<be<f32>*>(ptr) = val; }

[[maybe_unused]] inline void writePtr(u8* ptr, u8* val) { *reinterpret_cast<gptr<u8>*>(ptr) = val; }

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

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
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
    const u32 target = static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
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

[[maybe_unused]] inline void writeGuestVec3(u8* dst, u32 baseAddr) {
    writeF32(dst + 0x00u, readGuestF32(baseAddr + 0x00u));
    writeF32(dst + 0x04u, readGuestF32(baseAddr + 0x04u));
    writeF32(dst + 0x08u, readGuestF32(baseAddr + 0x08u));
}

[[maybe_unused]] inline void writeNegatedGuestVec3(u8* dst, u32 baseAddr) {
    writeF32(dst + 0x00u, -readGuestF32(baseAddr + 0x00u));
    writeF32(dst + 0x04u, -readGuestF32(baseAddr + 0x04u));
    writeF32(dst + 0x08u, -readGuestF32(baseAddr + 0x08u));
}

[[maybe_unused]] inline void copyNegatedVec3(u8* dst, const u8* src) {
    writeF32(dst + 0x00u, -readF32(src + 0x00u));
    writeF32(dst + 0x04u, -readF32(src + 0x04u));
    writeF32(dst + 0x08u, -readF32(src + 0x08u));
}

[[maybe_unused]] inline void copyActorPos(u8* dst, const u8* actor) {
    writeU32(dst + 0x00u, readU32(actor + 0x204u));
    writeU32(dst + 0x04u, readU32(actor + 0x214u));
    writeU32(dst + 0x08u, readU32(actor + 0x224u));
}

[[maybe_unused]] inline f32 ppcS32BiasToF32(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | (rawVal ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
}

[[maybe_unused]] inline f32 rsqrtFast(f32 x, u32 threeAddr, u32 halfAddr) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 halfEst = est * readGuestF32(halfAddr);
    const f32 sq = est * est;
    const f32 nr = std::fmaf(-sq, x, readGuestF32(threeAddr));
    return nr * halfEst;
}

[[maybe_unused]] inline f32 horizontalDistance(f32 x0, f32 z0, f32 x1, f32 z1, u32 minDistSqAddr,
                                               u32 halfAddr, u32 threeAddr) {
    const f32 dz = z0 - z1;
    const f32 dx = x0 - x1;
    const f32 distSq = std::fmaf(dx, dx, dz * dz);
    f32 scale = readGuestF32(minDistSqAddr);
    if (distSq > scale) {
        scale = rsqrtFast(distSq, threeAddr, halfAddr);
    }
    return scale * distSq;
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

[[maybe_unused]] inline void copyMessageVec4(u8* dst, u8* msg) {
    u8* payload = callPtr(readU32(readPtr(msg) + 0x14u), msg);
    writeU32(dst + 0x00u, readU32(payload + 0x00u));
    writeU32(dst + 0x04u, readU32(payload + 0x04u));
    writeU32(dst + 0x08u, readU32(payload + 0x08u));
    writeU32(dst + 0x0cu, readU32(payload + 0x0cu));
}

[[maybe_unused]] inline void flushXLinkSlot(u8* self, u32 slotOff, u32 expectedTagOff,
                                            u32 fmtAddr) {
    u8* node = readPtr(self + slotOff);
    if (node != nullptr && readU32(node + 0x0cu) == readU32(self + expectedTagOff)) {
        u8* emitter = readPtr(node + 0x10u);
        u8* fmt = guestPtr(fmtAddr);
        const u32 argVal = readU32(readPtr(node + 0x14u));
        callVoid(0x03b9f470u, emitter, fmt, argVal);
        callVoid(0x03ba12a8u, emitter, node, fmt, argVal);
        callVoid(0x03b95ad8u, node, 0xffffffffu);
    }
}

[[maybe_unused]] inline void spawnFortressAttachment(u8* self, u32 strFieldOff, u32 vtblFieldOff,
                                                     u32 flagByteOff) {
    botw::GuestLocal<std::array<u8, 0xf8>> localBuf;
    u8* buf = localBuf.ptr()->data();
    // buf + 0x00: 4-byte flag scratch; buf + 0x04: Vec3; buf + 0x10..0x24: SafeStrings;
    // buf + 0x28: outHandle; buf + 0x2c..0xef: 0xc4-byte pack; buf + 0xf0: 0x100eb37cu
    writeU32(buf + 0x28u, 0u);
    writeU32(buf + 0xf0u, 0x100eb37cu);
    callVoid(0x031f9818u, buf + 0x2cu);

    u8* actor = readPtr(self);
    copyActorPos(buf + 0x04u, actor);
    writeSafeString(buf + 0x10u, 0x100eb390u);
    callVoid(0x031f9870u, buf + 0x2cu, buf + 0x04u, buf + 0x10u, 0x0cu, 4u);

    callVoid(0x020227f0u, buf + 0x04u, actor + 0x1f8u);
    writeSafeString(buf + 0x18u, 0x100eb393u);
    callVoid(0x031f9870u, buf + 0x2cu, buf + 0x04u, buf + 0x18u, 0x0cu, 4u);

    writeSafeString(buf + 0x20u, 0x100eb38cu);
    *(buf + flagByteOff) = 1u;
    callVoid(0x031f9870u, buf + 0x2cu, buf + flagByteOff, buf + 0x20u, 1u, 3u);

    callVoid(readU32(readPtr(self + vtblFieldOff) + 0x1cu), self + strFieldOff);
    u8* mgr = readGuestPtr(0x10463f6cu);
    callVoid(0x037b5e8cu, readGuestPtr(0x1047c2b8u), readPtr(self + strFieldOff),
             readPtr(mgr + 0x10u), self + 0x2c0u, buf + 0x28u, 0u, 1u);
}

[[maybe_unused]] inline void transformAndWriteBasis(u8* mtx, const u8* dir1Src, const u8* dir2Src,
                                                    u8* outDir1, u8* outDir2) {
    copyVec3(outDir1, dir1Src);
    callVoid(0x03c6fe08u, mtx, outDir1, outDir1);
    copyVec3(outDir2, dir2Src);
    callVoid(0x03c6fe08u, mtx, outDir2, outDir2);
}

[[maybe_unused]] inline u32 readActorDirOrStored(u8* self, u8* outVec) {
    const f32 x = readF32(self + 0x5cu);
    const f32 y = readF32(self + 0x60u);
    const f32 z = readF32(self + 0x64u);
    const f32 lenSq = std::fmaf(z, z, std::fmaf(x, x, y * y));
    if (lenSq > readGuestF32(0x100c06d8u)) {
        writeF32(outVec + 0x00u, x);
        writeF32(outVec + 0x04u, y);
        writeF32(outVec + 0x08u, z);
        return 1u;
    }
    copyNegatedVec3(outVec, readPtr(self + 0x08u) + 0x200u);
    return 1u;
}

[[maybe_unused]] inline u32 readFallbackOrBoneDir(u8* self, u8* outVec) {
    u8* bone = readPtr(readPtr(self + 0x08u) + 0x488u);
    if (bone == nullptr) {
        writeGuestVec3(outVec, 0x10549df4u);
        return 1u;
    }
    copyVec3(outVec, bone + 0x18u);
    return 1u;
}

[[maybe_unused]] inline u8* validateFlameBallMessage(u8* self, u8* msg) {
    if (msg == nullptr) {
        return nullptr;
    }
    if (static_cast<s32>(callU32(readU32(readPtr(msg) + 0x34u), msg)) != -1) {
        return nullptr;
    }
    u8* msgIdPtr = callPtr(readU32(readPtr(msg) + 0x24u), msg);
    if (readU32(msgIdPtr) != 0x08000058u) {
        return nullptr;
    }
    if (callPtr(readU32(readPtr(msg) + 0x2cu), msg) == nullptr) {
        return nullptr;
    }
    u8* payload = callPtr(readU32(readPtr(msg) + 0x2cu), msg);
    if (callU32(readU32(readPtr(self + 0x0cu) + 0xd4u), self) == 0u) {
        return nullptr;
    }
    return payload;
}

[[maybe_unused]] inline void sendFlameBallActionTail(u8* self, u8* buf, u32 dirKeyAddr,
                                                     u32 boolKeyAddr, u32 intKeyAddr,
                                                     u32 actionNameAddr, u32 dtorDbgAddr,
                                                     u8* dirPtr) {
    writeSafeString(buf + 0x08u, dirKeyAddr);
    callVoid(0x030ec7dcu, buf + 0x38u, dirPtr, buf + 0x08u, 0xffffffffu);

    writeSafeString(buf + 0x08u, boolKeyAddr);
    callVoid(0x030ec860u, buf + 0x38u, 1u, buf + 0x08u, 0xffffffffu);

    writeSafeString(buf + 0x08u, intKeyAddr);
    callVoid(0x030ecec8u, buf + 0x38u, 0u, buf + 0x08u, 0xffffffffu);

    callVoid(0x037b8284u, self, guestPtr(actionNameAddr), buf + 0x38u);
    callVoid(0x0420cd64u, buf + 0x38u, 0x20u, 0x34u, dtorDbgAddr, 0u, 0u);
}

} // namespace

namespace uking {

f32 calcTargetDistance_02850aa4(u8* self) {
    u8* actor = readPtr(self);
    if (*readPtr(self + 0x28u) == 0u) {
        botw::GuestLocal<std::array<u8, 0x0c>> posBuf;
        copyActorPos(posBuf.ptr()->data(), actor);
        return callF32(0x03c6fd44u, posBuf.ptr()->data(), readPtr(self + 0x2cu));
    }
    u8* targetPos = readPtr(self + 0x2cu);
    return horizontalDistance(readF32(actor + 0x204u), readF32(actor + 0x224u),
                              readF32(targetPos + 0x00u), readF32(targetPos + 0x08u), 0x10146160u,
                              0x10146164u, 0x10146168u);
}

void triggerTimedActionWithRandomFloat_02902310(u8* self) {
    botw::GuestLocal<std::array<u8, 0xe0>> localBuf;
    u8* buf = localBuf.ptr()->data();

    writeU32(buf + 0x14u, 0u);
    writeU32(buf + 0xdcu, 0x1015fc98u);
    callVoid(0x031f9818u, buf + 0x18u);

    copyActorPos(buf + 0x08u, readPtr(self));
    writeSafeString(buf + 0x00u, 0x1015fcb4u);
    callVoid(0x031f9870u, buf + 0x18u, buf + 0x08u, buf + 0x00u, 0x0cu, 4u);

    const u32 rnd = callU32(0x030c499cu, readGuestU32(0x1046c948u));
    const f32 unit = std::bit_cast<f32>((rnd >> 9) | 0x3f800000u);
    const f32 val =
        (unit - readGuestF32(0x1015fca8u)) * readGuestF32(0x1015fcacu) + readGuestF32(0x1015fcb0u);
    callVoid(0x037b55a4u, static_cast<f64>(val), buf + 0x14u);

    const u32 vfn = readU32(readPtr(self + 0x0cu) + 0x164u);
    callVoid(vfn, self, self + 0x54u, buf + 0x14u);
}

void initStaticActorParamBlock_0247ec64() {
    const u32 v0 = readGuestU32(0x10549dd0u);
    const u32 v1 = readGuestU32(0x10549dd4u);
    const u32 v2 = readGuestU32(0x10549dd8u);

    writeGuestU32(0x104c9870u, 0u);
    writeGuestU32(0x104c9874u, readGuestU32(0x100c09e8u));
    writeGuestU32(0x104c9878u, readGuestU32(0x100c09ecu));
    writeGuestU32(0x104c987cu, 0x008004efu);
    writeGuestU8(0x104c9880u, 0u);
    writeGuestU8(0x104c9881u, 0xfeu);

    static constexpr std::array<u32, 5> kStringAddrs = {
        0x100c0a18u, 0x100c0a2cu, 0x100c0a44u, 0x100c09f0u, 0x100c0a04u,
    };
    for (u32 i = 0u; i < kStringAddrs.size(); ++i) {
        const u32 base = 0x104c9884u + i * 8u;
        writeGuestU32(base + 0x00u, kStringAddrs[i]);
        writeGuestU32(base + 0x04u, kSafeStringVtable);
    }

    for (u32 i = 0u; i < 5u; ++i) {
        const u32 base = 0x104c98acu + i * 12u;
        writeGuestU32(base + 0x00u, v0);
        writeGuestU32(base + 0x04u, v1);
        writeGuestU32(base + 0x08u, v2);
    }
}

void initNamedSubObject_029f594c(u8* self, u8* strParam) {
    *(self + 0x98u) = 0xffu;
    callVoid(0x030b0cb8u, self + 0x30u, strParam);

    botw::GuestLocal<std::array<u8, 0xe8>> localBuf;
    u8* buf = localBuf.ptr()->data();
    // buf + 0x00..0x07: SafeString; buf + 0x08..0x13: FixedSafeString header;
    // buf + 0x14..0x93: char[128]; buf + 0x94..0xe3: sub-struct (SafeString at +0x9c)
    writePtr(buf + 0x08u, buf + 0x14u);
    writeU32(buf + 0x0cu, 0x10263950u);
    writeU32(buf + 0x10u, 0x80u);
    callVoid(0x030b0fbcu, buf + 0x08u);

    *readPtr(buf + 0x08u) = readGuestU8(0x10263a00u);
    writeU32(buf + 0x0cu, 0x1018520cu);

    callVoid(readU32(readPtr(strParam + 0x04u) + 0x1cu), strParam);
    callVoid(0x030b0e10u, buf + 0x08u, guestPtr(0x101857c0u), readPtr(strParam));

    callVoid(0x037e5bfcu, buf + 0x94u);
    writeSafeString(buf + 0x00u, 0x101857acu);
    callVoid(0x030b0cb8u, buf + 0x9cu, buf + 0x00u);
    callVoid(0x037e63a4u, self, buf + 0x08u, buf + 0x94u, 0u);
    callVoid(0x037e5be8u, buf + 0x94u, 0u);
}

void invokeVec3Delegate_0207b630(u8* outVec, u8* delegatePtr) {
    u8* obj = readPtr(delegatePtr + 0x04u);
    const s16 idx = readS16(delegatePtr + 0x0au);
    botw::GuestLocal<std::array<u8, 0x0c>> resultBuf;
    u8* result = resultBuf.ptr()->data();

    if (obj == nullptr || idx == 0) {
        writeU32(result + 0x00u, 0u);
        writeU32(result + 0x04u, 0u);
        writeU32(result + 0x08u, 0u);
    } else {
        const s32 adjOffset = static_cast<s32>(readS16(delegatePtr + 0x08u));
        u8* adjObj = obj + adjOffset;
        if (idx < 0) {
            callVoid(readU32(delegatePtr + 0x0cu), result, adjObj);
        } else {
            const s32 vtblOffset = static_cast<s32>(readS16(delegatePtr + 0x0eu));
            u8* vtbl = readPtr(adjObj + vtblOffset);
            callVoid(readU32(vtbl + static_cast<u32>(idx) * 8u + 4u), result, adjObj);
        }
    }

    copyVec3(outVec, result);
}

void raycastVerticalFromActor_0297e69c(u8* self) {
    botw::GuestLocal<std::array<u8, 0x18>> rayBuf;
    u8* buf = rayBuf.ptr()->data();

    u8* actor = readPtr(self);
    const f32 x = readF32(actor + 0x204u);
    const f32 y = readF32(actor + 0x214u);
    const f32 z = readF32(actor + 0x224u);
    const f32 topY = (*(actor + 0x437u) == 0u) ? (y + readGuestF32(0x101737b8u))
                                               : (y + (readF32(actor + 0x474u) - y));
    const f32 bottomY = topY - readF32(readPtr(self + 0x20u));

    writeF32(buf + 0x00u, x);
    writeF32(buf + 0x04u, topY);
    writeF32(buf + 0x08u, z);
    writeF32(buf + 0x0cu, x);
    writeF32(buf + 0x10u, bottomY);
    writeF32(buf + 0x14u, z);
    callVoid(0x02b678a8u, buf + 0x00u, buf + 0x0cu, 0u, 0u, 0u);
}

void destroySubActorHolder_02a07650(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    u8* sub = readPtr(self + 0x0cu);
    writeU32(self + 0x54cu, 0x10186c00u);
    writeU32(self + 0x10u, 0x10186c10u);
    if (sub != nullptr) {
        writeU32(self + 0x0cu, 0u);
        callVoid(0x0308e808u, self);
        writeS32(sub + 0x08u, readS32(sub + 0x08u) - 1);
    }

    callVoid(0x037fd130u, readGuestPtr(0x1047c3d8u), readPtr(self + 0x4e8u));
    callVoid(0x039883bcu, self + 0x52cu, 2u);
    callVoid(0x0378da14u, self + 0x514u);
    callVoid(0x0420cd64u, self + 0x4ecu, 5u, 8u, 0x02a0c018u, 0u, 0u);
    callVoid(0x0420cd64u, self + 0x58u, 5u, 0xdcu, 0x02a0dad4u, 0u, 0u);
    callVoid(0x030bb614u, self + 0x14u, 2u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void triggerActorAlertAction_02811d98(u8* self) {
    botw::GuestLocal<std::array<u8, 0x6d4>> localBuf;
    u8* buf = localBuf.ptr()->data();
    // buf + 0x00..0x07: SafeString A; buf + 0x08..0x0f: SafeString B;
    // buf + 0x10..0x4f: 0x40-byte handle query struct; buf + 0x50..0x6d3: 0x684-byte pack
    callVoid(0x0420cbd8u, buf + 0x50u, 0x20u, 0x34u, 0x028120b8u);
    writeU32(buf + 0x6d0u, 0u);

    writeSafeString(buf + 0x00u, 0x1013c9a4u);
    u8* actorName = callPtr(0x0294e9e0u, readPtr(self));
    callVoid(0x030ec7dcu, buf + 0x50u, actorName, buf + 0x00u, 0xffffffffu);

    u8* target = readPtr(readPtr(self + 0x20u));
    if (readGuestU32(0x10486fbcu) == 0u) {
        writeGuestU32(0x10486fbcu, 1u);
        writeGuestU32(0x1048712cu, 0x1013c8e0u);
    }
    if (target != nullptr && callU32(readU32(readPtr(target) + 0x0cu), target) == 0u) {
        target = nullptr;
    }
    if (target != nullptr) {
        u8* sub = readPtr(readPtr(self) + 0x390u);
        if (sub != nullptr) {
            writeSafeString(buf + 0x08u, 0x1013c9b0u);
            callVoid(0x030ec270u, sub + 0xd4u, target + 0x1f4u, buf + 0x08u);
        }
    }

    u8* actor = readPtr(self);
    writeU32(buf + 0x10u, 2u);
    writeU32(buf + 0x14u, 0u);
    const u32 defaultFloatBits = readGuestU32(0x1013c900u);
    for (u32 i = 0u; i < 6u; ++i) {
        writeU32(buf + 0x18u + i * 4u, defaultFloatBits);
    }
    callVoid(0x0378dca0u, buf + 0x30u);
    const u32 limitBits = readGuestU32(0x1013c98cu);
    writeU32(buf + 0x3cu, limitBits);
    writeU32(buf + 0x40u, limitBits);
    writeU32(buf + 0x44u, 0xffffffffu);
    *(buf + 0x48u) = 0u;
    writeU32(buf + 0x4cu, 0u);
    callVoid(0x0294caa0u, actor, 0u, buf + 0x10u);
    callVoid(0x0378da14u, buf + 0x30u);

    callVoid(0x037b8284u, self, guestPtr(0x1013c99cu), buf + 0x50u);

    const u32 rawCount = readU32(readGuestPtr(0x1047c258u) + 0xe8u);
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | rawCount;
    const f32 countF = static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(0x1013c990u));
    const f32 duration = readF32(readPtr(self + 0x50u)) * countF;
    writeF32(self + 0x54u, duration);
    writeF32(self + 0x58u, duration);
    writeU32(self + 0x5cu, readGuestU32(0x1013c998u));

    callVoid(0x0420cd64u, buf + 0x50u, 0x20u, 0x34u, 0x02812154u, 0u, 0u);
}

void emitGuardAndFlushEffects_0285ff38(u8* self) {
    u8* actor = readPtr(self);

    botw::GuestLocal<std::array<u8, 0x698>> localBuf;
    u8* buf = localBuf.ptr()->data();
    // buf + 0x00..0x07: SafeString; buf + 0x08..0x13: Vec3;
    // buf + 0x14..0x693: 0x680-byte pack; buf + 0x694: 0
    callVoid(0x0420cbd8u, buf + 0x14u, 0x20u, 0x34u, 0x0286132cu);
    writeU32(buf + 0x694u, 0u);

    if (*(self + 0x165u) == 0u) {
        callVoid(0x0379864cu, actor, buf + 0x08u);
    } else {
        callVoid(0x02510ef4u, self, buf + 0x08u);
    }

    writeSafeString(buf + 0x00u, 0x1014872cu);
    callVoid(0x030ec7dcu, buf + 0x14u, buf + 0x08u, buf + 0x00u, 0xffffffffu);

    writeSafeString(buf + 0x00u, 0x10148720u);
    callVoid(0x030ec75cu, buf + 0x14u, buf + 0x00u, 0xffffffffu,
             static_cast<f64>(readGuestF32(0x10148714u)));

    flushXLinkSlot(self, 0x1e8u, 0x1ecu, 0x1014851cu);
    flushXLinkSlot(self, 0x1f0u, 0x1f4u, 0x10148534u);

    callVoid(0x037b8284u, self, guestPtr(0x10148718u), buf + 0x14u);
    callVoid(0x0420cd64u, buf + 0x14u, 0x20u, 0x34u, 0x028613c8u, 0u, 0u);
}

} // namespace uking

BOTW_EXPORT(0x02850aa4, &uking::calcTargetDistance_02850aa4);
BOTW_EXPORT(0x02902310, &uking::triggerTimedActionWithRandomFloat_02902310);
BOTW_EXPORT(0x0247ec64, &uking::initStaticActorParamBlock_0247ec64);
BOTW_EXPORT(0x029f594c, &uking::initNamedSubObject_029f594c);
BOTW_EXPORT(0x0207b630, &uking::invokeVec3Delegate_0207b630);
BOTW_EXPORT(0x0297e69c, &uking::raycastVerticalFromActor_0297e69c);
BOTW_EXPORT(0x02a07650, &uking::destroySubActorHolder_02a07650);
BOTW_EXPORT(0x02811d98, &uking::triggerActorAlertAction_02811d98);
BOTW_EXPORT(0x0285ff38, &uking::emitGuardAndFlushEffects_0285ff38);
