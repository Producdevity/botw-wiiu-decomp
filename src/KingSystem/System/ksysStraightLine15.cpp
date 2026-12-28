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

[[maybe_unused]] inline f64 u32ToF64Sub(u32 val, u32 biasAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | static_cast<u64>(val);
    return std::bit_cast<f64>(bits) - readGuestF64(biasAddr);
}

[[maybe_unused]] inline f64 s32ToF64Sub(u32 val, u32 biasAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | static_cast<u64>(val ^ 0x80000000u);
    return std::bit_cast<f64>(bits) - readGuestF64(biasAddr);
}

[[maybe_unused]] inline void initSafeString(u8* buf, u32 cstrAddr, u32 vtblAddr = 0x10263910u) {
    writeU32(buf + 0u, cstrAddr);
    writeU32(buf + 4u, vtblAddr);
}

[[maybe_unused]] inline u8* initTaskSlotBase(u8* self, u8* parent, u32 allocSize, u32 vtblAddr,
                                             u32 modeFlag) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, allocSize);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<std::array<u8, 4>> dummyTag;
    callVoid(0x0329df04u, self, dummyTag.ptr()->data(), parent, modeFlag);
    writeU32(self + 0x08u, vtblAddr);
    return self;
}

[[maybe_unused]] inline void finishTaskSlotName(u8* self, u8* taskNameBuf, u32 nameAddr) {
    botw::GuestLocal<std::array<u8, 8>> literalStr;
    initSafeString(literalStr.ptr()->data(), nameAddr);
    callVoid(0x030b0cb8u, taskNameBuf, literalStr.ptr()->data());

    const u32 arg = callU32(0x0367a1a0u, readGuestU32(0x1047be88u));
    callVoid(0x031947c4u, self, taskNameBuf, arg);
}

[[maybe_unused]] inline f32 unpackSignedByteAxis(const u8* self, u32 byteOff, u32 packedBiasAddr,
                                                 u32 subBiasAddr, u32 fineFnAddr) {
    const f32 scale = readGuestF32(0x102bc474u);
    const s32 raw = static_cast<s8>(readU8(self + byteOff));
    const f32 base = static_cast<f32>(s32ToF64Sub(static_cast<u32>(raw), 0x102bc478u));

    if ((readU8(self) & 1u) != 0u) {
        return std::fmaf(base, scale, readGuestF32(packedBiasAddr));
    }

    const f32 tmp = std::fmaf(base, scale, -readGuestF32(subBiasAddr));
    const s32 fine = callS32(fineFnAddr, self);
    const f32 fineF = static_cast<f32>(s32ToF64Sub(static_cast<u32>(fine), 0x102bc478u));
    return std::fmaf(fineF, readGuestF32(0x102bc484u), tmp) + readGuestF32(0x102bc4e4u);
}

[[maybe_unused]] inline void initDebugTrackerStatic(u32 baseAddr, u32 valAAddr, u32 vtblA,
                                                    u32 vtblB, u32 vtblC, u32 initFnAddr,
                                                    u32 regGlobalAddr) {
    writeGuestU32(baseAddr + 0x00u, 0u);
    writeGuestU32(baseAddr + 0x04u, 0u);
    writeGuestU32(baseAddr + 0x08u, baseAddr);
    writeGuestU32(baseAddr + 0x0cu, 0u);
    callVoid(0x030a594cu, guestPtr(baseAddr + 0x10u));
    writeGuestU32(baseAddr + 0x4cu, 0x1027a5dcu);
    writeGuestU32(baseAddr + 0x1cu, 0x1027a614u);
    writeGuestU32(baseAddr + 0x20u, baseAddr + 0x2cu);
    writeGuestU32(baseAddr + 0x24u, 0x10263950u);
    writeGuestU32(baseAddr + 0x28u, 0x20u);
    callVoid(0x030b0fbcu, guestPtr(baseAddr + 0x20u));
    writeGuestU32(baseAddr + 0x50u, readGuestU32(valAAddr));
    writeGuestU8(readGuestU32(baseAddr + 0x20u), readGuestU8(0x10263a00u));
    writeGuestU32(baseAddr + 0x24u, vtblA);
    writeGuestU32(baseAddr + 0x54u, 0u);
    writeGuestU32(baseAddr + 0x4cu, vtblB);
    writeGuestU32(baseAddr + 0x1cu, vtblC);
    callVoid(initFnAddr, guestPtr(baseAddr + 0x58u));
    callVoid(0x0420ce6cu, guestPtr(regGlobalAddr));
}

} // namespace

namespace ksys {

u32 checkObjectInViewBounds_0313ae60(u8* actorObj) {
    botw::GuestLocal<std::array<u8, 12>> posBuf;
    botw::GuestLocal<std::array<u8, 132>> listA;
    botw::GuestLocal<std::array<u8, 132>> listB;

    writeU32(listA.ptr()->data(), 0u);
    callVoid(0x0420cbd8u, listA.ptr()->data() + 4u, 0x10u, 8u, 0x0313c6ccu);
    writeU32(listB.ptr()->data(), 0u);
    callVoid(0x0420cbd8u, listB.ptr()->data() + 4u, 0x10u, 8u, 0x0313c6ccu);

    u8* mgr = readGuestPtr(0x1046ca84u);
    const u32 key = callU32(0x031378ecu, actorObj);
    callVoid(0x031107c4u, mgr, key, listA.ptr()->data());

    writeU32(posBuf.ptr()->data() + 0u, readU32(actorObj + 0x38u));
    writeU32(posBuf.ptr()->data() + 4u, readU32(actorObj + 0x3cu));
    writeU32(posBuf.ptr()->data() + 8u, readU32(actorObj + 0x40u));

    const u32 inside = callU32(0x03111590u, listA.ptr()->data(), posBuf.ptr()->data());
    callVoid(0x0420cd64u, listB.ptr()->data() + 4u, 0x10u, 8u, 0x0313c6b8u, 0u, 0u);
    callVoid(0x0420cd64u, listA.ptr()->data() + 4u, 0x10u, 8u, 0x0313c6b8u, 0u, 0u);
    return inside ^ 1u;
}

void allocAndRegisterResourceEntry_035f8a20(u8* unusedCtx, u8* heap, u8* outPair, u8* nameStr,
                                            u8 flag) {
    (void)unusedCtx;
    u8* mem = callPtr(0x0308e5a0u, 0x30u, heap, 4u);
    u8* entry = (mem != nullptr) ? callPtr(0x037e5ec0u, mem) : nullptr;
    writePtr(outPair, entry);
    writePtr(outPair + 8u, callPtr(0x0308e5b4u, 0x70u, heap, 4u));

    botw::GuestLocal<std::array<u8, 4>> outHandle;
    botw::GuestLocal<std::array<u8, 8>> defaultName;
    botw::GuestLocal<std::array<u8, 8>> argName;
    botw::GuestLocal<std::array<u8, 80>> descBuf;

    callVoid(0x037e5bfcu, descBuf.ptr()->data());
    initSafeString(defaultName.ptr()->data(), 0x102f6ad4u);
    callVoid(0x030b0cb8u, descBuf.ptr()->data() + 8u, defaultName.ptr()->data());

    writeU32(descBuf.ptr()->data() + 0x04u, 2u);
    writeU8(descBuf.ptr()->data() + 0x16u, 0u);
    writeU8(descBuf.ptr()->data() + 0x1au, flag);
    writeU32(descBuf.ptr()->data() + 0x20u, 0x2000u);
    initSafeString(argName.ptr()->data(), toGuestAddr(nameStr));
    writeU32(outHandle.ptr()->data(), 0u);

    callVoid(0x037e63a4u, readPtr(outPair), argName.ptr()->data(), descBuf.ptr()->data(),
             outHandle.ptr()->data());
    callVoid(0x037e5be8u, descBuf.ptr()->data(), 0u);
}

void buildTerrainQuadGrid_03926824(u8* self, u32 vtxBase, u32 idxBase) {
    vtxBase += readU32(self + 0x0cu) * 8u;
    idxBase += readU32(self + 0x14u) * 2u;
    writeU32(self + 0x1cu, readU32(self + 0x1cu) | 0x80000000u);

    botw::GuestLocal<std::array<u8, 4>> vtxCursor;
    botw::GuestLocal<std::array<u8, 4>> idxCursor;
    writeU32(vtxCursor.ptr()->data(), 0u);
    writeU32(idxCursor.ptr()->data(), 0u);

    const u32 stride = readU32(self + 0x24u);
    callVoid(0x03926b54u, self, vtxBase, idxBase, vtxCursor.ptr()->data(), idxCursor.ptr()->data(),
             0u, stride, 0u, 1u);
    callVoid(0x03926b54u, self, vtxBase, idxBase, vtxCursor.ptr()->data(), idxCursor.ptr()->data(),
             0u, stride, 1u, 0u);
    callVoid(0x03926b54u, self, vtxBase, idxBase, vtxCursor.ptr()->data(), idxCursor.ptr()->data(),
             0u, stride, 1u, 1u);
    callVoid(0x03926b54u, self, vtxBase, idxBase, vtxCursor.ptr()->data(), idxCursor.ptr()->data(),
             0u, stride, 0u, 0u);
}

void initAreaDataMgrStatic_0317ade0() {
    writeGuestU32(0x1054b77cu, readGuestU32(0x1028b340u));
    writeGuestU32(0x1054b784u, 0x008004efu);
    writeGuestU32(0x1054b778u, 0u);
    writeGuestU32(0x1054b780u, readGuestU32(0x1028b344u));
    writeGuestU64(0x1054b768u, callU64(0x040050a8u));
    writeGuestU32(0x1054b770u, 0u);
    writeGuestU32(0x1054b774u, 0u);
    writeGuestU32(0x1054b78cu, 0u);
    writeGuestU32(0x1054b790u, 0xffffffffu);
    writeGuestU32(0x1054b794u, 0x00100010u);
    writeGuestU32(0x1054b798u, 0u);
    writeGuestU32(0x1054b79cu, 0xffffffffu);
    writeGuestU32(0x1054b7a0u, 0x1028b128u);
    writeGuestU32(0x1054b7a4u, 0x1046ce88u);
    writeGuestU8(0x1054b7a8u, 0u);
    writeGuestU8(0x1054b7a9u, 4u);
    writeGuestU8(0x1054b7aau, 0x0bu);
    writeGuestU8(0x1054b7abu, 6u);
    writeGuestU32(0x1054b788u, 0x00100000u);
}

void rotateMappedVec2_035685c0(u8* self, u8* outVec2, u8* argKey, u8* rotModePtr) {
    const u32 rotMode = readU32(rotModePtr);
    u8* src = callPtr(0x035685a8u, self, argKey);
    writeU32(outVec2 + 0u, readU32(src + 0u));
    writeU32(outVec2 + 4u, readU32(src + 4u));

    if (rotMode == 1u) {
        botw::GuestLocal<std::array<u8, 16>> mat;
        callVoid(0x02f06044u, readGuestF32(0x102e32ccu), mat.ptr()->data());
        const f32 x = readF32(outVec2 + 0u);
        const f32 y = readF32(outVec2 + 4u);
        const u8* m = mat.ptr()->data();
        const f32 nx = std::fmaf(readF32(m + 0u), x, readF32(m + 4u) * y);
        const f32 ny = std::fmaf(readF32(m + 8u), x, readF32(m + 12u) * y);
        writeF32(outVec2 + 0u, nx);
        writeF32(outVec2 + 4u, ny);
    } else if (rotMode == 2u) {
        botw::GuestLocal<std::array<u8, 16>> mat;
        callVoid(0x02f06044u, readGuestF32(0x102e32d4u), mat.ptr()->data());
        const f32 x = readF32(outVec2 + 0u);
        const f32 y = readF32(outVec2 + 4u);
        const u8* m = mat.ptr()->data();
        const f32 nx = std::fmaf(readF32(m + 0u), x, readF32(m + 4u) * y);
        const f32 ny = std::fmaf(readF32(m + 8u), x, readF32(m + 12u) * y);
        writeF32(outVec2 + 0u, nx);
        writeF32(outVec2 + 4u, ny);
    }
}

void requestSceneResourceLoad_037f2898(u8* self) {
    botw::GuestLocal<std::array<u8, 56>> reqDesc;
    botw::GuestLocal<std::array<u8, 8>> srcStr;
    botw::GuestLocal<std::array<u8, 12>> taskArg;

    u8* desc = reqDesc.ptr()->data();
    writeU8(desc + 0x00u, 1u);
    writeU8(desc + 0x01u, 1u);
    writeU8(desc + 0x02u, 9u);
    writeU32(desc + 0x04u, readU32(self + 0xe8u));
    writeU32(desc + 0x08u, 0u);
    writePtr(desc + 0x0cu, self + 0x22cu);
    writeU32(desc + 0x10u, 0u);
    writeU32(desc + 0x14u, 0u);
    writeU32(desc + 0x18u, 0u);
    initSafeString(desc + 0x1cu, 0x10263a00u);
    writeU32(desc + 0x24u, 0x1031f80cu);
    writeU8(desc + 0x28u, 0u);
    writeU32(desc + 0x2cu, 0xffffffffu);
    initSafeString(desc + 0x30u, 0x10263a00u);

    initSafeString(srcStr.ptr()->data(), 0x1031fe14u);
    callVoid(0x030b0cb8u, desc + 0x1cu, srcStr.ptr()->data());
    writeU8(desc + 0x28u, 0u);
    writeU32(desc + 0x2cu, 0xffffffffu);

    u8* arg = taskArg.ptr()->data();
    writeU32(arg + 0x00u, 0u);
    writePtr(arg + 0x04u, desc);
    writeU32(arg + 0x08u, 0u);

    callVoid(0x037d9294u, readPtr(self + 0xf8u), arg);
    callVoid(0x034f67f8u, readPtr(self + 0x4889a8u));
    callVoid(0x037fbff0u);
}

void bindEffectEmitterTextures_039ad148(u8* sys, const u8* argPair) {
    const u32 idx = readU32(argPair);
    u32 elem = readU32(sys + 0x9cu);
    if (idx < readU32(sys + 0x98u)) {
        elem += idx * 0x244u;
    }

    botw::GuestLocal<std::array<u8, 4>> handleFlags;
    botw::GuestLocal<std::array<u8, 8>> texName;

    initSafeString(texName.ptr()->data(), 0x1034bf64u);
    writeU32(handleFlags.ptr()->data(), 0x08000000u);
    callVoid(0x039bd64cu, elem, readU32(argPair + 4u), texName.ptr()->data(), 0u,
             handleFlags.ptr()->data(), 0u, 5u, 1u, 0u, 0xffffu);

    initSafeString(texName.ptr()->data(), 0x1034bf84u);
    writeU32(handleFlags.ptr()->data(), 0x08000000u);
    callVoid(0x039bd64cu, elem, readU32(argPair + 4u), texName.ptr()->data(), 1u,
             handleFlags.ptr()->data(), 0u, 5u, 1u, 0u, 0xffffu);
}

void buildAndSubmitTagMismatchLog_0313deac(u8* self, u8* argA, u8* outTarget) {
    callVoid(0x0313dea8u, argA, outTarget, self + 0x10u, 1u);
    callVoid(0x0313dea8u, argA, outTarget, self + 0x20u, 0u);

    if (callS32(0x0313dde0u, self, 0xeu) != 0 && callS32(0x0313dc30u, self + 0x20u, 0x13u) == 0) {
        botw::GuestLocal<std::array<u8, 140>> fixedStr;
        u8* str = fixedStr.ptr()->data();
        writePtr(str + 0x00u, str + 0x0cu);
        writeU32(str + 0x04u, 0x10263950u);
        writeU32(str + 0x08u, 0x80u);
        callVoid(0x030b0fbcu, str);
        writeU8(str + 0x0cu, readGuestU8(0x10263a00u));
        writeU32(str + 0x04u, 0x10285400u);

        const u32 tag1 = callU32(0x0313cdd0u, 0xeu);
        const u32 tag2 = callU32(0x0313cdd0u, 0x13u);
        callVoid(0x030b0e10u, str, 0x10285914u, tag1, tag2);
        callVoid(0x033a2cbcu, outTarget, str, 0u);
    }
}

u8* appendDrawCommandEntry_0370b7b8(u8* self, u8* cmdArg) {
    if (readS32(self + 0x04u) <= readS32(self + 0x0cu)) {
        return nullptr;
    }

    botw::GuestLocal<std::array<u8, 12>> tmpCtx;
    callVoid(0x03a4db98u, self + 0x10u, 0x2800u, cmdArg, 0x20u, 0u);
    callVoid(0x03a4d844u, tmpCtx.ptr()->data(), self + 0x10u, 0u);

    u8* slot = readPtr(self + 0x08u);
    const u32 idx = readU32(self + 0x0cu);
    if (idx < readU32(self + 0x04u)) {
        slot += idx * 0x20u;
    }

    writeU8(self + 0x39u, 4u);
    callVoid(0x03a4d510u, self + 0x2cu, slot);
    callVoid(0x03a4d844u, tmpCtx.ptr()->data(), self + 0x10u, 0u);

    const u8 res = static_cast<u8>(
        callU32(0x03a7496cu, slot, tmpCtx.ptr()->data(), readU32(self + 0x14u), 1u));
    writeU8(self, res);
    return self + 0x2cu;
}

u32 lookupAndClearResourceEntry_033052d0(u8* self, u8* key) {
    if (key == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12>> holder;
    u8* h = holder.ptr()->data();
    writeU8(h + 0x00u, 0u);
    writeU32(h + 0x04u, 0u);
    callVoid(0x031f9dc0u, h, key);
    writeU8(h + 0x08u, 0u);

    const u32 found = callU32(0x0378da58u, self + 0x08u, key);
    if (callS32(0x03305188u, self, h, found) == 0) {
        callVoid(0x031f9d70u, h, 2u);
        return 0u;
    }

    callVoid(0x0378dce8u, self + 0x08u, key, 0u);
    callVoid(0x031f9d70u, h, 2u);
    return 1u;
}

bool checkElapsedTimerFlag_034f5bb4(u8* self, s32 timeoutMs) {
    if (((readU8(self + 1u) >> 2) & 1u) == 0u) {
        return false;
    }

    const u64 elapsedTicks = callU64(0x040050a8u) - readU64(self + 0x70u);
    const u64 freq = readGuestU64(0x1054ab18u);
    const s64 elapsedConverted = static_cast<s64>(callU64(0x04211df0u, elapsedTicks, freq));
    if (elapsedConverted >= static_cast<s64>(timeoutMs)) {
        writeU64(self + 0x70u, callU64(0x040050a8u));
        writeU8(self + 1u, readU8(self + 1u) & 0xfbu);
        callVoid(0x037fbff0u);
        return true;
    }
    return false;
}

u32 loadMeshSubResource_036db670(u8* self, u8* req) {
    u8* lock = self + 0x50u;
    callVoid(0x030bb668u, lock);
    if (callS32(0x03929c98u, req + 0x28u, self + 0x4238u, readU32(req + 0x1cu),
                readU16(self + 0x428cu)) == 0) {
        callVoid(0x030bb69cu, lock);
        return 8u;
    }

    u8* res = callPtr(0x036d7990u, self, self + 0x198u, readU32(req + 0x18u), readU32(req + 0x1cu),
                      req + 0x20u);
    if (res == nullptr) {
        callVoid(0x030bb69cu, lock);
        return 3u;
    }

    callVoid(0x036d5908u, self, res);
    callVoid(0x030bb69cu, lock);
    return 1u;
}

u32 queryByamlKeyValue_038adfcc(u8* argA, u8* argB, u8* outVal) {
    botw::GuestLocal<std::array<u8, 4>> optA;
    botw::GuestLocal<std::array<u8, 4>> optB;
    botw::GuestLocal<std::array<u8, 4>> optC;
    botw::GuestLocal<std::array<u8, 152>> ctx;

    writeU32(optA.ptr()->data(), 15u);
    callVoid(0x034cc1f8u, ctx.ptr()->data(), 0u, optA.ptr()->data());
    writeU32(optB.ptr()->data(), 8u);
    callVoid(0x034c9b4cu, ctx.ptr()->data(), optB.ptr()->data());
    writeU32(optC.ptr()->data(), 11u);
    callVoid(0x034c9d94u, ctx.ptr()->data(), optC.ptr()->data());
    callVoid(0x034c9e1cu, ctx.ptr()->data(), argA, argB);

    if (callS32(0x034cc2ccu, ctx.ptr()->data(), 0u) == 0) {
        callVoid(0x034cc278u, ctx.ptr()->data(), 2u);
        return 0u;
    }

    callVoid(0x034c9f68u, ctx.ptr()->data(), outVal);
    callVoid(0x034cc278u, ctx.ptr()->data(), 2u);
    return 1u;
}

void spliceAndResetTaskNode_03276494(u8* self, u8* node) {
    botw::GuestLocal<std::array<u8, 28>> saved;
    u8* s = saved.ptr()->data();

    writeU8(s + 0x19u, readU8(node + 0x19u));
    writeU32(s + 0x14u, readU32(node + 0x14u));
    writeU32(s + 0x0cu, readU32(node + 0x0cu));
    writeU32(s + 0x10u, readU32(node + 0x10u));
    writeU32(s + 0x08u, readU32(node + 0x08u));
    writeU8(s + 0x18u, readU8(node + 0x18u));

    u8* oldNext = readPtr(node + 0x00u);
    writePtr(s + 0x04u, s);
    writePtr(s + 0x00u, s);
    writePtr(node + 0x00u, s);
    writePtr(oldNext + 0x04u, s);
    writePtr(readPtr(s + 0x00u) + 0x04u, node);

    u8* oldPrev = readPtr(node + 0x04u);
    u8* curNext = readPtr(node + 0x00u);
    writePtr(s + 0x00u, oldNext);
    u8* prevNext = readPtr(oldPrev + 0x00u);
    writePtr(curNext + 0x04u, oldPrev);
    writePtr(oldPrev + 0x00u, readPtr(node + 0x00u));
    writePtr(prevNext + 0x04u, node);
    writePtr(node + 0x00u, prevNext);

    writeU32(node + 0x14u, 0u);
    writeU8(node + 0x19u, 1u);
    writeU32(node + 0x08u, 0u);
    writeU32(node + 0x10u, 0xffffffffu);
    writeU8(node + 0x18u, 0u);
    writeU32(node + 0x0cu, 0xffffffffu);

    callVoid(0x03274cf8u, readPtr(readPtr(self + 0x14u)), self, s);

    u8* sPrev = readPtr(s + 0x04u);
    u8* sNext = readPtr(s + 0x00u);
    u8* sPrevNext = readPtr(sPrev + 0x00u);
    writePtr(sNext + 0x04u, sPrev);
    writePtr(sPrev + 0x00u, readPtr(s + 0x00u));
    writePtr(sPrevNext + 0x04u, s);
}

void initPhysicsDebugData_0335daa4() {
    writeGuestU32(0x1054f50cu, readGuestU32(0x102b4f20u));
    writeGuestU32(0x1054f514u, 0x008004efu);
    writeGuestU32(0x1054f508u, 0u);
    writeGuestU32(0x1054f510u, readGuestU32(0x102b4f24u));
    writeGuestU64(0x1054f4f8u, callU64(0x040050a8u));

    const u32 valA = readGuestU32(0x102b4f28u);
    writeGuestU32(0x1054f500u, 0u);
    writeGuestU32(0x1054f504u, 0u);
    const u32 valB = readGuestU32(0x102b4c70u);

    for (u32 i = 0u; i < 7u; ++i) {
        const u32 base = 0x1046db78u + i * 0x24u;
        writeGuestU32(base + 0x00u, valA);
        writeGuestU32(base + 0x04u, valB);
        writeGuestU32(base + 0x08u, valA);
    }
}

void initNavMeshDebugData_03538c00() {
    writeGuestU32(0x1055607cu, readGuestU32(0x102dac30u));
    writeGuestU32(0x10556080u, readGuestU32(0x102dac34u));
    writeGuestU32(0x10556084u, 0x008004efu);
    writeGuestU32(0x10556078u, 0u);
    writeGuestU64(0x10556068u, callU64(0x040050a8u));
    writeGuestU32(0x10556074u, 0u);
    writeGuestU32(0x10556070u, 0u);
    writeGuestU32(0x10556088u, readGuestU32(0x102dac38u));
    writeGuestU32(0x1055605cu, 0x10263910u);
    writeGuestU32(0x10556060u, 0x102dac54u);
    writeGuestU32(0x10556064u, 0x10263910u);
    writeGuestU32(0x10556054u, 0x10263910u);
    writeGuestU32(0x10556058u, 0x102dac40u);
    writeGuestU32(0x1055608cu, readGuestU32(0x102dac3cu));
    writeGuestU32(0x10556050u, 0x102dac48u);
}

u8* createTaskSlotTypeB_03629cc8(u8* self, u8* cfgData, u8* parent) {
    self = initTaskSlotBase(self, parent, 0x44u, 0x102fd9fcu, 1u);
    if (self == nullptr) {
        return nullptr;
    }

    for (u32 i = 0u; i < 5u; ++i) {
        writeU32(self + 0x30u + i * 4u, readU32(cfgData + i * 4u));
    }

    botw::GuestLocal<std::array<u8, 40>> taskNameBuf;
    callVoid(0x03192504u, taskNameBuf.ptr()->data());
    finishTaskSlotName(self, taskNameBuf.ptr()->data(), 0x102fd558u);
    return self;
}

void getBodyCenterOrFallback_03798e80(u8* self, u8* body, u8* outVec3) {
    if (body == nullptr) {
        writeU32(self + 0x324u, readU32(self + 0x224u));
        writeU32(self + 0x320u, readU32(self + 0x214u));
        writeU32(self + 0x31cu, readU32(self + 0x204u));
        return;
    }

    botw::GuestLocal<std::array<u8, 24>> aabb;
    u8* box = aabb.ptr()->data();
    writeU32(box + 0x00u, readGuestU32(0x10549dd0u));
    writeU32(box + 0x04u, readGuestU32(0x10549dd4u));
    writeU32(box + 0x08u, readGuestU32(0x10549dd8u));
    writeU32(box + 0x0cu, readGuestU32(0x10549e00u));
    writeU32(box + 0x10u, readGuestU32(0x10549e04u));
    writeU32(box + 0x14u, readGuestU32(0x10549e08u));
    callVoid(0x0348c6c4u, body, box);

    const f32 half = readGuestF32(0x1031a828u);
    writeF32(outVec3 + 0x00u, (readF32(box + 0x00u) + readF32(box + 0x0cu)) * half);
    writeF32(outVec3 + 0x04u, (readF32(box + 0x04u) + readF32(box + 0x10u)) * half);
    writeF32(outVec3 + 0x08u, (readF32(box + 0x08u) + readF32(box + 0x14u)) * half);
}

void saveSystemSlot_037f5acc(u8* self, const u8* slotInfo) {
    writeU32(self + 0x0cu, 7u);

    botw::GuestLocal<std::array<u8, 40>> reqBuf;
    u8* req = reqBuf.ptr()->data();
    u8* sysMgr = readGuestPtr(0x1047c3c8u);
    writeU8(req + 0x00u, readU8(slotInfo + 1u));
    writeU8(req + 0x01u, 0u);
    writeU8(req + 0x02u, readU8(slotInfo + 0u));
    writeU32(req + 0x04u, readU32(sysMgr + 0xe8u));
    writeU32(req + 0x08u, 0u);
    writePtr(req + 0x0cu, sysMgr + 0x1ccu);
    writePtr(req + 0x10u, self);
    writeU32(req + 0x14u, 0u);
    writePtr(req + 0x18u, sysMgr + 0x1d4u);
    initSafeString(req + 0x1cu, 0x10263a00u);
    writeU32(req + 0x24u, 0x1031ff88u);

    callVoid(0x030b0cb8u, req + 0x1cu, self + 0x284u);
    callVoid(0x037d8690u, self + 0x8cu, req);

    botw::GuestLocal<std::array<u8, 8>> pathStr;
    initSafeString(pathStr.ptr()->data(), readU32(self + 0x284u));
    if (callS32(0x037fbd00u, pathStr.ptr()->data()) != 0) {
        callVoid(0x037fbff0u);
    }
}

u32 readConfigEntryParams_0314d6d0(u8* entry, u8* reader) {
    callVoid(0x034213a8u, reader, entry);
    callVoid(0x0342150cu, reader, entry + 0x0cu);

    botw::GuestLocal<std::array<u8, 8>> key;
    initSafeString(key.ptr()->data(), 0x10286948u);
    const u32 ok1 = callU32(0x03421128u, reader, entry + 0x18u, key.ptr()->data());
    initSafeString(key.ptr()->data(), 0x10286954u);
    const u32 ok2 = callU32(0x03420d1cu, reader, entry + 0x3cu, key.ptr()->data());
    initSafeString(key.ptr()->data(), 0x10286964u);
    const u32 ok3 = callU32(0x03420d1cu, reader, entry + 0x40u, key.ptr()->data());
    callVoid(0x03421254u, reader, entry + 0x24u);
    return ok1 & ok2 & ok3;
}

bool computePointDistanceThreshold_035d6e64(u8* self, u8* outDist) {
    botw::GuestLocal<std::array<u8, 12>> vecA;
    botw::GuestLocal<std::array<u8, 12>> vecB;

    const u32 z0 = readGuestU32(0x10549dd0u);
    const u32 z1 = readGuestU32(0x10549dd4u);
    const u32 z2 = readGuestU32(0x10549dd8u);

    u8* a = vecA.ptr()->data();
    u8* b = vecB.ptr()->data();
    writeU32(b + 0x00u, z0);
    writeU32(b + 0x04u, z1);
    writeU32(b + 0x08u, z2);
    writeU32(a + 0x00u, z0);
    writeU32(a + 0x04u, z1);
    writeU32(a + 0x08u, z2);

    if (callS32(0x030e1e64u, self, a, b) == 0) {
        return false;
    }

    const f32 az0 = std::fabs(readF32(a + 0x08u));
    const f32 az1 = std::fabs(readF32(b + 0x08u));
    const f32 maxZ = ((az1 - az0) >= 0.0f) ? az1 : az0;

    const f32 ay0 = std::fabs(readF32(a + 0x04u));
    const f32 ay1 = std::fabs(readF32(b + 0x04u));
    const f32 maxY = ((ay1 - ay0) >= 0.0f) ? ay1 : ay0;

    const f32 maxYZ = ((maxZ - maxY) >= 0.0f) ? maxZ : maxY;
    const f32 clamped = ((-maxYZ) >= 0.0f) ? readGuestF32(0x102edb2cu) : maxYZ;
    writeF32(outDist, clamped);
    return clamped != readGuestF32(0x102ed45cu);
}

u32 addDefaultEntryIfAbsent_0315744c(u8* table, u8* optObj) {
    botw::GuestLocal<std::array<u8, 8>> keyName;
    initSafeString(keyName.ptr()->data(), 0x102876a0u);
    const u32 idx = callU32(0x037b81a4u, table, keyName.ptr()->data());
    if (idx != 0xffffu) {
        botw::GuestLocal<std::array<u8, 1668>> tmpArray;
        callVoid(0x0420cbd8u, tmpArray.ptr()->data(), 0x20u, 0x34u, 0x0315856cu);
        writeU32(tmpArray.ptr()->data() + 1664u, 0u);
        u8* target = (optObj != nullptr) ? (optObj + 0x40u) : tmpArray.ptr()->data();

        botw::GuestLocal<std::array<u8, 8>> defaultVal;
        initSafeString(defaultVal.ptr()->data(), 0x102876acu);
        callVoid(0x030ec860u, target, 0u, defaultVal.ptr()->data(), 0xffffffffu);
        callVoid(0x037b7e9cu, table, idx, target);
        callVoid(0x0420cd64u, tmpArray.ptr()->data(), 0x20u, 0x34u, 0x03158608u, 0u, 0u);
    }
    return 1u;
}

u8* updateInterpolatedTransform_03362c04(u8* self) {
    botw::GuestLocal<std::array<u8, 12>> rotAngles;
    const u32 zeroF = readGuestU32(0x102b4f40u);
    writeU32(rotAngles.ptr()->data() + 0x00u, zeroF);
    writeU32(rotAngles.ptr()->data() + 0x04u, readU32(self + 0x6cu));
    writeU32(rotAngles.ptr()->data() + 0x08u, zeroF);

    botw::GuestLocal<std::array<u8, 52>> rotMtx;
    callVoid(0x020225b4u, rotMtx.ptr()->data(), rotAngles.ptr()->data());

    botw::GuestLocal<std::array<u8, 48>> tmpMtxA;
    botw::GuestLocal<std::array<u8, 48>> tmpMtxB;
    callVoid(0x03488a30u, readPtr(self + 0x08u), tmpMtxA.ptr()->data());
    callVoid(0x03488a84u, tmpMtxB.ptr()->data(), readPtr(self + 0x08u));
    callVoid(0x03c6fe90u, tmpMtxB.ptr()->data(), rotMtx.ptr()->data(), tmpMtxA.ptr()->data());

    if (readF32(self + 0xa0u) < readGuestF32(0x102b4f48u)) {
        callVoid(0x037924b4u, self + 0xa0u);
        callVoid(0x02054accu, readF32(self + 0xa0u), self + 0x18u, self + 0x70u,
                 tmpMtxA.ptr()->data());
        writeU32(self + 0x44u, readU32(tmpMtxA.ptr()->data() + 0x2cu));
        writeU32(self + 0x24u, readU32(tmpMtxA.ptr()->data() + 0x0cu));
        writeU32(self + 0x34u, readU32(tmpMtxA.ptr()->data() + 0x1cu));
    } else {
        callVoid(0x03c6fe5cu, tmpMtxA.ptr()->data(), self + 0x18u);
    }
    return self + 0x18u;
}

void initSoundSystemDebug_034f34f8() {
    initDebugTrackerStatic(0x10555680u, 0x102d0208u, 0x102cff5cu, 0x102d0164u, 0x102d00f4u,
                           0x038e6df8u, 0x1046ff94u);
}

void initAudioResourceDebug_034fc864() {
    initDebugTrackerStatic(0x105557dcu, 0x102d0cd4u, 0x102d0b9cu, 0x102d0c84u, 0x102d0c14u,
                           0x037e591cu, 0x1046ffb4u);
}

u32 initLightMapParamNodes_035d6698(u8* self) {
    botw::GuestLocal<std::array<u8, 8>> keyStr;
    botw::GuestLocal<std::array<u8, 8>> labelStr;
    botw::GuestLocal<std::array<u8, 8>> typeStr;

    initSafeString(keyStr.ptr()->data(), readGuestU32(0x1047ae78u));
    initSafeString(labelStr.ptr()->data(), 0x102edaa4u);
    initSafeString(typeStr.ptr()->data(), 0x102edaacu);
    callVoid(0x03acfdfcu, self + 0x4cu, keyStr.ptr()->data(), labelStr.ptr()->data(),
             typeStr.ptr()->data(), self + 0x08u);

    writeU32(self + 0x58u, readGuestU32(0x102ed45cu));
    initSafeString(typeStr.ptr()->data(), 0x102edaa0u);
    initSafeString(labelStr.ptr()->data(), 0x102edabcu);
    initSafeString(keyStr.ptr()->data(), readGuestU32(0x1047ae74u));
    callVoid(0x03acfdfcu, self + 0x5cu, keyStr.ptr()->data(), labelStr.ptr()->data(),
             typeStr.ptr()->data(), self + 0x08u);

    writeU8(self + 0x68u, 0u);
    return 1u;
}

u8* createTaskSlotTypeA_03629be8(u8* self, u8* cfgData, u8* parent) {
    self = initTaskSlotBase(self, parent, 0x3cu, 0x102fd8c4u, 1u);
    if (self == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x30u, readU32(cfgData + 0x00u));
    writeU32(self + 0x34u, readU32(cfgData + 0x04u));
    writeU32(self + 0x38u, readU32(cfgData + 0x08u));

    botw::GuestLocal<std::array<u8, 40>> taskNameBuf;
    callVoid(0x03192504u, taskNameBuf.ptr()->data());
    writeU32(taskNameBuf.ptr()->data() + 0x08u, readU32(cfgData + 0x00u));
    finishTaskSlotName(self, taskNameBuf.ptr()->data(), 0x102fd54cu);
    return self;
}

u8* initGpuDrawWork_036de11c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x400u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x08u, 0u);
    callVoid(0x04211384u, self + 0x10u, 0x10u);

    writeU32(self + 0x24u, 0u);
    writeU32(self + 0x20u, 0u);
    const u32 defaultMask = readGuestU32(0x10305a04u);
    writeU32(self + 0x2cu, readU32(self + 0x2cu) & 0x07ffffffu);
    writeU32(self + 0x28u, defaultMask);
    writeU32(self + 0x34u, 0u);
    writeU32(self + 0x38u, 0u);
    writeU32(self + 0x30u, 0xffffffffu);

    callVoid(0x04211384u, self + 0x3cu, 0x14u);
    callVoid(0x04211384u, self + 0x50u, 0x14u);

    writeU32(self + 0x3cu, 0u);
    writeU32(self + 0x68u, 0u);
    writeU32(self + 0x64u, 0u);
    writeU32(self + 0x4cu, 0u);
    writeU32(self + 0x5cu, 0u);
    writeU32(self + 0x40u, 0u);
    writeU32(self + 0x54u, 0u);
    writeU32(self + 0x44u, 0u);
    writeU32(self + 0x58u, 0u);
    writeU32(self + 0x60u, 0u);
    writeU32(self + 0x50u, 0u);
    writeU32(self + 0x48u, 0u);
    return self;
}

void emitSubBodyShape_03799b88(u8* actor, u8* collector) {
    u8* phys = callPtr(0x037966a8u, actor);
    if (phys == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 48>> matA;
    botw::GuestLocal<std::array<u8, 12>> posIn;
    botw::GuestLocal<std::array<u8, 12>> posArg;
    botw::GuestLocal<std::array<u8, 12>> rotIn;
    botw::GuestLocal<std::array<u8, 12>> rotArg;
    botw::GuestLocal<std::array<u8, 12>> scaleArg;

    callVoid(0x0344e6a0u, phys, matA.ptr()->data());
    callVoid(0x0344c0b8u, phys, posIn.ptr()->data());
    writeU32(posArg.ptr()->data() + 0x00u, readU32(posIn.ptr()->data() + 0x00u));
    writeU32(posArg.ptr()->data() + 0x04u, readU32(posIn.ptr()->data() + 0x04u));
    writeU32(posArg.ptr()->data() + 0x08u, readU32(posIn.ptr()->data() + 0x08u));

    callVoid(0x0344a890u, phys, rotIn.ptr()->data());
    writeU32(scaleArg.ptr()->data() + 0x00u, readU32(matA.ptr()->data() + 0x08u));
    writeU32(rotArg.ptr()->data() + 0x00u, readU32(rotIn.ptr()->data() + 0x00u));
    writeU32(scaleArg.ptr()->data() + 0x04u, readU32(matA.ptr()->data() + 0x18u));
    writeU32(rotArg.ptr()->data() + 0x04u, readU32(rotIn.ptr()->data() + 0x04u));
    writeU32(scaleArg.ptr()->data() + 0x08u, readU32(matA.ptr()->data() + 0x28u));
    writeU32(rotArg.ptr()->data() + 0x08u, readU32(rotIn.ptr()->data() + 0x08u));

    callVoid(0x03467a54u, collector, posArg.ptr()->data(), phys + 0x34u, rotArg.ptr()->data(),
             scaleArg.ptr()->data());
}

void initResidentResourceMgr_037c0f9c(u8* self, s32 skipRegister) {
    u8* heap = readPtr(readGuestPtr(0x1046ff74u) + 0x28u);
    u8* mem = callPtr(0x0308e5a0u, 0xa4u, heap, 4u);
    u8* mgr = (mem != nullptr) ? callPtr(0x037cbe2cu, mem) : nullptr;
    writePtr(self + 0x634u, mgr);

    botw::GuestLocal<std::array<u8, 28>> initCfg;
    u8* cfg = initCfg.ptr()->data();
    writePtr(cfg + 0x00u, heap);
    writeU32(cfg + 0x04u, readGuestU32(0x1031c26cu));
    writeU32(cfg + 0x08u, readGuestU32(0x1031c270u));
    writeU32(cfg + 0x0cu, readGuestU32(0x1031c274u));
    writeU32(cfg + 0x10u, readGuestU32(0x1031c278u));
    writeU32(cfg + 0x14u, readGuestU32(0x1031c27cu));
    writeU32(cfg + 0x18u, 370000u);

    callVoid(0x037cbfe8u, mgr, cfg);
    if (skipRegister == 0) {
        callVoid(0x031480b0u, readPtr(self + 0x11cu), readPtr(self + 0x634u));
    }
}

void applyContactReactionState_03345410(u8* self, u8* hitInfo, s32 skipTargetResolve) {
    if (skipTargetResolve == 0) {
        const u32 target = callU32(0x03357bc8u, readPtr(hitInfo + 0x08u));
        callVoid(0x0334511cu, self, hitInfo, hitInfo + 0x70u, target);
    }

    u8* owner = readPtr(self);
    u8* hitTarget = readPtr(hitInfo + 0x08u);
    if (((readU32(hitTarget + 0x34u) >> 26) & 1u) == 0u) {
        callVoid(0x03713060u, readGuestF32(0x102b402cu), readPtr(owner + 0x394u), 0x11u, 0u);
    } else {
        callVoid(0x03713060u, readGuestF32(0x102b3fd8u), readPtr(owner + 0x394u), 0x11u, 0u);
    }

    u8* stateObj = readPtr(readPtr(self) + 0x330u);
    writeU8(stateObj + 0x7cu, readU8(stateObj + 0x7cu) | 1u);
    callVoid(0x03c6fe5cu, hitInfo + 0x70u, stateObj + 0x34u);
}

void allocEffectParticleHeaps_0338cd38(u8* self, u8* parentHeap, u8* dbgFlag) {
    botw::GuestLocal<std::array<u8, 8>> heapName;

    initSafeString(heapName.ptr()->data(), 0x102b7facu);
    writePtr(self + 0x28u, callPtr(0x03625220u, 0x01600000u, heapName.ptr()->data(), parentHeap,
                                   dbgFlag, 4u, 1u, 0u));

    initSafeString(heapName.ptr()->data(), 0x102b7fc0u);
    writePtr(self + 0x2cu, callPtr(0x03625220u, 0x00300000u, heapName.ptr()->data(), parentHeap,
                                   dbgFlag, 4u, 1u, 0u));

    u8* heapA = readPtr(self + 0x28u);
    writeU16(heapA + 0x90u, readU16(heapA + 0x90u) | 1u);
    u8* heapB = readPtr(self + 0x2cu);
    writeU16(heapB + 0x90u, readU16(heapB + 0x90u) | 1u);
    writePtr(self + 0x30u, dbgFlag);
}

void initNavMeshSystemStatic_03469a74() {
    writeGuestU8(0x10554ee4u, 0u);
    writeGuestU8(0x10554ee5u, 0xfeu);
    writeGuestU32(0x10554f00u, 0u);
    callVoid(0x03e9776cu, guestPtr(0x10554ee8u));
    writeGuestU32(0x10554ee8u, 0x102c9014u);
    callVoid(0x0420ce6cu, guestPtr(0x1046fe44u));
    writeGuestU8(0x10554f0cu, 1u);
    writeGuestU32(0x10554f08u, 0xffff0001u);
    writeGuestU32(0x10554f04u, 0x102c908cu);
    writeGuestU32(0x10554f14u, 0xffff0001u);
    writeGuestU8(0x10554f18u, 1u);
    writeGuestU32(0x10554f10u, 0x102c904cu);
    writeGuestU32(0x10554efcu, 0xffff0001u);
    writeGuestU32(0x10554ef4u, 0xffff0001u);
    writeGuestU32(0x10554ef8u, 0x102c911cu);
    writeGuestU32(0x10554ef0u, 0x102c90d4u);
}

void drawEffectDebugMarker_037169c0(u8* self, u8* ctx, u8* mtx, const u8* colorPtr) {
    if (((readU16(self + 0x28u) >> 1) & 1u) == 0u) {
        return;
    }
    if (readF32(self + 0x08u) < readGuestF32(0x1030b188u)) {
        return;
    }

    botw::GuestLocal<std::array<u8, 52>> drawArg;
    u8* arg = drawArg.ptr()->data();
    const f32 scale = callF32(0x0385ed60u, readPtr(self));
    writeF32(arg + 0x00u, scale);

    const u32 fillVal = readGuestU32(0x1030afecu);
    writeU32(arg + 0x04u, readGuestU32(0x1030afe8u));
    for (u32 i = 0u; i < 7u; ++i) {
        writeU32(arg + 0x08u + i * 4u, fillVal);
    }
    writeU32(arg + 0x24u, readU32(colorPtr));
    writePtr(arg + 0x28u, self);
    writeU32(arg + 0x2cu, readGuestU32(0x1030b0fcu));
    writeU8(arg + 0x30u, 0u);
    callVoid(0x037153e8u, self, ctx, mtx, arg, 0x0u, scale);
}

u8* createTaskSlotTypeC_03911b88(u8* self, u8* objArg, u8* parent) {
    self = initTaskSlotBase(self, parent, 0x40u, 0x10339018u, 0u);
    if (self == nullptr) {
        return nullptr;
    }

    writePtr(self + 0x2cu, objArg);
    writeU32(self + 0x3cu, 0u);
    writeU32(self + 0x34u, 0xffffffffu);
    writeU32(self + 0x38u, 0u);
    writeU32(self + 0x30u, 0u);

    botw::GuestLocal<std::array<u8, 40>> taskNameBuf;
    callVoid(0x03192504u, taskNameBuf.ptr()->data());
    finishTaskSlotName(self, taskNameBuf.ptr()->data(), 0x10338ec4u);
    return self;
}

void clearEmitterSlots_0397f344(u8* self) {
    for (u32 i = 0; i < 16; ++i)
        writeU32(self + 0x28u + i * 4u, 0xffffffffu);
}

void clearEmitterTables_0397f384(u8* self) {
    u8* const indices = self + 0x148u;
    u8* const values = self + 0x4148u;
    for (u32 i = 0; i < 16 * 256; ++i) {
        writeU32(indices + i * 4u, 0xffffffffu);
        writeU32(values + i * 4u, 0u);
    }
}

void prepareParticleEmitterStream_0397f428(u8* self) {
    u8* cfg = readPtr(self + 0x08u);
    const u32 count = readU32(cfg + 0x1d0u);
    writeU32(self + 0x0cu, count);

    const u64 pair = callU64(0x0397f008u, count, readU32(self + 0x20u));
    const u32 hi = static_cast<u32>(pair >> 32);
    const u32 lo = static_cast<u32>(pair);

    const f32 scaled = static_cast<f32>(u32ToF64Sub(hi, 0x10349180u)) * readGuestF32(0x10349190u);
    s32 iVal = static_cast<s32>(scaled);
    const f32 roundBack = static_cast<f32>(s32ToF64Sub(static_cast<u32>(iVal), 0x10349170u));
    if (roundBack != scaled && scaled < readGuestF32(0x10349168u)) {
        iVal -= 1;
    }

    writeU32(self + 0x134u, static_cast<u32>(iVal + 1));
    callVoid(0x0397f068u, self, lo, readU32(self + 0x04u));
    clearEmitterSlots_0397f344(self);
    clearEmitterTables_0397f384(self);
    writeU8(self + 0x10u, 1u);
}

void setScaledModelMatrix_039971ac(u8* self, const u8* mtx, const u8* scale) {
    botw::GuestLocal<std::array<u8, 48>> scaledMtx;
    u8* dst = scaledMtx.ptr()->data();

    const f32 sx = readF32(scale + 0x00u);
    const f32 sy = readF32(scale + 0x04u);
    const f32 sz = readF32(scale + 0x08u);

    writeF32(dst + 0x00u, readF32(mtx + 0x00u) * sx);
    writeF32(dst + 0x04u, readF32(mtx + 0x04u) * sy);
    writeF32(dst + 0x08u, readF32(mtx + 0x08u) * sz);
    writeF32(dst + 0x0cu, readF32(mtx + 0x0cu));

    writeF32(dst + 0x10u, readF32(mtx + 0x10u) * sx);
    writeF32(dst + 0x14u, readF32(mtx + 0x14u) * sy);
    writeF32(dst + 0x18u, readF32(mtx + 0x18u) * sz);
    writeF32(dst + 0x1cu, readF32(mtx + 0x1cu));

    writeF32(dst + 0x20u, readF32(mtx + 0x20u) * sx);
    writeF32(dst + 0x24u, readF32(mtx + 0x24u) * sy);
    writeF32(dst + 0x28u, readF32(mtx + 0x28u) * sz);
    writeF32(dst + 0x2cu, readF32(mtx + 0x2cu));

    writeU8(self + 0xc4u, readU8(self + 0xc4u) & 0xbfu);
    callVoid(0x03bf84f4u, self + 0x84u, dst);
    writeU8(self + 0xc4u, readU8(self + 0xc4u) | 0x22u);
}

void formatActorDebugInfo_031401f8(const u8* info, u8* outStr) {
    callVoid(0x030b0e10u, outStr, 0x10285a80u, readU32(info + 0x34u), readU16(info + 0x18u));
    callVoid(0x030b0f34u, outStr, 0x10285b3cu, readU32(info + 0x04u), readU32(info + 0x00u),
             readU32(info + 0x08u), readU32(info + 0x0cu));
    callVoid(0x030b0f34u, outStr, 0x10285ad8u, readU32(info + 0x10u), readU32(info + 0x14u));
    callVoid(0x030b0f34u, outStr, 0x10285b08u, readU8(info + 0x1au), readU8(info + 0x1bu));
    callVoid(0x030b0f34u, outStr, 0x10285aa8u, readU32(readGuestPtr(0x1046e118u) + 0x10u),
             readU32(info + 0x20u), readU32(info + 0x24u), readU32(info + 0x28u));
}

u32 initLightMapActorBinding_0362d1c4(u8* self, u8* unusedArg, u8* actorInfo) {
    (void)unusedArg;
    writeU8(self + 0x40u, 1u);
    u8* sub = readPtr(self + 0x04u);
    if (sub != nullptr) {
        writeU32(sub + 0x2cu, readU32(self + 0x34u));
        u8* sub2 = readPtr(self + 0x04u);
        writeU32(sub2 + 0x0cu, readGuestU32(0x10549de8u));
        writeU32(sub2 + 0x10u, readGuestU32(0x10549decu));
        writeU32(sub2 + 0x14u, readGuestU32(0x10549df0u));
    }

    callVoid(0x0329e0c4u, self, readU32(self + 0x30u), 1u);
    writeU8(self + 0x41u, 1u);

    botw::GuestLocal<std::array<u8, 8>> keyStr;
    initSafeString(keyStr.ptr()->data(), 0x102fd664u);
    u8* found = callPtr(0x03be1e94u, keyStr.ptr()->data(), actorInfo);
    writePtr(self + 0x54u, found);
    if (found != nullptr) {
        writeU8(found + 0x68u, readU8(found + 0x68u) & 0xfeu);
        u8* cur = readPtr(self + 0x54u);
        writeU8(cur + 0x68u, readU8(cur + 0x68u) & 0xfdu);
    }
    return 1u;
}

void loadPhysMaterialTables_038dcb00(u8* self, u8* heap, u8* archive) {
    u8* memA = callPtr(0x0308e5a0u, 0x30u, heap, 4u);
    u8* handleA = (memA != nullptr) ? callPtr(0x037e5ec0u, memA) : nullptr;
    writePtr(self + 0x8d68u, handleA);

    botw::GuestLocal<std::array<u8, 4>> resPtrA;
    writePtr(resPtrA.ptr()->data(), callPtr(0x038dc908u, self));
    callVoid(0x034c6e08u, archive, heap, resPtrA.ptr()->data());

    u8* memB = callPtr(0x0308e5a0u, 0x30u, heap, 4u);
    u8* handleB = (memB != nullptr) ? callPtr(0x037e5ec0u, memB) : nullptr;
    writePtr(self + 0x8d6cu, handleB);

    botw::GuestLocal<std::array<u8, 4>> resPtrB;
    writePtr(resPtrB.ptr()->data(), callPtr(0x038dca04u, self));
    callVoid(0x034c6ff4u, archive, heap, resPtrB.ptr()->data());
}

bool allocActorPackHeap_031cad88(u8* self, u8* parentHeap, u8* param) {
    botw::GuestLocal<std::array<u8, 8>> heapName;
    initSafeString(heapName.ptr()->data(), 0x102911b8u);

    const u32 customSize = callU32(0x037d36acu);
    u8* heap = nullptr;
    if (customSize == 0u) {
        heap = callPtr(0x03624facu, parentHeap, heapName.ptr()->data(), param,
                       readU32(readGuestPtr(0x1046cd00u) + 0x98u), 4u, 1u, 1u);
    } else {
        const u32 sizeArg = callU32(0x037d36acu);
        heap = callPtr(0x03624facu, parentHeap, heapName.ptr()->data(), param, sizeArg, 4u, 1u, 1u);
    }
    writePtr(self + 0x17504u, heap);
    return heap != nullptr;
}

} // namespace ksys

BOTW_EXPORT(0x0397f344, &ksys::clearEmitterSlots_0397f344);
BOTW_EXPORT(0x0397f384, &ksys::clearEmitterTables_0397f384);
BOTW_EXPORT(0x0313ae60, &ksys::checkObjectInViewBounds_0313ae60);
BOTW_EXPORT(0x035f8a20, &ksys::allocAndRegisterResourceEntry_035f8a20);
BOTW_EXPORT(0x03926824, &ksys::buildTerrainQuadGrid_03926824);
BOTW_EXPORT(0x0317ade0, &ksys::initAreaDataMgrStatic_0317ade0);
BOTW_EXPORT(0x035685c0, &ksys::rotateMappedVec2_035685c0);
BOTW_EXPORT(0x037f2898, &ksys::requestSceneResourceLoad_037f2898);
BOTW_EXPORT(0x039ad148, &ksys::bindEffectEmitterTextures_039ad148);
BOTW_EXPORT(0x0313deac, &ksys::buildAndSubmitTagMismatchLog_0313deac);
BOTW_EXPORT(0x0370b7b8, &ksys::appendDrawCommandEntry_0370b7b8);
BOTW_EXPORT(0x033052d0, &ksys::lookupAndClearResourceEntry_033052d0);
BOTW_EXPORT(0x034f5bb4, &ksys::checkElapsedTimerFlag_034f5bb4);
BOTW_EXPORT(0x036db670, &ksys::loadMeshSubResource_036db670);
BOTW_EXPORT(0x038adfcc, &ksys::queryByamlKeyValue_038adfcc);
BOTW_EXPORT(0x03276494, &ksys::spliceAndResetTaskNode_03276494);
BOTW_EXPORT(0x0335daa4, &ksys::initPhysicsDebugData_0335daa4);
BOTW_EXPORT(0x03538c00, &ksys::initNavMeshDebugData_03538c00);
BOTW_EXPORT(0x03629cc8, &ksys::createTaskSlotTypeB_03629cc8);
BOTW_EXPORT(0x03798e80, &ksys::getBodyCenterOrFallback_03798e80);
BOTW_EXPORT(0x037f5acc, &ksys::saveSystemSlot_037f5acc);
BOTW_EXPORT(0x0314d6d0, &ksys::readConfigEntryParams_0314d6d0);
BOTW_EXPORT(0x035d6e64, &ksys::computePointDistanceThreshold_035d6e64);
BOTW_EXPORT(0x0315744c, &ksys::addDefaultEntryIfAbsent_0315744c);
BOTW_EXPORT(0x03362c04, &ksys::updateInterpolatedTransform_03362c04);
BOTW_EXPORT(0x034f34f8, &ksys::initSoundSystemDebug_034f34f8);
BOTW_EXPORT(0x034fc864, &ksys::initAudioResourceDebug_034fc864);
BOTW_EXPORT(0x035d6698, &ksys::initLightMapParamNodes_035d6698);
BOTW_EXPORT(0x03629be8, &ksys::createTaskSlotTypeA_03629be8);
BOTW_EXPORT(0x036de11c, &ksys::initGpuDrawWork_036de11c);
BOTW_EXPORT(0x03799b88, &ksys::emitSubBodyShape_03799b88);
BOTW_EXPORT(0x037c0f9c, &ksys::initResidentResourceMgr_037c0f9c);
BOTW_EXPORT(0x03345410, &ksys::applyContactReactionState_03345410);
BOTW_EXPORT(0x0338cd38, &ksys::allocEffectParticleHeaps_0338cd38);
BOTW_EXPORT(0x03469a74, &ksys::initNavMeshSystemStatic_03469a74);
BOTW_EXPORT(0x037169c0, &ksys::drawEffectDebugMarker_037169c0);
BOTW_EXPORT(0x03911b88, &ksys::createTaskSlotTypeC_03911b88);
BOTW_EXPORT(0x0397f428, &ksys::prepareParticleEmitterStream_0397f428);
BOTW_EXPORT(0x039971ac, &ksys::setScaledModelMatrix_039971ac);
BOTW_EXPORT(0x031401f8, &ksys::formatActorDebugInfo_031401f8);
BOTW_EXPORT(0x0362d1c4, &ksys::initLightMapActorBinding_0362d1c4);
BOTW_EXPORT(0x038dcb00, &ksys::loadPhysMaterialTables_038dcb00);
BOTW_EXPORT(0x031cad88, &ksys::allocActorPackHeap_031cad88);
