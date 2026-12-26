#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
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

[[maybe_unused]] inline u32 uintToHalfFloatBits(f32 val) { return callU32(0x03c21e80u, val); }

[[maybe_unused]] inline u32 updateHalfFloatField(u32 halfBits, u8* dst) {
    return callU32(0x03c225d0u, halfBits, dst);
}

[[maybe_unused]] inline f32 uint32ToF32ViaBias(u32 val, u32 biasDoubleAddr) {
    const f64 d = std::bit_cast<f64>(0x4330000000000000ull | static_cast<u64>(val));
    return static_cast<f32>(d - readGuestF64(biasDoubleAddr));
}

template <size_t Channels>
[[maybe_unused]] inline void
processAudioRingBuffer(u8* ringObj, const std::array<u8*, Channels>& ioChPtrs, s32 sampleCount) {
    const u32 writeIdx = readU32(ringObj + 0x40u);
    const u32 byteCount = static_cast<u32>(sampleCount << 2);
    const u32 ringByteOff = writeIdx * 4u;
    const u32 totalSamples = static_cast<u32>(sampleCount) * readU32(ringObj + 0x38u);
    const u8* ringArray = toHostPtr(readU32(ringObj + 0x34u));

    for (size_t i = 0; i < Channels; ++i) {
        const u32 chAddr = readU32(ringArray + i * 4u);
        callVoid(0x04004e68u, toHostPtr(chAddr + ringByteOff), byteCount);
    }
    for (size_t i = 0; i < Channels; ++i) {
        const u32 chAddr = readU32(ringArray + i * 4u);
        callVoid(0x04004fd0u, toHostPtr(chAddr + ringByteOff), ioChPtrs[i], byteCount, 0u);
    }

    u32 nextWrite = writeIdx + static_cast<u32>(sampleCount);
    if (totalSamples <= nextWrite) {
        nextWrite = 0u;
    }
    writeU32(ringObj + 0x40u, nextWrite);

    const u32 bufferedCount = readU32(ringObj + 0x4cu);
    const u32 delayThreshold = readU32(ringObj + 0x3cu);
    if (bufferedCount < delayThreshold) {
        writeU32(ringObj + 0x4cu, bufferedCount + 1u);
    }

    const u32 markerIdx = readU32(ringObj + 0x48u);
    for (size_t i = 0; i < Channels; ++i) {
        callVoid(0x04004e68u, ioChPtrs[i], byteCount);
    }

    const u32 readIdx = readU32(ringObj + 0x44u);
    if (markerIdx == readIdx || readU32(ringObj + 0x4cu) < delayThreshold) {
        for (size_t i = 0; i < Channels; ++i) {
            callVoid(0x04004fd8u, ioChPtrs[i], 0u, byteCount);
        }
        callVoid(0x03bb62b4u, toHostPtr(readU32(ringObj + 0x30u)), ringObj + 0x14u);
        return;
    }

    for (size_t i = 0; i < Channels; ++i) {
        const u32 chAddr = readU32(ringArray + i * 4u);
        callVoid(0x04004fd0u, ioChPtrs[i], toHostPtr(chAddr + readIdx * 4u), byteCount, 0u);
    }

    const u32 nextRead = readIdx + static_cast<u32>(sampleCount);
    writeU32(ringObj + 0x44u, (nextRead < totalSamples) ? nextRead : 0u);
    callVoid(0x03bb62b4u, toHostPtr(readU32(ringObj + 0x30u)), ringObj + 0x14u);
}

} // namespace

namespace gsys {

void setupModelResourceAndBuffers(u8* self, u8* argObj, u8* modelRes, u8* nameCstr, u8* extParam,
                                  u8 enableFlag, u32 modeFlags) {
    writeU32(self + 0x74u, toGuestAddr(extParam));
    writeU32(self + 0x14u, toGuestAddr(argObj));
    writeU8(self + 0x94u, enableFlag);
    writeU32(self + 0x70u, toGuestAddr(modelRes));

    botw::GuestLocal<std::array<u8, 8>> nameArg{};
    u8* nameArgPtr = nameArg.ptr()->data();
    writeU32(nameArgPtr + 0u, toGuestAddr(nameCstr));
    writeU32(nameArgPtr + 4u, 0x10263910u);
    callVoid(0x030b0cb8u, self + 0x78u, nameArgPtr);

    writeU8(self + 0x9cu, static_cast<u8>(modeFlags));
    writeU8(self + 0x98u, 1u);

    const u32 bufHandle = callU32(readGuestU32(readU32(self + 0xcu) + 0xacu), self, modelRes);
    writeU32(self + 0x3cu, bufHandle);

    const u32 subObjAddr = callU32(readGuestU32(readU32(self + 0xcu) + 0xb4u), self, modelRes);
    writeU32(self + 0x1cu, subObjAddr);
    callVoid(0x03a28460u, toHostPtr(subObjAddr), modeFlags);

    botw::GuestLocal<std::array<u8, 8>> scopeGuard{};
    u8* scopePtr = scopeGuard.ptr()->data();
    callVoid(0x03a3e184u, scopePtr, modelRes);
    callVoid(0x03c47fc4u, scopePtr);

    const u32 resObjAddr = callU32(readGuestU32(readU32(self + 0xcu) + 0xa4u), self, modelRes);
    writeU32(self + 0x18u, resObjAddr);

    if (callU32(readGuestU32(readU32(self + 0xcu) + 0x24u), self) != 0u) {
        const u32 optData = callU32(readGuestU32(readU32(self + 0xcu) + 0xccu), self, modelRes);
        writeU32(self + 0x38u, optData);
    }

    const u32 buildToken = callU32(readGuestU32(readU32(self + 0xcu) + 0xd4u), self, modelRes);
    const u32 extraData = callU32(readGuestU32(readU32(self + 0xcu) + 0xdcu), self, modelRes);
    writeU32(self + 0x40u, extraData);

    callVoid(0x030c08e0u, toHostPtr(readGuestU32(0x1046c92cu)));

    botw::GuestLocal<std::array<u8, 88>> fixedStr{};
    u8* strPtr = fixedStr.ptr()->data();
    writeU32(strPtr + 0u, toGuestAddr(strPtr + 16u));
    writeU32(strPtr + 4u, 0x10263950u);
    writeU32(strPtr + 8u, 0x48u);
    callVoid(0x030b0fbcu, strPtr);
    writeU8(toHostPtr(readU32(strPtr + 0u)), readGuestU8(0x10263a00u));
    writeU32(strPtr + 4u, 0x1035d9d8u);

    const u32 modelLabel = callU32(readGuestU32(readU32(self + 0xcu) + 0x7cu), self);
    callVoid(0x030b0e10u, strPtr, 0x1035daecu, toHostPtr(modelLabel));
    callVoid(readGuestU32(readU32(self + 0xcu) + 0xe4u), self, strPtr, toHostPtr(buildToken));
    callVoid(readGuestU32(readU32(self + 0xcu) + 0xbcu), self, modelRes);
    callVoid(0x030c0900u, toHostPtr(readGuestU32(0x1046c92cu)));

    botw::GuestLocal<std::array<u8, 4>> outCount{};
    writeU32(outCount.ptr()->data(), 0u);
    u8* resObj = toHostPtr(readU32(self + 0x18u));
    callVoid(0x03a3e9e0u, self, toHostPtr(readU32(resObj + 0xcu)), resObj, outCount.ptr()->data());
    callVoid(readGuestU32(readU32(self + 0xcu) + 0x20cu), self, modelRes);
    callVoid(0x03a3eb60u, self);
    callVoid(readGuestU32(readU32(self + 0xcu) + 0xc4u), self);
    callVoid(readGuestU32(readU32(self + 0xcu) + 0xecu), self, modelRes);
    callVoid(0x030c08e0u, toHostPtr(readGuestU32(0x1046c92cu)));
    callVoid(readGuestU32(readU32(self + 0xcu) + 0xf4u), self, modelRes);
    callVoid(0x030c0900u, toHostPtr(readGuestU32(0x1046c92cu)));
    callVoid(readGuestU32(readU32(self + 0xcu) + 0x204u), self, modelRes,
             readU32(outCount.ptr()->data()));
    callVoid(0x03c47fc4u, nullptr);
    callVoid(0x03a3e1d4u, scopePtr, 2u);
}

void initStaticResourcePools() {
    struct PoolDesc {
        u32 nameA;
        u32 nameB;
        u32 fnAddr;
        u32 elemSize;
        u32 dstGlobal;
    };
    static constexpr std::array<PoolDesc, 6> kPools{{
        {0x10354b88u, 0x10354b18u, 0x039f6aecu, 0xcc8u, 0x10595fccu},
        {0x10354b9cu, 0x10354abcu, 0x039f6b24u, 0x224u, 0x10595fd0u},
        {0x10354b30u, 0x10354b48u, 0x039f6b90u, 0xcc8u, 0x10595fd4u},
        {0x10354b68u, 0x10354ad8u, 0x039f6bc8u, 0x224u, 0x10595fd8u},
        {0x10354aacu, 0x10354bb8u, 0x039f6c34u, 0x208u, 0x10595fdcu},
        {0x10354bd4u, 0x10354afcu, 0x039f6c9cu, 0x208u, 0x10595fe0u},
    }};

    for (const auto& desc : kPools) {
        botw::GuestLocal<std::array<u8, 16>> strPair{};
        u8* pairPtr = strPair.ptr()->data();
        writeU32(pairPtr + 0u, desc.nameA);
        writeU32(pairPtr + 4u, 0x10263910u);
        writeU32(pairPtr + 8u, desc.nameB);
        writeU32(pairPtr + 12u, 0x10263910u);
        const u32 result =
            callU32(0x03a91538u, pairPtr, pairPtr + 8u, desc.fnAddr, 3u, desc.elemSize);
        writeGuestU32(desc.dstGlobal, result);
    }
}

void loadAndRegisterResource(u8* mgr, u8* targetObj, u32 pathCstr, u32 archiveName,
                             u32 loadOption) {
    botw::GuestLocal<std::array<u8, 80>> loadArg{};
    u8* loadArgPtr = loadArg.ptr()->data();
    writeU32(loadArgPtr + 0u, 0u);
    writeU32(loadArgPtr + 4u, 0u);
    writeU32(loadArgPtr + 8u, toGuestAddr(loadArgPtr));
    writeU32(loadArgPtr + 12u, 0u);
    callVoid(0x030a594cu, loadArgPtr + 16u);
    writeU32(loadArgPtr + 0x4cu, 0x1027a5dcu);
    writeU32(loadArgPtr + 0x1cu, 0x1027a614u);
    writeU32(loadArgPtr + 0x20u, toGuestAddr(loadArgPtr + 0x2cu));
    writeU32(loadArgPtr + 0x24u, 0x10263950u);
    writeU32(loadArgPtr + 0x28u, 0x20u);
    callVoid(0x030b0fbcu, loadArgPtr + 0x20u);
    writeU8(toHostPtr(readU32(loadArgPtr + 0x20u)), readGuestU8(0x10263a00u));

    botw::GuestLocal<std::array<u8, 36>> resLoadArg{};
    u8* resArgPtr = resLoadArg.ptr()->data();
    writeU32(resArgPtr + 0u, pathCstr);
    writeU32(resArgPtr + 4u, archiveName);
    writeU32(resArgPtr + 8u, archiveName);
    writeU8(resArgPtr + 12u, 0u);
    writeU32(resArgPtr + 16u, 0u);
    writeU32(resArgPtr + 20u, 0x10263a00u);
    writeU32(resArgPtr + 24u, 0x10263910u);
    writeU32(resArgPtr + 28u, loadOption);
    writeU32(resArgPtr + 32u, 4u);

    writeU32(loadArgPtr + 0x1cu, 0x103509dcu);
    writeU32(loadArgPtr + 0x24u, 0x1035067cu);
    writeU32(loadArgPtr + 0x4cu, 0x1035099cu);

    u8* loadedRes = callPtr(0x030b74d4u, loadArgPtr, resArgPtr);
    writeU32(loadArgPtr + 0x1cu, 0x1027a664u);
    callVoid(0x030b6ff0u, loadArgPtr, 0u);

    writeU32(targetObj + 0x29cu, 0xffffffffu);
    callVoid(0x039c1e50u, mgr, targetObj, loadedRes, loadOption);

    botw::GuestLocal<std::array<u8, 12>> lookupRes{};
    u8* lookupPtr = lookupRes.ptr()->data();
    writeU32(lookupPtr + 0u, 0u);
    writeU32(lookupPtr + 8u, 0u);
    if (callU32(0x039c304cu, lookupPtr + 0u, lookupPtr + 8u, loadedRes) != 0u) {
        callVoid(0x03adf318u, lookupPtr + 4u, toHostPtr(readU32(lookupPtr + 0u)));
        callVoid(0x039c3694u, mgr, targetObj, lookupPtr + 4u);
        callVoid(0x039c4ae4u, mgr, targetObj, lookupPtr + 4u);
    }

    const u32 globalResMgr = readGuestU32(0x1046c8f4u);
    if (globalResMgr != 0u) {
        callVoid(0x030b80f0u, toHostPtr(globalResMgr), loadedRes);
    }
    callVoid(0x039be3c0u, mgr, targetObj);
    callVoid(0x039c545cu, mgr);
}

void setRenderLayerShaderParams(u8* owner, u32 p1, u32 p2, u32 p3, u32 p4, u32 p5, u32 p6, u32 p7,
                                u8* p8) {
    u8* inner = toHostPtr(readU32(owner + 4u));
    u8* target = inner + 4u;

    botw::GuestLocal<std::array<u8, 28>> paramStorage{};
    u8* storagePtr = paramStorage.ptr()->data();

    writeU32(storagePtr + 0u, p1);
    callVoid(0x03a83f6cu, target, toHostPtr(readU32(inner + 8u)), 0x1au, storagePtr + 0u, 0u, 1u);
    writeU32(storagePtr + 4u, p2);
    callVoid(0x03a83f6cu, target, toHostPtr(readU32(inner + 8u)), 0x1bu, storagePtr + 4u, 0u, 1u);
    writeU32(storagePtr + 8u, p3);
    callVoid(0x03a83f6cu, target, toHostPtr(readU32(inner + 8u)), 0x1cu, storagePtr + 8u, 0u, 1u);
    writeU32(storagePtr + 12u, p4);
    callVoid(0x03a83f6cu, target, toHostPtr(readU32(inner + 8u)), 0x1du, storagePtr + 12u, 0u, 1u);

    writeF32(storagePtr + 16u, uint32ToF32ViaBias(p5, 0x10356d48u));
    callVoid(0x03a83f6cu, target, toHostPtr(readU32(inner + 8u)), 0x1eu, storagePtr + 16u, 0u, 1u);
    writeF32(storagePtr + 20u, uint32ToF32ViaBias(p6, 0x10356d48u));
    callVoid(0x03a83f6cu, target, toHostPtr(readU32(inner + 8u)), 0x1fu, storagePtr + 20u, 0u, 1u);
    writeF32(storagePtr + 24u, uint32ToF32ViaBias(p7, 0x10356d48u));
    callVoid(0x03a83f6cu, target, toHostPtr(readU32(inner + 8u)), 0x20u, storagePtr + 24u, 0u, 1u);
    callVoid(0x03a83f6cu, target, toHostPtr(readU32(inner + 8u)), 0x21u, p8, 0u, 3u);
}

void destroyRendererResources(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x1cu, 0x103500d8u);
    callVoid(0x0420cd64u, self + 0x1780u, 8u, 0x38u, 0x03a17578u, 0u, 0u);
    callVoid(0x0420cd64u, self + 0x15c0u, 8u, 0x38u, 0x03a17578u, 0u, 0u);
    callVoid(0x0420cd64u, self + 0x12a8u, 8u, 0x58u, 0x03a17550u, 0u, 0u);
    callVoid(0x0420cd64u, self + 0xf88u, 2u, 0x90u, 0x03a175c8u, 0u, 0u);
    callVoid(0x0420cd64u, self + 0xf38u, 4u, 0x10u, 0x03a175b4u, 0u, 0u);
    callVoid(0x0420cd64u, self + 0xe08u, 4u, 0x1cu, 0x03a17630u, 0u, 0u);
    callVoid(0x0420cd64u, self + 0xca8u, 2u, 0x10u, 0x03a1758cu, 0u, 0u);
    callVoid(0x0420cd64u, self + 0xc28u, 3u, 0x10u, 0x03a1758cu, 0u, 0u);
    callVoid(0x0420cd64u, self + 0x6f4u, 0x2au, 0x10u, 0x03a17564u, 0u, 0u);
    callVoid(0x0420cd64u, self + 0x454u, 0x2au, 0x10u, 0x03a17564u, 0u, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void updatePostEffectResources(u8* holderPtr, u8* param2) {
    u8* state = toHostPtr(readU32(holderPtr));
    const u32 mode = readU32(state + 4u);
    u8* ctx = state + 0x10u;

    if (mode == 0u) {
        writeU32(state + 0xf0u, callU32(0x03a4e588u, ctx, param2, toHostPtr(readU32(state + 0xf0u)),
                                        toHostPtr(readU32(state + 0xecu))));
        writeU32(state + 0xf8u, callU32(0x03a4e5ccu, ctx, param2, toHostPtr(readU32(state + 0xf8u)),
                                        toHostPtr(readU32(state + 0xf4u))));
        writeU32(state + 0x110u,
                 callU32(0x03a4e610u, ctx, param2, toHostPtr(readU32(state + 0x110u)),
                         toHostPtr(readU32(state + 0x10cu))));
        writeU32(state + 0x118u,
                 callU32(0x03a4e654u, ctx, param2, toHostPtr(readU32(state + 0x118u)),
                         toHostPtr(readU32(state + 0x114u))));
        writeU32(state + 0x108u, callU32(0x03a4dec4u, ctx, toHostPtr(readU32(state + 0x108u))));
        writeU32(state + 0xe4u, callU32(0x03a4dec4u, ctx, toHostPtr(readU32(state + 0xe4u))));
    } else if (mode == 1u) {
        writeU32(state + 0xc4u, callU32(0x03a4e588u, ctx, param2, toHostPtr(readU32(state + 0xc4u)),
                                        toHostPtr(readU32(state + 0xc0u))));
        writeU32(state + 0xccu, callU32(0x03a4e5ccu, ctx, param2, toHostPtr(readU32(state + 0xccu)),
                                        toHostPtr(readU32(state + 0xc8u))));
        writeU32(state + 0xe4u, callU32(0x03a4e610u, ctx, param2, toHostPtr(readU32(state + 0xe4u)),
                                        toHostPtr(readU32(state + 0xe0u))));
        writeU32(state + 0xdcu, callU32(0x03a4dec4u, ctx, toHostPtr(readU32(state + 0xdcu))));
        writeU32(state + 0xb8u, callU32(0x03a4dec4u, ctx, toHostPtr(readU32(state + 0xb8u))));
    } else if (mode == 2u) {
        writeU32(state + 0x74u, callU32(0x03a4e588u, ctx, param2, toHostPtr(readU32(state + 0x74u)),
                                        toHostPtr(readU32(state + 0x70u))));
        writeU32(state + 0x7cu, callU32(0x03a4e5ccu, ctx, param2, toHostPtr(readU32(state + 0x7cu)),
                                        toHostPtr(readU32(state + 0x78u))));
        writeU32(state + 0x94u, callU32(0x03a4e610u, ctx, param2, toHostPtr(readU32(state + 0x94u)),
                                        toHostPtr(readU32(state + 0x90u))));
        writeU32(state + 0x8cu, callU32(0x03a4dec4u, ctx, toHostPtr(readU32(state + 0x8cu))));
        writeU32(state + 0x60u, callU32(0x03a4dec4u, ctx, toHostPtr(readU32(state + 0x60u))));
        writeU32(state + 0x68u, callU32(0x03a4dec4u, ctx, toHostPtr(readU32(state + 0x68u))));
    }
}

void loadShaderArchiveResource(u8* outPtr, u32 loadOption, u32 pathCstr, u32 archiveName) {
    botw::GuestLocal<std::array<u8, 80>> loadArg{};
    u8* loadArgPtr = loadArg.ptr()->data();
    writeU32(loadArgPtr + 0u, 0u);
    writeU32(loadArgPtr + 4u, 0u);
    writeU32(loadArgPtr + 8u, toGuestAddr(loadArgPtr));
    writeU32(loadArgPtr + 12u, 0u);
    callVoid(0x030a594cu, loadArgPtr + 16u);
    writeU32(loadArgPtr + 0x4cu, 0x1027a5dcu);
    writeU32(loadArgPtr + 0x1cu, 0x1027a614u);
    writeU32(loadArgPtr + 0x20u, toGuestAddr(loadArgPtr + 0x2cu));
    writeU32(loadArgPtr + 0x24u, 0x10263950u);
    writeU32(loadArgPtr + 0x28u, 0x20u);
    callVoid(0x030b0fbcu, loadArgPtr + 0x20u);
    writeU8(toHostPtr(readU32(loadArgPtr + 0x20u)), readGuestU8(0x10263a00u));

    botw::GuestLocal<std::array<u8, 36>> resLoadArg{};
    u8* resArgPtr = resLoadArg.ptr()->data();
    writeU32(resArgPtr + 0u, pathCstr);
    writeU32(resArgPtr + 4u, archiveName);
    writeU32(resArgPtr + 8u, archiveName);
    writeU8(resArgPtr + 12u, 0u);
    writeU32(resArgPtr + 16u, toGuestAddr(loadArgPtr));
    writeU32(resArgPtr + 20u, 0x10263a00u);
    writeU32(resArgPtr + 24u, 0x10263910u);
    writeU32(resArgPtr + 28u, loadOption);
    writeU32(resArgPtr + 32u, 0x20u);

    writeU32(loadArgPtr + 0x1cu, 0x1035defcu);
    writeU32(loadArgPtr + 0x24u, 0x1035de44u);
    writeU32(loadArgPtr + 0x4cu, 0x1035debcu);

    u8* resObj = callPtr(0x030b81b8u, toHostPtr(readGuestU32(0x1046c8f4u)), resArgPtr);
    if (readGuestU32(0x10486f8cu) == 0u) {
        writeGuestU32(0x10486f8cu, 1u);
        writeGuestU32(0x1049265cu, 0x1035deacu);
    }
    if (resObj == nullptr || callU32(readGuestU32(readU32(resObj) + 0xcu), resObj) == 0u) {
        resObj = nullptr;
    }
    writeU32(outPtr, toGuestAddr(resObj));
    writeU32(loadArgPtr + 0x1cu, 0x1027a664u);
    callVoid(0x030b6ff0u, loadArgPtr, 0u);
}

u8* constructLightMapMgr(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x998u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<std::array<u8, 8>> nameArg{};
    u8* namePtr = nameArg.ptr()->data();
    writeU32(namePtr + 0u, 0x1036217cu);
    writeU32(namePtr + 4u, 0x10263910u);
    callVoid(0x03ad3140u, self, namePtr, 0u);

    writeU32(self + 0x20u, 0x10362340u);
    writeU32(self + 0x18cu, 0x10362330u);

    u8* subPair = self + 0x190u;
    if (toGuestAddr(subPair) == 0u) {
        subPair = callPtr(0x0308e578u, 8u);
    }
    if (subPair != nullptr) {
        writeU32(subPair + 4u, 0u);
        writeU32(subPair + 0u, 0u);
    }

    callVoid(0x03a66bc0u, self + 0x198u);
    callVoid(0x03a66f30u, self + 0x224u);
    callVoid(0x0420cbd8u, self + 0x56cu, 1u, 0xa0u, 0x03a7e38cu);
    callVoid(0x0420cbd8u, self + 0x60cu, 1u, 0x17cu, 0x03a82f34u);
    callVoid(0x0420cbd8u, self + 0x788u, 1u, 0xcu, 0x03a724f4u);

    writeU32(self + 0x794u, 0u);
    writeU32(self + 0x798u, readGuestU32(0x10549dd0u));
    writeU32(self + 0x79cu, readGuestU32(0x10549dd4u));
    writeU32(self + 0x7a8u, readGuestU32(0x1036159cu));
    writeU32(self + 0x7a0u, readGuestU32(0x10549dd8u));
    writeU32(self + 0x7a4u, readGuestU32(0x103615b0u));

    callVoid(0x03abd324u, self + 0x7acu);
    writeU8(self + 0x994u, 0u);

    writeU32(namePtr + 0u, 0x10362190u);
    writeU32(namePtr + 4u, 0x10263910u);
    callVoid(0x03ad425cu, self, self + 0x198u, namePtr);

    writeU32(namePtr + 0u, 0x10362184u);
    writeU32(namePtr + 4u, 0x10263910u);
    callVoid(0x03ad425cu, self, self + 0x224u, namePtr);
    return self;
}

void executeRenderSceneSync(u8* self) {
    u32 syncCtxAddr = 0u;
    if (((readU32(self + 0x30cu) >> 19u) & 1u) != 0u) {
        syncCtxAddr = callU32(0x03a12680u, self);
    }
    writeU32(self + 0x340u, syncCtxAddr);

    botw::GuestLocal<std::array<u8, 8>> sectionLabel{};
    u8* labelPtr = sectionLabel.ptr()->data();
    writeU32(labelPtr + 0u, 0x10358040u);
    writeU32(labelPtr + 4u, 0x10263910u);
    callVoid(0x03a049b4u, toHostPtr(readGuestU32(0x1047e3f8u)), labelPtr, 3u);
    callVoid(0x03a126ccu, self, 0xcu);

    const u32 globalDispMgr = readGuestU32(0x1047ec78u);
    callVoid(0x03ae9bdcu, toHostPtr(globalDispMgr), readU32(self + 0x340u) != 0u ? 1u : 0u);

    const u32 curCtxAddr = readU32(self + 0x340u);
    u8* targetList = toHostPtr(globalDispMgr + 0x2a0u);
    if (curCtxAddr != 0u && callU32(readGuestU32(readU32(targetList) + 0x24u), targetList) != 0u) {
        botw::GuestLocal<std::array<u8, 8>> keyStr{};
        u8* keyPtr = keyStr.ptr()->data();
        writeU32(keyPtr + 0u, 0x1035804cu);
        writeU32(keyPtr + 4u, 0x10263910u);
        callVoid(readGuestU32(0x10263910u + 0x1cu), keyPtr);

        botw::GuestLocal<std::array<u8, 12>> outArgs{};
        u8* outPtr = outArgs.ptr()->data();
        writeU32(outPtr + 0u, 7u);
        writeU32(outPtr + 4u, 0u);
        writeU32(outPtr + 8u, 0u);
        callVoid(0x030cb7dcu, toHostPtr(curCtxAddr), toHostPtr(readU32(keyPtr + 0u)), targetList,
                 outPtr + 0u, outPtr + 4u, outPtr + 8u);
    }

    const u32 globalAudioSync = readGuestU32(0x1047dc04u);
    if (globalAudioSync != 0u) {
        callVoid(0x039945e0u, toHostPtr(globalAudioSync), toHostPtr(readU32(self + 0x340u)));
    }

    const u32 globalEventMgr = readGuestU32(0x1047e3f0u);
    if (globalEventMgr != 0u) {
        callVoid(0x03b67300u, toHostPtr(readGuestU32(globalEventMgr + 0x14u)));
    }

    callVoid(0x03a126ccu, self, 0xdu);

    const u32 finishCtxAddr = readU32(self + 0x340u);
    if (finishCtxAddr != 0u) {
        callVoid(0x030cb940u, toHostPtr(finishCtxAddr));
        callVoid(0x030cbb84u, toHostPtr(finishCtxAddr));
    }

    callVoid(0x03a04a50u, toHostPtr(readGuestU32(0x1047e3f8u)));
    callVoid(0x04005140u);
}

void startWorkerThreadTask(u8* taskObj, u8* workDescPtr, u8* heapPtr) {
    if (readU8(taskObj + 4u) != 0u) {
        return;
    }

    writeU32(taskObj + 0xcu, readU32(workDescPtr));
    writeU32(taskObj + 8u, callU32(0x03bc9aa4u, taskObj));
    writeU32(taskObj + 0x50u, callU32(0x0308e5a0u, 0x6a0u, heapPtr, 8u));
    writeU32(taskObj + 0x54u, callU32(0x0308e5b4u, 0x1000u, heapPtr, 4u));

    const u32 targetCore = readGuestU32(readGuestU32(0x1047f05cu) + 0x58u);
    const u32 curCore = callU32(0x04005070u);

    if (targetCore == readGuestU32(0x1054aba0u + curCore * 4u)) {
        callVoid(0x03bc99a0u, taskObj);
    } else {
        callVoid(0x040050e8u, toHostPtr(0x1059824cu));

        botw::GuestLocal<std::array<u8, 4>> coreAttrArg{};
        writeU32(coreAttrArg.ptr()->data(), targetCore);
        const u8* attrPtr = callPtr(0x03bc9a18u, coreAttrArg.ptr()->data());

        const u32 osThreadAddr = readU32(taskObj + 0x50u);
        const u32 stackTopAddr = readU32(taskObj + 0x54u) + 0x1000u;
        callVoid(0x04005008u, toHostPtr(osThreadAddr), 0x03bc9a54u, 0u, taskObj,
                 toHostPtr(stackTopAddr), 0x1000u, 0x10u, static_cast<u32>(readU16(attrPtr)) | 8u);

        callVoid(readGuestU32(readGuestU32(0x10598248u) + 0x1cu), toHostPtr(0x10598244u));
        callVoid(0x040051a8u, toHostPtr(osThreadAddr), toHostPtr(readGuestU32(0x10598244u)));
        callVoid(0x04005170u, toHostPtr(osThreadAddr));

        botw::GuestLocal<std::array<u8, 4>> coreWaitArg{};
        writeU32(coreWaitArg.ptr()->data(), targetCore);
        const u8* waitPtr = callPtr(0x03bc9a18u, coreWaitArg.ptr()->data());
        callVoid(0x04005200u, toHostPtr(0x1059824cu), readU32(waitPtr + 4u));
    }

    writeU32(taskObj + 0x2cu, readU32(taskObj + 8u));
    writeU32(taskObj + 0x30u, readU32(taskObj + 0xcu));
    callVoid(0x04005298u, taskObj + 0x34u, taskObj + 0x10u, 8u);
    callVoid(0x04005298u, taskObj + 0x3cu, taskObj + 0x18u, 8u);
    writeU32(taskObj + 0x44u, readU32(taskObj + 0x20u));
    callVoid(0x04005298u, taskObj + 0x48u, taskObj + 0x24u, 8u);
    writeU8(taskObj + 4u, 1u);
}

bool compareAndUpdateHalfFloatMatrix(u8* unusedCtx, u8* primaryOut, u8* secondaryOut,
                                     const u8* matPtr, s32 hasFourthCol, s32 checkMode) {
    (void)unusedCtx;
    u32 changed = 0u;

    if (hasFourthCol == 0) {
        changed |=
            updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x00u)), primaryOut + 0x00u);
        changed |=
            updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x04u)), primaryOut + 0x10u);
        changed |=
            updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x18u)), primaryOut + 0x04u);
        changed |=
            updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x1cu)), primaryOut + 0x14u);
        changed |=
            updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x30u)), primaryOut + 0x08u);
        changed |=
            updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x34u)), primaryOut + 0x18u);
        changed |=
            updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x48u)), primaryOut + 0x0cu);
        changed |=
            updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x4cu)), primaryOut + 0x1cu);
        changed |= updateHalfFloatField(0u, primaryOut + 0x20u);
        changed |= updateHalfFloatField(0u, primaryOut + 0x30u);
        changed |= updateHalfFloatField(0u, primaryOut + 0x24u);
        changed |= updateHalfFloatField(0u, primaryOut + 0x34u);
        changed |= updateHalfFloatField(0u, primaryOut + 0x28u);
        changed |= updateHalfFloatField(0u, primaryOut + 0x38u);
        changed |= updateHalfFloatField(0u, primaryOut + 0x2cu);
        changed |= updateHalfFloatField(0u, primaryOut + 0x3cu);
        return changed != 0u;
    }

    changed |=
        updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x18u)), primaryOut + 0x04u);
    changed |=
        updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x1cu)), primaryOut + 0x14u);
    changed |=
        updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x30u)), primaryOut + 0x08u);
    changed |=
        updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x34u)), primaryOut + 0x18u);
    changed |=
        updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x48u)), primaryOut + 0x0cu);
    changed |=
        updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x4cu)), primaryOut + 0x1cu);
    changed |=
        updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x08u)), primaryOut + 0x20u);
    changed |=
        updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x0cu)), primaryOut + 0x30u);
    changed |=
        updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x20u)), primaryOut + 0x24u);
    changed |=
        updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x24u)), primaryOut + 0x34u);
    changed |=
        updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x38u)), primaryOut + 0x28u);
    changed |=
        updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x3cu)), primaryOut + 0x38u);
    changed |=
        updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x50u)), primaryOut + 0x2cu);
    changed |=
        updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x54u)), primaryOut + 0x3cu);

    u8* firstRowTarget = primaryOut;
    if (checkMode != 0) {
        if (readGuestU32(0x1048a8dcu) == 0u) {
            writeGuestU32(0x1048a8dcu, 1u);
            callVoid(0x03c1d184u, toHostPtr(0x10485740u));
            callVoid(0x0420ce6cu, toHostPtr(0x1047f110u));
        }
        if (readGuestU32(0x10485754u) == 2u) {
            firstRowTarget = secondaryOut;
        }
    }

    changed |=
        updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x00u)), firstRowTarget + 0x00u);
    changed |=
        updateHalfFloatField(uintToHalfFloatBits(readF32(matPtr + 0x04u)), firstRowTarget + 0x10u);
    return changed != 0u;
}

void initSoundSubObjectWithDefaults(u8* self, u32 param2) {
    if (readU32(self + 8u) != 0u) {
        return;
    }

    writeU32(self + 8u, callU32(readGuestU32(readU32(self + 0x10u) + 0x2cu), self, param2));
    const u32 cfgHolder = callU32(readGuestU32(readU32(self + 0x10u) + 0x24u), self);
    const u32 cfgBaseAddr = readGuestU32(cfgHolder + 4u);

    u32 resA = callU32(0x03b99f70u, toHostPtr(cfgBaseAddr),
                       toHostPtr(readU32(toHostPtr(readU32(self + 0u)) + 8u)));
    u32 resB = cfgBaseAddr;

    if (resA == 0u) {
        callVoid(readGuestU32(readU32(self + 0x10u) + 0x24u), self);
        resA = 0x104976a4u;
        if (readGuestU32(0x104928d8u) == 0u) {
            writeGuestU32(0x104976ccu, 0u);
            writeGuestU32(0x104976c8u, 0u);
            writeGuestU32(0x104928d8u, 1u);
            writeGuestU32(0x104976bcu, 0u);
            writeGuestU32(0x104976a8u, 0u);
            writeGuestU32(0x104976b4u, 0u);
            writeGuestU32(0x104976acu, 0u);
            writeGuestU32(0x104976b0u, 0u);
            writeGuestU32(0x104976b8u, 0u);
            writeGuestU32(0x104976d0u, 0u);
            writeGuestU32(0x104976c0u, 0u);
            writeGuestU32(0x104976c4u, 0u);
        }
        writeGuestU32(0x104976a4u, 1u);

        resB = 0x104976d4u;
        if (readGuestU32(0x104928d4u) == 0u) {
            writeGuestU32(0x104976d8u, 0u);
            writeGuestU32(0x10497700u, 0u);
            writeGuestU32(0x104928d4u, 1u);
            writeGuestU32(0x104976ecu, 0u);
            writeGuestU32(0x104976d4u, 0u);
            writeGuestU32(0x104976f0u, 0u);
            writeGuestU32(0x10497704u, 0u);
            writeGuestU32(0x1049771cu, 0u);
            writeGuestU32(0x1049772cu, 0u);
            writeGuestU32(0x10497714u, 0u);
            writeGuestU32(0x10497730u, 0u);
            writeGuestU32(0x104976e8u, 0u);
            writeGuestU32(0x104976dcu, 0u);
            writeGuestU32(0x104976f4u, 0u);
            writeGuestU32(0x10497708u, 0u);
            writeGuestU32(0x10497720u, 0u);
            writeGuestU32(0x10497728u, 0u);
            writeGuestU32(0x10497710u, 0u);
            writeGuestU32(0x104976fcu, 0u);
            writeGuestU32(0x104976e4u, 0u);
            writeGuestU32(0x104976e0u, 0u);
            writeGuestU32(0x104976f8u, 0u);
            writeGuestU32(0x1049770cu, 0u);
            writeGuestU32(0x10497718u, 0u);
            writeGuestU32(0x10497724u, 0u);
        }
        writeGuestU8(0x10497734u, 1u);
    }

    callVoid(0x03ba1544u, self, toHostPtr(readU32(self + 8u)), toHostPtr(resA), toHostPtr(resB),
             toHostPtr(cfgBaseAddr + 100u), param2);
}

void exchangeAudioRingBuffers6Ch(u8* ringObj, u8* ch0, u8* ch1, u8* ch2, u8* ch3, u8* ch4, u8* ch5,
                                 s32 sampleCount) {
    processAudioRingBuffer<6>(ringObj, {{ch0, ch1, ch2, ch3, ch4, ch5}}, sampleCount);
}

void exchangeAudioRingBuffers4Ch(u8* ringObj, u8* ch0, u8* ch1, u8* ch2, u8* ch3, s32 sampleCount) {
    processAudioRingBuffer<4>(ringObj, {{ch0, ch1, ch2, ch3}}, sampleCount);
}

void exchangeAudioRingBuffers2Ch(u8* ringObj, u8* ch0, u8* ch1, s32 sampleCount) {
    processAudioRingBuffer<2>(ringObj, {{ch0, ch1}}, sampleCount);
}

void bindEffectShaderAndUniforms(u8* effectObj, u8* drawCtx, u32 param3, s32 passIdx, s32 clearFlag,
                                 u32 param6, u32 param7) {
    if ((readU8(effectObj + 0x15u) & 2u) != 0u) {
        callVoid(0x03c57664u, effectObj, drawCtx, param6, param7);
        callVoid(0x03c580bcu, effectObj, drawCtx);
        return;
    }

    u32 layerVal = static_cast<u32>(readU16(effectObj + 10u) >> 14u);
    if (layerVal > 3u) {
        layerVal = 3u;
    }
    writeU32(drawCtx + 0xb8u, layerVal & 0xffffu);

    const u32 customPtr = readU32(effectObj + 0x10u);
    if (customPtr == 0u) {
        callVoid(0x03c47a80u, drawCtx,
                 static_cast<u32>(readU8(effectObj + 0x14u)) + static_cast<u32>(passIdx * 12));
    } else {
        callVoid(0x03c47ad0u, drawCtx, toHostPtr(customPtr), passIdx);
    }

    if (passIdx != 1) {
        const u32 regLoc = callU32(0x03c479c0u, drawCtx, 8u);
        const f32 fillVal = readGuestF32(0x103dfb60u);
        const f32 wVal = readGuestF32(0x103dfb5cu) * uint32ToF32ViaBias(param3, 0x103dfae0u);

        botw::GuestLocal<std::array<u8, 16>> uniformVec{};
        u8* vecPtr = uniformVec.ptr()->data();
        writeF32(vecPtr + 0u, fillVal);
        writeF32(vecPtr + 4u, fillVal);
        writeF32(vecPtr + 8u, fillVal);
        writeF32(vecPtr + 12u, wVal);
        callVoid(0x04004920u, toHostPtr(regLoc), 4u, vecPtr);
    }

    callVoid(0x03c479d4u, drawCtx);

    if (clearFlag != 0) {
        const u32 regLoc = callU32(0x03c479c0u, drawCtx, 10u);
        botw::GuestLocal<std::array<u8, 16>> zeroVec{};
        u8* zeroPtr = zeroVec.ptr()->data();
        writeU32(zeroPtr + 0u, 0u);
        writeU32(zeroPtr + 4u, 0u);
        writeU32(zeroPtr + 8u, 0u);
        writeU32(zeroPtr + 12u, 0u);
        callVoid(0x04004920u, toHostPtr(regLoc), 4u, zeroPtr);
    }

    callVoid(0x03c57664u, effectObj, drawCtx, param6, param7);
    callVoid(0x03c580bcu, effectObj, drawCtx);
    callVoid(0x03c58344u, effectObj, drawCtx);
    callVoid(0x03c589d8u, effectObj);
}

u32 initAudioBufferNode(u8* self, u32 unusedParam, u8* heapPtr) {
    (void)unusedParam;
    if (readU8(self + 4u) != 0u) {
        return 1u;
    }

    callVoid(readGuestU32(readU32(heapPtr + 0xcu) + 0x84u), heapPtr, 4u);
    u8* node = callPtr(0x0308e5c8u, 0x10u, heapPtr, toHostPtr(0x103c8738u));
    if (node == nullptr) {
        writeU32(self + 0x44u, 0u);
        return 0u;
    }

    u8* listNode = node;
    if (toGuestAddr(listNode) == 0u) {
        listNode = callPtr(0x0308e578u, 0xcu);
    }
    if (listNode != nullptr) {
        const u32 listAddr = toGuestAddr(listNode);
        writeU32(listNode + 0u, listAddr);
        writeU32(listNode + 4u, listAddr);
        writeU32(listNode + 8u, 0u);
    }

    writeU32(node + 0xcu, 0xffffffffu);
    writeU32(self + 0x44u, toGuestAddr(node));

    writeU32(node + 0xcu, 0x174u);
    callVoid(readGuestU32(readU32(heapPtr + 0xcu) + 0x84u), heapPtr, 4u);
    const u32 bufSize = callU32(0x03bc38d8u);
    u8* dataBuf = callPtr(0x0308e5e0u, bufSize, heapPtr, toHostPtr(0x103c8738u));
    writeU32(self + 0x84u, toGuestAddr(dataBuf));
    if (dataBuf == nullptr) {
        callVoid(0x0308e6d0u, toHostPtr(readU32(self + 0x44u)));
        return 0u;
    }

    callVoid(0x03bd6d5cu, self + 0x8cu);
    writeU8(self + 4u, 1u);
    return 1u;
}

u32 resolveAndNotifyShaderArchive(u8* self, u8* paramStr, s32 initSubFlag) {
    botw::GuestLocal<std::array<u8, 36>> searchCtx{};
    u8* searchPtr = searchCtx.ptr()->data();
    callVoid(0x03b3e144u, searchPtr);
    callVoid(0x030b0cb8u, searchPtr + 0u, self + 0x24u);
    callVoid(0x030b0cb8u, searchPtr + 16u, self + 0x24u);
    callVoid(0x030b0cb8u, searchPtr + 24u, paramStr);

    const u32 archiveMgrAddr = readGuestU32(0x1047ed28u);
    u8* archiveMgr = toHostPtr(archiveMgrAddr);
    u8* extNamePtr = self + 0x78u;
    writeU32(searchPtr + 32u, toGuestAddr(extNamePtr));

    const s32 foundIdx = static_cast<s32>(callU32(0x03b3dcecu, archiveMgr, searchPtr));
    if (foundIdx < 0) {
        return 0u;
    }

    callVoid(readGuestU32(readU32(extNamePtr + 4u) + 0x1cu), extNamePtr);

    botw::GuestLocal<std::array<u8, 1036>> fmtBufA{};
    botw::GuestLocal<std::array<u8, 1036>> fmtBufB{};
    callVoid(0x03ad3bdcu, fmtBufB.ptr()->data(), 0x1036c970u, 0x1036c8f8u,
             toHostPtr(readU32(extNamePtr)));
    callVoid(0x03b3dfd8u, archiveMgr, foundIdx);

    callVoid(readGuestU32(readU32(self + 0x28u) + 0x1cu), self + 0x24u);
    callVoid(0x03ad3bdcu, fmtBufA.ptr()->data(), 0x1036c944u, toHostPtr(readU32(self + 0x24u)));
    callVoid(0x030b0cb8u, searchPtr + 24u, fmtBufA.ptr()->data());
    writeU32(searchPtr + 32u, 0u);

    const u32 resolvedIdx = callU32(0x03b3dcecu, archiveMgr, searchPtr);
    if (static_cast<s32>(resolvedIdx) < 0) {
        return 0u;
    }

    const u32 arrCount = readU32(archiveMgr + 0x18u);
    const u32 arrDataAddr = readU32(archiveMgr + 0x1cu);
    const u32 entryAddr =
        (resolvedIdx < arrCount) ? (arrDataAddr + resolvedIdx * 16u) : arrDataAddr;

    botw::GuestLocal<std::array<u8, 12>> handleSlots{};
    u8* slotsPtr = handleSlots.ptr()->data();
    callVoid(0x03adf318u, slotsPtr + 0u, toHostPtr(readGuestU32(entryAddr)));

    if (initSubFlag != 0) {
        const u32 resBase = readU32(slotsPtr + 0u);
        writeU32(slotsPtr + 4u, resBase + readGuestU32(resBase + 0x14u) + 0x30u);
        callVoid(0x03adec00u, slotsPtr + 4u, 0u, 0u);
    }

    writeU32(slotsPtr + 8u, readU32(slotsPtr + 0u));
    callVoid(readGuestU32(readU32(self + 0x20u) + 0x54u), self, slotsPtr + 8u);
    return 1u;
}

u8* constructShadowSystem(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xe20u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03aac034u, self);

    botw::GuestLocal<std::array<u8, 8>> nameArg{};
    u8* namePtr = nameArg.ptr()->data();
    writeU32(namePtr + 0u, 0x10367d44u);
    writeU32(namePtr + 4u, 0x10263910u);
    callVoid(0x03ad3140u, self + 0x350u, namePtr, 0u);

    writeU32(self + 0x1cu, 0x10367e08u);
    writeU32(self + 0x370u, 0x10367e40u);
    writeU32(self + 0x4e0u, 0u);
    writeU32(self + 0x4dcu, 0x10367e30u);
    callVoid(0x03a82f34u, self + 0x4e4u);

    const u32 val700 = readGuestU32(0x10367700u);
    const u32 val790 = readGuestU32(0x10367790u);
    const u32 val6f0 = readGuestU32(0x103676f0u);
    writeU32(self + 0x668u, val700);
    writeU32(self + 0x670u, val790);
    writeU32(self + 0x664u, val700);
    writeU32(self + 0x660u, 0u);
    writeU32(self + 0x66cu, val6f0);

    callVoid(0x03abd324u, self + 0x674u);
    callVoid(0x0420cbd8u, self + 0x85cu, 2u, 0x268u, 0x03aabe28u);

    writeU8(self + 0xd2cu, 1u);
    u8* paramBase = self + 0xd30u;
    if (toGuestAddr(paramBase) == 0u) {
        paramBase = callPtr(0x0308e578u, 0x10u);
    }
    if (paramBase != nullptr) {
        callVoid(0x03acfe58u, paramBase);
        writeU32(paramBase + 8u, 0x10367390u);
    }

    writeU32(namePtr + 0u, 0x10367d5cu);
    writeU32(namePtr + 4u, 0x10263910u);
    callVoid(0x03aa7584u, self + 0xd40u, self, 0u, namePtr);

    writeU32(namePtr + 0u, 0x10367d70u);
    writeU32(namePtr + 4u, 0x10263910u);
    callVoid(0x03aa7584u, self + 0xdb0u, self, 1u, namePtr);

    writeU32(namePtr + 0u, 0x10367d4cu);
    writeU32(namePtr + 4u, 0x10263910u);
    callVoid(0x03b3f408u, self + 0x4dcu, namePtr);
    return self;
}

BOTW_EXPORT(0x03a3ec0c, &setupModelResourceAndBuffers);
BOTW_EXPORT(0x039f63e8, &initStaticResourcePools);
BOTW_EXPORT(0x039c54b0, &loadAndRegisterResource);
BOTW_EXPORT(0x03a0ac2c, &setRenderLayerShaderParams);
BOTW_EXPORT(0x03a17644, &destroyRendererResources);
BOTW_EXPORT(0x03a4decc, &updatePostEffectResources);
BOTW_EXPORT(0x03a42ff0, &loadShaderArchiveResource);
BOTW_EXPORT(0x03a6841c, &constructLightMapMgr);
BOTW_EXPORT(0x03a12720, &executeRenderSceneSync);
BOTW_EXPORT(0x03bc9ad4, &startWorkerThreadTask);
BOTW_EXPORT(0x03c232a4, &compareAndUpdateHalfFloatMatrix);
BOTW_EXPORT(0x03ba1a04, &initSoundSubObjectWithDefaults);
BOTW_EXPORT(0x03bb3e78, &exchangeAudioRingBuffers6Ch);
BOTW_EXPORT(0x03bb3bd8, &exchangeAudioRingBuffers4Ch);
BOTW_EXPORT(0x03bb3a20, &exchangeAudioRingBuffers2Ch);
BOTW_EXPORT(0x03c58dd4, &bindEffectShaderAndUniforms);
BOTW_EXPORT(0x03ba95f4, &initAudioBufferNode);
BOTW_EXPORT(0x03ad37e0, &resolveAndNotifyShaderArchive);
BOTW_EXPORT(0x03aa7804, &constructShadowSystem);

} // namespace gsys
