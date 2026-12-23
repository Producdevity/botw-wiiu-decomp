#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"
#include "botw/types.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace {

struct GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};

template <std::size_t N> struct GuestFixedSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
    botw::be<u32> capacity;
    std::array<u8, N> buffer;
};

[[maybe_unused]] constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;
[[maybe_unused]] constexpr u32 kOSBlockSetAddr = 0x04004fd8u;
[[maybe_unused]] constexpr u32 kDCStoreRangeAddr = 0x04004e50u;
[[maybe_unused]] constexpr u32 kOSGetCoreIdAddr = 0x04005070u;
[[maybe_unused]] constexpr u32 kOSGetTimeAddr = 0x040050a8u;
[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readGuestS32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*botw::guest_to_host<botw::be<s32>>(addr));
#else
    (void)addr;
    return 0;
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

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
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

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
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

[[maybe_unused]] inline void writeGuestU64(u32 addr, u64 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u64>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}

[[maybe_unused]] inline u64 readU64(const u8* p) {
    return static_cast<u64>(*reinterpret_cast<const botw::be<u64>*>(p));
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<botw::be<u64>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<botw::gptr<u8>*>(p) = v; }

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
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

[[maybe_unused]] inline f64 s32ToF64Sub(u32 val, u32 biasAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | static_cast<u64>(val ^ 0x80000000u);
    return std::bit_cast<f64>(bits) - readGuestF64(biasAddr);
}

[[maybe_unused]] inline u32 fctiwzU32(f64 val) {
    if (std::isnan(val) || val <= -2147483648.0) {
        return 0x80000000u;
    }
    if (val >= 2147483647.0) {
        return 0x7fffffffu;
    }
    return static_cast<u32>(static_cast<s32>(val));
}

[[maybe_unused]] inline void notifyModelSlotFlag(u8* self, u32 targetOffset, u32 warnStrAddr,
                                                 u32 keyStrAddr, u32 labelStrAddr) {
    if (readU8(readGuestPtr(0x1047b3fcu) + 0x349u) != 0u) {
        return;
    }

    botw::GuestLocal<GuestSafeString> warnStr;
    warnStr->cstr = warnStrAddr;
    warnStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x037fbd08u, 1u, warnStr.ptr());

    botw::GuestLocal<std::array<u8, 0x50>> reqBuf;
    callVoid(0x037e5bfcu, reqBuf.ptr()->data());

    botw::GuestLocal<GuestSafeString> labelStr;
    labelStr->cstr = labelStrAddr;
    labelStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x030b0cb8u, reqBuf.ptr()->data() + 0x08u, labelStr.ptr());

    writeU32(reqBuf.ptr()->data() + 0x38u, readU32(self + 0x160u));
    writeU8(reqBuf.ptr()->data() + 0x00u, 1u);
    writeU8(reqBuf.ptr()->data() + 0x1au, 0u);

    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = keyStrAddr;
    keyStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x037e63a4u, self + targetOffset, keyStr.ptr(), reqBuf.ptr()->data(), 0u);
    callVoid(0x037e5be8u, reqBuf.ptr()->data(), 0u);
}

[[maybe_unused]] inline u32 parseTypedParamEntry(u8* outEntry, u8* paramData, u8* context,
                                                 u32 checkFnAddr, u32 readFnAddr, u32 kindTag) {
    botw::GuestLocal<botw::be<u32>> checkOut;
    *checkOut.ptr() = 0u;
    if (callU32(checkFnAddr, paramData, checkOut.ptr(), context) != 0u) {
        botw::GuestLocal<botw::be<u32>> valueOut;
        *valueOut.ptr() = 0u;
        writeU32(outEntry + 0x04u, 0xffffffffu);
        writeU32(outEntry + 0x08u, 0u);
        if (callU32(readFnAddr, paramData, valueOut.ptr(), context, 0u) != 0u) {
            writeU32(outEntry + 0x0cu, kindTag);
            writeU32(outEntry + 0x04u, static_cast<u32>(*valueOut.ptr()));
            return 1u;
        }
    }
    return 0u;
}

[[maybe_unused]] inline s32 sumQuadtreeTileCounts(u8* self, u32 allocFnAddr) {
    const u32 width = readU32(self + 0x24u);
    const u32 height = readU32(self + 0x28u);
    const u32 halfW = width >> 1u;
    const u32 halfH = height >> 1u;
    const u32 flags = readU32(self + 0x1cu) & 1u;

    const s32 c0 = callS32(allocFnAddr, halfW + 1u, halfH + 1u, flags);
    const u32 remH = height - halfH;
    writeS32(self + 0x50u, c0);
    const s32 c1 = callS32(allocFnAddr, halfW + 1u, remH + 1u, flags);
    const u32 remW = width - halfW;
    writeS32(self + 0x58u, c1);
    const s32 c2 = callS32(allocFnAddr, remW + 1u, halfH + 1u, flags);
    writeS32(self + 0x60u, c2);
    const s32 c3 = callS32(allocFnAddr, remW + 1u, remH + 1u, flags);
    writeS32(self + 0x68u, c3);
    writeU32(self + 0x4cu, 0u);

    const s32 sum01 = readS32(self + 0x50u) + readS32(self + 0x58u);
    writeS32(self + 0x5cu, sum01);
    const s32 sum012 = sum01 + readS32(self + 0x60u);
    writeS32(self + 0x54u, readS32(self + 0x50u));
    writeS32(self + 0x64u, sum012);
    return sum012 + c3;
}

[[maybe_unused]] inline u32 evalParticleRandomGain(u8* outPos, u8* outVel, u8* emitter, u32 r6Arg,
                                                   u32 r7Arg, const u8* param, f32 scale,
                                                   u32 evalFnAddr) {
    if (callU32(evalFnAddr, outPos, outVel, emitter, r6Arg, r7Arg, param, scale) == 0u) {
        return 0u;
    }

    const f32 baseGain = readF32(readPtr(emitter + 0x10cu) + 0x860u);
    const u32 rngState = readU32(emitter + 0x138u);
    const u64 rngBits = (static_cast<u64>(0x43300000u) << 32) | static_cast<u64>(rngState);
    const f32 normRand = static_cast<f32>(std::bit_cast<f64>(rngBits) - readGuestF64(0x103c5040u)) *
                         readGuestF32(0x103c5048u);
    const f32 paramScale = readF32(param + 0x94u);
    const f32 signedRand = (normRand + normRand) - readGuestF32(0x103c5060u);
    writeU32(emitter + 0x138u, rngState * 0x41c64e6du + 0x3039u);
    writeF32(outPos + 0x04u, signedRand * baseGain * paramScale);
    return 1u;
}

[[maybe_unused]] inline u32 submitRenderResourceBlock(u8* self, u8* actor, u32 srcOff,
                                                      u32 dstGlobalAddr, u32 bitA, u32 bitB) {
    u8* resBlock = readPtr(actor + 0x188u);
    if (readPtr(resBlock + srcOff) != nullptr) {
        botw::GuestLocal<std::array<u8, 0x0c>> tagBuf;
        writeU32(tagBuf.ptr()->data() + 0x00u, 0u);
        writeU32(tagBuf.ptr()->data() + 0x04u, 0u);
        writeU8(tagBuf.ptr()->data() + 0x08u, 0u);

        u8* dstPtr = callPtr(0x03b68620u, tagBuf.ptr()->data(),
                             readU32(readPtr(actor + 0x74u) + 0x0cu), 0x80u);
        if (dstPtr != nullptr) {
            callVoid(kOSBlockMoveAddr, dstPtr, readPtr(readPtr(actor + 0x188u) + srcOff), 0x80u,
                     0u);
            callVoid(0x03b684d8u, tagBuf.ptr()->data(), 1u);
            const u32 flags = readU32(self + 0x530u);
            callVoid(0x03b68674u, guestPtr(dstGlobalAddr), tagBuf.ptr()->data(),
                     (flags >> bitA) & 1u, (flags >> bitB) & 1u);
            return 1u;
        }
    }
    return 0u;
}

} // namespace

namespace ksys {

void calcActorBoneOffset_0336354c(u8* self, u8* outVec) {
    const u32 zeroBits = readGuestU32(0x102b4f40u);
    writeU32(outVec + 0x00u, zeroBits);
    writeU32(outVec + 0x08u, zeroBits);
    writeU32(outVec + 0x04u, zeroBits);

    botw::GuestLocal<std::array<u8, 0x30>> matA;
    botw::GuestLocal<std::array<u8, 0x30>> matB;
    botw::GuestLocal<std::array<u8, 0x30>> matC;
    botw::GuestLocal<std::array<u8, 0x30>> matD;
    botw::GuestLocal<std::array<u8, 0x0c>> colVec;
    botw::GuestLocal<std::array<u8, 0x0c>> refVec;

    callVoid(0x03488a30u, readPtr(self + 0x08u), matA.ptr()->data());
    writeU32(colVec.ptr()->data() + 0x00u, readU32(matA.ptr()->data() + 0x04u));
    writeU32(colVec.ptr()->data() + 0x04u, readU32(matA.ptr()->data() + 0x14u));
    writeU32(colVec.ptr()->data() + 0x08u, readU32(matA.ptr()->data() + 0x24u));
    writeU32(refVec.ptr()->data() + 0x00u, readGuestU32(0x10549de8u));
    writeU32(refVec.ptr()->data() + 0x04u, readGuestU32(0x10549decu));
    writeU32(refVec.ptr()->data() + 0x08u, readGuestU32(0x10549df0u));

    callVoid(0x02435580u, matB.ptr()->data(), colVec.ptr()->data(), refVec.ptr()->data());
    callVoid(0x03c6fe90u, matB.ptr()->data(), matA.ptr()->data(), matC.ptr()->data());
    callVoid(0x02054accu, matD.ptr()->data(), matC.ptr()->data(), matA.ptr()->data(),
             readGuestF32(0x1046dcacu));
    callVoid(0x0348bea8u, readPtr(self + 0x08u), outVec, matD.ptr()->data());
}

void notifyModelSlotA_03390378(u8* self) {
    notifyModelSlotFlag(self, 0x10u, 0x102b8ca8u, 0x102b8cb0u, 0x102b8cccu);
}

void notifyModelSlotB_033907ac(u8* self) {
    notifyModelSlotFlag(self, 0xd0u, 0x102b8d1cu, 0x102b8d24u, 0x102b8d34u);
}

void calcShapeScaledDelta_03436204(u32 unusedArg, u8* outPair, u32 shapeFlag, u8* shapeObj,
                                   const u8* scaleA, const u8* scaleB) {
    (void)unusedArg;

    botw::GuestLocal<std::array<u8, 0x30>> matA;
    botw::GuestLocal<std::array<u8, 0x30>> matB;

    callVoid(0x03c0b48cu, shapeObj, matB.ptr()->data(), shapeFlag);
    callVoid(0x03c0b608u, shapeObj, matB.ptr()->data(), readF32(scaleB));
    callVoid(0x03c0b48cu, shapeObj, matA.ptr()->data(), shapeFlag);
    callVoid(0x03c0b608u, shapeObj, matA.ptr()->data(), readF32(scaleA));

    const u8* a = matA.ptr()->data();
    const u8* b = matB.ptr()->data();
    writeF32(outPair + 0x10u, readF32(a + 0x14u) - readF32(b + 0x14u));
    writeF32(outPair + 0x04u, readF32(a + 0x08u) - readF32(b + 0x08u));
    writeF32(outPair + 0x0cu, readF32(a + 0x10u) - readF32(b + 0x10u));
    writeF32(outPair + 0x00u, readF32(a + 0x04u) - readF32(b + 0x04u));
    writeF32(outPair + 0x08u, readF32(a + 0x0cu) - readF32(b + 0x0cu));
    writeF32(outPair + 0x14u, readF32(a + 0x18u) - readF32(b + 0x18u));
}

void submitResourceLoadInfo_034ee6b8(u8* self) {
    botw::GuestLocal<std::array<u8, 0x54>> reqBuf;
    u8* buf = reqBuf.ptr()->data();

    callVoid(0x037e5bfcu, buf);
    writeU32(buf + 0x38u, readU32(self + 0x4cu));
    writeU8(buf + 0x00u, 1u);
    writeU8(buf + 0x16u, 1u);
    writeU8(buf + 0x1cu, 0u);
    writeU8(buf + 0x1au, 0u);

    botw::GuestLocal<GuestSafeString> strA;
    strA->cstr = 0x102cf998u;
    strA->vtbl = kSafeStringVtblAddr;
    callVoid(0x030b0cb8u, buf + 0x08u, strA.ptr());

    botw::GuestLocal<GuestSafeString> strB;
    strB->cstr = 0x102cf9acu;
    strB->vtbl = kSafeStringVtblAddr;
    callVoid(0x030b0cb8u, buf + 0x48u, strB.ptr());

    writeU32(buf + 0x24u, 0x016ff800u);

    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = 0x102cf9acu;
    keyStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x037e63a4u, self + 0xa0u, keyStr.ptr(), buf, 0u);
    callVoid(0x037e5be8u, buf, 0u);
}

void initStaticEntryA_0352d9e8() {
    writeGuestU32(0x10555eccu, readGuestU32(0x102d8b28u));
    writeGuestU32(0x10555ed4u, 0x008004efu);
    writeGuestU32(0x10555ec8u, 0u);
    writeGuestU32(0x10555ed0u, readGuestU32(0x102d8b2cu));
    writeGuestU64(0x10555eb8u, callU64(kOSGetTimeAddr));
    writeGuestU32(0x10555ec0u, 0u);
    writeGuestU32(0x10555ec4u, 0u);
    writeGuestU32(0x10555eacu, kSafeStringVtblAddr);
    writeGuestU32(0x10555ea8u, 0x102d8b38u);
    writeGuestU32(0x10555edcu, readGuestU32(0x102d8b34u));
    writeGuestU32(0x10555eb4u, kSafeStringVtblAddr);
    writeGuestU32(0x10555ed8u, readGuestU32(0x102d8b30u));
    writeGuestU32(0x10555eb0u, 0x102d8b48u);
}

void initStaticEntryB_035357f8() {
    writeGuestU32(0x10555fdcu, readGuestU32(0x102da28cu));
    writeGuestU32(0x10555fd8u, 0u);
    writeGuestU32(0x10555fe4u, 0x008004efu);
    writeGuestU32(0x10555fe0u, readGuestU32(0x102da290u));
    writeGuestU64(0x10555fc8u, callU64(kOSGetTimeAddr));
    writeGuestU32(0x10555fd4u, 0u);
    writeGuestU32(0x10555fd0u, 0u);
    writeGuestU32(0x10555fbcu, kSafeStringVtblAddr);
    writeGuestU32(0x10555fb8u, 0x102da2a4u);
    writeGuestU32(0x10555fc4u, kSafeStringVtblAddr);
    writeGuestU32(0x10555fe8u, readGuestU32(0x102da294u));
    writeGuestU32(0x10555fc0u, 0x102da29cu);
    writeGuestU32(0x10555fecu, readGuestU32(0x102da298u));
}

void resetPlayerHoldState_03587348(u8* self) {
    u8* holder = readPtr(self + 0x58u);
    if (holder != nullptr && readU32(holder + 0x0cu) == readU32(self + 0x5cu)) {
        u8* owner = readPtr(holder + 0x10u);
        const u32 targetId = readU32(readPtr(holder + 0x14u));
        callVoid(0x03b9f470u, owner, guestPtr(0x102e571cu), targetId);
        u8* curHolder = readPtr(self + 0x58u);
        callVoid(0x03ba12a8u, owner, curHolder, guestPtr(0x102e571cu),
                 readU32(readPtr(curHolder + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(self + 0x58u), 0xffffffffu);
    }

    botw::GuestLocal<GuestSafeString> actionStr;
    actionStr->cstr = 0x102e595cu;
    actionStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x03586eecu, self, actionStr.ptr());
    writeU32(self + 0x60u, 0x3cu);
    writeU8(self + 0x18cu, static_cast<u8>(readU8(self + 0x18cu) & 0xf7u));
}

void initRenderPassSlots_038c5284(u8* self, u32 passParam) {
    botw::GuestLocal<GuestSafeString> passName;
    passName->cstr = 0x10332278u;
    passName->vtbl = kSafeStringVtblAddr;
    const u32 idx = callU32(0x03a7dc28u, self, passName.ptr());
    u8* entry = nullptr;
    if (static_cast<s32>(idx) >= 0 && idx < readU32(self + 0x1cu)) {
        entry = readPtr(self + 0x20u) + idx * 0xacu;
    }

    callVoid(0x03a7b7e8u, entry, 2u, passParam);

    botw::GuestLocal<GuestSafeString> slotName;
    slotName->cstr = 0x103322c0u;
    slotName->vtbl = kSafeStringVtblAddr;
    callVoid(0x03a7b9bcu, entry, 0u, slotName.ptr());

    slotName->cstr = 0x103322c8u;
    slotName->vtbl = kSafeStringVtblAddr;
    callVoid(0x03a7b9bcu, entry, 1u, slotName.ptr());
}

u8* createTaskWrapper_03911c64(u8* self, u32 param, u8* config) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x34u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<botw::be<u32>> initOut;
    callVoid(0x0329df04u, self, initOut.ptr(), config, 0u);
    writeU32(self + 0x2cu, param);
    writeU32(self + 0x30u, 0u);
    writeU32(self + 0x08u, 0x10339150u);

    botw::GuestLocal<std::array<u8, 0x28>> descBuf;
    callVoid(0x03192504u, descBuf.ptr()->data());

    botw::GuestLocal<GuestSafeString> labelStr;
    labelStr->cstr = 0x10338ed0u;
    labelStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x030b0cb8u, descBuf.ptr()->data(), labelStr.ptr());
    writeU32(descBuf.ptr()->data() + 0x10u, 2u);

    u8* mgr = callPtr(0x0367a1a0u, readGuestPtr(0x1047be88u));
    callVoid(0x031947c4u, self, descBuf.ptr()->data(), mgr);
    return self;
}

u32 initShaderParamNode_0392c900(u8* self, u8* resArg) {
    if (callU32(0x0392c450u, self, resArg) == 0u) {
        return 0u;
    }

    botw::GuestLocal<GuestSafeString> nameStr;
    botw::GuestLocal<GuestSafeString> descStr;
    botw::GuestLocal<GuestSafeString> groupStr;

    nameStr->cstr = readGuestU32(0x1047d070u);
    nameStr->vtbl = kSafeStringVtblAddr;
    descStr->cstr = 0x1033ace8u;
    descStr->vtbl = kSafeStringVtblAddr;
    groupStr->cstr = 0x1033a0a8u;
    groupStr->vtbl = kSafeStringVtblAddr;

    callVoid(0x03acfdfcu, self + 0x7cu, nameStr.ptr(), descStr.ptr(), groupStr.ptr(), self + 0x60u);
    writeU8(self + 0x88u, 0u);

    botw::GuestLocal<GuestSafeString> listStr;
    listStr->cstr = readGuestU32(0x1047d064u);
    listStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x03ad425cu, self + 0x04u, self + 0x60u, listStr.ptr());
    return 1u;
}

u32 computeScaledHeightCeil_0337db64(u8* self) {
    botw::GuestLocal<std::array<u8, 0x24>> bounds;
    u8* b = bounds.ptr()->data();

    writeU32(b + 0x00u, readGuestU32(0x10549e00u));
    writeU32(b + 0x04u, readGuestU32(0x10549e04u));
    writeU32(b + 0x08u, readGuestU32(0x10549e08u));
    const u32 z0 = readGuestU32(0x10549dd0u);
    const u32 z1 = readGuestU32(0x10549dd4u);
    const u32 z2 = readGuestU32(0x10549dd8u);
    writeU32(b + 0x0cu, z0);
    writeU32(b + 0x10u, z1);
    writeU32(b + 0x14u, z2);
    writeU32(b + 0x18u, z0);
    writeU32(b + 0x1cu, z1);
    writeU32(b + 0x20u, z2);

    callVoid(0x03421628u, self + 0x40cu, b);
    const f32 scaled = readGuestF32(0x102b7300u) * readF32(b + 0x04u);
    u32 count = fctiwzU32(static_cast<f64>(scaled));
    if (static_cast<f32>(s32ToF64Sub(count, 0x102b72c0u)) != scaled &&
        readGuestF32(0x102b7278u) <= scaled) {
        count += 1u;
    }
    return count;
}

void initStaticEntryC_03534e8c() {
    writeGuestU32(0x10555facu, readGuestU32(0x102d9f18u));
    writeGuestU32(0x10555fb0u, readGuestU32(0x102d9f1cu));
    writeGuestU32(0x10555fb4u, 0x008004efu);
    writeGuestU32(0x10555fa8u, 0u);
    writeGuestU64(0x10555f98u, callU64(kOSGetTimeAddr));
    writeGuestU32(0x10555fa4u, 0u);
    writeGuestU32(0x10555fa0u, 0u);
    writeGuestU32(0x10555f8cu, kSafeStringVtblAddr);
    writeGuestU32(0x10555f88u, 0x102d9f20u);
    writeGuestU32(0x10555f94u, kSafeStringVtblAddr);
    writeGuestU32(0x10555f90u, 0x102d9f28u);
    writeGuestU32(0x10555f84u, kSafeStringVtblAddr);
    writeGuestU32(0x10555f80u, 0x102d9f30u);
}

void resetEnemyAnimState_0353762c(u8* self) {
    if (callU32(0x03537580u, self) == 0u || callS32(0x035375acu, self) < 2) {
        writeU8(self + 0x17cu, 1u);
        return;
    }

    const s32 stateIdx = callS32(0x035375d0u, self);
    writeS32(self + 0x144u, stateIdx);

    botw::GuestLocal<GuestSafeString> stateName;
    stateName->cstr = readGuestU32(static_cast<u32>(stateIdx) * 4u + 0x1047013cu);
    stateName->vtbl = kSafeStringVtblAddr;
    callVoid(0x0354ed84u, self + 0x0cu, stateName.ptr());
    writeU32(self + 0x138u, 1u);

    u8* params = readPtr(self + 0x134u);
    callVoid(0x03bb5d88u, self + 0x158u, readF32(params + 0x1fcu));
    callVoid(0x03bb60c8u, self + 0x158u, readGuestF32(0x102da93cu),
             readF32(readPtr(self + 0x134u) + 0x1ecu));
    writeU32(self + 0x150u, readGuestU32(0x102da940u));
}

void applyAnimSlotState_03550684(u8* self) {
    if (readS32(self + 0x140u) == 1) {
        u8* nameTable = readPtr(self + 0x158u);
        const u32 slot = readU32(self + 0x144u);
        if (slot < readU32(self + 0x154u)) {
            nameTable += slot * 4u;
        }
        const u32 res = callU32(0x0354ed84u, self + 0x0cu, readPtr(nameTable));
        writeU32(self + 0x150u, res);
        writeU8(self + 0x18cu, static_cast<u8>(readU8(self + 0x18cu) & 0xfbu));
        callVoid(0x03bb5d88u, self + 0x164u, readGuestF32(0x102e0df8u));
        return;
    }

    botw::GuestLocal<GuestSafeString> stateName;
    stateName->cstr = readGuestU32(readU32(self + 0x140u) * 4u + 0x104701c8u);
    stateName->vtbl = kSafeStringVtblAddr;
    const u32 res = callU32(0x0354ed84u, self + 0x0cu, stateName.ptr());
    writeU32(self + 0x150u, res);
    writeU8(self + 0x18cu, static_cast<u8>(readU8(self + 0x18cu) & 0xfbu));
    callVoid(0x03bb5d88u, self + 0x164u, readGuestF32(0x102e0df8u));
}

u64 updateGridCellCoord_03561538(u8* self) {
    const f32 cellSize = readGuestF32(0x102e2e74u);
    const u32 cellX = fctiwzU32(static_cast<f64>(readF32(self + 0x4448u) / cellSize));
    const u32 cellZ = fctiwzU32(static_cast<f64>(readF32(self + 0x4450u) / cellSize));
    const s32 prevX = readS32(self + 0x1118u);
    const s32 prevZ = readS32(self + 0x111cu);

    const f64 xF64 = s32ToF64Sub(cellX, 0x102e2e78u);
    writeU32(self + 0x111cu, cellZ);
    writeF32(self + 0x1128u, static_cast<f32>(xF64) * cellSize);
    writeU32(self + 0x1118u, cellX);
    writeF32(self + 0x112cu, static_cast<f32>(s32ToF64Sub(cellZ, 0x102e2e78u)) * cellSize);

    const u32 deltaX = cellX - static_cast<u32>(prevX);
    const u32 deltaZ = cellZ - static_cast<u32>(prevZ);
    return (static_cast<u64>(deltaX) << 32) | static_cast<u64>(deltaZ);
}

void drawDebugLabel3D_0361bb0c(u32 unusedArg, u8* params, u8 hiddenFlag) {
    (void)unusedArg;

    u8* mgr = readGuestPtr(0x1047c318u);
    if (mgr == nullptr) {
        return;
    }
    u8* canvas = readPtr(mgr + 0x640u);
    if (canvas == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x34>> drawDesc;
    u8* d = drawDesc.ptr()->data();

    writeU32(d + 0x00u, 0x102fc1e4u);
    writeU32(d + 0x04u, toGuestAddr(d + 0x18u));
    writeU32(d + 0x08u, 0x0000ffffu);
    writeU32(d + 0x0cu, 0x0361cc8cu);
    writeU32(d + 0x10u, 0x0000ffffu);
    writeU32(d + 0x14u, 0x0361cc8cu);

    writeU32(d + 0x18u, readU32(params + 0x00u));
    writeU32(d + 0x1cu, kSafeStringVtblAddr);
    writeU32(d + 0x20u, readU32(params + 0x08u));
    writeU32(d + 0x24u, readU32(params + 0x0cu));
    writeU32(d + 0x28u, readU32(params + 0x10u));
    writeU32(d + 0x2cu, readU32(params + 0x14u));

    callVoid(0x038445d0u, canvas, params + 0x0cu, (hiddenFlag ^ 1u) & 0xffu, d,
             readGuestF32(0x102fc214u));
}

u8* allocAndRegisterItem_036944cc(u8* self, u8* allocator, u32 arg) {
    u8* mem = callPtr(0x0308e5a0u, 0x18u, allocator, 4u);
    u8* item = nullptr;
    if (mem != nullptr) {
        item = callPtr(0x0369434cu, mem);
    }

    callVoid(0x036941ccu, item, allocator, arg, 1u, readGuestF32(0x103044f4u));
    if (readPtr(item + 0x0cu) != nullptr) {
        u8* oldList = readPtr(item + 0x0cu);
        writePtr(item + 0x0cu, nullptr);
        callVoid(0x0308e808u, item);
        writeS32(oldList + 0x08u, readS32(oldList + 0x08u) - 1);
    }

    writePtr(item + 0x0cu, self + 0x58u);
    callVoid(0x0308e7e8u, self + 0x58u, item);
    writeS32(self + 0x60u, readS32(self + 0x60u) + 1);
    return item;
}

s32 sumQuadtreeTileA_036f19c8(u8* self) { return sumQuadtreeTileCounts(self, 0x039282c8u); }

s32 sumQuadtreeTileB_036f1cd4(u8* self) { return sumQuadtreeTileCounts(self, 0x03927158u); }

void allocZeroedWorkBuffers_038c5a0c(s32 count, s32 slotIdx) {
    u8* holder = readGuestPtr(0x10553b80u + static_cast<u32>(slotIdx) * 4u);
    const s32 alignedCount = ((count >> 1) + ((count < 0 && (count & 1) != 0) ? 1 : 0)) * 2;
    writeS32(holder + 0x17dcu, alignedCount);
    writeS32(holder + 0x17e0u, readS32(holder + 0x17dcu) * 300);

    u8* workA = callPtr(0x034228b0u, readU32(holder + 0x17e0u), 0x400u);
    writePtr(holder + 0x17b8u, workA);

    u8* workB = callPtr(0x034228b0u, readU32(holder + 0x17e0u), 0x400u);
    writePtr(holder + 0x17bcu, workB);

    callVoid(kOSBlockSetAddr, readPtr(holder + 0x17b8u), 0u, readU32(holder + 0x17e0u));
    callVoid(kOSBlockSetAddr, readPtr(holder + 0x17bcu), 0u, readU32(holder + 0x17e0u));
    callVoid(kDCStoreRangeAddr, readPtr(holder + 0x17b8u), readU32(holder + 0x17e0u));
    callVoid(kDCStoreRangeAddr, readPtr(holder + 0x17bcu), readU32(holder + 0x17e0u));
}

u32 parseParamType09_032554c4(u32 unusedArg, u8* outEntry, u8* paramData, u8* context) {
    (void)unusedArg;
    return parseTypedParamEntry(outEntry, paramData, context, 0x0321030cu, 0x0322e0a8u, 9u);
}

u32 parseParamType0A_03255590(u32 unusedArg, u8* outEntry, u8* paramData, u8* context) {
    (void)unusedArg;
    return parseTypedParamEntry(outEntry, paramData, context, 0x0321035cu, 0x0322e0b8u, 10u);
}

u32 parseParamType0B_0325565c(u32 unusedArg, u8* outEntry, u8* paramData, u8* context) {
    (void)unusedArg;
    return parseTypedParamEntry(outEntry, paramData, context, 0x032103acu, 0x0322e0c8u, 11u);
}

u32 parseParamType0C_03255728(u32 unusedArg, u8* outEntry, u8* paramData, u8* context) {
    (void)unusedArg;
    return parseTypedParamEntry(outEntry, paramData, context, 0x032103fcu, 0x0322e0d8u, 12u);
}

u32 parseParamType0D_032557f4(u32 unusedArg, u8* outEntry, u8* paramData, u8* context) {
    (void)unusedArg;
    return parseTypedParamEntry(outEntry, paramData, context, 0x0321044cu, 0x0322e0e8u, 13u);
}

u32 parseParamType0E_032558c0(u32 unusedArg, u8* outEntry, u8* paramData, u8* context) {
    (void)unusedArg;
    return parseTypedParamEntry(outEntry, paramData, context, 0x0321049cu, 0x0322e0f8u, 14u);
}

u32 parseParamType0F_0325598c(u32 unusedArg, u8* outEntry, u8* paramData, u8* context) {
    (void)unusedArg;
    return parseTypedParamEntry(outEntry, paramData, context, 0x032104ecu, 0x0322e108u, 15u);
}

u32 parseParamType10_03255a58(u32 unusedArg, u8* outEntry, u8* paramData, u8* context) {
    (void)unusedArg;
    return parseTypedParamEntry(outEntry, paramData, context, 0x0321053cu, 0x0322e118u, 16u);
}

u32 parseParamType11_03255b24(u32 unusedArg, u8* outEntry, u8* paramData, u8* context) {
    (void)unusedArg;
    return parseTypedParamEntry(outEntry, paramData, context, 0x0321058cu, 0x0322e128u, 17u);
}

void updateBoundsCenterExtent_0340cfd4(u8* self, const u8* rect) {
    const f32 half = readGuestF32(0x102c0db4u);
    const f32 minX = readF32(rect + 0x00u);
    const f32 minY = readF32(rect + 0x04u);
    const f32 maxX = readF32(rect + 0x08u);
    const f32 maxY = readF32(rect + 0x0cu);

    const f32 centerY = (minY + maxY) * half;
    const f32 centerX = (minX + maxX) * half;
    const f32 extY = (maxY - minY) * half;
    const f32 extX = (maxX - minX) * half;

    writeF32(self + 0xb0u, centerX - extX);
    writeF32(self + 0xb4u, centerY - extY);
    writeF32(self + 0xb8u, centerX + extX);
    writeF32(self + 0xbcu, centerY + extY);
    callVoid(0x030c1e78u, self + 0xc8u, self + 0xb0u);
    writeU8(self + 0xc8u, 1u);
    writeU32(self + 0x15cu, readGuestU32(0x102c0db8u));
    writeU32(self + 0x160u, readGuestU32(0x102c0db0u));
}

void registerGlobalResourcePack_03416eac() {
    callVoid(0x0361dffcu, guestPtr(0x102c24e4u));

    botw::GuestLocal<std::array<u8, 0x54>> reqBuf;
    u8* buf = reqBuf.ptr()->data();
    callVoid(0x037e5cd4u, buf, 0u, 1u, 0u);
    writeU32(buf + 0x44u, 0x10553834u);

    botw::GuestLocal<GuestSafeString> packStr;
    packStr->cstr = 0x102c24f4u;
    packStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x030b0cb8u, buf + 0x08u, packStr.ptr());

    writeU8(buf + 0x00u, 1u);
    writeGuestU8(0x1055383au, 1u);

    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = 0x102c24d0u;
    keyStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x037e63a4u, guestPtr(0x10553844u), keyStr.ptr(), buf, 0u);
    callVoid(0x037e5be8u, buf, 0u);
    callVoid(0x0361e0e0u, guestPtr(0x102c24e4u));
}

void attachNodeToGroup_0347976c(u8* self, u8* node) {
    callVoid(0x030bb668u, self + 0x28u);
    u8* owner = readPtr(node + 0x54u);
    if (owner != self && owner == nullptr) {
        writePtr(node + 0x54u, self);
        callVoid(0x0308e7e8u, self + 0xf4u, node + readS32(self + 0x100u));
        writeS32(self + 0xfcu, readS32(self + 0xfcu) + 1);
        callVoid(0x03484eacu, node, readPtr(readPtr(self + 0x14u) + 0x20u));

        botw::GuestLocal<std::array<u8, 8>> optBuf;
        u8* opt = optBuf.ptr()->data();
        writeU8(opt + 0x00u, 0u);
        writeU8(opt + 0x01u, 1u);
        writeU8(opt + 0x02u, 1u);
        writeU32(opt + 0x04u, readGuestU32(0x102c96c8u));
        callVoid(0x03eea198u, readPtr(readPtr(self + 0x14u) + 0x20u), node + 0x48u,
                 readPtr(readPtr(self + 0x14u) + 0x24u), opt);
    }
    callVoid(0x030bb69cu, self + 0x28u);
}

void registerParamEntries_035935b8(u8* self) {
    callVoid(0x035924f0u, self + 0x14u, 1u, readU32(self + 0x0cu));

    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = 0x102e7078u;
    keyStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x03593430u, self, readPtr(self + 0x1cu), keyStr.ptr(), 1u, 0u);

    writeU8(self + 0x20u, static_cast<u8>(readU8(self + 0x20u) | 1u));
    keyStr->cstr = 0x102e7084u;
    keyStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x03593430u, self, self + 0xf58u, keyStr.ptr(), 0u, 0u);

    keyStr->cstr = 0x102e7094u;
    keyStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x03593430u, self, self + 0xf88u, keyStr.ptr(), 0u, 0u);
}

void setTargetResource_03841ea0(u8* self, u32 value, s32 allocFlag) {
    callVoid(0x030bb668u, self + 0x140u);
    if (((readU32(self + 0x70cu) >> 18u) & 1u) == 0u) {
        if (allocFlag == 0) {
            writeU32(self + 0x694u, value);
            writeU32(self + 0x70cu, (readU32(self + 0x70cu) & 0xfffdffffu) | 0x40000u);
        } else {
            botw::GuestLocal<GuestSafeString> tagStr;
            tagStr->cstr = 0x103260e8u;
            tagStr->vtbl = kSafeStringVtblAddr;
            const u32 cloned =
                callU32(0x030a5fa0u, readPtr(self + 0x698u), tagStr.ptr(), value, 4u, 1u, 0u);
            writeU32(self + 0x694u, cloned);
            writeU32(self + 0x70cu, readU32(self + 0x70cu) | 0x60000u);
        }
    }
    callVoid(0x030bb69cu, self + 0x140u);
}

u32 bindDisplaySlot_038e3e6c(u8* self, u8* outInfo, u32 key, u32 value) {
    u8* mutex = self + 0x2f38u;
    callVoid(0x030bb668u, mutex);
    u8* entryPtr = callPtr(0x038e35acu, self, key, value, 1u, 1u);
    if (entryPtr == nullptr) {
        callVoid(0x030bb69cu, mutex);
        return 0u;
    }

    writeU32(outInfo + 0x0cu, key);
    writePtr(outInfo + 0x00u, entryPtr);
    writeU32(outInfo + 0x08u, toGuestAddr(self) | (readU32(outInfo + 0x08u) & 3u));

    u8* slot = callPtr(0x038e36e8u, entryPtr);
    const u32 prevFlags = readU32(slot + 0x18u);
    writeU32(slot + 0x14u, readU32(outInfo + 0x04u));
    const u32 bit0 = (readU32(outInfo + 0x08u) & 1u) << 15u;
    writeU32(slot + 0x18u, bit0 | (prevFlags & 0xffff7fffu));
    writeU32(slot + 0x18u,
             ((readU32(outInfo + 0x08u) & 2u) << 13u) | bit0 | (prevFlags & 0xffff3fffu));
    callVoid(0x030bb69cu, mutex);
    return 1u;
}

u32 checkStreamCapacity_03b99094(u8* self, s32 count, u32 arg) {
    u8* stream = callPtr(0x03b9b7b4u, readPtr(self + 0x08u));
    if (static_cast<u32>(readS32(stream + 0x20u) + count) < readU32(stream + 0x04u)) {
        return callU32(0x03b99054u, self, 2u, arg);
    }

    u8* ownerPtr = readPtr(self + 0x04u);
    const u32 ownerId = (ownerPtr != nullptr) ? readU32(ownerPtr) : 0u;
    callVoid(0x03b9cb08u, readPtr(self + 0x08u), 0x18u, ownerId, guestPtr(0x103c6a38u), count);
    return 0u;
}

void resetParticleParams_03b67588(u8* self, u8* target) {
    botw::GuestLocal<std::array<u8, 0x24>> savedArr;
    u8* s = savedArr.ptr()->data();

    callVoid(0x0420cbd8u, s, 3u, 0x0cu, 0x03b67a70u);

    writeU32(s + 0x18u, readU32(target + 0x128u));
    writeU8(s + 0x20u, 0u);
    writeU32(s + 0x10u, readU32(target + 0x120u));
    writeU32(s + 0x1cu, readU32(target + 0x12cu));
    writeU8(s + 0x08u, 0u);
    writeU32(s + 0x04u, readU32(target + 0x114u));
    writeU32(s + 0x00u, readU32(target + 0x110u));
    writeU8(s + 0x14u, 0u);
    writeU32(s + 0x0cu, readU32(target + 0x11cu));

    callVoid(0x04211a94u, target, 0x14au);

    writeU32(target + 0x128u, readU32(s + 0x18u));
    writeU8(target + 0x118u, 0u);
    writeU32(target + 0x114u, readU32(s + 0x04u));
    writeU32(target + 0x110u, readU32(s + 0x00u));
    writeU32(target + 0x11cu, readU32(s + 0x0cu));
    writeU32(target + 0x120u, readU32(s + 0x10u));
    writeU8(target + 0x130u, 0u);
    writeU32(target + 0x12cu, readU32(s + 0x1cu));
    writeU8(target + 0x124u, 0u);
    writeS32(self + 0x4cu, readS32(self + 0x4cu) + 1);
}

u32 updateEmitterBounds_03b7be10(u8* self) {
    u8* ctx = readPtr(self + 0x04u);
    if (ctx == nullptr) {
        return 0u;
    }

    writeU32(ctx + 0x4058u, readU32(ctx + 0x4054u));
    u8* emitter = readPtr(self + 0x08u);
    const u32 elemIdx = readU32(self + 0x14u);
    const f32 p1 = readF32(self + 0x10u);
    const f32 p2 = readF32(self + 0x0cu);

    callVoid(0x03b5e234u, ctx + 0x4014u, readPtr(emitter + 0x188u),
             readPtr(emitter + 0x15cu) + elemIdx * 0xb0u + 0x10u, emitter + 0x42cu,
             emitter + 0x484u, readF32(emitter + 0x4b4u), p1, p2);

    emitter = readPtr(self + 0x08u);
    callVoid(0x03b5e754u, ctx + 0x4024u, readPtr(emitter + 0x188u),
             readPtr(emitter + 0x15cu) + elemIdx * 0xb0u + 0x10u, emitter + 0x42cu,
             emitter + 0x490u, readF32(emitter + 0x4c0u), p1, p2);

    callVoid(0x03b7bdb8u, readGuestPtr(0x1047f00cu), readPtr(self + 0x08u), ctx);
    return 1u;
}

void initSoundDebugGlobals_03bcec58() {
    writeGuestU32(0x10598260u, kSafeStringVtblAddr);
    writeGuestU32(0x1059825cu, 0x103ce7a8u);
    writeGuestU32(0x10598264u, 0u);
    writeGuestU32(0x10598268u, 0u);
    writeGuestU32(0x1059826cu, 0x10598264u);
    writeGuestU32(0x10598270u, 0u);
    callVoid(0x030a594cu, guestPtr(0x10598274u));

    writeGuestU32(0x105982b0u, 0x1027a5dcu);
    writeGuestU32(0x10598280u, 0x1027a614u);
    writeGuestU32(0x10598284u, 0x10598290u);
    writeGuestU32(0x10598288u, 0x10263950u);
    writeGuestU32(0x1059828cu, 0x20u);
    callVoid(0x030b0fbcu, guestPtr(0x10598284u));

    writeGuestU8(readGuestU32(0x10598284u), readGuestU8(0x10263a00u));
    writeGuestU32(0x10598288u, 0x103ce358u);
    writeGuestU32(0x105982b0u, 0x103ce6a0u);
    writeGuestU32(0x10598280u, 0x103ce6e0u);
    callVoid(0x0420ce6cu, guestPtr(0x1047f0b0u));
}

void initColorPresetPalette_03bbcf14() {
    writeGuestU32(0x105981f4u, readGuestU32(0x103cccc0u));
    writeGuestU32(0x105981e4u, readGuestU32(0x103ccf64u));
    writeGuestU32(0x105981e8u, readGuestU32(0x103cccc0u));
    writeGuestU32(0x105981ecu, readGuestU32(0x103ccf34u));
    writeGuestU32(0x105981f0u, readGuestU32(0x103cccc0u));
    writeGuestU32(0x105981b4u, readGuestU32(0x103cd014u));
    writeGuestU32(0x105981b8u, readGuestU32(0x103cd014u));
    writeGuestU32(0x105981d4u, readGuestU32(0x103cd018u));
    writeGuestU32(0x105981d8u, readGuestU32(0x103ccf2cu));
    writeGuestU32(0x105981f8u, readGuestU32(0x103cd018u));
    writeGuestU32(0x105981fcu, readGuestU32(0x103cd018u));
    writeGuestU32(0x10598200u, readGuestU32(0x103cccc0u));
    writeGuestU32(0x105981dcu, readGuestU32(0x103ccf64u));
    writeGuestU32(0x105981e0u, readGuestU32(0x103cccc0u));
    writeGuestU32(0x105981c4u, readGuestU32(0x103ccf28u));
    writeGuestU32(0x105981bcu, readGuestU32(0x103cccccu));
    writeGuestU32(0x105981c0u, readGuestU32(0x103cccccu));
    writeGuestU32(0x10598214u, readGuestU32(0x103cccc0u));
    writeGuestU32(0x10598218u, readGuestU32(0x103cccc0u));
    writeGuestU32(0x1059821cu, readGuestU32(0x103cccc0u));
    writeGuestU32(0x10598220u, readGuestU32(0x103cccccu));
    writeGuestU32(0x105981c8u, readGuestU32(0x103ccf28u));
    writeGuestU32(0x10598204u, readGuestU32(0x103cccccu));
    writeGuestU32(0x105981ccu, readGuestU32(0x103ccf34u));
    writeGuestU32(0x10598208u, readGuestU32(0x103cccccu));
    writeGuestU32(0x1059820cu, readGuestU32(0x103cccccu));
    writeGuestU32(0x105981d0u, readGuestU32(0x103ccf34u));
    writeGuestU32(0x10598210u, readGuestU32(0x103cccccu));
}

u32 acquireEmitterWorkSlot_03b75c6c(u8* self) {
    if (readU8(readPtr(readPtr(self + 0x08u) + 0x10cu) + 0x752u) != 0u) {
        return 0u;
    }

    u8* slot = callPtr(0x03b75b54u, readGuestPtr(0x1047f004u));
    writePtr(self + 0x04u, slot);
    if (slot != nullptr) {
        const u8* src =
            readPtr(readPtr(self + 0x08u) + 0x15cu) + readS32(self + 0x14u) * 0xb0 + 0x10;
        writeU32(slot + 0x280cu, readU32(src + 0x00u));
        writeU32(slot + 0x2810u, readU32(src + 0x04u));
        writeU32(slot + 0x2814u, readU32(src + 0x08u));
        writeU32(slot + 0x2818u, readU32(src + 0x0cu));
    }
    return 1u;
}

u32 isChannelGroupActive_03bb3424(u8* channel) {
    const s32 subIdx = callS32(0x03bb33f4u, channel);
    const s32 groupIdx = callS32(0x03bb3418u, channel);
    if (readGuestU32(0x1048a8dcu) == 0u) {
        writeGuestU32(0x1048a8dcu, 1u);
        callVoid(0x03c1d184u, guestPtr(0x10485740u));
        callVoid(0x0420ce6cu, guestPtr(0x1047f06cu));
    }

    const s32 entryIdx = groupIdx * 3 + subIdx;
    const u32 activeVal = (readGuestS32(0x104858a0u + static_cast<u32>(entryIdx) * 4u) == 0)
                              ? readGuestU32(0x104858c4u + static_cast<u32>(entryIdx) * 0x0cu)
                              : readGuestU32(0x10485930u + static_cast<u32>(entryIdx) * 0x0cu);
    return activeVal != 0u ? 1u : 0u;
}

u32 appendLinkedEntry_03be3500(u8* self, u32 key, u32 val, u8* allocator) {
    if (callU32(0x03be33f8u, self, key) != 0u) {
        return 0u;
    }

    u8* mem = callPtr(0x0308e5a0u, 0x70u, allocator, 4u);
    u8* node = (mem != nullptr) ? callPtr(0x03be4ca4u, mem) : nullptr;
    callVoid(0x03be4e6cu, node, key, val);
    callVoid(0x0308e7e8u, self + 0x04u, node + readS32(self + 0x10u));
    writeS32(self + 0x0cu, readS32(self + 0x0cu) + 1);
    return 1u;
}

void writeFormattedRecord_03beb704(u8* dst, u8* srcPtr, u32 arg) {
    if (readU32(srcPtr) == 0u) {
        return;
    }

    botw::GuestLocal<std::array<botw::be<u32>, 2>> headerPair;
    const u32 tag = callU32(0x03be1114u, srcPtr);
    (*headerPair)[0] = tag;
    (*headerPair)[1] = tag;
    callVoid(0x03beb580u, dst, headerPair.ptr()->data(), arg);
    callVoid(0x03be113cu, srcPtr);
    callVoid(0x03beb674u, dst);
    callVoid(0x03be1164u, srcPtr);
    callVoid(0x03beb68cu, dst);
    callVoid(0x03be118cu, srcPtr);
    callVoid(0x03beb6a4u, dst);
    callVoid(0x03be11b4u, srcPtr);
    callVoid(0x03beb6bcu, dst);
    const u32 body = callU32(0x03be11dcu, srcPtr);
    callVoid(0x03beb6e4u, dst, body);
    callVoid(0x03be1218u, srcPtr);
    callVoid(0x03beb6ecu, dst);
}

u32 submitPrimaryRenderBlock_03b646f4(u8* self, u8* actor) {
    return submitRenderResourceBlock(self, actor, 0x188u, 0x10597c18u, 5u, 20u);
}

u32 submitSecondaryRenderBlock_03b648e4(u8* self, u8* actor) {
    return submitRenderResourceBlock(self, actor, 0x1a4u, 0x10597c14u, 4u, 19u);
}

void initRenderResourceTables_03a21ac8() {
    botw::GuestLocal<GuestSafeString> strA;
    botw::GuestLocal<GuestSafeString> strB;

    strA->cstr = 0x1035a87cu;
    strA->vtbl = kSafeStringVtblAddr;
    strB->cstr = 0x1035a888u;
    strB->vtbl = kSafeStringVtblAddr;
    writeGuestU32(0x10596260u, callU32(0x03a91538u, strA.ptr(), strB.ptr(), 0x03a21f84u, 0u, 400u));

    strA->cstr = 0x1035a85cu;
    strA->vtbl = kSafeStringVtblAddr;
    strB->cstr = 0x1035a89cu;
    strB->vtbl = kSafeStringVtblAddr;
    writeGuestU32(0x10596264u,
                  callU32(0x03a91538u, strA.ptr(), strB.ptr(), 0x03a21fbcu, 0u, 0x26cu));

    strA->cstr = 0x1035a86cu;
    strA->vtbl = kSafeStringVtblAddr;
    strB->cstr = 0x1035a8bcu;
    strB->vtbl = kSafeStringVtblAddr;
    writeGuestU32(0x10596268u,
                  callU32(0x03a91538u, strA.ptr(), strB.ptr(), 0x03a21ff4u, 0u, 0x51cu));
}

void setupEnvUniformBlockB_039b17b4(u8* self, u32 slot, u8* desc) {
    u8* tableHolder = readPtr(self + 0x1f0u);
    const u32 idx = readU8(desc);
    u8* entry = readPtr(tableHolder + 0x08u);
    if (idx < readU32(tableHolder + 0x04u)) {
        entry += idx * 0x3444u;
    }
    u8* target = readPtr(entry + 0x2e5cu);
    callVoid(0x03976bacu, target, slot, 0u);

    botw::GuestLocal<botw::be<u32>> blockSize;
    *blockSize.ptr() = 0x200u;
    botw::GuestLocal<GuestSafeString> blockName;
    blockName->cstr = 0x1034c6b8u;
    blockName->vtbl = kSafeStringVtblAddr;
    botw::GuestLocal<std::array<u8, 0x40>> uniformDesc;

    const u32 loc = callU32(0x039bd5ccu, desc, 1u);
    callVoid(0x0399c408u, uniformDesc.ptr()->data(), blockName.ptr(), loc, blockSize.ptr(), 2u, 0u,
             0x30u, 0xffffu);

    u8* u = uniformDesc.ptr()->data();
    writeU32(u + 0x24u, readU32(target + 0x1e08u));
    writeU32(u + 0x28u, readU32(target + 0x1e0cu));
    writeU32(u + 0x34u, 5u);
    writeU32(u + 0x38u, 3u);
    callVoid(0x0399be9cu, desc, slot, u);
}

void updateCameraProjection_03a9afd8(u8* self) {
    const u32 mode = readU32(self + 0xb8u);
    if (mode == 0u) {
        botw::GuestLocal<std::array<u8, 0x18>> proj;
        callVoid(0x030c17f0u, proj.ptr()->data(), readF32(self + 0x110u), readF32(self + 0x120u),
                 readF32(self + 0x140u) * readGuestF32(0x10365ce0u), readF32(self + 0x130u));
        u8* mat = callPtr(0x030c1008u, proj.ptr()->data());
        callVoid(0x03c6fa4cu, mat, self + 0x184u);
        callVoid(0x030c18dcu, proj.ptr()->data(), 2u);
    } else if (mode == 1u) {
        botw::GuestLocal<std::array<u8, 0x18>> view;
        botw::GuestLocal<std::array<u8, 0xac>> proj;
        const f32 zeroF = readGuestF32(0x10365c00u);
        callVoid(0x030c3fc4u, view.ptr()->data(), zeroF, zeroF,
                 readF32(self + 0x130u) * readF32(self + 0x150u));
        callVoid(0x030c1cc4u, proj.ptr()->data(), view.ptr()->data(), readF32(self + 0x110u),
                 readF32(self + 0x120u));
        u8* mat = callPtr(0x030c1008u, proj.ptr()->data());
        callVoid(0x03c6fa4cu, mat, self + 0x184u);
        callVoid(0x030c1dd4u, proj.ptr()->data(), 2u);
    }
}

void initMaterialSamplerNode_03a479d0(u8* self, u8* allocator, u8* owner, u8* item, u8* parent) {
    writePtr(self + 0x0cu, parent);
    u8* parentData = readPtr(parent + 0x4cu);
    if (parentData == nullptr) {
        callVoid(0x03a262ccu, self, 0u);
    } else {
        callVoid(0x03a262ccu, self, readU8(parentData + 0x9cu));
    }

    writePtr(self + 0x34u, owner);
    writeU16(self + 0x1eu, static_cast<u16>(readU16(self + 0x1eu) & 0xdfffu));

    u8* mem = callPtr(0x0308e5a0u, 0x10u, allocator, 4u);
    u8* sub = (mem != nullptr) ? callPtr(0x03a3c12cu, mem) : nullptr;
    writePtr(self + 0x2cu, sub);
    callVoid(0x03a3c1a8u, sub, 4u, allocator);
    writeU8(item + 0x33u, static_cast<u8>((readU8(item + 0x33u) & 0xdfu) | 0x10u));
    callVoid(0x03a3c3f0u, readPtr(self + 0x2cu), 0u, item);
    writePtr(self + 0x08u, owner + 0x80u);
    writeU16(self + 0x1eu, static_cast<u16>(readU16(self + 0x1eu) | 0x100u));
}

void setupEnvUniformBlockA_039b16d0(u8* self, u32 slot, u8* desc) {
    u8* tableHolder = readPtr(self + 0x1f0u);
    const u32 idx = readU8(desc);
    u8* entry = readPtr(tableHolder + 0x08u);
    if (idx < readU32(tableHolder + 0x04u)) {
        entry += idx * 0x3444u;
    }
    u8* target = readPtr(entry + 0x2e5cu);

    botw::GuestLocal<botw::be<u32>> blockSize;
    *blockSize.ptr() = 0x10u;
    botw::GuestLocal<GuestSafeString> blockName;
    blockName->cstr = 0x1034c698u;
    blockName->vtbl = kSafeStringVtblAddr;
    botw::GuestLocal<std::array<u8, 0x40>> uniformDesc;

    const u32 loc = callU32(0x039bd5ccu, desc, 0u);
    callVoid(0x0399c408u, uniformDesc.ptr()->data(), blockName.ptr(), loc, blockSize.ptr(), 2u, 0u,
             0x21u, 0xffffu);

    u8* u = uniformDesc.ptr()->data();
    writeU32(u + 0x24u, readU32(target + 0x1e00u));
    writeU32(u + 0x28u, readU32(target + 0x1e04u));
    writeU32(u + 0x34u, 4u);
    writeU32(u + 0x38u, 3u);
    callVoid(0x0399be9cu, desc, slot, u);
}

u8* cloneShaderNode_03a288a4(u8* self, u8* src, u8* allocator, u32 arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x44u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03a26258u, self);
    writeU32(self + 0x10u, 0x1035b42cu);
    const u8 srcFlag = readU8(src + 0x3cu);
    writeU32(self + 0x40u, 0u);
    writeU8(self + 0x3cu, srcFlag);
    callVoid(0x03a2706cu, self, src, allocator, arg);

    u8* clone = callPtr(0x03a2f84cu, allocator, readU32(readPtr(src + 0x40u) + 0x38u), 1u);
    writePtr(self + 0x40u, clone);
    writeU8(clone + 0x33u, static_cast<u8>(readU8(clone + 0x33u) | 0x10u));
    writeU8(readPtr(self + 0x40u) + 0x33u,
            static_cast<u8>(readU8(readPtr(self + 0x40u) + 0x33u) & 0xdfu));
    return self;
}

void bindTextureSamplers_039b2684(u8* self, u8* desc) {
    u8* tableHolder = readPtr(self + 0x1f0u);
    const u32 idx = readU8(desc);
    u8* entry = readPtr(tableHolder + 0x08u);
    if (idx < readU32(tableHolder + 0x04u)) {
        entry += idx * 0x3444u;
    }
    u8* target = readPtr(entry + 0x2e5cu);

    callVoid(0x0399c2b0u, desc, 4u);
    callVoid(0x03977b9cu, target, 2u);
    callVoid(0x0399c2b0u, desc, 0x16u);
    callVoid(0x03977b9cu, target, 3u);
    callVoid(0x0399c2b0u, desc, 5u);
    callVoid(0x03977b9cu, target, 0u);
    callVoid(0x0399c2b0u, desc, 7u);
    callVoid(0x03977b9cu, target, 4u);
    callVoid(0x0399c2b0u, desc, 0x10u);
    callVoid(0x03977b9cu, target, 5u);
}

} // namespace ksys

BOTW_EXPORT(0x0336354c, &ksys::calcActorBoneOffset_0336354c);
BOTW_EXPORT(0x03390378, &ksys::notifyModelSlotA_03390378);
BOTW_EXPORT(0x033907ac, &ksys::notifyModelSlotB_033907ac);
BOTW_EXPORT(0x03436204, &ksys::calcShapeScaledDelta_03436204);
BOTW_EXPORT(0x034ee6b8, &ksys::submitResourceLoadInfo_034ee6b8);
BOTW_EXPORT(0x0352d9e8, &ksys::initStaticEntryA_0352d9e8);
BOTW_EXPORT(0x035357f8, &ksys::initStaticEntryB_035357f8);
BOTW_EXPORT(0x03587348, &ksys::resetPlayerHoldState_03587348);
BOTW_EXPORT(0x038c5284, &ksys::initRenderPassSlots_038c5284);
BOTW_EXPORT(0x03911c64, &ksys::createTaskWrapper_03911c64);
BOTW_EXPORT(0x0392c900, &ksys::initShaderParamNode_0392c900);
BOTW_EXPORT(0x0337db64, &ksys::computeScaledHeightCeil_0337db64);
BOTW_EXPORT(0x03534e8c, &ksys::initStaticEntryC_03534e8c);
BOTW_EXPORT(0x0353762c, &ksys::resetEnemyAnimState_0353762c);
BOTW_EXPORT(0x03550684, &ksys::applyAnimSlotState_03550684);
BOTW_EXPORT(0x03561538, &ksys::updateGridCellCoord_03561538);
BOTW_EXPORT(0x0361bb0c, &ksys::drawDebugLabel3D_0361bb0c);
BOTW_EXPORT(0x036944cc, &ksys::allocAndRegisterItem_036944cc);
BOTW_EXPORT(0x036f19c8, &ksys::sumQuadtreeTileA_036f19c8);
BOTW_EXPORT(0x036f1cd4, &ksys::sumQuadtreeTileB_036f1cd4);
BOTW_EXPORT(0x038c5a0c, &ksys::allocZeroedWorkBuffers_038c5a0c);
BOTW_EXPORT(0x032554c4, &ksys::parseParamType09_032554c4);
BOTW_EXPORT(0x03255590, &ksys::parseParamType0A_03255590);
BOTW_EXPORT(0x0325565c, &ksys::parseParamType0B_0325565c);
BOTW_EXPORT(0x03255728, &ksys::parseParamType0C_03255728);
BOTW_EXPORT(0x032557f4, &ksys::parseParamType0D_032557f4);
BOTW_EXPORT(0x032558c0, &ksys::parseParamType0E_032558c0);
BOTW_EXPORT(0x0325598c, &ksys::parseParamType0F_0325598c);
BOTW_EXPORT(0x03255a58, &ksys::parseParamType10_03255a58);
BOTW_EXPORT(0x03255b24, &ksys::parseParamType11_03255b24);
BOTW_EXPORT(0x0340cfd4, &ksys::updateBoundsCenterExtent_0340cfd4);
BOTW_EXPORT(0x03416eac, &ksys::registerGlobalResourcePack_03416eac);
BOTW_EXPORT(0x0347976c, &ksys::attachNodeToGroup_0347976c);
BOTW_EXPORT(0x035935b8, &ksys::registerParamEntries_035935b8);
BOTW_EXPORT(0x03841ea0, &ksys::setTargetResource_03841ea0);
BOTW_EXPORT(0x038e3e6c, &ksys::bindDisplaySlot_038e3e6c);
BOTW_EXPORT(0x03b99094, &ksys::checkStreamCapacity_03b99094);
BOTW_EXPORT(0x03b67588, &ksys::resetParticleParams_03b67588);
BOTW_EXPORT(0x03b7be10, &ksys::updateEmitterBounds_03b7be10);
BOTW_EXPORT(0x03bcec58, &ksys::initSoundDebugGlobals_03bcec58);
BOTW_EXPORT(0x03bbcf14, &ksys::initColorPresetPalette_03bbcf14);
BOTW_EXPORT(0x03b75c6c, &ksys::acquireEmitterWorkSlot_03b75c6c);
BOTW_EXPORT(0x03bb3424, &ksys::isChannelGroupActive_03bb3424);
BOTW_EXPORT(0x03be3500, &ksys::appendLinkedEntry_03be3500);
BOTW_EXPORT(0x03beb704, &ksys::writeFormattedRecord_03beb704);
BOTW_EXPORT(0x03b646f4, &ksys::submitPrimaryRenderBlock_03b646f4);
BOTW_EXPORT(0x03b648e4, &ksys::submitSecondaryRenderBlock_03b648e4);
BOTW_EXPORT(0x03a21ac8, &ksys::initRenderResourceTables_03a21ac8);
BOTW_EXPORT(0x039b17b4, &ksys::setupEnvUniformBlockB_039b17b4);
BOTW_EXPORT(0x03a9afd8, &ksys::updateCameraProjection_03a9afd8);
BOTW_EXPORT(0x03a479d0, &ksys::initMaterialSamplerNode_03a479d0);
BOTW_EXPORT(0x039b16d0, &ksys::setupEnvUniformBlockA_039b16d0);
BOTW_EXPORT(0x03a288a4, &ksys::cloneShaderNode_03a288a4);
BOTW_EXPORT(0x039b2684, &ksys::bindTextureSamplers_039b2684);
