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
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
[[maybe_unused]] constexpr u32 kEmptyCharAddr = 0x10263a00u;

struct [[maybe_unused]] GuestVaList {
    u8 gpr;
    u8 fpr;
    std::array<u8, 2> pad;
    botw::be<u32> overflowArgArea;
    botw::be<u32> regSaveArea;
};

struct [[maybe_unused]] GuestRegSaveArea {
    std::array<botw::be<u32>, 8> gprs;
    std::array<botw::be<f64>, 8> fprs;
};

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readGuestU16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*botw::guest_to_host<botw::be<u16>>(addr));
#else
    (void)addr;
    return 0u;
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

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline s16 readS16(const u8* p) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline s8 readS8(const u8* p) { return static_cast<s8>(*p); }

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline u8* toHostPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline u8* readPtr(const u8* p) { return toHostPtr(readU32(p)); }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeS16(u8* p, s16 v) { *reinterpret_cast<botw::be<s16>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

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

[[maybe_unused]] inline f32 uint32ToF32ViaBias(u32 val, u32 biasDoubleAddr) {
    const f64 d = std::bit_cast<f64>(0x4330000000000000ull | static_cast<u64>(val));
    return static_cast<f32>(d - readGuestF64(biasDoubleAddr));
}

[[maybe_unused]] inline void writeSafeString(u8* dst, u32 strAddr) {
    writeU32(dst + 0x00u, strAddr);
    writeU32(dst + 0x04u, kSafeStringVtable);
}

[[maybe_unused]] inline u8* getShaderProgramEntry(u32 slotIdx) {
    const u32 shaderMgr = readGuestU32(0x1047ed58u);
    if (slotIdx < readGuestU32(shaderMgr + 0x14u)) {
        return toHostPtr(readGuestU32(readGuestU32(shaderMgr + 0x1cu) + slotIdx * 4u));
    }
    return nullptr;
}

[[maybe_unused]] inline void bindShaderUniformBlocks(const u8* progPtr, const u8* targetObj) {
    const u8* blockTable = readPtr(progPtr + 0x3cu);
    const u32 pixelData = readU32(targetObj + 0x04u);
    const u32 blockSize = readU32(targetObj + 0x08u);
    if (readS32(blockTable) != -1) {
        if (readS8(blockTable + 1u) != -1) {
            callVoid(0x04004848u, static_cast<s32>(readS8(blockTable + 1u)), blockSize, pixelData);
        }
        if (readS8(blockTable + 0u) != -1) {
            callVoid(0x04004918u, static_cast<s32>(readS8(blockTable + 0u)), blockSize, pixelData);
        }
        if (readS8(blockTable + 2u) != -1) {
            callVoid(0x04004818u, static_cast<s32>(readS8(blockTable + 2u)), blockSize, pixelData);
        }
    }
}

[[maybe_unused]] inline void drawGlobalQuadMesh() {
    const u32 globalDrawMgr = readGuestU32(0x1047ebc0u);
    if (readGuestU32(globalDrawMgr + 0x1d8u) != 0u) {
        callVoid(0x040045f0u, readGuestU32(globalDrawMgr + 0x1c8u),
                 readGuestU32(globalDrawMgr + 0x1d8u), readGuestU32(globalDrawMgr + 0x1c4u),
                 readGuestU32(globalDrawMgr + 0x1ccu) + readGuestU32(globalDrawMgr + 0x1d0u), 0u,
                 1u, 0u);
    }
}

[[maybe_unused]] inline void bindPairShaderUbos(u8* progPtr, u8* drawCtx, u8* uboA, u8* uboB) {
    callVoid(0x03a7ad10u, progPtr, drawCtx, 1u);
    callVoid(0x03a833ecu, uboA, drawCtx, readPtr(progPtr + 0x4cu), 0xffffffffu, 0u);
    u32 secondUboAddr = readU32(progPtr + 0x4cu);
    if (readU32(progPtr + 0x48u) > 1u) {
        secondUboAddr += 0x0cu;
    }
    callVoid(0x03a833ecu, uboB, drawCtx, toHostPtr(secondUboAddr), 0xffffffffu, 0u);
}

[[maybe_unused]] inline void cloneSubResourceFlag(u8* self, const u8* src, u8* ctx, u32 fieldOff) {
    const u8* srcSub = readPtr(src + fieldOff);
    if (srcSub == nullptr) {
        return;
    }
    u8* cloned = callPtr(0x03a2f84cu, ctx, readPtr(srcSub + 0x38u), 1u);
    writeU32(self + fieldOff, toGuestAddr(cloned));
    if (cloned != nullptr) {
        writeU8(cloned + 0x33u, readU8(cloned + 0x33u) | 0x10u);
        u8* stored = readPtr(self + fieldOff);
        writeU8(stored + 0x33u, readU8(stored + 0x33u) & 0xdfu);
    }
}

[[maybe_unused]] inline bool tryQueueCollisionPair(u8* world, u32 vecOffset, const u8* pair) {
    u8* bodyA = readPtr(pair + 0x00u);
    bodyA += readS8(bodyA + 0x05u);
    u8* bodyB = readPtr(pair + 0x04u);
    bodyB += readS8(bodyB + 0x05u);
    const u8* entityA = bodyA + readS8(bodyA + 0x10u);
    const u8* entityB = bodyB + readS8(bodyB + 0x10u);

    if (readU8(world + 0x68u) != 0u && readU8(entityA + 0xe8u) != 5u &&
        readU8(entityB + 0xe8u) != 5u && readU32(entityA + 0xc8u) != readU32(entityB + 0xc8u)) {
        u32 count = readU32(world + vecOffset + 0x04u);
        if (count == (readU32(world + vecOffset + 0x08u) & 0x3fffffffu)) {
            callVoid(0x03f76650u, toHostPtr(0x105baf54u), world + vecOffset, 8u);
            count = readU32(world + vecOffset + 0x04u);
        }
#if BOTW_GUEST_LAYOUT
        u8* dst = toHostPtr(readU32(world + vecOffset) + count * 8u);
#else
        u8* dst = readPtr(world + vecOffset) + count * 8u;
#endif
        if (dst != nullptr) {
            writeU32(dst + 0x00u, readU32(pair + 0x00u));
            writeU32(dst + 0x04u, readU32(pair + 0x04u));
            count = readU32(world + vecOffset + 0x04u);
        }
        writeU32(world + vecOffset + 0x04u, count + 1u);
        return true;
    }
    return false;
}

[[maybe_unused]] inline u8* initFormatFixedSafeString(u32 allocSize, u32 capacity, u32 baseVtbl,
                                                      u32 finalVtbl, u8* self, const u8* fmt,
                                                      u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                                      u32 a7, f64 f1, f64 f2, f64 f3, f64 f4,
                                                      f64 f5, f64 f6, f64 f7, f64 f8) {
    botw::GuestLocal<GuestRegSaveArea> regSave{};
    regSave.ptr()->gprs[0] = toGuestAddr(self);
    regSave.ptr()->gprs[1] = toGuestAddr(fmt);
    regSave.ptr()->gprs[2] = a2;
    regSave.ptr()->gprs[3] = a3;
    regSave.ptr()->gprs[4] = a4;
    regSave.ptr()->gprs[5] = a5;
    regSave.ptr()->gprs[6] = a6;
    regSave.ptr()->gprs[7] = a7;
    regSave.ptr()->fprs[0] = f1;
    regSave.ptr()->fprs[1] = f2;
    regSave.ptr()->fprs[2] = f3;
    regSave.ptr()->fprs[3] = f4;
    regSave.ptr()->fprs[4] = f5;
    regSave.ptr()->fprs[5] = f6;
    regSave.ptr()->fprs[6] = f7;
    regSave.ptr()->fprs[7] = f8;

    if (self == nullptr) {
        self = callPtr(0x0308e578u, allocSize);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, toGuestAddr(self + 0x0cu));
    writeU32(self + 0x08u, capacity);
    writeU32(self + 0x04u, kBufferedSafeStringVtable);
    callVoid(0x030b0fbcu, self);
    writeU32(self + 0x04u, baseVtbl);
    writeU8(toHostPtr(readU32(self + 0x00u)), readGuestU8(kEmptyCharAddr));

    botw::GuestLocal<std::array<botw::be<u32>, 8>> overflowArea{};
    botw::GuestLocal<GuestVaList> vaList{};
    vaList.ptr()->gpr = 2u;
    vaList.ptr()->fpr = 0u;
    vaList.ptr()->pad = {0u, 0u};
    vaList.ptr()->overflowArgArea = toGuestAddr(overflowArea.ptr());
    vaList.ptr()->regSaveArea = toGuestAddr(regSave.ptr());

    writeU32(self + 0x04u, finalVtbl);
    callVoid(0x030b0df8u, self, fmt, vaList.ptr());
    return self;
}

} // namespace

namespace agl {

void drawPass_03b19824(u8* self, u8* drawCtx, u8* targetObj) {
    const u8* holder = getShaderProgramEntry(0x76u);

    botw::GuestLocal<std::array<u8, 152>> gfxCtx{};
    u8* const statePtr = gfxCtx.ptr()->data();
    callVoid(0x030c0928u, statePtr);
    writeU32(statePtr + 0x04u, readU32(statePtr + 0x04u) & 0xfffffff9u);
    const u32 v6c = (readU32(statePtr + 0x6cu) & 0xfffffff0u) | 7u;
    writeU32(statePtr + 0x6cu, v6c);
    writeU32(statePtr + 0x20u, (readU32(statePtr + 0x20u) & 0xe0e0e0e0u) | 0x00080008u);
    const u32 v18 = readU32(statePtr + 0x18u);
    const u32 blendField = (v6c != 0u) ? 0u : 0x10u;
    writeU32(statePtr + 0x18u,
             (v18 & 0xffff008fu) | ((((v18 >> 8) & 0xffu) | 1u) << 8) | (blendField & 0x70u));
    callVoid(0x030c0a80u, statePtr, drawCtx);

    u8* const progPtr = readPtr(readPtr(holder) + 0x08u);
    callVoid(0x03a84740u, self + 0x18u, drawCtx);
    callVoid(0x03a7ad10u, progPtr, drawCtx, 1u);
    callVoid(0x03a82dc8u, targetObj + 0x1b8u, readPtr(targetObj + 0x4ccu));
    callVoid(0x03a833ecu, targetObj + 0x3cu, drawCtx, readPtr(progPtr + 0x4cu), 0xffffffffu, 0u);

    u32 secondUboAddr = readU32(progPtr + 0x4cu);
    if (readU32(progPtr + 0x48u) > 1u) {
        secondUboAddr += 0x0cu;
    }
    callVoid(0x03a833ecu, targetObj + 0x1b8u, drawCtx, toHostPtr(secondUboAddr), 0xffffffffu, 0u);

    bindShaderUniformBlocks(progPtr, targetObj);
    drawGlobalQuadMesh();
}

void drawQuadPass_03ac7ee4(u8* drawCtx, u8* shaderProg, u8* targetObj) {
    s32 w = readS32(targetObj + 0xc4u);
    if (w < 1) {
        w = 1;
    }
    const s32 minH = callS32(0x03a7e470u, targetObj + 0xa8u);
    s32 h = readS32(targetObj + 0xc8u);
    if (h < minH) {
        h = minH;
    }

    s32 w2 = readS32(targetObj + 0xc4u);
    if (w2 < 1) {
        w2 = 1;
    }
    const s32 minH2 = callS32(0x03a7e470u, targetObj + 0xa8u);
    s32 h2 = readS32(targetObj + 0xc8u);
    if (h2 < minH2) {
        h2 = minH2;
    }

    const f32 invDen = readGuestF32(0x1036a284u);
    botw::GuestLocal<std::array<botw::be<f32>, 4>> sizeVec{};
    (*sizeVec.ptr())[0] = uint32ToF32ViaBias(static_cast<u32>(w), 0x1036a288u);
    (*sizeVec.ptr())[1] = uint32ToF32ViaBias(static_cast<u32>(h), 0x1036a288u);
    (*sizeVec.ptr())[2] = invDen / uint32ToF32ViaBias(static_cast<u32>(w2), 0x1036a288u);
    (*sizeVec.ptr())[3] = invDen / uint32ToF32ViaBias(static_cast<u32>(h2), 0x1036a288u);

    u8* uboPtr = readPtr(shaderProg + 0x34u);
    if (readU32(shaderProg + 0x30u) > 1u) {
        uboPtr += 0x0cu;
    }
    if (readS32(uboPtr) != -1) {
        callVoid(0x03a788f8u, uboPtr, drawCtx, 4u, sizeVec.ptr()->data());
    }

    callVoid(0x03a7acecu, shaderProg);
    callVoid(0x03a833ecu, targetObj, drawCtx, readPtr(shaderProg + 0x4cu), 0xffffffffu, 0u);
    callVoid(0x03a84740u, toHostPtr(readGuestU32(0x1047ec50u) + 0x5b0u), drawCtx);

    const u32 globalDrawMgr = readGuestU32(0x1047ebc0u);
    if (readGuestU32(globalDrawMgr + 0x3c8u) != 0u) {
        callVoid(0x040045f0u, readGuestU32(globalDrawMgr + 0x3b8u),
                 readGuestU32(globalDrawMgr + 0x3c8u), readGuestU32(globalDrawMgr + 0x3b4u),
                 readGuestU32(globalDrawMgr + 0x3bcu) + readGuestU32(globalDrawMgr + 0x3c0u), 0u,
                 1u, 0u);
    }
}

void drawBloomPass_03ac89a4(u8* drawCtx, u8* targetObj, s32 flagA, s32 flagB, u32 value) {
    u32 idx = 0u;
    if (flagB == 0) {
        idx = (flagA != 0) ? 0x1du : 0x1fu;
    } else {
        idx = (flagA == 0) ? 0x1au : 0x18u;
    }
    u8* const shaderProg = getShaderProgramEntry(idx);
    callVoid(0x03a7ad10u, shaderProg, drawCtx, 1u);

    botw::GuestLocal<botw::be<f32>> paramVal{};
    *paramVal.ptr() = uint32ToF32ViaBias(value ^ 0x80000000u, 0x1036a2a0u);

    u8* uboPtr = readPtr(shaderProg + 0x34u);
    if (readU32(shaderProg + 0x30u) > 3u) {
        uboPtr += 0x24u;
    }
    if (readS32(uboPtr) != -1) {
        callVoid(0x03a788f8u, uboPtr, drawCtx, 4u, paramVal.ptr());
    }
    drawQuadPass_03ac7ee4(drawCtx, shaderProg, targetObj);
}

void drawDepthShadowPass_03abe12c(u8* drawCtx, const u8* paramA, const u8* paramB) {
    u8* const prog = getShaderProgramEntry(0x37u);
    callVoid(0x03a7ad10u, prog, drawCtx, 1u);

    u8* ubo = readPtr(prog + 0x34u);
    if (readS32(ubo) != -1) {
        callVoid(0x03a788f8u, ubo, drawCtx, 0x0cu, toHostPtr(0x10549864u));
        ubo = readPtr(prog + 0x34u);
    }

    u32 count = readU32(prog + 0x30u);
    u8* const ubo1 = (count < 2u) ? ubo : (ubo + 0x0cu);
    if (readS32(ubo1) != -1) {
        callVoid(0x03a788f8u, ubo1, drawCtx, 0x0cu, paramA);
        count = readU32(prog + 0x30u);
        ubo = readPtr(prog + 0x34u);
    }

    if (count > 2u) {
        ubo += 0x18u;
    }
    if (readS32(ubo) != -1) {
        callVoid(0x03a788f8u, ubo, drawCtx, 0x10u, paramB);
    }
    callVoid(0x03a847d4u, drawCtx);
}

void processCollisionPairA_040c6948(u8* mgr, u8* pair) {
    u8* const world = readPtr(mgr + 0x04u);
    if (tryQueueCollisionPair(world, 0x6cu, pair)) {
        return;
    }

    u8* bodyA = readPtr(pair + 0x00u);
    bodyA += readS8(bodyA + 0x05u);
    u8* bodyB = readPtr(pair + 0x04u);
    bodyB += readS8(bodyB + 0x05u);

    u8* const dispatcher = readPtr(readPtr(world + 0x0cu) + 0x70u);
    const u8* const tableBase = readPtr(dispatcher + 0x00u);
    const s32 idx = readS8(tableBase + readS8(bodyA + 0x1au) * 10 + readS8(bodyB + 0x1au) + 0x1e60);
    if (idx != 0) {
        writeU32(dispatcher + 0x18u, readU32(tableBase + idx * 0x40 + 0x1ee0));
        callVoid(0x0409ba64u, bodyA, bodyB, dispatcher);
    }
}

u32 addMeshVertexEntry_04271b44(u8* self, u8* entry, const u8* keyPtr, const u8* valPtr,
                                u8* outPrevIdx) {
    const u32 key = readU32(keyPtr);
    const u32 val = readU32(valPtr);
    const s32 nextCount = readS32(self + 0xd8u) + 1;
    const u32 cap = readU32(self + 0xdcu) & 0x3fffffffu;
    if (static_cast<s32>(cap) < nextCount) {
        const s32 doubled = static_cast<s32>(cap << 1);
        const s32 reqCap = (nextCount < doubled) ? doubled : nextCount;
        callVoid(0x03f7657cu, toHostPtr(0x105baf54u), self + 0xd4u, static_cast<u32>(reqCap), 8u);
    }

    const s32 stackCount = readS32(self + 0xe4u);
    const s16 entryIdx = readS16(entry + 0x02u);
    u8* const slotPtr = readPtr(self + 0xd4u) + entryIdx * 8;
    s32 resolvedIdx = 0;

    if (stackCount == 0 || readU32(readPtr(self + 0xe0u) + stackCount * 4 - 4) != key) {
        botw::GuestLocal<botw::be<u32>> keyLocal{};
        *keyLocal.ptr() = key;
        resolvedIdx = callS32(0x0426cd80u, self, keyLocal.ptr());
    } else {
        resolvedIdx = static_cast<s32>(static_cast<s16>(static_cast<s16>(stackCount) - 1));
    }

    if (static_cast<u32>(readS16(slotPtr + 0x00u)) == static_cast<u32>(resolvedIdx)) {
        writeS16(outPrevIdx, -1);
        return 1u;
    }

    const s16 newIdx = static_cast<s16>(readU32(self + 0xd8u));
    if (readU32(self + 0xd8u) == (readU32(self + 0xdcu) & 0x3fffffffu)) {
        callVoid(0x03f76650u, toHostPtr(0x105baf54u), self + 0xd4u, 8u);
    }

    u8* const arr = readPtr(self + 0xd4u);
    writeU32(self + 0xd8u, readU32(self + 0xd8u) + 1u);
    writeS16(slotPtr + 0x02u, newIdx);
    writeU32(slotPtr + 0x04u, val);

    u8* const newSlot = arr + newIdx * 8;
    writeS16(newSlot + 0x00u, static_cast<s16>(resolvedIdx));
    writeU16(newSlot + 0x02u, 0xffffu);
    writeU16(newSlot + 0x04u, 0xc000u);
    writeS16(entry + 0x02u, newIdx);
    writeS16(outPrevIdx, entryIdx);
    return 1u;
}

void processCollisionPairB_040c6abc(u8* mgr, u8* pair) {
    u8* const world = readPtr(mgr + 0x04u);
    if (tryQueueCollisionPair(world, 0xa4u, pair)) {
        return;
    }

    u8* bodyA = readPtr(pair + 0x00u);
    bodyA += readS8(bodyA + 0x05u);
    u8* bodyB = readPtr(pair + 0x04u);
    bodyB += readS8(bodyB + 0x05u);

    u8* const contact = callPtr(0x03ff4dfcu, bodyA, bodyB);
    if (contact != nullptr) {
        callVoid(0x0409beccu, contact);
    }
}

void drawEffectEmitter_03b944c8(u8* mgr, u8* emitter, u8* drawCtx) {
    const u8* const res = readPtr(emitter + 0x00u);
    const u32 strBase = readU32(res + 0x4cu);
    if (strBase == 0u) {
        return;
    }

    const u8* const tableBase = readPtr(res + 0x34u);
    const u32 dataBase = readU32(res + 0x48u);
    const u8* const desc = readPtr(emitter + 0x0cu);
    u8* const out = emitter + 0x60u;

    if (desc != nullptr) {
        const u32 off0 = readU32(desc + 0x00u) & 0xffffffu;
        writeU32(out + 0x00u, (readU8(toHostPtr(strBase + off0)) == 0u) ? 0u : (strBase + off0));

        const u32 off1 = readU32(desc + 0x04u) & 0xffffffu;
        writeU32(out + 0x04u, (readU8(toHostPtr(strBase + off1)) == 0u) ? 0u : (strBase + off1));

        writeU32(out + 0x08u, readU32(tableBase + (readU32(desc + 0x08u) & 0xffffffu) * 4u));
        writeU32(out + 0x0cu, readU32(tableBase + (readU32(desc + 0x0cu) & 0xffffffu) * 4u));
        writeU32(out + 0x10u, readU32(tableBase + (readU32(desc + 0x10u) & 0xffffffu) * 4u));
        writeU8(
            out + 0x14u,
            static_cast<u8>(readU32(tableBase + (readU32(desc + 0x1cu) & 0xffffffu) * 4u) & 1u));
        writeU32(out + 0x18u, readU32(tableBase + (readU32(desc + 0x14u) & 0xffffffu) * 4u));

        const u8* const blob = toHostPtr(dataBase + (readU32(desc + 0x18u) & 0xffffffu));
        writeU32(out + 0x20u, toGuestAddr(blob + 4u));
        writeU32(out + 0x1cu, readU32(blob));
    }

    u8* const sys = callPtr(0x03bb1598u);
    u8* const threadInfoPtr = callPtr(0x03bb10f4u, sys);

    botw::GuestLocal<botw::be<u32>> localHandle{};
    const s32 ok = callS32(0x03b942a4u, mgr, localHandle.ptr());
    bool shouldDraw = (ok != 0);
    if (!shouldDraw) {
        const u8* const info = readPtr(threadInfoPtr);
        shouldDraw = (info != nullptr && readS32(info + 0x08u) > 0);
    }
    if (shouldDraw) {
        callVoid(0x03b93dfcu, mgr, emitter, drawCtx, static_cast<u32>(*localHandle.ptr()));
        callVoid(0x03ba2510u, emitter);
    }
}

u8* createPtclResource_03b63208(u8* self, u8* heap, const u8* header, u32 resId, u8* allocator,
                                u32 argFlag, u8* userData) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x6f0u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x6ecu, 0x103a5ac8u);
    callVoid(0x03b649f4u, self + 0x3cu);

    u8* const subObj = self + 0x6bcu;
    writeU32(subObj + 0x0cu, 0u);
    writeU32(subObj + 0x00u, 0x103a5730u);
    writeU32(subObj + 0x04u, 0u);
    writeU32(subObj + 0x08u, 0u);

    writeU32(self + 0x08u, toGuestAddr(header));
    writeU32(self + 0x6e8u, toGuestAddr(userData));
    writeU32(self + 0x04u, toGuestAddr(allocator));

    if (readU32(header + 0x00u) != 0x45465442u) {
        callVoid(0x03b5b4e0u, toHostPtr(0x103a5850u));
    }
    if (readS32(header + 0x04u) != 0x14) {
        callVoid(0x03b5b894u, toHostPtr(0x103a5828u));
        callVoid(0x03b5b894u, toHostPtr(0x103a583cu), 0x14u);
        callVoid(0x03b5b4e0u, toHostPtr(0x103a5864u));
    }

    callVoid(0x03b63194u, self, heap, header + 0x30u, resId, argFlag);
    return self;
}

void drawLightMapPass_03a5f540(u8* unusedObj, u8* drawCtx, u8* targetObj, u8* uboA, u8* uboB) {
    (void)unusedObj;
    const u8* const holder = getShaderProgramEntry(0x94u);

    botw::GuestLocal<std::array<u8, 152>> gfxCtx{};
    u8* const statePtr = gfxCtx.ptr()->data();
    callVoid(0x030c0928u, statePtr);
    writeU32(statePtr + 0x04u, readU32(statePtr + 0x04u) & 0xfffffff9u);
    const u32 v6c = (readU32(statePtr + 0x6cu) & 0xfffffff0u) | 0x0fu;
    writeU32(statePtr + 0x6cu, v6c);
    const u32 v18 = readU32(statePtr + 0x18u);
    const u32 blendField = (v6c != 0u) ? 0u : 0x10u;
    writeU32(statePtr + 0x18u, (v18 & 0xfffffe8fu) | (blendField & 0x70u));
    callVoid(0x030c0a80u, statePtr, drawCtx);

    u8* const progPtr = readPtr(readPtr(holder) + 0x08u);
    bindPairShaderUbos(progPtr, drawCtx, uboA, uboB);
    bindShaderUniformBlocks(progPtr, targetObj);
    callVoid(0x03a84740u, toHostPtr(readGuestU32(0x1047ec50u) + 0x4fcu), drawCtx);
    drawGlobalQuadMesh();
}

void dispatchEnvPasses_039d1eac(u8* self, const u8* renderArg) {
    if (callS32(0x039cf794u, self) != 0) {
        callVoid(0x03b36640u, readPtr(self + 0x210u), readU8(renderArg),
                 readPtr(renderArg + 0x1b0u));
    }
    if (callS32(0x039cf7c0u, self) != 0) {
        callVoid(0x03b3bf48u, readPtr(self + 0x214u), readU8(renderArg));
    }
    if (callS32(0x039cf7ecu, self) != 0) {
        callVoid(0x03b278a0u, readPtr(self + 0x218u), readU8(renderArg));
        u8* const viewData = readPtr(renderArg + 0x0cu);
        callVoid(0x03b28894u, readF32(viewData + 0x140u), readF32(viewData + 0x144u),
                 readF32(viewData + 0x154u), readF32(viewData + 0x14cu), readPtr(self + 0x21cu),
                 readU8(renderArg), viewData + 0x60u, viewData + 0xc0u);
    }
    if (callS32(0x039cf888u, self) != 0) {
        u8* const viewData = readPtr(renderArg + 0x0cu);
        callVoid(0x03a5cd88u, readF32(viewData + 0x140u), readF32(viewData + 0x144u),
                 readF32(viewData + 0x154u), readF32(viewData + 0x14cu), readPtr(self + 0x224u),
                 readU8(renderArg), viewData + 0x60u, viewData + 0xc0u);
    }
    if (callS32(0x039cf850u, self) != 0) {
        u8* const viewData = readPtr(renderArg + 0x0cu);
        callVoid(0x03a5e264u, readF32(viewData + 0x140u), readF32(viewData + 0x144u),
                 readF32(viewData + 0x154u), readF32(viewData + 0x14cu), readPtr(self + 0x220u),
                 readU8(renderArg), viewData + 0x60u, viewData + 0xc0u);
    }
    if (callS32(0x039cf824u, self) != 0) {
        u8* const viewData = readPtr(renderArg + 0x0cu);
        callVoid(0x03a5eff4u, readF32(viewData + 0x140u), readF32(viewData + 0x144u),
                 readGuestF32(0x10352a60u), readGuestF32(0x10352a64u), readPtr(self + 0x22cu),
                 readU8(renderArg), viewData + 0x60u);
    }
    if (callS32(0x039cf8c0u, self) != 0) {
        u8* const subObj = readPtr(self + 0x230u);
        u8* const viewData =
            readPtr(renderArg + 0x0cu) + static_cast<u32>(readU8(renderArg + 0x207u)) * 0x31cu;
        callVoid(0x03a59cf4u, readF32(viewData + 0x140u), readF32(viewData + 0x144u), subObj,
                 readU8(renderArg), viewData, viewData + 0xc0u, readU8(subObj + 0x4a4u) ^ 1u, 0u);
    }
}

void adjustTimelineValue_03a48f98(f32 value, u32 unusedArg, u8* holderPtr, s32 mode) {
    (void)unusedArg;
    u8* const node = readPtr(holderPtr);
    writeF32(node + 0x3cu, value);
    writeU8(node + 0x44u, readU8(node + 0x44u) | 0x10u);

    const f32 factor = readGuestF32(0x1035e4c8u);
    const u8 modeBits = readU8(node + 0x47u) & 3u;
    if (mode == 0) {
        if (modeBits == 0u) {
            writeF32(node + 0x1cu, std::fmaf(value, factor, readF32(node + 0x1cu)));
            writeU32(node + 0x20u, readU32(node + 0x20u));
            writeU8(node + 0x44u, readU8(node + 0x44u) | 0x10u);
            writeU32(node + 0x24u, readU32(node + 0x24u));
        } else if (modeBits == 2u) {
            writeF32(node + 0x1cu, readF32(node + 0x1cu) + value);
            writeU32(node + 0x20u, readU32(node + 0x20u));
            writeU8(node + 0x44u, readU8(node + 0x44u) | 0x10u);
            writeU32(node + 0x24u, readU32(node + 0x24u));
        }
    } else if (modeBits == 0u) {
        writeF32(node + 0x1cu, -std::fmaf(value, factor, -readF32(node + 0x1cu)));
        writeU32(node + 0x20u, readU32(node + 0x20u));
        writeU8(node + 0x44u, readU8(node + 0x44u) | 0x10u);
        writeU32(node + 0x24u, readU32(node + 0x24u));
    } else if (modeBits == 1u) {
        writeF32(node + 0x1cu, readF32(node + 0x1cu) - value);
        writeU32(node + 0x20u, readU32(node + 0x20u));
        writeU8(node + 0x44u, readU8(node + 0x44u) | 0x10u);
        writeU32(node + 0x24u, readU32(node + 0x24u));
    }
}

u8* cloneResourceObj_03a2cb54(u8* self, const u8* src, u8* ctx, u8* val_3) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x58u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03a26258u, self);
    writeU32(self + 0x3cu, 0u);
    writeU32(self + 0x10u, 0x1035c178u);
    writeU32(self + 0x40u, 0u);
    writeU32(self + 0x44u, readU32(src + 0x44u));
    writeU32(self + 0x48u, readU32(src + 0x48u));
    writeU32(self + 0x4cu, readU32(src + 0x4cu));
    const u32 v50 = readU32(src + 0x50u);
    writeU8(self + 0x55u, 0u);
    writeU32(self + 0x50u, v50);
    writeU8(self + 0x54u, 4u);
    writeU8(self + 0x56u, readU8(src + 0x56u));
    writeU8(self + 0x57u, readU8(src + 0x57u));
    callVoid(0x03a2706cu, self, src, ctx, val_3);

    botw::GuestLocal<botw::be<u32>> modeLocal{};
    *modeLocal.ptr() = static_cast<u32>(readU8(src + 0x54u));
    callVoid(0x03a2cae0u, self, modeLocal.ptr());

    cloneSubResourceFlag(self, src, ctx, 0x3cu);
    cloneSubResourceFlag(self, src, ctx, 0x40u);
    return self;
}

void renderEnvPass_039d19d4(u8* self, u8* drawCtx, u8* viewInfo, const u8* sceneState) {
    if (callS32(0x039cf824u, self) != 0) {
        u8* const sub = readPtr(self + 0x22cu);
        if (readU8(sub + 0x3b0u) != 0u) {
            const u32 idx = readU8(viewInfo);
            u32 arrBase = readU32(sceneState + 0x08u);
            if (idx < readU32(sceneState + 0x04u)) {
                arrBase += idx * 0x3444u;
            }
            const u32 stereoOff = (readS32(sub + 0x3c0u) == 1) ? 0xbd0u : 0u;
            callVoid(0x03a5f21cu, sub, drawCtx, idx, toHostPtr(arrBase + stereoOff + 0x828u));
            callVoid(0x039bd008u, viewInfo, drawCtx, sceneState, 3u, 0u, 0u, 0u);

            const u32 idx2 = readU8(viewInfo);
            u32 arrBase2 = readU32(sceneState + 0x08u);
            if (idx2 < readU32(sceneState + 0x04u)) {
                arrBase2 += idx2 * 0x3444u;
            }
            u8* const sub2 = readPtr(self + 0x22cu);
            const u32 stereoOff2 = (readS32(sub2 + 0x3c0u) == 1) ? 0xbd0u : 0u;
            callVoid(0x03a5f70cu, sub2, drawCtx, idx2, toHostPtr(arrBase2 + stereoOff2 + 0xd3cu));

            const u8* const sub3 = readPtr(self + 0x22cu);
            u32 elemBase = readU32(sub3 + 0x194u);
            if (static_cast<u32>(readU8(viewInfo)) < readU32(sub3 + 0x190u)) {
                elemBase += static_cast<u32>(readU8(viewInfo)) * 0x7b4u;
            }
            writeU32(viewInfo + 0x68u, elemBase + 0x1a8u);
        }
    }
    callVoid(0x0399c200u, viewInfo, drawCtx, 0u);
}

s32 findEnvNodeIndex_039c7e54(const u8* self, u32 kind, const u8* nameSafeStr) {
    const u8 emptyChar = readGuestU8(kEmptyCharAddr);
    if (kind == 0u) {
        if (readU8(readPtr(nameSafeStr)) != emptyChar) {
            const s32 typeId =
                static_cast<s32>(static_cast<s16>(readGuestU16(readGuestU32(0x10597824u))));
            return callS32(0x03a92740u, readPtr(readPtr(self + 0x04u) + 0x1f0u) + 0x41f4u, typeId,
                           nameSafeStr);
        }
    } else if (kind == 1u) {
        if (readU8(readPtr(nameSafeStr)) != emptyChar) {
            const s32 typeId =
                static_cast<s32>(static_cast<s16>(readGuestU16(readGuestU32(0x10597828u))));
            return callS32(0x03a92740u, readPtr(readPtr(self + 0x04u) + 0x1f0u) + 0x41f4u, typeId,
                           nameSafeStr);
        }
    } else if (kind == 4u && readU8(readPtr(nameSafeStr)) != emptyChar) {
        u8* const mgr = readPtr(readPtr(self + 0x04u) + 0x1f0u) + 0x3bd0u;
        if (callPtr(0x039d3c68u, mgr) != nullptr) {
            u8* const target =
                callPtr(0x039d3c68u, readPtr(readPtr(self + 0x04u) + 0x1f0u) + 0x3bd0u);
            return callS32(0x03a8a5b0u, target, nameSafeStr);
        }
    }
    return -1;
}

void setViewportScaleUbos_03a0a80c(u8* self, u8* val_1, const u8* rect) {
    botw::GuestLocal<std::array<botw::be<f32>, 10>> buf{};
    u8* const raw = reinterpret_cast<u8*>(buf.ptr()->data());
    callVoid(0x030c4448u, rect, raw + 0x20u, val_1);

    const f32 one = readGuestF32(0x10356d38u);
    const f32 fallback = readGuestF32(0x10356d3cu);
    const f32 w0 = readF32(raw + 0x20u);
    const f32 h0 = readF32(raw + 0x24u);
    const f32 w1 = readF32(rect + 0x08u) - readF32(rect + 0x00u);
    const f32 h1 = readF32(rect + 0x0cu) - readF32(rect + 0x04u);

    writeF32(raw + 0x00u, w0);
    writeF32(raw + 0x04u, h0);
    writeF32(raw + 0x08u, (fallback < w0) ? (one / w0) : fallback);
    writeF32(raw + 0x0cu, (fallback < h0) ? (one / h0) : fallback);

    writeF32(raw + 0x10u, w1);
    writeF32(raw + 0x14u, h1);
    writeF32(raw + 0x18u, (fallback < w1) ? (one / w1) : fallback);
    writeF32(raw + 0x1cu, (fallback < h1) ? (one / h1) : fallback);

    u8* const holder = readPtr(self + 0x04u);
    callVoid(0x03a83f6cu, holder + 0x04u, readPtr(holder + 0x08u), 8u, raw + 0x00u, 0u, 1u);
    callVoid(0x03a83f6cu, holder + 0x04u, readPtr(holder + 0x08u), 9u, raw + 0x10u, 0u, 1u);
}

u8* formatFixedSafeString_03aba8b0(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x10cu, 0x100u, 0x103693f8u, 0x10369470u, self, fmt, a2, a3,
                                     a4, a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

u8* formatFixedSafeString_03ae273c(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x40cu, 0x400u, 0x1036d4c8u, 0x1036d530u, self, fmt, a2, a3,
                                     a4, a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

u8* formatFixedSafeString_03ae2890(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x10cu, 0x100u, 0x1036d440u, 0x1036d568u, self, fmt, a2, a3,
                                     a4, a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

u8* formatFixedSafeString_03ae7510(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x40cu, 0x400u, 0x1036da30u, 0x1036da98u, self, fmt, a2, a3,
                                     a4, a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

u8* formatFixedSafeString_03b06040(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x10cu, 0x100u, 0x1036fb28u, 0x1036fb90u, self, fmt, a2, a3,
                                     a4, a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

u8* formatFixedSafeString_03b09d0c(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x4cu, 0x40u, 0x1036fee8u, 0x1036ff50u, self, fmt, a2, a3, a4,
                                     a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

u8* formatFixedSafeString_03b0b480(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x2cu, 0x20u, 0x103700f8u, 0x10370160u, self, fmt, a2, a3, a4,
                                     a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

u8* formatFixedSafeString_03b3fa94(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x40cu, 0x400u, 0x10375114u, 0x1037517cu, self, fmt, a2, a3,
                                     a4, a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

u8* formatFixedSafeString_03b471b0(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x40cu, 0x400u, 0x10375248u, 0x103752b0u, self, fmt, a2, a3,
                                     a4, a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

u8* formatFixedSafeString_03b4fa08(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x10cu, 0x100u, 0x103a4b70u, 0x103a4bd8u, self, fmt, a2, a3,
                                     a4, a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

u8* formatFixedSafeString_039bd8a0(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x40cu, 0x400u, 0x10350220u, 0x10350288u, self, fmt, a2, a3,
                                     a4, a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

u8* formatFixedSafeString_03a177d4(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x4cu, 0x40u, 0x10358868u, 0x103588d0u, self, fmt, a2, a3, a4,
                                     a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

u8* formatFixedSafeString_03a197bc(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x4cu, 0x40u, 0x103589f0u, 0x10358a58u, self, fmt, a2, a3, a4,
                                     a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

u8* formatFixedSafeString_03a1c10c(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x40cu, 0x400u, 0x10359508u, 0x10359570u, self, fmt, a2, a3,
                                     a4, a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

u8* formatFixedSafeString_03a1d454(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x40cu, 0x400u, 0x10359968u, 0x103599d0u, self, fmt, a2, a3,
                                     a4, a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

u8* formatFixedSafeString_03a640b0(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x2cu, 0x20u, 0x103604d8u, 0x10360560u, self, fmt, a2, a3, a4,
                                     a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

u8* formatFixedSafeString_03a723a0(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x1cu, 0x10u, 0x103610a8u, 0x10361110u, self, fmt, a2, a3, a4,
                                     a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

u8* formatFixedSafeString_03a91b6c(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x40cu, 0x400u, 0x10363c08u, 0x10363c70u, self, fmt, a2, a3,
                                     a4, a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

u8* formatFixedSafeString_03a95fd0(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x40cu, 0x400u, 0x103643a0u, 0x10364408u, self, fmt, a2, a3,
                                     a4, a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

u8* formatFixedSafeString_03a973c4(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x40cu, 0x400u, 0x10364764u, 0x103647ccu, self, fmt, a2, a3,
                                     a4, a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

u8* formatFixedSafeString_03aa1d74(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x8cu, 0x80u, 0x10366254u, 0x103662f4u, self, fmt, a2, a3, a4,
                                     a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

u8* formatFixedSafeString_03aa2098(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x40cu, 0x400u, 0x1036632cu, 0x10366394u, self, fmt, a2, a3,
                                     a4, a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

u8* formatFixedSafeString_03aab930(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                   u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                   f64 f8) {
    return initFormatFixedSafeString(0x2cu, 0x20u, 0x10367298u, 0x10367338u, self, fmt, a2, a3, a4,
                                     a5, a6, a7, f1, f2, f3, f4, f5, f6, f7, f8);
}

BOTW_EXPORT(0x03b19824, &agl::drawPass_03b19824);
BOTW_EXPORT(0x03ac7ee4, &agl::drawQuadPass_03ac7ee4);
BOTW_EXPORT(0x03aba8b0, &agl::formatFixedSafeString_03aba8b0);
BOTW_EXPORT(0x03ae273c, &agl::formatFixedSafeString_03ae273c);
BOTW_EXPORT(0x03ae2890, &agl::formatFixedSafeString_03ae2890);
BOTW_EXPORT(0x03ae7510, &agl::formatFixedSafeString_03ae7510);
BOTW_EXPORT(0x03b06040, &agl::formatFixedSafeString_03b06040);
BOTW_EXPORT(0x03b09d0c, &agl::formatFixedSafeString_03b09d0c);
BOTW_EXPORT(0x03b0b480, &agl::formatFixedSafeString_03b0b480);
BOTW_EXPORT(0x03b3fa94, &agl::formatFixedSafeString_03b3fa94);
BOTW_EXPORT(0x03b471b0, &agl::formatFixedSafeString_03b471b0);
BOTW_EXPORT(0x03b4fa08, &agl::formatFixedSafeString_03b4fa08);
BOTW_EXPORT(0x03ac89a4, &agl::drawBloomPass_03ac89a4);
BOTW_EXPORT(0x03abe12c, &agl::drawDepthShadowPass_03abe12c);
BOTW_EXPORT(0x040c6948, &agl::processCollisionPairA_040c6948);
BOTW_EXPORT(0x04271b44, &agl::addMeshVertexEntry_04271b44);
BOTW_EXPORT(0x040c6abc, &agl::processCollisionPairB_040c6abc);
BOTW_EXPORT(0x03b944c8, &agl::drawEffectEmitter_03b944c8);
BOTW_EXPORT(0x03b63208, &agl::createPtclResource_03b63208);
BOTW_EXPORT(0x03a5f540, &agl::drawLightMapPass_03a5f540);
BOTW_EXPORT(0x039d1eac, &agl::dispatchEnvPasses_039d1eac);
BOTW_EXPORT(0x03a48f98, &agl::adjustTimelineValue_03a48f98);
BOTW_EXPORT(0x03a2cb54, &agl::cloneResourceObj_03a2cb54);
BOTW_EXPORT(0x039d19d4, &agl::renderEnvPass_039d19d4);
BOTW_EXPORT(0x039c7e54, &agl::findEnvNodeIndex_039c7e54);
BOTW_EXPORT(0x039bd8a0, &agl::formatFixedSafeString_039bd8a0);
BOTW_EXPORT(0x03a0a80c, &agl::setViewportScaleUbos_03a0a80c);
BOTW_EXPORT(0x03a177d4, &agl::formatFixedSafeString_03a177d4);
BOTW_EXPORT(0x03a197bc, &agl::formatFixedSafeString_03a197bc);
BOTW_EXPORT(0x03a1c10c, &agl::formatFixedSafeString_03a1c10c);
BOTW_EXPORT(0x03a1d454, &agl::formatFixedSafeString_03a1d454);
BOTW_EXPORT(0x03a640b0, &agl::formatFixedSafeString_03a640b0);
BOTW_EXPORT(0x03a723a0, &agl::formatFixedSafeString_03a723a0);
BOTW_EXPORT(0x03a91b6c, &agl::formatFixedSafeString_03a91b6c);
BOTW_EXPORT(0x03a95fd0, &agl::formatFixedSafeString_03a95fd0);
BOTW_EXPORT(0x03a973c4, &agl::formatFixedSafeString_03a973c4);
BOTW_EXPORT(0x03aa1d74, &agl::formatFixedSafeString_03aa1d74);
BOTW_EXPORT(0x03aa2098, &agl::formatFixedSafeString_03aa2098);
BOTW_EXPORT(0x03aab930, &agl::formatFixedSafeString_03aab930);

} // namespace agl
