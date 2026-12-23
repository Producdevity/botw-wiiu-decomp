#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

constexpr u32 kSafeStringVtable = 0x10263910u;

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readGuestU16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*botw::guest_to_host<be<u16>>(addr));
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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(p));
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const be<u16>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(p));
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<be<f32>*>(p) = v; }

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
    return 0ull;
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

[[maybe_unused]] inline f32 sint32ToF32ViaBias(s32 val, u32 biasDoubleAddr) {
    const u32 flipped = static_cast<u32>(val) ^ 0x80000000u;
    const f64 d = std::bit_cast<f64>(0x4330000000000000ull | static_cast<u64>(flipped));
    return static_cast<f32>(d - readGuestF64(biasDoubleAddr));
}

inline void writeSafeString(u8* dst, u32 strAddr) {
    writeU32(dst + 0u, strAddr);
    writeU32(dst + 4u, kSafeStringVtable);
}

inline void copyWord3(u8* dst, const u8* src) {
    writeU32(dst + 0u, readU32(src + 0u));
    writeU32(dst + 4u, readU32(src + 4u));
    writeU32(dst + 8u, readU32(src + 8u));
}

struct TypeRegistryDesc {
    u32 nameA;
    u32 nameB;
    u32 factoryFn;
    u32 kindFlag;
    u32 objSize;
    u32 dstGlobal;
};

template <size_t N>
inline void registerTypeEntries(const std::array<TypeRegistryDesc, N>& entries) {
    for (const auto& entry : entries) {
        botw::GuestLocal<std::array<u8, 16>> strPair{};
        u8* pairPtr = strPair.ptr()->data();
        writeSafeString(pairPtr + 0u, entry.nameA);
        writeSafeString(pairPtr + 8u, entry.nameB);
        const u32 result = callU32(0x03a91538u, pairPtr, pairPtr + 8u, entry.factoryFn,
                                   entry.kindFlag, entry.objSize);
        writeGuestU32(entry.dstGlobal, result);
    }
}

inline void initParameterListNode(u8* paramBase, u32 nameAddr, u32 labelAddr, u32 typeAddr,
                                  u8* parentObj) {
    botw::GuestLocal<std::array<u8, 24>> strs{};
    u8* strsPtr = strs.ptr()->data();
    writeSafeString(strsPtr + 0u, nameAddr);
    writeSafeString(strsPtr + 8u, labelAddr);
    writeSafeString(strsPtr + 16u, typeAddr);
    callVoid(0x03acfdfcu, paramBase, strsPtr + 0u, strsPtr + 8u, strsPtr + 16u, parentObj);
}

inline void initTypedParamObj(u8* self, u8* argObj, u32 typeId, u32 vtbl94, u32 vtbl10,
                              u32 vtbl34) {
    callVoid(0x03aca5a8u, self, typeId, argObj);
    writeU32(self + 0x94u, vtbl94);
    writeU32(self + 0x10u, vtbl10);
    writeU32(self + 0x34u, vtbl34);
}

inline void initRenderBufferTexture(u8* self) {
    callVoid(0x03a7e618u, self + 8u, 1u, 0x14u, 1u, 1u, 1u, 1u, 0u, 0u, 1u);

    botw::GuestLocal<std::array<u8, 24>> blocks{};
    u8* tmpPtr = blocks.ptr()->data();
    u8* copyPtr = tmpPtr + 12u;
    copyWord3(tmpPtr, self + 0xbcu);

    s32 alignVal = static_cast<s32>(readU32(self + 0x58u));
    if (alignVal < 0x20) {
        alignVal = 0x20;
    }
    callVoid(0x03a4d6fcu, tmpPtr, static_cast<u32>(alignVal));
    copyWord3(copyPtr, tmpPtr);
    callVoid(0x03a7e6f8u, self + 8u, copyPtr, 0u);
}

inline void bindCubemapUbosAndDraw(u8* drawCtx, u8* progPtr, u8* texObj, u8* uboA, u8* uboB) {
    callVoid(0x03a833ecu, uboA, drawCtx, toHostPtr(readU32(progPtr + 0x4cu)), 0xffffffffu, 0u);
    u32 secondUboAddr = readU32(progPtr + 0x4cu);
    if (readU32(progPtr + 0x48u) > 1u) {
        secondUboAddr += 0xcu;
    }
    callVoid(0x03a833ecu, uboB, drawCtx, toHostPtr(secondUboAddr), 0xffffffffu, 0u);

    const u32 globalResMgr = readGuestU32(0x1047ec50u);
    callVoid(0x03a84740u, toHostPtr(globalResMgr + 0x5b0u), drawCtx);

    const u32 globalDrawMgr = readGuestU32(0x1047ebc0u);
    if (readGuestU32(globalDrawMgr + 0x3c8u) != 0u) {
        callVoid(0x040045f0u, readGuestU32(globalDrawMgr + 0x3b8u),
                 readGuestU32(globalDrawMgr + 0x3c8u), readGuestU32(globalDrawMgr + 0x3b4u),
                 readGuestU32(globalDrawMgr + 0x3bcu) + readGuestU32(globalDrawMgr + 0x3c0u), 0u,
                 1u, 0u);
    }

    callVoid(0x03a775ecu, toHostPtr(readU32(texObj + 0x1cu)), drawCtx);
}

} // namespace

namespace agl {

void initShaderArchiveRegistry() {
    static constexpr std::array<TypeRegistryDesc, 5> kEntries{{
        {0x1036552cu, 0x103654b0u, 0x03a9a37cu, 0u, 0xd8u, 0x1059780cu},
        {0x10365490u, 0x103654a0u, 0x03a9a438u, 0u, 0x114u, 0x10597810u},
        {0x1036553cu, 0x103654ccu, 0x03a9a4f4u, 0u, 0x18cu, 0x10597814u},
        {0x10365550u, 0x103654f0u, 0x03a9a5b0u, 0u, 0x134u, 0x10597818u},
        {0x10365508u, 0x10365514u, 0x03a9a66cu, 0u, 0x174u, 0x1059781cu},
    }};
    registerTypeEntries(kEntries);
}

u32 computeParticleMotionSample(f32 timeStep, u8* outVel, u8* outDir, u8* emitterObj, u32 unusedA,
                                u32 unusedB, u8* paramObj) {
    (void)unusedA;
    (void)unusedB;

    const u8* subObj = toHostPtr(readU32(emitterObj + 0x10cu));
    const f32 scaleGlobal = readGuestF32(0x103d336cu);
    const f32 freqScale = readF32(subObj + 0x840u);
    f32 phaseBias = readF32(subObj + 0x848u);
    if (readU8(subObj + 0x839u) != 0u) {
        const f32 scaledStep = timeStep * scaleGlobal;
        phaseBias = scaledStep + scaledStep;
    }

    const u32 seed = readU32(emitterObj + 0x138u);
    writeU32(emitterObj + 0x138u, seed * 0x41c64e6du + 0x3039u);

    const f32 seedFloat = uint32ToF32ViaBias(seed, 0x103c5040u);
    const f32 scaledSeed = seedFloat * readGuestF32(0x103c5048u);
    const f32 phaseAccum = std::fmaf(scaledSeed, freqScale, phaseBias);

    const f32 periodNum = uint32ToF32ViaBias(readGuestU32(0x103d3370u), 0x103c5040u);
    const f32 invScale = periodNum / scaleGlobal;
    const f32 angle = std::fmaf(-freqScale, readGuestF32(0x103c504cu), phaseAccum) * invScale;

    const u64 convRes = callU64(0x0421184cu, angle);
    const u32 lowBits = static_cast<u32>(convRes & 0xffffffffu);
    const u32 tableOff = (lowBits >> 20) & 0xff0u;
    const f32 frac =
        uint32ToF32ViaBias(lowBits & 0x00ffffffu, 0x103c5040u) * readGuestF32(0x103c5050u);

    const u32 tableAddr = 0x103d3794u + tableOff;
    const f32 sinVal = std::fmaf(readGuestF32(tableAddr + 12u), frac, readGuestF32(tableAddr + 8u));
    const f32 cosVal = std::fmaf(readGuestF32(tableAddr + 4u), frac, readGuestF32(tableAddr + 0u));

    const f32 xAmp = readF32(subObj + 0x85cu) * readF32(paramObj + 0x90u);
    const f32 zAmp = readF32(subObj + 0x864u) * readF32(paramObj + 0x98u);
    const f32 yConst = readGuestF32(0x103beab0u);

    writeF32(outVel + 0u, cosVal * xAmp);
    writeF32(outVel + 4u, yConst);
    writeF32(outVel + 8u, sinVal * zAmp);

    const f32 dirScale = readF32(paramObj + 0x6cu);
    writeF32(outDir + 0u, cosVal * dirScale);
    writeF32(outDir + 4u, yConst);
    writeF32(outDir + 8u, sinVal * dirScale);
    return 1u;
}

void updateFogVolumeUniforms(u8* volumeObj) {
    writeU32(volumeObj + 0x1fcu, 0u);
    callVoid(0x03b4af4cu, volumeObj, 0u);

    const u32 stride = readU32(volumeObj + 0x218u);
    const u32 val208 = readU32(volumeObj + 0x208u);
    const u32 val20c = readU32(volumeObj + 0x20cu);
    const u32 val210 = readU32(volumeObj + 0x210u);
    const u32 val214 = readU32(volumeObj + 0x214u);

    const f32 f210 = sint32ToF32ViaBias(static_cast<s32>(val210), 0x103a3fc8u);
    const f32 f208Twice = sint32ToF32ViaBias(static_cast<s32>(val208 * stride * 2u), 0x103a3fc8u);
    const f32 f214Diff = sint32ToF32ViaBias(
        static_cast<s32>(val214 * stride - (val208 - val20c) * stride), 0x103a3fc8u);

    writeF32(volumeObj + 0x1ecu, f210);
    writeF32(volumeObj + 0x1f0u, f208Twice);
    writeF32(volumeObj + 0x1f4u, f214Diff);
    writeF32(volumeObj + 0x1f8u, readGuestF32(0x103a3fc0u));

    callVoid(0x03a83cbcu, volumeObj + 0x1a0u);
    u8* uboCtx = toHostPtr(readU32(volumeObj + 0x1a4u));
    callVoid(0x03a83f6cu, volumeObj + 0x1a0u, uboCtx, 0u, volumeObj + 0x1ccu, 0u, 1u);
    callVoid(0x03a83f6cu, volumeObj + 0x1a0u, uboCtx, 1u, volumeObj + 0x1ecu, 0u, 1u);
    callVoid(0x03a83f6cu, volumeObj + 0x1a0u, uboCtx, 2u, volumeObj + 0x1dcu, 0u, 1u);

    const u32 elemOffset =
        readU32(volumeObj + 0x1acu) * readU8(volumeObj + 0x1c1u) * readU16(volumeObj + 0x1c4u) +
        readU32(volumeObj + 0x1b8u);
    botw::GuestLocal<std::array<u8, 12>> memBlock{};
    u8* blockPtr = memBlock.ptr()->data();
    writeU32(blockPtr + 0u, readU32(volumeObj + 0x1b4u));
    writeU32(blockPtr + 4u, elemOffset);
    writeU32(blockPtr + 8u, readU32(volumeObj + 0x1bcu));
    callVoid(0x03a4d724u, blockPtr, readU32(volumeObj + 0x1a8u));
}

void initDepthOfFieldParams(u8* self, u8* argObj, u8* heap) {
    callVoid(0x03ab6fa0u, self, argObj, 0u, heap);
    initParameterListNode(self + 0x2b4u, 0x10369270u, 0x10369278u, 0x10368bf0u,
                          toHostPtr(readU32(self + 0x18u)));
    writeU8(self + 0x2c0u, 1u);

    botw::GuestLocal<std::array<u8, 8>> listName{};
    writeSafeString(listName.ptr()->data(), 0x1036928cu);
    callVoid(0x03ad425cu, self + 0x124u, toHostPtr(readU32(self + 0x18u)), listName.ptr()->data());
    callVoid(0x03abc33cu, self, 0u);

    writeU32(self + 0x2d4u, readU32(self + 0x2d4u) & 0xfffffff9u);
    writeU32(self + 0x2e8u, readU32(self + 0x2e8u) & 0xfffffeffu);
    writeU32(self + 0x36cu, readU32(self + 0x36cu) & 0xfffffff9u);
    writeU32(self + 0x380u, readU32(self + 0x380u) | 0x100u);
    writeU32(self + 0x388u, (readU32(self + 0x388u) & 0xe000e000u) | 0x01010101u);

    botw::GuestLocal<std::array<u8, 8>> resName{};
    writeSafeString(resName.ptr()->data(), 0x10369280u);
    callVoid(0x03abd63cu, self + 0x400u, argObj, resName.ptr()->data(), heap);
}

void initShaderDebugBuffers(u8* self, u8* heap) {
    callVoid(0x03a4db98u, self + 0xb4u, 4u, heap, 0x40u, 0u);

    botw::GuestLocal<std::array<u8, 12>> tempBlock{};
    callVoid(0x03a4d844u, tempBlock.ptr()->data(), self + 0xb4u, 0u);

    callVoid(0x03a4db98u, self + 0x22cu, 2u, heap, 0x20u, 0u);
    botw::GuestLocal<std::array<u8, 12>> tempBlockB{};
    callVoid(0x03a4d844u, tempBlockB.ptr()->data(), self + 0x22cu, 0u);

    callVoid(0x03a8431cu, self, 1u, heap);

    const u32 ptrBc = readU32(self + 0xbcu);
    if (ptrBc == 0u) {
        u8* mapped = callPtr(0x03a4d8f8u, self + 0xb4u);
        writeU32(mapped, 0u);
    } else {
        const u32 baseAddr = readGuestU32(ptrBc);
        const u32 offset = callU32(0x03a4d8f8u, self + 0xb4u);
        writeGuestU32(baseAddr + offset, 0u);
    }

    botw::GuestLocal<std::array<u8, 12>> blockC{};
    callVoid(0x03a4d844u, blockC.ptr()->data(), self + 0xb4u, 0u);
    callVoid(0x03a84a34u, self + 0xd0u, blockC.ptr()->data(), 4u, 4u);
    callVoid(0x03a84ae4u, self + 0xd0u, 0u, 0x105u, 0u, 0u);
    callVoid(0x03a84518u, self, 0u, self + 0xd0u, 0u);
    callVoid(0x03a8458cu, self);

    botw::GuestLocal<std::array<u8, 12>> blockD{};
    botw::GuestLocal<std::array<u8, 12>> blockDCopy{};
    callVoid(0x03a4d844u, blockD.ptr()->data(), self + 0x22cu, 0u);
    copyWord3(blockDCopy.ptr()->data(), blockD.ptr()->data());
    callVoid(0x03a7588cu, self + 0x248u, blockDCopy.ptr()->data(), 4u, 1u);
    writeU32(self + 0x24cu, 1u);
}

void drawMeshShadowPass(u8* self, u8* drawCtx, u32 passIdx, u8* meshObj, u8* depthState,
                        u32 drawFlags) {
    botw::GuestLocal<std::array<u8, 24>> stateBackup{};
    u8* backupPtr = stateBackup.ptr()->data();
    callVoid(0x030c4190u, backupPtr, depthState);

    const u32 mask = ((passIdx & 0x20u) != 0u) ? 0u : (1u << (passIdx & 0x1fu));
    if ((readU32(meshObj + 0x10u) & mask) != 0u) {
        botw::GuestLocal<std::array<u8, 152>> depthBlendState{};
        u8* statePtr = depthBlendState.ptr()->data();
        callVoid(0x030c0928u, statePtr);
        writeU32(statePtr + 24u, readU32(statePtr + 24u) & 0xfffffeffu);
        writeU32(statePtr + 4u, readU32(statePtr + 4u) & 0xfffffff9u);
        callVoid(0x030c0a80u, statePtr, drawCtx);

        callVoid(0x03b3c094u, self, drawCtx, 0xffffffffu, meshObj + 0x14u, meshObj, self + 8u,
                 drawFlags);
        callVoid(0x030c44ccu, backupPtr, drawCtx, depthState);
        callVoid(0x030c078cu, depthState, drawCtx);

        callVoid(0x030c0928u, statePtr);
        const u32 cur24 = readU32(statePtr + 24u);
        const u32 merged24 = ((cur24 >> 8) & 0xfeu) | readU8(meshObj + 0x70u);
        writeU32(statePtr + 24u, (cur24 & 0xffff00ffu) | ((merged24 & 0xffu) << 8));

        const u32 v74 = readU32(meshObj + 0x74u);
        const u32 v78 = readU32(meshObj + 0x78u);
        const u32 v7c = readU32(meshObj + 0x7cu);
        const u32 cur32 = readU32(statePtr + 32u);
        writeU32(statePtr + 32u, (cur32 & 0xe000e000u) | ((v7c & 7u) << 21) | ((v7c & 7u) << 5) |
                                     ((v78 & 0x1fu) << 24) | ((v78 & 0x1fu) << 8) |
                                     ((v74 & 0x1fu) << 16) | (v74 & 0x1fu));

        const u32 cur4 = readU32(statePtr + 4u);
        writeU32(statePtr + 4u, (cur4 & 0xfffffff9u) | ((readU8(meshObj + 0x68u) & 1u) << 1));

        callVoid(0x030c0a80u, statePtr, drawCtx);
        callVoid(0x03b3c748u, self, drawCtx, 0xffffffffu, meshObj + 0x14u, meshObj, self + 8u);
    }
}

void initPostFxTypeRegistry() {
    static constexpr std::array<TypeRegistryDesc, 4> kEntries{{
        {0x10373dfcu, 0x10373e0cu, 0x03b3124cu, 3u, 0xcc8u, 0x10597b0cu},
        {0x10373e20u, 0x10373e38u, 0x03b31280u, 3u, 0x224u, 0x10597b10u},
        {0x10373da0u, 0x10373dd0u, 0x03b312b4u, 3u, 0xcccu, 0x10597b14u},
        {0x10373db4u, 0x10373d70u, 0x03b312e8u, 3u, 0x224u, 0x10597b18u},
    }};
    registerTypeEntries(kEntries);
}

void initBloomParams(u8* self, u8* argObj, u8* heap) {
    callVoid(0x03aac0a0u, self, argObj, 0u, heap);
    initParameterListNode(self + 0xd30u, 0x10367da0u, 0x10367da8u, 0x10367270u,
                          toHostPtr(readU32(self + 0x18u)));
    writeU8(self + 0xd3cu, 1u);

    botw::GuestLocal<std::array<u8, 8>> listName{};
    writeSafeString(listName.ptr()->data(), 0x10367d9cu);
    callVoid(0x03ad425cu, self + 0x350u, toHostPtr(readU32(self + 0x18u)), listName.ptr()->data());
    callVoid(0x03aa56a4u, self + 0x20u);
    callVoid(0x03aa5e34u, self + 0x20u);
    callVoid(0x03abc33cu, self, 0u);
    callVoid(0x03aa799cu, self, heap);
    callVoid(0x03aa8094u, self, heap);

    botw::GuestLocal<std::array<u8, 8>> resName{};
    writeSafeString(resName.ptr()->data(), 0x10367db0u);
    callVoid(0x03abd63cu, self + 0x674u, argObj, resName.ptr()->data(), heap);
}

void allocUniformBlockMemory(u8* blockObj, u8* heap, u32 param3, u32 param4) {
    const u32 blockSize = callU32(0x03a838b8u, blockObj, param3, param4);
    const u32 vtblAddr = readU32(blockObj + 0x28u);
    const u32 align = callU32(readGuestU32(vtblAddr + 0x24u), blockObj);
    u8* handle = callPtr(0x0308e5a0u, 0x1cu, heap, 4u);

    botw::GuestLocal<std::array<u8, 24>> memBlocks{};
    u8* memBlockPtr = memBlocks.ptr()->data();
    u8* memBlockCopyPtr = memBlockPtr + 12u;

    if (handle == nullptr) {
        callVoid(0x03a4db98u, nullptr, blockSize, heap, align, 2u);
        callVoid(0x03a4d844u, memBlockPtr, nullptr, 0u);
    } else {
        callVoid(0x03a4d9f4u, handle);
        writeU32(handle + 0x18u, 0x10362a60u);
        callVoid(0x03a4db98u, handle, blockSize, heap, align, 2u);
        callVoid(0x03a4d844u, memBlockPtr, handle, 0u);
    }
    writeU8(blockObj + 0x22u, readU8(blockObj + 0x22u) | 2u);

    copyWord3(memBlockCopyPtr, memBlockPtr);
    callVoid(0x03a838dcu, blockObj, memBlockCopyPtr, param3, param4);
}

void initRenderBufferSub(u8* self, u32 unusedArg, u32 val0, u32 val4, const u8* blockInfo,
                         u32 valC8) {
    (void)unusedArg;

    writeU32(self + 0u, val0);
    writeU32(self + 4u, val4);
    callVoid(0x03a4d6c8u, self + 0xacu);
    writeU32(self + 0xb8u, 0u);

    const u32 b0 = readU32(blockInfo + 0u);
    writeU32(self + 0xbcu, b0);
    writeU32(self + 0xc0u, readU32(blockInfo + 4u));
    writeU32(self + 0xc4u, readU32(blockInfo + 8u));
    writeU32(self + 0xc8u, valC8);

    if (b0 != 0u) {
        initRenderBufferTexture(self);
    }

    writeU8(self + 0xa8u, 0u);
    writeU32(self + 0xccu, 0xffffffffu);
    writeU32(self + 0xd0u, 0xffffffffu);
}

void initColorCorrectionParams(u8* self, u8* argObj, u8* heap) {
    callVoid(0x03aa2a90u, self, argObj, 0u, heap);
    initParameterListNode(self + 0x4b0u, 0x103669d0u, 0x103669d8u, 0x10366230u,
                          toHostPtr(readU32(self + 0x18u)));
    writeU8(self + 0x4bcu, 1u);

    botw::GuestLocal<std::array<u8, 8>> listName{};
    writeSafeString(listName.ptr()->data(), 0x103669c0u);
    callVoid(0x03ad425cu, self + 0x320u, toHostPtr(readU32(self + 0x18u)), listName.ptr()->data());
    callVoid(0x03abc33cu, self, 0u);
    callVoid(0x03a9d594u, self + 0x20u);

    botw::GuestLocal<std::array<u8, 8>> resName{};
    writeSafeString(resName.ptr()->data(), 0x103669c8u);
    callVoid(0x03abd63cu, self + 0x4c4u, argObj, resName.ptr()->data(), heap);
}

void drawEnvTexRenderPass(u32 unusedArg, u8* drawCtx, u8* envObj, u8* renderTarget) {
    (void)unusedArg;

    callVoid(0x030c078cu, envObj + 0x180u, drawCtx);
    callVoid(0x030c44ccu, envObj + 0x480u, drawCtx, envObj + 0x180u);

    const u32 shaderMgr = readGuestU32(0x1047ed58u);
    u32 progAddr = 0u;
    if (readGuestU32(shaderMgr + 0x14u) > 0x89u) {
        progAddr = readGuestU32(readGuestU32(shaderMgr + 0x1cu) + 0x224u);
    }
    u8* progPtr = toHostPtr(progAddr);
    callVoid(0x03a7ad10u, progPtr, drawCtx, 1u);

    callVoid(0x03a833ecu, renderTarget + 4u, drawCtx, toHostPtr(readU32(progPtr + 0x4cu)),
             0xffffffffu, 0u);

    const u32 globalResMgr = readGuestU32(0x1047ec50u);
    callVoid(0x03a84740u, toHostPtr(globalResMgr + 0x4fcu), drawCtx);

    const u32 globalDrawMgr = readGuestU32(0x1047ebc0u);
    if (readGuestU32(globalDrawMgr + 0x1d8u) != 0u) {
        callVoid(0x040045f0u, readGuestU32(globalDrawMgr + 0x1c8u),
                 readGuestU32(globalDrawMgr + 0x1d8u), readGuestU32(globalDrawMgr + 0x1c4u),
                 readGuestU32(globalDrawMgr + 0x1ccu) + readGuestU32(globalDrawMgr + 0x1d0u), 0u,
                 1u, 0u);
    }

    callVoid(0x03a77f4cu, toHostPtr(readU32(envObj + 0x1bcu)), drawCtx);
}

void setupLightPrePassTexture(u8* self, u8* argObj, u32 format, u32 width, u32 height, u8* nameCstr,
                              u32 flag) {
    const u32 nameAddr = toGuestAddr(nameCstr);
    writeU32(self + 0x4a0u, nameAddr);

    u8* texMgr = toHostPtr(readGuestU32(0x1047eb9cu));
    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    writeSafeString(nameStr.ptr()->data(), nameAddr);

    const u32 createAddr = (flag == 0u) ? 0x03ac47c0u : 0x03ac4ac0u;
    u8* tex = callPtr(createAddr, texMgr, argObj, nameStr.ptr()->data(), format, width, height, 1u,
                      0u, 0u, 1u, 0u);
    callVoid(0x03ab8c40u, self, argObj, tex);
    writeU8(self + 0x4aau, static_cast<u8>(flag));
    writeU8(self + 0x4a8u, 1u);
}

void drawBloomCombinePass(u8* self, u8* drawCtx, u32 unusedArg, u8* samplerState,
                          u8* uniformBlock) {
    (void)unusedArg;

    if (readU8(self + 0x1b8u) == 0u) {
        return;
    }

    callVoid(0x030c0a80u, self + 0x2e8u, drawCtx);

    botw::GuestLocal<std::array<u8, 24>> stateBackup{};
    u8* backupPtr = stateBackup.ptr()->data();
    callVoid(0x030c4190u, backupPtr, samplerState);
    callVoid(0x030c44ccu, backupPtr, drawCtx, samplerState);
    callVoid(0x030c078cu, samplerState, drawCtx);

    const u32 shaderMgr = readGuestU32(0x1047ed58u);
    u32 progAddr = 0u;
    if (readGuestU32(shaderMgr + 0x14u) > 7u) {
        progAddr = readGuestU32(readGuestU32(shaderMgr + 0x1cu) + 0x1cu);
    }
    u8* progPtr = toHostPtr(progAddr);
    callVoid(0x03a7ad10u, progPtr, drawCtx, 1u);

    botw::GuestLocal<std::array<u8, 16>> bloomParams{};
    u8* bloomPtr = bloomParams.ptr()->data();
    const f32 padVal = readGuestF32(0x10366ee4u);
    writeF32(bloomPtr + 0u, readF32(self + 0x380u));
    writeF32(bloomPtr + 4u, readF32(self + 0x384u));
    writeF32(bloomPtr + 8u, padVal);
    writeF32(bloomPtr + 12u, padVal);

    const u32 uniformLocAddr = readU32(progPtr + 0x34u);
    if (static_cast<s32>(readGuestU32(uniformLocAddr)) != -1) {
        callVoid(0x03a788f8u, toHostPtr(uniformLocAddr), drawCtx, 4u, bloomPtr);
    }

    callVoid(0x03a833ecu, uniformBlock, drawCtx, toHostPtr(readU32(progPtr + 0x4cu)), 0xffffffffu,
             0u);
    u32 secondUboAddr = readU32(progPtr + 0x4cu);
    if (readU32(progPtr + 0x48u) > 1u) {
        secondUboAddr += 0xcu;
    }
    callVoid(0x03a833ecu, self + 0xf28u, drawCtx, toHostPtr(secondUboAddr), 0xffffffffu, 0u);

    const u32 globalResMgr = readGuestU32(0x1047ec50u);
    callVoid(0x03a84740u, toHostPtr(globalResMgr + 0x4fcu), drawCtx);

    const u32 globalDrawMgr = readGuestU32(0x1047ebc0u);
    if (readGuestU32(globalDrawMgr + 0x1d8u) != 0u) {
        callVoid(0x040045f0u, readGuestU32(globalDrawMgr + 0x1c8u),
                 readGuestU32(globalDrawMgr + 0x1d8u), readGuestU32(globalDrawMgr + 0x1c4u),
                 readGuestU32(globalDrawMgr + 0x1ccu) + readGuestU32(globalDrawMgr + 0x1d0u), 0u,
                 1u, 0u);
    }
}

u8* createParamObjType0(u8* self, u8* argObj) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xb8u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    initTypedParamObj(self, argObj, 0u, 0x1036b09cu, 0x1036b0e4u, 0x1036b0f4u);

    u8* paramA = self + 0x98u;
    callVoid(0x03acfe58u, paramA);
    writeU32(paramA + 8u, 0x1036a9acu);
    initParameterListNode(paramA, 0x1036ab00u, 0x1036ab10u, 0x1036a7cau, self + 0x38u);
    writeF32(paramA + 0xcu, readGuestF32(0x1036aafcu));

    u8* paramB = self + 0xa8u;
    callVoid(0x03acfe58u, paramB);
    writeU32(paramB + 8u, 0x1036a91cu);
    initParameterListNode(paramB, 0x1036ab2cu, 0x1036ab3cu, 0x1036a7c9u, self + 0x38u);
    writeU32(paramB + 0xcu, 2u);

    return self;
}

u8* createParamObjType1(u8* self, u8* argObj) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xb8u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    initTypedParamObj(self, argObj, 1u, 0x1036b13cu, 0x1036b184u, 0x1036b194u);

    u8* paramA = self + 0x98u;
    callVoid(0x03acfe58u, paramA);
    writeU32(paramA + 8u, 0x1036a9acu);
    initParameterListNode(paramA, 0x1036ab50u, 0x1036ab60u, 0x1036a7cau, self + 0x38u);
    writeF32(paramA + 0xcu, readGuestF32(0x1036aafcu));

    u8* paramB = self + 0xa8u;
    callVoid(0x03acfe58u, paramB);
    writeU32(paramB + 8u, 0x1036a91cu);
    initParameterListNode(paramB, 0x1036ab7cu, 0x1036ab8cu, 0x1036a7c9u, self + 0x38u);
    writeU32(paramB + 0xcu, 2u);

    return self;
}

u8* createParamObjType6(u8* self, u8* argObj) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xc0u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    initTypedParamObj(self, argObj, 6u, 0x1036affcu, 0x1036b044u, 0x1036b054u);

    u8* paramA = self + 0x98u;
    callVoid(0x03acfe58u, paramA);
    writeU32(paramA + 8u, 0x1036aa3cu);
    initParameterListNode(paramA, 0x1036ac98u, 0x1036aca4u, 0x1036a7cbu, self + 0x38u);
    writeF32(paramA + 0xcu, readGuestF32(0x10549db0u));
    writeF32(paramA + 0x10u, readGuestF32(0x10549db4u));

    u8* paramB = self + 0xacu;
    callVoid(0x03acfe58u, paramB);
    writeU32(paramB + 8u, 0x1036aa3cu);
    initParameterListNode(paramB, 0x1036acb4u, 0x1036acc0u, 0x1036a7cbu, self + 0x38u);
    const f32 defaultVal = readGuestF32(0x1036ac94u);
    writeF32(paramB + 0xcu, defaultVal);
    writeF32(paramB + 0x10u, defaultVal);

    return self;
}

u8* createIndexedParamPair(u8* self, u32 index, u8* paramList) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x28u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<std::array<u8, 268>> strBufA{};
    botw::GuestLocal<std::array<u8, 16>> strsA{};
    u8* strsAPtr = strsA.ptr()->data();
    writeSafeString(strsAPtr + 0u, 0x10373d10u);
    writeSafeString(strsAPtr + 8u, 0x10372cefu);

    u8* formattedA = callPtr(0x03b30628u, strBufA.ptr()->data(), toHostPtr(0x10373d04u), index);
    u8* paramA = self;
    callVoid(0x03acfe58u, paramA);
    writeU32(paramA + 8u, 0x10373174u);
    callVoid(0x03acfdfcu, paramA, formattedA, strsAPtr + 0u, strsAPtr + 8u, paramList);
    writeF32(paramA + 0xcu, readGuestF32(0x10549db0u));
    writeF32(paramA + 0x10u, readGuestF32(0x10549db4u));

    botw::GuestLocal<std::array<u8, 268>> strBufB{};
    botw::GuestLocal<std::array<u8, 16>> strsB{};
    u8* strsBPtr = strsB.ptr()->data();
    writeSafeString(strsBPtr + 0u, 0x10373d34u);
    writeSafeString(strsBPtr + 8u, 0x10372cedu);

    u8* formattedB = callPtr(0x03b30628u, strBufB.ptr()->data(), toHostPtr(0x10373d58u), index);
    u8* paramB = self + 0x14u;
    callVoid(0x03acfe58u, paramB);
    writeU32(paramB + 8u, 0x10373054u);
    callVoid(0x03acfdfcu, paramB, formattedB, strsBPtr + 0u, strsBPtr + 8u, paramList);
    writeU32(paramB + 0xcu, 0u);

    writeU32(self + 0x24u, index);
    return self;
}

void drawCubemapPassB(u32 unused0, u8* drawCtx, u32 unused2, s32 passIdx, u8* texObj, u8* uboA,
                      u8* uboB) {
    (void)unused0;
    (void)unused2;

    callVoid(0x030c078cu, texObj, drawCtx);
    botw::GuestLocal<std::array<u8, 28>> backup{};
    u8* backupRet = callPtr(0x030c4190u, backup.ptr()->data(), texObj);
    callVoid(0x030c44ccu, backupRet, drawCtx, texObj);

    const u32 shaderMgr = readGuestU32(0x1047ed58u);
    u32 mgrArrAddr = 0u;
    if (readGuestU32(shaderMgr + 0x14u) > 0x86u) {
        mgrArrAddr = readGuestU32(readGuestU32(shaderMgr + 0x1cu) + 0x218u);
    }
    const u32 holderAddr = readGuestU32(mgrArrAddr);
    const u32 factor = readGuestU16(readGuestU32(holderAddr + 0x18u) + 0x18u);
    const s32 scaledIdx = static_cast<s32>(factor * static_cast<u32>(passIdx));

    u32 progAddr = 0u;
    if (scaledIdx < 1) {
        progAddr = readGuestU32(holderAddr + 8u);
    } else {
        progAddr = readGuestU32(holderAddr + 0x10u);
        if (static_cast<u32>(scaledIdx) - 1u < readGuestU32(holderAddr + 0xcu)) {
            progAddr += static_cast<u32>(scaledIdx) * 0xacu - 0xacu;
        }
    }
    u8* progPtr = toHostPtr(progAddr);
    callVoid(0x03a7ad10u, progPtr, drawCtx, 1u);

    bindCubemapUbosAndDraw(drawCtx, progPtr, texObj, uboA, uboB);
}

void initDoubleBufferedGpuWork(u8* self, u32 bufSize) {
    writeU32(self + 4u, bufSize);
    const u32 alignedSize = (bufSize + 0x23u) & 0xffffffe0u;

    const u32 bufA = callU32(0x03b5b600u, alignedSize, 0x100u);
    writeU32(self + 8u, bufA);
    u32 bufB = callU32(0x03b5b600u, alignedSize, 0x100u);
    const u32 curA = readU32(self + 8u);
    writeU32(self + 0xcu, bufB);

    if (curA != 0u) {
        if (bufB != 0u) {
            callVoid(0x04004e68u, toHostPtr(curA), alignedSize);
            callVoid(0x04004e68u, toHostPtr(readU32(self + 0xcu)), alignedSize);
            callVoid(0x04211a94u, self + 0x10u, 8u);
            callVoid(0x04211a94u, self + 0x50u, 1u);
            callVoid(0x04211a94u, self + 0x30u, 8u);
            callVoid(0x04211a94u, self + 0x54u, 1u);

            const u32 ptrA = readU32(self + 8u);
            const u32 sz = readU32(self + 4u);
            const u32 ptrB = readU32(self + 0xcu);
            writeU32(self + 0x30u, sz);
            writeU32(self + 0x2cu, ptrA + sz);
            writeU32(self + 0x4cu, ptrB + sz);
            writeU32(self + 0x10u, sz);
            writeU32(self + 0x14u, ptrA);
            writeU32(self + 0x34u, ptrB);

            callVoid(0x040046d0u, 0x40u, toHostPtr(ptrA), alignedSize);
            callVoid(0x040046d0u, 0x40u, toHostPtr(readU32(self + 0x34u)), alignedSize);
            writeU32(self + 0x18u, 0x10u);
            writeU32(self + 0x38u, 0x10u);
            return;
        }
        callVoid(0x03b5b6b8u, toHostPtr(curA), 0u);
        bufB = readU32(self + 0xcu);
        writeU32(self + 8u, 0u);
    }

    if (bufB != 0u) {
        callVoid(0x03b5b6b8u, toHostPtr(bufB), 0u);
        writeU32(self + 0xcu, 0u);
    }
    callVoid(0x03b65330u, self);
    writeU8(self + 0u, 1u);
}

void drawCubemapPassA(u8* self, u8* drawCtx, u32 unused2, u8* texObj, u8* uboA, u8* uboB) {
    (void)unused2;

    callVoid(0x030c078cu, texObj, drawCtx);
    botw::GuestLocal<std::array<u8, 28>> backup{};
    u8* backupRet = callPtr(0x030c4190u, backup.ptr()->data(), texObj);
    callVoid(0x030c44ccu, backupRet, drawCtx, texObj);

    const u32 shaderMgr = readGuestU32(0x1047ed58u);
    u32 progAddr = 0u;
    if (readGuestU32(shaderMgr + 0x14u) > 0x7fu) {
        progAddr = readGuestU32(readGuestU32(shaderMgr + 0x1cu) + 0x1fcu);
    }
    u8* progPtr = toHostPtr(progAddr);
    callVoid(0x03a7ad10u, progPtr, drawCtx, 1u);

    botw::GuestLocal<std::array<u8, 4>> uniformVal{};
    writeU32(uniformVal.ptr()->data(), readU32(self + 0x2b0u));
    const u32 uniformLocAddr = readU32(progPtr + 0x34u);
    if (static_cast<s32>(readGuestU32(uniformLocAddr)) != -1) {
        callVoid(0x03a788f8u, toHostPtr(uniformLocAddr), drawCtx, 4u, uniformVal.ptr()->data());
    }

    bindCubemapUbosAndDraw(drawCtx, progPtr, texObj, uboA, uboB);
}

u32 updateCubemapRenderTarget(u8* self, u8* argObj, u32 slotIdx) {
    u32 entryAddr = readU32(self + 0xcu);
    if (slotIdx < readU32(self + 8u)) {
        entryAddr += slotIdx * 0x610u;
    }
    u8* entryPtr = toHostPtr(entryAddr);
    u8* rtPtr = entryPtr + 0x27cu;

    if (((readU32(self + 4u) >> 6) & 1u) == 0u) {
        callVoid(0x03b00db0u, rtPtr);
        return 0u;
    }

    if (readU8(entryPtr + 0x5b4u) == 0u ||
        readU32(entryPtr + 0x5acu) != readU32(entryPtr + 0x5b8u) ||
        readU32(entryPtr + 0x5b0u) != readU32(entryPtr + 0x5bcu)) {
        callVoid(0x03b00db0u, rtPtr);
        callVoid(0x03b0141cu, rtPtr, argObj, 1u, readU32(entryPtr + 0x5b8u),
                 readU32(entryPtr + 0x5bcu), 0x1036fd7cu, 1u);
        callVoid(0x030c078cu, entryPtr + 0x3fcu, argObj);
        callVoid(0x03a76184u, readGuestF32(0x1036fd64u), entryPtr + 0x3fcu, argObj, 0u, 1u,
                 toHostPtr(0x1054a4fcu), 0u);
        return 1u;
    }
    return 0u;
}

void initRenderBufferMain(u8* self, u8* heap, u32 val0, const u8* vecA, u32 valB8,
                          const u8* blockInfo, u32 valC8) {
    writeU32(self + 0u, val0);

    u8* allocated = callPtr(0x0308e5a0u, 0x69cu, heap, 4u);
    u32 objAddr = 0u;
    if (allocated != nullptr) {
        objAddr = callU32(0x03a84c80u, allocated);
    }
    writeU32(self + 4u, objAddr);

    copyWord3(self + 0xacu, vecA);
    writeU32(self + 0xb8u, valB8);

    const u32 b0 = readU32(blockInfo + 0u);
    writeU32(self + 0xbcu, b0);
    writeU32(self + 0xc0u, readU32(blockInfo + 4u));
    writeU32(self + 0xc4u, readU32(blockInfo + 8u));
    writeU32(self + 0xc8u, valC8);

    if (b0 != 0u) {
        initRenderBufferTexture(self);
    }

    writeU32(self + 0xccu, 0xffffffffu);
    writeU8(self + 0xa8u, 1u);
    writeU32(self + 0xd0u, 0xffffffffu);
}

void drawRadialBlurPass(u8* self, u8* drawCtx, const u8* viewportRect, u8* samplerState) {
    if (readU8(self + 0x6b8u) == 0u) {
        return;
    }
    if ((static_cast<s32>(readU32(self + 0x198u)) <= 0 || readU32(self + 0x194u) == 0u) &&
        readU8(self + 0x75cu) == 0u) {
        return;
    }
    if (readU8(self + 0x6b9u) == 0u || readU32(self + 0x360u) == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 152>> stateObj{};
    u8* statePtr = stateObj.ptr()->data();
    callVoid(0x030c0928u, statePtr);
    writeU32(statePtr + 24u, readU32(statePtr + 24u) & 0xfffffeffu);
    writeU32(statePtr + 4u, readU32(statePtr + 4u) & 0xfffffffdu);
    callVoid(0x030c0a80u, statePtr, drawCtx);
    callVoid(0x030c44ccu, samplerState, drawCtx, viewportRect);

    botw::GuestLocal<std::array<u8, 384>> uniformScope{};
    u8* scopePtr = uniformScope.ptr()->data();
    callVoid(0x03a83008u, scopePtr, toHostPtr(readU32(self + 0x360u)));

    botw::GuestLocal<std::array<u8, 8>> uvScale{};
    u8* uvScalePtr = uvScale.ptr()->data();
    writeF32(uvScalePtr + 0u, readF32(viewportRect + 0u) /
                                  (readF32(viewportRect + 16u) - readF32(viewportRect + 8u)));
    writeF32(uvScalePtr + 4u, readF32(viewportRect + 4u) /
                                  (readF32(viewportRect + 20u) - readF32(viewportRect + 12u)));
    callVoid(0x03ac5e84u, drawCtx, scopePtr, samplerState, uvScalePtr, toHostPtr(0x10549db0u));
}

BOTW_EXPORT(0x03a99f54, &initShaderArchiveRegistry);
BOTW_EXPORT(0x03b6f390, &computeParticleMotionSample);
BOTW_EXPORT(0x03b4afbc, &updateFogVolumeUniforms);
BOTW_EXPORT(0x03ab4f4c, &initDepthOfFieldParams);
BOTW_EXPORT(0x03b38718, &initShaderDebugBuffers);
BOTW_EXPORT(0x03b3d09c, &drawMeshShadowPass);
BOTW_EXPORT(0x03b2fff0, &initPostFxTypeRegistry);
BOTW_EXPORT(0x03aa843c, &initBloomParams);
BOTW_EXPORT(0x03a83958, &allocUniformBlockMemory);
BOTW_EXPORT(0x03a8f250, &initRenderBufferSub);
BOTW_EXPORT(0x03a9e82c, &initColorCorrectionParams);
BOTW_EXPORT(0x03ab9018, &drawEnvTexRenderPass);
BOTW_EXPORT(0x03ab8f18, &setupLightPrePassTexture);
BOTW_EXPORT(0x03aa4dc8, &drawBloomCombinePass);
BOTW_EXPORT(0x03aca7f0, &createParamObjType0);
BOTW_EXPORT(0x03aca97c, &createParamObjType1);
BOTW_EXPORT(0x03acb204, &createParamObjType6);
BOTW_EXPORT(0x03b2fa74, &createIndexedParamPair);
BOTW_EXPORT(0x03b07c5c, &drawCubemapPassB);
BOTW_EXPORT(0x03b65398, &initDoubleBufferedGpuWork);
BOTW_EXPORT(0x03b02b24, &drawCubemapPassA);
BOTW_EXPORT(0x03b015d8, &updateCubemapRenderTarget);
BOTW_EXPORT(0x03a8f120, &initRenderBufferMain);
BOTW_EXPORT(0x03ac96c0, &drawRadialBlurPass);

} // namespace agl
