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

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(p));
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

[[maybe_unused]] inline u32 f32ToU32WithBias(f32 val, u32 biasFloatAddr) {
    const f32 bias = readGuestF32(biasFloatAddr);
    if (val >= bias) {
        return static_cast<u32>(static_cast<s32>(val - bias)) + 0x80000000u;
    }
    return static_cast<u32>(static_cast<s32>(val));
}

[[maybe_unused]] inline void writeSafeString(u8* dst, u32 strAddr) {
    writeU32(dst + 0u, strAddr);
    writeU32(dst + 4u, kSafeStringVtable);
}

[[maybe_unused]] inline void copyWord3(u8* dst, const u8* src) {
    writeU32(dst + 0u, readU32(src + 0u));
    writeU32(dst + 4u, readU32(src + 4u));
    writeU32(dst + 8u, readU32(src + 8u));
}

[[maybe_unused]] inline u8* resolveAndPrepareHeap(u8* baseHeap) {
    u8* heap = baseHeap;
    if (heap == nullptr) {
        heap = callPtr(0x030aa1acu, toHostPtr(readGuestU32(0x1046c8b0u)));
    }
    const u32 vtblAddr = readU32(heap + 0xcu);
    callVoid(readGuestU32(vtblAddr + 0x7cu), heap);
    return heap;
}

[[maybe_unused]] inline void initParameterListNode(u8* paramBase, u32 nameAddr, u32 labelAddr,
                                                   u32 typeAddr, u8* parentObj) {
    botw::GuestLocal<std::array<u8, 24>> strs{};
    u8* strsPtr = strs.ptr()->data();
    writeSafeString(strsPtr + 0u, nameAddr);
    writeSafeString(strsPtr + 8u, labelAddr);
    writeSafeString(strsPtr + 16u, typeAddr);
    callVoid(0x03acfdfcu, paramBase, strsPtr + 0u, strsPtr + 8u, strsPtr + 16u, parentObj);
}

[[maybe_unused]] inline void initParameterU32Node(u8* paramBase, u32 nameAddr, u32 labelAddr,
                                                  u8* parentObj, u32 defaultVal) {
    callVoid(0x03acfe58u, paramBase);
    writeU32(paramBase + 8u, 0x1036a91cu);
    initParameterListNode(paramBase, nameAddr, labelAddr, 0x1036a7c9u, parentObj);
    writeU32(paramBase + 0xcu, defaultVal);
}

[[maybe_unused]] inline void initParameterVec2Node(u8* paramBase, u32 vtblAddr, u32 nameAddr,
                                                   u32 labelAddr, u32 typeAddr, u8* parentObj,
                                                   u32 defaultX, u32 defaultY) {
    callVoid(0x03acfe58u, paramBase);
    writeU32(paramBase + 8u, vtblAddr);
    initParameterListNode(paramBase, nameAddr, labelAddr, typeAddr, parentObj);
    writeU32(paramBase + 0xcu, defaultX);
    writeU32(paramBase + 0x10u, defaultY);
}

[[maybe_unused]] inline void initTexInfoBlock(u8* dstTex, u32 texAddr, u32 format, u32 dim,
                                              u32 mipFlag) {
    callVoid(0x03a7e618u, dstTex, 1u, format, dim, dim, 1u, 1u, mipFlag, 0u, 1u);
    botw::GuestLocal<std::array<u8, 12>> block{};
    copyWord3(block.ptr()->data(), toHostPtr(texAddr));
    callVoid(0x03a7e6f8u, dstTex, block.ptr()->data(), 0u);
}

[[maybe_unused]] inline void resolveNamedParamEntry(u8* targetNode, u8* resHolderPtr,
                                                    u32 nameAddr) {
    botw::GuestLocal<std::array<u8, 4>> resPtrLocal{};
    writeU32(resPtrLocal.ptr()->data(), readU32(resHolderPtr));
    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    writeSafeString(nameStr.ptr()->data(), nameAddr);
    const u32 hash = callU32(0x03acfdbcu, nameStr.ptr()->data());
    const s32 idx = callS32(0x03adea7cu, resPtrLocal.ptr()->data(), hash);
    if (idx == -1) {
        return;
    }
    const u32 resAddr = readU32(resPtrLocal.ptr()->data());
    const u32 entryAddr =
        resAddr + static_cast<u32>(readGuestU16(resAddr + 6u)) * 4u + static_cast<u32>(idx) * 8u;
    if (entryAddr != 0u) {
        botw::GuestLocal<std::array<u8, 4>> entryLocal{};
        writeU32(entryLocal.ptr()->data(), entryAddr);
        callVoid(0x03ad0684u, targetNode, entryLocal.ptr()->data());
    }
}

[[maybe_unused]] inline void copySurfaceTexels(u8* dst, u32 srcAddr) {
    copyWord3(dst, toHostPtr(srcAddr));
}

} // namespace

namespace agl {

void initializeAglGraphicsSystem(u8* config) {
    u8* baseHeap = toHostPtr(readU32(config + 0u));

    u8* heap = resolveAndPrepareHeap(baseHeap);
    callVoid(0x03a53df4u, heap);
    callVoid(0x03a53f7cu, toHostPtr(readGuestU32(0x1047e658u)), heap,
             toHostPtr(readU32(config + 8u)));
    writeGuestU32(readGuestU32(0x1047e658u) + 0x5cu, readU32(config + 0x20u));

    heap = resolveAndPrepareHeap(baseHeap);
    callVoid(0x03a54b94u, heap);
    callVoid(0x03a54cfcu, toHostPtr(readGuestU32(0x1047e660u)), heap, readU32(config + 0x24u),
             readU32(config + 0x28u));

    heap = resolveAndPrepareHeap(baseHeap);
    callVoid(0x03b3e844u, heap);
    callVoid(0x03b3e9f8u, toHostPtr(readGuestU32(0x1047ed30u)), heap,
             toHostPtr(readU32(config + 8u)), readU32(config + 4u), readU32(config + 0xcu));

    heap = resolveAndPrepareHeap(baseHeap);
    callVoid(0x03b3f294u, heap);
    callVoid(0x03b3f4a8u, toHostPtr(readGuestU32(0x1047ed38u)), heap, config + 0x2cu);

    heap = resolveAndPrepareHeap(baseHeap);
    callVoid(0x03b40314u, heap);
    writeGuestU8(readGuestU32(0x1047ed58u) + 0x580u, readU8(config + 0x138u));

    heap = resolveAndPrepareHeap(baseHeap);
    callVoid(0x03ac2adcu, heap);
    callVoid(0x03ac3008u, toHostPtr(readGuestU32(0x1047eb9cu)), readU32(config + 0x10u),
             readU32(config + 0x14u), readU32(config + 0x18u), heap,
             toHostPtr(readU32(config + 8u)));

    heap = resolveAndPrepareHeap(baseHeap);
    callVoid(0x03b4a3c0u, heap);
    callVoid(0x03b4a5b8u, toHostPtr(readGuestU32(0x1047ee64u)), readU32(config + 0x1cu), heap);

    if (readU32(config + 8u) != 0u) {
        callVoid(0x03abc9a4u);
        callVoid(0x03abcb94u, toHostPtr(readGuestU32(0x1047eb84u)),
                 toHostPtr(readU32(config + 8u)));
    }

    heap = resolveAndPrepareHeap(baseHeap);
    callVoid(0x03add81cu, heap);
    callVoid(0x03adda44u, toHostPtr(readGuestU32(0x1047ebc8u)), heap);

    heap = resolveAndPrepareHeap(baseHeap);
    callVoid(0x03ad5cbcu, heap);
    callVoid(0x03adb0e0u, toHostPtr(readGuestU32(0x1047ebc0u)), heap);

    heap = resolveAndPrepareHeap(baseHeap);
    callVoid(0x03ae3fa8u, heap);
    callVoid(0x03ae4124u, toHostPtr(readGuestU32(0x1047ec50u)), heap);

    heap = resolveAndPrepareHeap(baseHeap);
    callVoid(0x03ade42cu, heap);
    callVoid(0x03ade5c8u, toHostPtr(readGuestU32(0x1047ec38u)), heap);

    botw::GuestLocal<std::array<u8, 4>> localFlag{};
    callVoid(0x03b3e108u, localFlag.ptr()->data());
    writeU8(localFlag.ptr()->data(), readU8(config + 0x139u));
    callVoid(0x03b3d840u, baseHeap);
    callVoid(0x03b3da00u, toHostPtr(readGuestU32(0x1047ed28u)), localFlag.ptr()->data(),
             toHostPtr(readU32(config + 8u)));
    writeGuestU8(0x1047e6c0u, 1u);
}

u8* setupLightMapRenderTarget(u8* self, u8* argObj, u32 slotIdx, u32 width, u32 height,
                              u32 updateFlag, u32 mipFlag) {
    u32 entryAddr = readU32(self + 0x14u);
    if (slotIdx < readU32(self + 0x10u)) {
        entryAddr += slotIdx * 0xc64u;
    }
    u8* entryPtr = toHostPtr(entryAddr);
    writeU32(entryPtr + 0xbd0u, readU32(entryPtr + 0xbd0u) | 1u);

    const f32 widthF = uint32ToF32ViaBias(width, 0x1036ed20u);
    const f32 heightF = uint32ToF32ViaBias(height, 0x1036ed20u);
    const f32 minDim = readGuestF32(0x1036ecc4u);

    writeF32(entryPtr + 0x6dcu, widthF);
    writeF32(entryPtr + 0x6e0u, heightF);

    const f32 rectMinX = (widthF <= minDim) ? widthF : minDim;
    const f32 rectMaxX = (widthF <= minDim) ? minDim : widthF;
    const f32 rectMinY = (minDim < heightF) ? minDim : heightF;
    const f32 rectMaxY = (minDim < heightF) ? heightF : minDim;

    writeF32(entryPtr + 0x6e4u, rectMinX);
    writeF32(entryPtr + 0x6e8u, rectMinY);
    writeF32(entryPtr + 0x6ecu, rectMaxX);
    writeF32(entryPtr + 0x6f0u, rectMaxY);

    u8* texMgr = toHostPtr(readGuestU32(0x1047eb9cu));
    botw::GuestLocal<std::array<u8, 8>> texName{};
    writeSafeString(texName.ptr()->data(), 0x1036ed74u);

    const u32 flags4 = readU32(self + 4u);
    if (((flags4 >> 8) & 1u) == 0u) {
        u8* tex = callPtr(0x03ac487cu, texMgr, argObj, texName.ptr()->data(), 0x1du, width, height,
                          1u, 1u, 0u, mipFlag ^ 1u, 1u, 0u);
        writeU32(entryPtr + 0x6d8u, toGuestAddr(tex));
        callVoid(0x03a82dc8u, entryPtr + 0x264u);
        callVoid(0x02f4c3c0u, entryPtr + 0x71cu, tex, readU8(entryPtr + 0x7c2u),
                 readU16(entryPtr + 0x7c0u));
        writeU32(entryPtr + 0x6f8u, entryAddr + 0x71cu);
        writeU32(entryPtr + 0x6fcu, 0u);
    } else if (((flags4 >> 9) & 1u) == 0u) {
        u8* tex = callPtr(0x03ac487cu, texMgr, argObj, texName.ptr()->data(), 0x1au, width, height,
                          1u, 1u, 0u, mipFlag ^ 1u, 1u, 0u);
        writeU32(entryPtr + 0x6d8u, toGuestAddr(tex));
        callVoid(0x03a82dc8u, entryPtr + 0x264u);
        callVoid(0x02f4c3c0u, entryPtr + 0x71cu, tex, 0u, 0u);
        writeU32(entryPtr + 0x6fcu, 0u);
        writeU32(entryPtr + 0x6f8u, entryAddr + 0x71cu);
    } else {
        u8* tex = callPtr(0x03ac487cu, texMgr, argObj, texName.ptr()->data(), 0x1au, width, height,
                          2u, 1u, 0u, mipFlag ^ 1u, 1u, 0u);
        writeU32(entryPtr + 0x6d8u, toGuestAddr(tex));
        callVoid(0x03a82dc8u, entryPtr + 0x264u);
        callVoid(0x02f4c3c0u, entryPtr + 0x71cu, tex, 0u, 0u);
        callVoid(0x02f4c3c0u, entryPtr + 0x874u, tex, 0u, 1u);
        writeU32(entryPtr + 0x6fcu, entryAddr + 0x874u);
        writeU32(entryPtr + 0x6f8u, entryAddr + 0x71cu);
    }

    const u32 flags8 = readU32(self + 8u);
    if ((flags8 & 1u) != 0u) {
        writeU32(self + 8u, flags8 | 2u);
    }
    if (updateFlag != 0u) {
        callVoid(0x03af3e10u, self, argObj, slotIdx);
    }
    return toHostPtr(readU32(entryPtr + 0x6d8u));
}

u32 updateEnvProbeCubemapPass(u8* self, u8* drawCtx, u32 faceIdx, u32 sliceIdx, u32 mipLevel) {
    const u8 flags = readU8(self + 0x698u);
    if (((flags >> 5) & 1u) != 1u) {
        return 0u;
    }

    const u32 shift = mipLevel & 0x3fu;
    u32 dim = (shift < 32u) ? (readU32(self + 0x198u) >> shift) : 0u;
    if (static_cast<s32>(dim) < 1) {
        dim = 1u;
    }
    const u32 scale = (((flags >> 6) & 1u) != 0u) ? 2u : 1u;
    const u32 size = dim * scale;

    if (((flags >> 4) & 1u) != 1u || readU32(self + 0x394u) != size) {
        const u32 depthTexAddr = readU32(self + 0x2d8u);
        if (depthTexAddr != 0u) {
            initTexInfoBlock(self + 0x2e8u, depthTexAddr, 0x3cu, size, 0u);
        }
        const u32 colorTexAddr = readU32(self + 0x234u);
        if (colorTexAddr != 0u) {
            const u8* colorTex = toHostPtr(colorTexAddr);
            initTexInfoBlock(self + 0x238u, colorTexAddr, readU16(colorTex + 0x98u), size,
                             readU8(colorTex + 0x8eu));
        }
    }

    writeU32(self + 0x394u, size);
    writeU32(self + 0x38cu, sliceIdx);
    writeU32(self + 0x388u, faceIdx);
    writeU32(self + 0x390u, mipLevel);

    botw::GuestLocal<std::array<u8, 12>> depthInfo{};
    u8* depthInfoPtr = depthInfo.ptr()->data();
    const bool hasColor = readU32(self + 0x234u) != 0u;
    const bool hasDepth = readU32(self + 0x2d8u) != 0u;

    if (hasDepth) {
        copySurfaceTexels(depthInfoPtr, toGuestAddr(self + 0x2dcu));
    } else {
        writeU32(depthInfoPtr + 0u, 0u);
        writeU32(depthInfoPtr + 4u, 0u);
        writeU32(depthInfoPtr + 8u, 0u);
    }

    u8* targetBuf = hasColor ? (self + 0x238u) : (self + 0x17cu);
    const u32 targetMip = hasColor ? 0u : readU32(self + 0x390u);
    const u32 targetSlice = hasColor ? 0u : (readU32(self + 0x388u) * 6u + readU32(self + 0x38cu));
    u8* depthBuf = hasDepth ? (self + 0x2e8u) : nullptr;

    callVoid(0x03a858ecu, self, drawCtx, targetBuf, targetMip, targetSlice, depthBuf, depthInfoPtr,
             1u);
    writeU8(self + 0x698u, readU8(self + 0x698u) | 0x10u);
    return 1u;
}

u8* createParamObjType4(u8* self, u32 subId) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xe8u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03aca5a8u, self, 4u, subId);
    writeU32(self + 0x94u, 0x1036b1dcu);
    writeU32(self + 0x10u, 0x1036b224u);
    writeU32(self + 0x34u, 0x1036b234u);

    u8* parent = self + 0x38u;
    initParameterU32Node(self + 0x98u, 0x1036ac18u, 0x1036ac20u, parent, 4u);
    initParameterU32Node(self + 0xa8u, 0x1036ac34u, 0x1036ac10u, parent, 0u);
    initParameterU32Node(self + 0xb8u, 0x1036ac40u, 0x1036ac12u, parent, 1u);
    initParameterU32Node(self + 0xc8u, 0x1036ac4cu, 0x1036ac14u, parent, 2u);
    initParameterU32Node(self + 0xd8u, 0x1036ac58u, 0x1036ac16u, parent, 5u);
    return self;
}

u8* constructRadialBlurRenderer(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x7acu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0u, 0x1036a304u);
    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    writeSafeString(nameStr.ptr()->data(), 0x1036a6d4u);
    callVoid(0x03ad3140u, self + 4u, nameStr.ptr()->data(), 0u);

    u8* listNode = self + 0x190u;
    const u32 listNodeAddr = toGuestAddr(listNode);
    writeU32(listNode + 4u, listNodeAddr);
    writeU32(listNode + 8u, 0u);
    writeU32(listNode + 0u, listNodeAddr);

    writeU32(self + 0u, 0x1036a738u);
    writeU32(self + 0x24u, 0x1036a760u);

    callVoid(0x0420cbd8u, self + 0x19cu, 7u, 0xcu, 0x03ac9814u);
    callVoid(0x0420cbd8u, self + 0x1f0u, 7u, 0x24u, 0x03aca018u);

    u8* stateBlock = self + 0x35cu;
    callVoid(0x03a82f34u, stateBlock + 0xcu);
    callVoid(0x03a75964u, stateBlock + 0x188u);
    callVoid(0x03a7732cu, stateBlock + 0x1c8u);
    callVoid(0x03ac54a8u, stateBlock + 0x328u);

    writeU32(self + 0x6bcu, 0u);
    writeU32(self + 0x6b4u, 0u);
    writeU8(self + 0x6b8u, 1u);
    writeU8(self + 0x6bau, 0u);
    writeU8(self + 0x6b9u, 0u);

    callVoid(0x03ad4ed0u, self + 0x6c0u);
    writeU32(self + 0x6d8u, 0x1036a66cu);

    u8* flagParam = self + 0x6dcu;
    callVoid(0x03acfe58u, flagParam);
    writeU32(flagParam + 8u, 0x1036a594u);
    initParameterListNode(flagParam, 0x1036a6dcu, 0x1036a6f4u, 0x1036a2f0u, self + 0x6c0u);
    writeU8(flagParam + 0xcu, 1u);

    callVoid(0x03acb204u, self + 0x6ecu, 0xffffffffu);

    botw::GuestLocal<std::array<u8, 8>> resName{};
    writeSafeString(resName.ptr()->data(), 0x1036a72cu);
    callVoid(0x03b3f408u, self, resName.ptr()->data());

    writeU32(self + 0x6b0u, 0u);
    writeU32(self + 0x6a4u, 0u);
    writeU32(self + 0x364u, 0x1du);
    writeU32(self + 0x500u, toGuestAddr(self + 0x524u));
    writeU8(self + 0x680u, 0u);
    writeU32(self + 0x67cu, 5u);
    writeU32(self + 0x6acu, 0u);
    writeU32(self + 0x6a0u, 0x1du);
    writeU32(self + 0x6a8u, 0u);
    writeU32(self + 0x35cu, 0u);
    writeU32(self + 0x360u, 0u);
    return self;
}

void updateParticleOrbitAttributes(u32 unusedArg, u8* particleSys, s32 particleIdx) {
    (void)unusedArg;

    const u8* subObj = toHostPtr(readU32(particleSys + 0x10cu));
    const u32 attrStrideOff = static_cast<u32>(particleIdx) * 0xb0u;
    u8* posPtr = toHostPtr(readU32(particleSys + 0x144u) + static_cast<u32>(particleIdx) * 0x30u);
    u8* attrPtr = toHostPtr(readU32(particleSys + 0x158u) + attrStrideOff);

    if (readU8(subObj + 0x7d8u) != 0u) {
        const f32 velScale = readF32(subObj + 0x7e8u);
        writeF32(posPtr + 0x10u,
                 std::fmaf(readF32(particleSys + 0x420u), velScale, readF32(posPtr + 0x10u)));
        writeF32(posPtr + 0x14u,
                 std::fmaf(readF32(particleSys + 0x424u), velScale, readF32(posPtr + 0x14u)));
        writeF32(posPtr + 0x18u,
                 std::fmaf(readF32(particleSys + 0x428u), velScale, readF32(posPtr + 0x18u)));
        subObj = toHostPtr(readU32(particleSys + 0x10cu));
    }

    if (readU8(subObj + 0x7d9u) != 0u) {
        botw::GuestLocal<std::array<u8, 12>> outVec{};
        u8* outVecPtr = outVec.ptr()->data();
        const u8* curveOwner = toHostPtr(readU32(particleSys + 0x3b0u));
        callVoid(0x03b5de40u, readF32(particleSys + 0x3c0u), readF32(particleSys + 0x410u),
                 outVecPtr, toHostPtr(readU32(curveOwner + 0x188u)), particleSys + 0x3e0u,
                 particleSys + 0x400u);
        const f32 amp = readF32(toHostPtr(readU32(particleSys + 0x10cu)) + 0x7ecu);
        writeF32(attrPtr + 0u, readF32(outVecPtr + 0u) * amp);
        writeF32(attrPtr + 4u, readF32(outVecPtr + 4u) * amp);
        writeF32(attrPtr + 8u, readF32(outVecPtr + 8u) * amp);
        subObj = toHostPtr(readU32(particleSys + 0x10cu));
    }

    if (readU8(subObj + 0x7dau) != 0u) {
        botw::GuestLocal<std::array<u8, 12>> outRot{};
        u8* outRotPtr = outRot.ptr()->data();
        const u8* curveOwner = toHostPtr(readU32(particleSys + 0x3b0u));
        callVoid(0x03b5ec74u, readF32(particleSys + 0x410u), outRotPtr,
                 toHostPtr(readU32(curveOwner + 0x188u)), particleSys + 0x3f0u,
                 particleSys + 0x400u);
        writeU32(attrPtr + 0x20u, readU32(outRotPtr + 0u));
        writeU32(attrPtr + 0x24u, readU32(outRotPtr + 4u));
        writeU32(attrPtr + 0x28u, readU32(outRotPtr + 8u));
        subObj = toHostPtr(readU32(particleSys + 0x10cu));
    }

    if (readU8(subObj + 0x7dcu) != 0u || readU8(subObj + 0x7deu) != 0u) {
        botw::GuestLocal<std::array<u8, 16>> outColA{};
        u8* outColAPtr = outColA.ptr()->data();
        u8* curveOwner = toHostPtr(readU32(particleSys + 0x3b0u));
        callVoid(0x03b5e234u, readF32(curveOwner + 0x4b4u), readF32(particleSys + 0x3c0u),
                 readF32(particleSys + 0x410u), outColAPtr, toHostPtr(readU32(curveOwner + 0x188u)),
                 particleSys + 0x400u, curveOwner + 0x42cu, curveOwner + 0x484u);
        subObj = toHostPtr(readU32(particleSys + 0x10cu));
        if (readU8(subObj + 0x7dcu) != 0u) {
            writeF32(attrPtr + 0x30u, readF32(outColAPtr + 0u));
            writeF32(attrPtr + 0x34u, readF32(outColAPtr + 4u));
            writeF32(attrPtr + 0x38u, readF32(outColAPtr + 8u));
            subObj = toHostPtr(readU32(particleSys + 0x10cu));
        }
        if (readU8(subObj + 0x7deu) != 0u) {
            writeF32(attrPtr + 0x3cu, readF32(outColAPtr + 12u));
            subObj = toHostPtr(readU32(particleSys + 0x10cu));
        }
    }

    if (readU8(subObj + 0x7ddu) != 0u || readU8(subObj + 0x7dfu) != 0u) {
        botw::GuestLocal<std::array<u8, 16>> outColB{};
        u8* outColBPtr = outColB.ptr()->data();
        u8* curveOwner = toHostPtr(readU32(particleSys + 0x3b0u));
        callVoid(0x03b5e754u, readF32(curveOwner + 0x4b4u), readF32(particleSys + 0x3c0u),
                 readF32(particleSys + 0x410u), outColBPtr, toHostPtr(readU32(curveOwner + 0x188u)),
                 particleSys + 0x400u, curveOwner + 0x43cu, curveOwner + 0x484u);
        subObj = toHostPtr(readU32(particleSys + 0x10cu));
        if (readU8(subObj + 0x7ddu) != 0u) {
            writeF32(attrPtr + 0x40u, readF32(outColBPtr + 0u));
            writeF32(attrPtr + 0x44u, readF32(outColBPtr + 4u));
            writeF32(attrPtr + 0x48u, readF32(outColBPtr + 8u));
            subObj = toHostPtr(readU32(particleSys + 0x10cu));
        }
        if (readU8(subObj + 0x7dfu) != 0u) {
            writeF32(attrPtr + 0x4cu, readF32(outColBPtr + 12u));
        }
    }
}

u8* createParticleEmitterInstance(u8* self, u8* emitterSet, u8* callParam2, u8* callParam3,
                                  s32 lifeOverride) {
    u8* pool = toHostPtr(readU32(self + 0xcu));
    u8* entry = callPtr(0x03b674d4u, pool);
    if (entry == nullptr) {
        return nullptr;
    }

    writeU32(entry + 0x74u, toGuestAddr(self));
    const s32 extSlot = readS32(emitterSet + 0x1a0u);
    if (extSlot != 0) {
        writeU32(entry + 0x2b0u,
                 readU32(self + 0xcu) + 0x15a4u + static_cast<u32>(extSlot - 1) * 0x2cu);
    }

    u8* resData = toHostPtr(readU32(emitterSet + 4u));
    const s32 texIdxA = readS32(resData + 0x92cu);
    const u32 poolAddr = readU32(self + 0xcu);
    if (texIdxA == 0) {
        if (readU8(toHostPtr(poolAddr) + 0x12acu) != 0u) {
            writeU32(entry + 0x2acu, poolAddr + 0x1418u);
        }
    } else if (readU8(toHostPtr(poolAddr + static_cast<u32>(texIdxA)) + 0x12acu) == 0u) {
        callVoid(0x03b5b5acu, toHostPtr(0x103a55e4u));
    } else {
        writeU32(entry + 0x2acu, poolAddr + 0x12b8u + static_cast<u32>(texIdxA + 8) * 0x2cu);
    }

    resData = toHostPtr(readU32(emitterSet + 4u));
    const s32 texIdxB = readS32(resData + 0x968u);
    if (texIdxB > 0) {
        if (readU32(emitterSet + 0x184u) == 0u) {
            callVoid(0x03b5b8e8u, entry, 0x10u);
        } else if (readU8(toHostPtr(readU32(self + 0xcu) + static_cast<u32>(texIdxB)) + 0x12a3u) ==
                   0u) {
            callVoid(0x03b5b5acu, toHostPtr(0x103a5618u));
        } else {
            writeU32(entry + 0x2a8u,
                     readU32(self + 0xcu) + 0x12b8u + static_cast<u32>(texIdxB - 1) * 0x2cu);
        }
    }

    resData = toHostPtr(readU32(emitterSet + 4u));
    callVoid(0x03b568bcu, entry, toHostPtr(readU32(resData + 0x764u)));
    callVoid(0x03b6757cu, toHostPtr(readU32(self + 0xcu)), entry);

    const u32 ok =
        callU32(0x03b579ccu, entry, emitterSet, callParam2, toHostPtr(readU32(self + 0x150u)));
    if (ok != 0u) {
        if (lifeOverride == -1) {
            writeU8(entry + 0u, 0u);
            writeU32(entry + 0x18u, 0xffffffffu);
        } else {
            writeU8(entry + 0u, 1u);
            writeU32(entry + 0x18u, static_cast<u32>(lifeOverride));
        }
        callVoid(0x03b5aaf8u, self, entry, callParam3);
        const u32 nextId = readU32(self + 0x20u);
        writeU32(entry + 0x10u, nextId);
        writeU32(self + 0x20u, nextId + 1u);
        return entry;
    }

    callVoid(0x03b57dccu, entry, static_cast<u32>(readU8(entry + 6u) == 0u));
    callVoid(0x03b67588u, toHostPtr(readU32(self + 0xcu)), entry);
    if (readU8(entry + 6u) != 0u) {
        callVoid(0x03b5b5acu, toHostPtr(0x103a55c8u));
    }
    return nullptr;
}

u8* initTypedParamObjBase(u8* self, u32 typeId, u32 subId) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x98u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 4u, 0u);
    writeU32(self + 8u, toGuestAddr(self));
    writeU32(self + 0u, 0u);
    writeU32(self + 12u, 0u);

    writeU32(self + 0x10u, 0x1036a7dcu);
    callVoid(0x03ad417cu, self + 0x14u);
    writeU32(self + 0x94u, 0x1036ae1cu);
    writeU32(self + 0x34u, 0x1036ae74u);
    writeU32(self + 0x10u, 0x1036ae64u);

    u8* paramObj = self + 0x38u;
    callVoid(0x03ad4ed0u, paramObj);
    writeU32(self + 0x54u, 0u);
    writeU32(self + 0x58u, 0u);
    writeU32(self + 0x5cu, typeId);
    writeU32(self + 0x60u, ((typeId << 8) + 0x100u) | (subId + 1u));

    u8* nodeA = self + 0x64u;
    callVoid(0x03acfe58u, nodeA);
    writeU32(nodeA + 8u, 0x1036a88cu);
    initParameterListNode(nodeA, 0x1036aaccu, 0x1036aad4u, 0x1036a7c8u, paramObj);
    writeU8(nodeA + 0xcu, 0u);

    u8* nodeB = self + 0x74u;
    callVoid(0x03acfe58u, nodeB);
    writeU32(nodeB + 8u, 0x1036a88cu);
    initParameterListNode(nodeB, 0x1036aadcu, 0x1036aadcu, 0x1036a7c8u, paramObj);
    writeU8(nodeB + 0xcu, 0u);

    u8* nodeC = self + 0x84u;
    initParameterU32Node(nodeC, 0x1036aaf0u, 0x1036aaf0u, paramObj, 0xffffffffu);

    botw::GuestLocal<std::array<u8, 8>> objName{};
    writeSafeString(objName.ptr()->data(), 0x1036aae4u);
    callVoid(0x03ad425cu, self + 0x14u, paramObj, objName.ptr()->data());
    return self;
}

u8* constructStaticLightMapMgr(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x3c4u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0u, 0x10372904u);
    botw::GuestLocal<std::array<u8, 8>> baseName{};
    writeSafeString(baseName.ptr()->data(), 0x10372a9cu);
    callVoid(0x03ad3140u, self + 4u, baseName.ptr()->data(), 0u);

    writeU32(self + 0u, 0x10372b2cu);
    writeU32(self + 0x24u, 0x10372b44u);
    writeU32(self + 0x194u, 0u);
    writeU32(self + 0x190u, 0u);
    writeU32(self + 0x198u, 0u);

    callVoid(0x03abd324u, self + 0x19cu);

    u8* paramObj = self + 0x384u;
    callVoid(0x03ad4ed0u, paramObj);
    writeU32(self + 0x39cu, 0x10372a54u);

    u8* enableNode = self + 0x3a0u;
    callVoid(0x03acfe58u, enableNode);
    writeU32(enableNode + 8u, 0x10372934u);
    initParameterListNode(enableNode, 0x10372ac4u, 0x10372aa4u, 0x103728f0u, paramObj);
    writeU8(enableNode + 0xcu, 1u);

    u8* countNode = self + 0x3b0u;
    callVoid(0x03acfe58u, countNode);
    writeU32(countNode + 8u, 0x103729c4u);
    initParameterListNode(countNode, 0x10372ae8u, 0x10372ad0u, 0x103728f1u, paramObj);
    writeU32(countNode + 0xcu, 0u);

    botw::GuestLocal<std::array<u8, 8>> strBuf{};
    writeSafeString(strBuf.ptr()->data(), 0x10372aacu);
    callVoid(0x03ad425cu, self + 4u, paramObj, strBuf.ptr()->data());

    writeSafeString(strBuf.ptr()->data(), 0x10372ab8u);
    callVoid(0x03b3f408u, self, strBuf.ptr()->data());

    writeU8(self + 0x3acu, 1u);
    return self;
}

void initTextureDataFromInfo(u8* self, u8* texInfo, u8* heap) {
    callVoid(0x03a7ffa0u);

    botw::GuestLocal<std::array<u8, 160>> texData{};
    u8* texDataPtr = texData.ptr()->data();
    callVoid(0x03a7e38cu, texDataPtr);

    u32 fmt = readU16(texInfo + 0x98u);
    if (fmt >= 0x2fu && fmt <= 0x3cu) {
        fmt = readGuestU8(0x103629a1u + fmt);
    }
    writeU32(self + 0xcu, fmt);

    s32 width = readS32(texInfo + 0x1cu);
    if (width < 1) {
        width = 1;
    }
    const s32 minHeight = callS32(0x03a7e470u, texInfo);
    s32 height = readS32(texInfo + 0x20u);
    if (height < minHeight) {
        height = minHeight;
    }
    callVoid(0x03a7e618u, texDataPtr, 1u, fmt, static_cast<u32>(width), static_cast<u32>(height),
             1u, 1u, 1u, 0u, 1u);

    if (heap == nullptr) {
        const u32 renderMgrAddr = readGuestU32(0x1047ed30u);
        heap = toHostPtr(readGuestU32(renderMgrAddr + 0x14u));
    }

    const u32 byteSize = readU32(texDataPtr + 0x38u);
    const u32 alignVal = readU32(texDataPtr + 0x50u);
    u8* bufObj = callPtr(0x0308e5a0u, 0x1cu, heap, 4u);
    if (bufObj != nullptr) {
        callVoid(0x03a4d9f4u, bufObj);
        writeU32(bufObj + 0x18u, 0x103629c0u);
    }
    callVoid(0x03a4db98u, bufObj, byteSize, heap, alignVal, 8u);

    botw::GuestLocal<std::array<u8, 12>> allocRange{};
    u8* rangePtr = allocRange.ptr()->data();
    callVoid(0x03a4d844u, rangePtr, bufObj, 0u);
    copyWord3(self, rangePtr);

    botw::GuestLocal<std::array<u8, 12>> texBlock{};
    u8* blockPtr = texBlock.ptr()->data();
    copyWord3(blockPtr, rangePtr);

    callVoid(0x03a7e6f8u, texDataPtr, blockPtr, 0u);
    callVoid(0x02f4c3c0u, self + 0x1d0u, texDataPtr, readU8(self + 0x276u), readU16(self + 0x274u));
    callVoid(0x03a8006cu, self, texDataPtr);
}

void processResShaderTask(u8* self) {
    const u32 targetObjAddr = readU32(self + 0x10u);
    const u32 taskKind = readU32(self + 0xcu);
    if (targetObjAddr == 0u && (taskKind == 0u || taskKind == 4u)) {
        return;
    }

    u8* owner = toHostPtr(readU32(self + 0x14u));
    u8* archiveMgr = toHostPtr(readU32(owner + 0x7b0u));
    botw::GuestLocal<std::array<u8, 16>> strBuf{};
    u8* strPtr = strBuf.ptr()->data();
    callVoid(0x03a4d518u, strPtr);

    if (taskKind < 2u) {
        u8* targetObj = toHostPtr(targetObjAddr);
        const u32 arg = readU32(targetObj + 0x5cu) * 0x102u + 0xffffu;
        if (taskKind == 0u) {
            callVoid(0x03b4f608u, owner, strPtr, targetObj, arg);
        } else {
            callVoid(0x03b4f7d4u, owner, strPtr, targetObj, arg);
        }
    } else if (taskKind < 3u) {
        botw::GuestLocal<std::array<u8, 8>> queryName{};
        writeSafeString(queryName.ptr()->data(), 0x103a407cu);
        const u32 idx = callU32(0x03ae8194u, archiveMgr, strPtr, queryName.ptr()->data(), 0u);
        callVoid(0x03b4ea14u, owner, strPtr);
        u8* resData = callPtr(0x03ae82f0u, archiveMgr, strPtr, idx);
        callVoid(0x03b4eb48u, owner, strPtr, resData, 0u);
    } else if (taskKind == 3u) {
        botw::GuestLocal<std::array<u8, 8>> queryName{};
        writeSafeString(queryName.ptr()->data(), 0x103a4064u);
        const u32 idx = callU32(0x03ae8194u, archiveMgr, strPtr, queryName.ptr()->data(), 0x201ffu);
        callVoid(0x03b4eeccu, owner, strPtr);
        u8* resData = callPtr(0x03ae82f0u, archiveMgr, strPtr, idx);
        callVoid(0x03b4eb48u, owner, strPtr, resData, 0u);
    } else if (taskKind == 4u) {
        u8* targetObj = toHostPtr(targetObjAddr);
        callVoid(0x03b4f504u, owner, strPtr, targetObj, readU32(targetObj + 0x5cu) + 1u);
    }

    callVoid(0x03a4d5b0u, strPtr, 2u);
}

u8* createParamObjType5(u8* self, u32 subId) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xd4u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03aca5a8u, self, 5u, subId);
    writeU32(self + 0x94u, 0x1036b27cu);
    writeU32(self + 0x34u, 0x1036b2d4u);
    writeU32(self + 0x10u, 0x1036b2c4u);

    u8* parent = self + 0x38u;
    const u32 defX = readGuestU32(0x10549db0u);
    const u32 defY = readGuestU32(0x10549db4u);
    initParameterVec2Node(self + 0x98u, 0x1036aa3cu, 0x1036ac64u, 0x1036ac6cu, 0x1036a7cbu, parent,
                          defX, defY);
    initParameterVec2Node(self + 0xacu, 0x1036aa3cu, 0x1036ac74u, 0x1036ac7cu, 0x1036a7cbu, parent,
                          defX, defY);
    initParameterVec2Node(self + 0xc0u, 0x1036aa3cu, 0x1036ac84u, 0x1036ac8cu, 0x1036a7cbu, parent,
                          defX, defY);
    return self;
}

u8* constructDynamicLightMapMgr(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xa44u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0u, 0x10372bf8u);
    writeU32(self + 4u, 0x10372bc8u);
    callVoid(0x03ad348cu, self + 8u);

    writeU32(self + 0u, 0x10372c54u);
    writeU32(self + 4u, 0x10372c6cu);
    writeU32(self + 0x28u, 0x10372c7cu);

    writeU32(self + 0x198u, 0u);
    writeU32(self + 0x194u, 0u);
    writeU32(self + 0x19cu, 0u);

    callVoid(0x03abd324u, self + 0x1a0u);
    writeU32(self + 0x3b0u, 0u);

    callVoid(0x0420cbd8u, self + 0x3b4u, 2u, 0x1cu, 0x03b293d8u);
    callVoid(0x0420cbd8u, self + 0x3ecu, 2u, 0x15cu, 0x03a84854u);
    callVoid(0x0420cbd8u, self + 0x6a4u, 2u, 0xb4u, 0x03a840fcu);

    callVoid(0x03a7e38cu, self + 0x80cu);
    callVoid(0x03a82f34u, self + 0x8acu);

    writeU32(self + 0xa28u, 0u);
    writeU32(self + 0xa40u, 0u);
    writeU8(self + 0xa3cu, 1u);
    writeU8(self + 0xa3eu, 1u);
    writeU8(self + 0xa3du, 1u);
    writeU8(self + 0xa3fu, 1u);
    writeU32(self + 0xa2cu, 0u);

    botw::GuestLocal<std::array<u8, 8>> resName{};
    writeSafeString(resName.ptr()->data(), 0x10372c24u);
    callVoid(0x03b3f408u, self + 4u, resName.ptr()->data());

    writeU32(self + 0x3acu, 0u);
    writeU32(self + 0x19cu, readU32(self + 0x19cu) | 1u);

    const u32 valA = readGuestU32(0x10372c18u);
    const u32 valB = readGuestU32(0x10372c20u);
    writeU32(self + 0x388u, valA);
    writeU32(self + 0x38cu, valA);
    writeU32(self + 0x390u, valA);
    writeU32(self + 0x394u, valA);
    writeU32(self + 0x398u, valA);
    writeU32(self + 0x39cu, valA);
    writeU32(self + 0x3a0u, valB);
    writeU32(self + 0x3a4u, valB);
    writeU32(self + 0x3a8u, valB);
    return self;
}

u32 createEnvProbeTextures(u8* self, u8* argObj, u32 colorFlag, u32 depthFlag) {
    s32 dim = readS32(self + 0x198u);
    if (dim < 1) {
        dim = 1;
    }

    callVoid(0x03a4d6c8u, self + 0x2dcu);
    u8* texMgr = toHostPtr(readGuestU32(0x1047eb9cu));

    if (colorFlag == 0u) {
        writeU32(self + 0x234u, 0u);
        u32 depthTexAddr = 0u;
        if (depthFlag != 0u) {
            botw::GuestLocal<std::array<u8, 8>> depthName{};
            writeSafeString(depthName.ptr()->data(), 0x10362b9cu);
            u8* depthTex = callPtr(0x03ac47c0u, texMgr, argObj, depthName.ptr()->data(), 0x3cu,
                                   static_cast<u32>(dim), static_cast<u32>(dim), 1u, self + 0x2dcu,
                                   0u, 1u, 0u);
            depthTexAddr = toGuestAddr(depthTex);
        }
        writeU32(self + 0x2d8u, depthTexAddr);
    } else {
        writeU8(self + 0x698u, readU8(self + 0x698u) | 0x40u);
        const u32 doubledDim = static_cast<u32>(dim) << 1;

        botw::GuestLocal<std::array<u8, 8>> colorName{};
        writeSafeString(colorName.ptr()->data(), 0x10362b84u);
        u8* colorTex = callPtr(0x03ac47c0u, texMgr, argObj, colorName.ptr()->data(),
                               readU16(self + 0x214u), doubledDim, doubledDim, 1u, 0u, 0u, 1u, 0u);
        writeU32(self + 0x234u, toGuestAddr(colorTex));

        u32 depthTexAddr = 0u;
        if (depthFlag != 0u) {
            botw::GuestLocal<std::array<u8, 8>> depthName{};
            writeSafeString(depthName.ptr()->data(), 0x10362b9cu);
            u8* depthTex = callPtr(0x03ac47c0u, texMgr, argObj, depthName.ptr()->data(), 0x3cu,
                                   doubledDim, doubledDim, 1u, self + 0x2dcu, 0u, 1u, 0u);
            depthTexAddr = toGuestAddr(depthTex);
        }
        writeU32(self + 0x2d8u, depthTexAddr);
    }

    const u8 flags = readU8(self + 0x698u) | 8u;
    writeU8(self + 0x698u, flags);
    if (depthFlag == 0u || readU32(self + 0x2d8u) != 0u) {
        writeU8(self + 0x698u, flags | 0x20u);
    }
    writeU32(self + 0x394u, 0xffffffffu);
    return (readU8(self + 0x698u) >> 5) & 1u;
}

BOTW_EXPORT(0x03a750b0, &initializeAglGraphicsSystem);
BOTW_EXPORT(0x03af3f74, &setupLightMapRenderTarget);
BOTW_EXPORT(0x03a85ad0, &updateEnvProbeCubemapPass);
BOTW_EXPORT(0x03acad64, &createParamObjType4);
BOTW_EXPORT(0x03ac946c, &constructRadialBlurRenderer);
BOTW_EXPORT(0x03b6eae4, &updateParticleOrbitAttributes);
BOTW_EXPORT(0x03b5abc0, &createParticleEmitterInstance);
BOTW_EXPORT(0x03aca5a8, &initTypedParamObjBase);
BOTW_EXPORT(0x03b27228, &constructStaticLightMapMgr);
BOTW_EXPORT(0x03a80078, &initTextureDataFromInfo);
BOTW_EXPORT(0x03b4b4f0, &processResShaderTask);
BOTW_EXPORT(0x03acb010, &createParamObjType5);
BOTW_EXPORT(0x03b28234, &constructDynamicLightMapMgr);
BOTW_EXPORT(0x03a85688, &createEnvProbeTextures);

} // namespace agl
