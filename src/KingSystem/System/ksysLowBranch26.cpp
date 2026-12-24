#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cmath>
#include <cstdint>
#include <type_traits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;

[[maybe_unused]] constexpr u32 kOperatorNewAddr = 0x0308e578u;
[[maybe_unused]] constexpr u32 kOperatorDeleteAddr = 0x0308e6d0u;
[[maybe_unused]] constexpr u32 kSafeStringCopyAddr = 0x030b0cb8u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringAssureTermAddr = 0x030b0fbcu;
[[maybe_unused]] constexpr u32 kOsBlockMoveAddr = 0x04004fd0u;
[[maybe_unused]] constexpr u32 kGhsArrayConstructAddr = 0x0420cbd8u;
[[maybe_unused]] constexpr u32 kGhsArrayDestroyAddr = 0x0420cd64u;
[[maybe_unused]] constexpr u32 kGhsArrayPreInitAddr = 0x04211384u;

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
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

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline s16 readGuestS16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s16>(*botw::guest_to_host<botw::be<s16>>(addr));
#else
    (void)addr;
    return 0;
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

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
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

[[maybe_unused]] inline u32 toGuestAddr(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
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

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline s16 readS16(const u8* p) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeS16(u8* p, s16 v) { *reinterpret_cast<botw::be<s16>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, const u8* v) {
    *reinterpret_cast<botw::gptr<u8>*>(p) = const_cast<u8*>(v);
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

template <typename... Args> [[maybe_unused]] inline s64 callS64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0ll;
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

template <typename R, typename... Args>
[[maybe_unused]] inline R vcallAt(const u8* obj, u32 vptrOff, u32 slotOff, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    const u32 vtbl = readU32(obj + vptrOff);
    const u32 fnAddr = readGuestU32(vtbl + slotOff);
    return botw::abi::call<R>(fnAddr, const_cast<u8*>(obj), std::forward<Args>(args)...);
#else
    (void)obj;
    (void)vptrOff;
    (void)slotOff;
    ((void)args, ...);
    if constexpr (!std::is_void_v<R>) {
        return R{};
    }
#endif
}

[[maybe_unused]] inline void initSafeString(u8* buf, u32 cstrAddr) {
    writeU32(buf + 0x00u, cstrAddr);
    writeU32(buf + 0x04u, kSafeStringVtblAddr);
}

[[maybe_unused]] inline void copyToFixedSafeString(u8* fixedStr, u8* srcSafeStr) {
    u8* const dst = readPtr(fixedStr + 0x00u);
    vcallAt<void>(srcSafeStr, 0x04u, 0x1cu);
    u8* const src = readPtr(srcSafeStr + 0x00u);
    if (dst == src) {
        return;
    }
    vcallAt<void>(srcSafeStr, 0x04u, 0x1cu);
    const u8 nul = readGuestU8(kNullCharAddr);
    const u8* scan = readPtr(srcSafeStr + 0x00u);
    s32 len = 0;
    while (*scan != nul) {
        ++len;
        ++scan;
        if (len > 0x80000) {
            len = 0;
            break;
        }
    }
    const s32 bufSize = readS32(fixedStr + 0x08u);
    if (bufSize <= len) {
        len = bufSize - 1;
    }
    callVoid(kOsBlockMoveAddr, dst, src, static_cast<u32>(len), 0u);
    writeU8(dst + len, nul);
}

[[maybe_unused]] inline u8* constructFixedStringWrapper(u8* self, u8* srcSafeStr, u32 baseVtbl,
                                                        u32 derivedVtbl) {
    if (self == nullptr) {
        self = callPtr(kOperatorNewAddr, 0x2cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    u8* baseStr = self;
    if (baseStr != nullptr || (baseStr = callPtr(kOperatorNewAddr, 0x2cu)) != nullptr) {
        u8* bufStr = baseStr;
        if (bufStr != nullptr || (bufStr = callPtr(kOperatorNewAddr, 0x0cu)) != nullptr) {
            u8* safeStr = bufStr;
            if (safeStr != nullptr || (safeStr = callPtr(kOperatorNewAddr, 8u)) != nullptr) {
                writePtr(safeStr + 0x00u, baseStr + 0x0cu);
                writeU32(safeStr + 0x04u, kSafeStringVtblAddr);
            }
            writeU32(bufStr + 0x08u, 0x20u);
            writeU32(bufStr + 0x04u, kBufferedSafeStringVtblAddr);
            callVoid(kBufferedSafeStringAssureTermAddr, bufStr);
        }
        writeU32(baseStr + 0x04u, baseVtbl);
        copyToFixedSafeString(baseStr, srcSafeStr);
    }
    writeU32(self + 0x04u, derivedVtbl);
    return self;
}

[[maybe_unused]] inline void initDisplayLayerBlock(u8* block) {
    callVoid(kGhsArrayConstructAddr, block + 0x24u, 0x13u, 0x10u, 0x036cecc4u);
    callVoid(kGhsArrayConstructAddr, block + 0x154u, 0x13u, 1u, 0x036cf360u);
    callVoid(kGhsArrayConstructAddr, block + 0x168u, 0x1du, 0x10u, 0x036cf39cu);
    callVoid(kGhsArrayConstructAddr, block + 0x338u, 0x1du, 0x2cu, 0x03a83618u);
    callVoid(kGhsArrayConstructAddr, block + 0x834u, 0x13u, 0x60u, 0x036cf3fcu);
    callVoid(kGhsArrayConstructAddr, block + 0xf54u, 0x13u, 0x108u, 0x036cf454u);
}

[[maybe_unused]] inline u32 resolveGuardedActorHandle(const u8* slotSpec, u8* handleOut,
                                                      u32 rttiStrAddr) {
    writeU8(handleOut + 0x00u, 0u);
    writeU32(handleOut + 0x04u, 0u);
    writeU8(handleOut + 0x08u, 0u);
    if (readS32(slotSpec + 0x04u) == -1) {
        return callU32(0x031f9dc0u, handleOut, nullptr);
    }
    u8* const lock = callPtr(0x0378d87cu, readU32(slotSpec + 0x00u));
    u8* actor = callPtr(0x0378d8dcu, readU32(slotSpec + 0x00u), readU32(slotSpec + 0x04u),
                        readU8(slotSpec + 0x08u));
    u32 res = 0u;
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, rttiStrAddr);
        }
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            actor = nullptr;
        }
        res = callU32(0x031f9dc0u, handleOut, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    return res;
}

[[maybe_unused]] inline void resolveSlotHandleUnchecked(const u8* baseSlots, u32 slotIdx,
                                                        const u8* fallbackNeg1Check,
                                                        u8* handleOut) {
    writeU8(handleOut + 0x08u, 0u);
    writeU8(handleOut + 0x00u, 0u);
    writeU32(handleOut + 0x04u, 0u);
    const u8* slot = (slotIdx < 6u) ? (baseSlots + slotIdx * 0x0cu) : baseSlots;
    if (slotIdx < 6u) {
        if (readS32(slot + 0x04u) == -1) {
            callVoid(0x031f9dc0u, handleOut, nullptr);
            return;
        }
    } else {
        if (readS32(fallbackNeg1Check) == -1) {
            callVoid(0x031f9dc0u, handleOut, nullptr);
            return;
        }
    }
    u8* const lock = callPtr(0x0378d87cu, readU32(slot + 0x00u));
    u8* actor =
        callPtr(0x0378d8dcu, readU32(slot + 0x00u), readU32(slot + 0x04u), readU8(slot + 0x08u));
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, 0x102a22b0u);
        }
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            actor = nullptr;
        }
        callVoid(0x031f9dc0u, handleOut, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
}

[[maybe_unused]] inline void releaseXLinkEventHandle(u8* eventPtr, u32 strAddr) {
    u8* const owner = readPtr(eventPtr + 0x10u);
    u8* const subName = readPtr(readPtr(eventPtr + 0x14u));
    callVoid(0x03b9f470u, owner, guestPtr(strAddr), subName);
    callVoid(0x03ba12a8u, owner, eventPtr, guestPtr(strAddr), readPtr(readPtr(eventPtr + 0x14u)));
    callVoid(0x03b95ad8u, eventPtr, 0xffffffffu);
}

} // namespace

namespace ksys {

u8* constructRenderManager_036c15b4(u8* self) {
    if (self == nullptr) {
        self = callPtr(kOperatorNewAddr, 0x5410u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x24u, 0u);
    writeU32(self + 0x28u, 0u);
    writeU32(self + 0x20u, 0u);
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x2cu, 0u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x04u, 0u);

    callVoid(kGhsArrayPreInitAddr, self + 0x30u, 0x9ccu);
    callVoid(kGhsArrayConstructAddr, self + 0x30u, 0x13u, 0x84u, 0x036cf2b8u);
    callVoid(kGhsArrayConstructAddr, self + 0x9fcu, 0x13u, 0x2cu, 0x03a83618u);

    callVoid(kGhsArrayPreInitAddr, self + 0xd40u, 0x22ecu);
    u8* blockA = self + 0xd40u;
    if (blockA != nullptr || (blockA = callPtr(kOperatorNewAddr, 0x22ecu)) != nullptr) {
        initDisplayLayerBlock(blockA);
    }

    callVoid(kGhsArrayPreInitAddr, self + 0x302cu, 0x22ecu);
    u8* blockB = self + 0x302cu;
    if (blockB != nullptr || (blockB = callPtr(kOperatorNewAddr, 0x22ecu)) != nullptr) {
        initDisplayLayerBlock(blockB);
    }

    u8* subPair = self + 0x5318u;
    if (subPair != nullptr || (subPair = callPtr(kOperatorNewAddr, 8u)) != nullptr) {
        writeU32(subPair + 0x04u, 0u);
        writeU32(subPair + 0x00u, 0u);
    }

    writeU32(self + 0x5320u, 0u);
    callVoid(kGhsArrayPreInitAddr, self + 0x5324u, 0x30u);
    callVoid(kGhsArrayConstructAddr, self + 0x5324u, 3u, 0x10u, 0x036cf39cu);
    callVoid(kGhsArrayConstructAddr, self + 0x5354u, 3u, 0x2cu, 0x03a83618u);

    writeU32(self + 0x53dcu, readGuestU32(0x10305a04u));
    writeU32(self + 0x53e4u, 0u);
    writeU32(self + 0x53e0u, 0u);

    u8* vec4 = self + 0x53e8u;
    if (vec4 != nullptr || (vec4 = callPtr(kOperatorNewAddr, 0x10u)) != nullptr) {
        const u32 v0 = readGuestU32(0x10305d84u);
        const u32 v1 = readGuestU32(0x10305d88u);
        writeU32(vec4 + 0x00u, v0);
        writeU32(vec4 + 0x08u, v1);
        writeU32(vec4 + 0x04u, v0);
        writeU32(vec4 + 0x0cu, v1);
    }

    writeU8(self + 0x5400u, 0u);
    writeU8(self + 0x5401u, 0u);
    writeU32(self + 0x5404u, 0u);
    writeU32(self + 0x53fcu, 0u);
    writeU32(self + 0x5408u, 0u);
    writeU32(self + 0x53f8u, readGuestU32(0x10305d8cu));

    u8* tailWord = self + 0x540cu;
    if (tailWord != nullptr || (tailWord = callPtr(kOperatorNewAddr, 4u)) != nullptr) {
        writeU32(tailWord, 0u);
    }

    writeU32(self + 0x10u, 0u);
    writeU32(self + 0x14u, 0u);
    return self;
}

u8* constructActorPhysicsSub_033386c0(u8* self, u8* val_0, u32 val_1, u8* nameHolder) {
    if (self == nullptr) {
        self = callPtr(kOperatorNewAddr, 0x38cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03334600u, self, val_0);
    writeU32(self + 0x00u, 0x102b2fd0u);
    callVoid(kGhsArrayConstructAddr, self + 0x314u, 2u, 0x0cu, 0x0333ad08u);
    callVoid(kGhsArrayConstructAddr, self + 0x32cu, 2u, 0x0cu, 0x0333ad08u);
    callVoid(kGhsArrayConstructAddr, self + 0x344u, 2u, 0x10u, 0x0333b09cu);

    const u32 initVal = readGuestU32(0x102b2f74u);
    writeU32(self + 0x370u, initVal);
    writeU32(self + 0x36cu, initVal);

    u8* const maskArrayBase = self + 0x374u;
    u8* maskInit = maskArrayBase;
    if (maskInit != nullptr || (maskInit = callPtr(kOperatorNewAddr, 0x14u)) != nullptr) {
        writeU32(maskInit + 0x10u, 0x102b2f44u);
        callVoid(kGhsArrayPreInitAddr, maskInit, 0x10u);
        callVoid(kGhsArrayConstructAddr, maskInit, 2u, 8u, 0x0333ad34u);
    }

    writeU32(self + 0x388u, val_1);

    constexpr std::array<u32, 4> kMaskTags = {8u, 10u, 2u, 12u};
    for (u32 i = 0u; i < 4u; ++i) {
        botw::GuestLocal<botw::be<u32>> tagIdxBuf(kMaskTags[i]);
        const u32 slotIdx = callU32(0x0332ebe4u, tagIdxBuf.ptr());
        botw::GuestLocal<botw::be<u32>> tagMaskBuf(kMaskTags[i]);
        const u32 mask = callU32(0x0332ec0cu, tagMaskBuf.ptr());
        u8* const target = (slotIdx < 2u) ? (maskArrayBase + slotIdx * 8u) : maskArrayBase;
        writeU32(target, readU32(target) | mask);
    }

    botw::GuestLocal<std::array<u8, 8>> keyStrA{};
    initSafeString(keyStrA.ptr()->data(), 0x102b2f78u);
    writeU32(self + 0x364u, callU32(0x03812978u, nameHolder, keyStrA.ptr()->data()));

    botw::GuestLocal<std::array<u8, 8>> keyStrB{};
    initSafeString(keyStrB.ptr()->data(), 0x102b2f88u);
    writeU32(self + 0x368u, callU32(0x03812978u, nameHolder, keyStrB.ptr()->data()));

    return self;
}

u32 checkActorPlacementNear_0330b474(u8* self, u8* strArg, const u8* slotSpec) {
    botw::GuestLocal<std::array<u8, 12>> handleBuf{};
    writeU8(handleBuf.ptr()->data() + 0x00u, 0u);
    writeU8(handleBuf.ptr()->data() + 0x08u, 0u);
    writeU32(handleBuf.ptr()->data() + 0x04u, 0u);

    if (readS32(slotSpec + 0x04u) == -1) {
        callVoid(0x031f9dc0u, handleBuf.ptr()->data(), nullptr);
        callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
        return 0u;
    }

    const u32 resolved = resolveGuardedActorHandle(slotSpec, handleBuf.ptr()->data(), 0x102ade9cu);
    if (resolved != 0u) {
        botw::GuestLocal<std::array<u8, 8>> nameStr{};
        initSafeString(nameStr.ptr()->data(), kNullCharAddr);
        callVoid(0x0339c384u, nameStr.ptr()->data(), slotSpec);
        if (callS32(0x036297a0u, nameStr.ptr()->data(), strArg, 0x2cu) != 0) {
            u8* const mtx = callPtr(0x030e3a9cu, handleBuf.ptr()->data());
            botw::GuestLocal<std::array<u8, 12>> posVec{};
            writeU32(posVec.ptr()->data() + 0x00u, readU32(mtx + 0x0cu));
            writeU32(posVec.ptr()->data() + 0x04u, readU32(mtx + 0x1cu));
            writeU32(posVec.ptr()->data() + 0x08u, readU32(mtx + 0x2cu));

            botw::GuestLocal<std::array<u8, 12>> queryObj{};
            botw::GuestLocal<std::array<u8, 16>> queryArg{};
            callVoid(0x0347d69cu, readGuestF32(0x102adec4u), readGuestPtr(0x1046fe50u),
                     queryObj.ptr()->data(), queryArg.ptr()->data(), posVec.ptr()->data());
            if (callS32(0x03473414u, queryObj.ptr()->data()) != 0) {
                u8* subObj = nullptr;
                if (self != nullptr) {
                    subObj = readPtr(self + 0x2cu);
                }
                u32 valA = callU32(0x03465f34u, self);
                u32 valB = callU32(0x03473bc0u, queryObj.ptr()->data());
                bool matched = false;
                if (subObj == nullptr) {
                    botw::GuestLocal<botw::be<u32>> valABuf(valA);
                    const f32 dist = callF32(0x03465f94u, valABuf.ptr(), valB);
                    matched = !(readGuestF32(0x102adef0u) < std::fabs(dist));
                } else {
                    botw::GuestLocal<botw::be<u32>> outFlag(0u);
                    matched = (vcallAt<s32>(subObj, 0x00u, 0x24u, self, valB, nullptr,
                                            outFlag.ptr()) != 0);
                }
                if (matched) {
                    callVoid(0x0347339cu, queryObj.ptr()->data(), 2u);
                    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
                    return 1u;
                }
            }
            callVoid(0x0347339cu, queryObj.ptr()->data(), 2u);
        }
    }
    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
    return 0u;
}

void drawModelShadowPass_036cc900(u8* self, const u8* modelWrap, s32 passType, u32 extraArg) {
    if (readU32(self + 0x5320u) == 0u) {
        return;
    }

    u8* const sysRoot = readGuestPtr(0x1047bf14u);
    u8* const mgr = readPtr(readPtr(readPtr(sysRoot + 0x2c0u) + 0x2dcu));

    botw::GuestLocal<std::array<u8, 64>> drawPacket{};
    u8* const pkt = drawPacket.ptr()->data();

    writeU32(pkt + 0x00u, 0x0000ffffu);
    writeU32(pkt + 0x04u, 0x036d25fcu);
    writeU32(pkt + 0x10u, static_cast<u32>(passType));
    writeU32(pkt + 0x14u, extraArg);

    u8* targetBuf = nullptr;
    if (passType == 0) {
        targetBuf = readPtr(mgr + 0x08u);
        writeU32(pkt + 0x0cu, readU32(modelWrap));
        callVoid(0x03a7acecu, targetBuf);
        const u32 count0 = readU32(targetBuf + 0x38u);
        u8* ptr0 = readPtr(targetBuf + 0x3cu);
        if (1u < count0) {
            ptr0 += 0x0cu;
        }
        writePtr(pkt + 0x18u, ptr0);
    } else {
        targetBuf = readPtr(mgr + 0x10u);
        writeU32(pkt + 0x0cu, readU32(modelWrap));
        callVoid(0x03a7acecu, targetBuf);
        const u32 count0 = readU32(targetBuf + 0x38u);
        u8* ptr0 = readPtr(targetBuf + 0x3cu);
        if (1u < count0) {
            ptr0 += 0x0cu;
        }
        writePtr(pkt + 0x18u, ptr0);
    }

    callVoid(0x03a7acecu, targetBuf);
    u8* ptr1 = readPtr(targetBuf + 0x3cu);
    if (2u < readU32(targetBuf + 0x38u)) {
        ptr1 += 0x18u;
    }
    writePtr(pkt + 0x1cu, ptr1);

    callVoid(0x03a7acecu, targetBuf);
    u8* ptr2 = readPtr(targetBuf + 0x3cu);
    if (5u < readU32(targetBuf + 0x38u)) {
        ptr2 += 0x3cu;
    }
    writePtr(pkt + 0x20u, ptr2);

    callVoid(0x03a7acecu, targetBuf);
    u8* ptr3 = readPtr(targetBuf + 0x3cu);
    if (6u < readU32(targetBuf + 0x38u)) {
        ptr3 += 0x48u;
    }
    writePtr(pkt + 0x24u, ptr3);

    writeU32(pkt + 0x38u, 0x0000ffffu);
    writePtr(pkt + 0x28u, pkt + 0x30u);
    writeU32(pkt + 0x30u, 0x10305ce4u);
    writePtr(pkt + 0x34u, pkt + 0x08u);
    writeU32(pkt + 0x3cu, 0x036d25fcu);

    u8* const drawObj = readPtr(readPtr(readPtr(modelWrap)) + 0x14u);
    writePtr(pkt + 0x2cu, drawObj);
    writePtr(pkt + 0x08u, targetBuf);

    u32 flag = 0u;
    if (((readU32(sysRoot + 0x944u) >> 15u) & 1u) != 0u && callS32(0x036f3d10u) != 0) {
        flag = 1u;
    }
    callVoid(0x03a7ad10u, targetBuf, drawObj, flag ^ 1u);
    callVoid(0x036cc610u, self, drawObj, readU32(modelWrap + 0x04u), targetBuf, extraArg);

    u8* resA = readPtr(targetBuf + 0x4cu);
    if (6u < readU32(targetBuf + 0x48u)) {
        resA += 0x48u;
    }
    callVoid(0x03a833ecu, readPtr(readPtr(readPtr(modelWrap)) + 0x38u), drawObj, resA, 6u, 0u);

    u8* resB = readPtr(targetBuf + 0x4cu);
    if (7u < readU32(targetBuf + 0x48u)) {
        resB += 0x54u;
    }
    callVoid(0x03a833ecu, readPtr(readPtr(readPtr(modelWrap)) + 0x4cu), drawObj, resB, 7u, 0u);

    u8* const viewObj = readPtr(readPtr(sysRoot + 0x2c0u) + 0x1e8u);
    vcallAt<void>(viewObj, 0x20u, 0x24u, drawObj);
    callVoid(0x036cbb3cu, self, pkt + 0x0cu);
}

u32 syncSceneSubResources_0359230c(u8* self, u32 val_0) {
    const u8 flags = readU8(self + 0x0cu);
    if ((flags & 1u) != 0u || ((flags >> 1u) & 1u) != 0u) {
        return 1u;
    }

    u8* const mgr = callPtr(0x03591ba0u, self, val_0, val_0);
    u8* const subMgr = readPtr(mgr + 0xf50u);

    botw::GuestLocal<std::array<u8, 12>> listBuf{};
    callVoid(0x0359218cu, subMgr, listBuf.ptr()->data());
    if (callS32(0x0396bf60u, listBuf.ptr()->data()) == 0) {
        return 0u;
    }

    s32 loadedCount = 0;
    const s32 totalCount = callS32(0x035921fcu, subMgr, listBuf.ptr()->data());
    for (s32 idx = 0; idx < totalCount; ++idx) {
        const u32 arrCount = readU32(self + 0x04u);
        u8* item = readPtr(self + 0x08u);
        if (static_cast<u32>(idx) < arrCount) {
            item += static_cast<u32>(idx) * 0x30u;
        }
        if (callS32(0x037e7300u, item) != 0) {
            callVoid(0x037e6bb0u, item, 0u);
            if (callS32(0x037e6128u, item) == 0) {
                writeU8(self + 0x0cu, readU8(self + 0x0cu) | 2u);
                return 1u;
            }
            u8* resObj = callPtr(0x037e61a8u, item);
            if (readGuestU32(0x10486c60u) == 0u) {
                writeGuestU32(0x10486c60u, 1u);
                writeGuestU32(0x10495410u, 0x102e6a7cu);
            }
            if (resObj == nullptr ||
                vcallAt<s32>(resObj, 0x00u, 0x0cu, guestPtr(0x10495410u)) == 0) {
                resObj = nullptr;
            }
            botw::GuestLocal<std::array<u8, 8>> nameStr{};
            initSafeString(
                nameStr.ptr()->data(),
                callU32(0x035922e0u, subMgr, listBuf.ptr()->data(), static_cast<u32>(idx)));
            callVoid(0x03592204u, resObj, nameStr.ptr()->data());
        }
        if (callS32(0x037e6128u, item) != 0) {
            ++loadedCount;
        }
    }

    if (loadedCount == totalCount) {
        writeU8(self + 0x0cu, readU8(self + 0x0cu) | 1u);
        return 1u;
    }
    return 0u;
}

void initSoundDeviceMgr_03717628(u8* self, u8* heap) {
    const u32 cookie = readGuestU32(0x104809b8u);
    u8* const rawMem = callPtr(0x0308e5b4u, cookie + 0x6800u, heap, 4u);
    u8* puVar3 = nullptr;
    if (rawMem == nullptr) {
        writeU32(self + 0x30u, 0u);
        writePtr(self + 0x34u, callPtr(0x0308e5a0u, 1u, heap, 4u));
        writeU32(self + 0x38u, 0u);
        puVar3 = callPtr(0x0308e5a0u, 0x58u, heap, 4u);
    } else {
        writePtr(self + 0x30u, callPtr(0x0420cb94u, rawMem + readGuestU32(0x104809b8u), 0x100u,
                                       0x68u, 0x03714074u, 0u));
        writePtr(self + 0x34u, callPtr(0x0308e5a0u, 1u, heap, 4u));
        writeU32(self + 0x38u, 0u);
        puVar3 = callPtr(0x0308e5a0u, 0x58u, heap, 4u);
    }

    if (puVar3 == nullptr) {
        writeU32(self + 0xbcu, 0u);
        callVoid(0x03823df8u, readGuestPtr(0x1047c448u), self + 0x14u);
        return;
    }

    writeU32(puVar3 + 0x00u, 0u);
    u8* fixedStr = puVar3 + 0x04u;
    if (fixedStr != nullptr || (fixedStr = callPtr(kOperatorNewAddr, 0x4cu)) != nullptr) {
        u8* baseStr = fixedStr;
        if (baseStr != nullptr || (baseStr = callPtr(kOperatorNewAddr, 0x4cu)) != nullptr) {
            u8* bufStr = baseStr;
            if (bufStr != nullptr || (bufStr = callPtr(kOperatorNewAddr, 0x0cu)) != nullptr) {
                u8* safeStr = bufStr;
                if (safeStr != nullptr || (safeStr = callPtr(kOperatorNewAddr, 8u)) != nullptr) {
                    writePtr(safeStr + 0x00u, baseStr + 0x0cu);
                    writeU32(safeStr + 0x04u, kSafeStringVtblAddr);
                }
                writeU32(bufStr + 0x08u, 0x40u);
                writeU32(bufStr + 0x04u, kBufferedSafeStringVtblAddr);
                callVoid(kBufferedSafeStringAssureTermAddr, bufStr);
            }
            writeU32(baseStr + 0x04u, 0x1030b1c4u);
            writeU8(readPtr(baseStr + 0x00u), readGuestU8(kNullCharAddr));
        }
        writeU32(fixedStr + 0x04u, 0x1030b1f4u);
    }

    writeU8(puVar3 + 0x54u, 0u);
    writeU32(puVar3 + 0x50u, readGuestU32(0x1030b278u));
    writePtr(self + 0xbcu, puVar3);
    callVoid(0x03823df8u, readGuestPtr(0x1047c448u), self + 0x14u);
}

void releaseAudioSlotTarget_0388fc28(u8* self, u8* target, s32 notifyFlag) {
    if (target == nullptr) {
        target = callPtr(0x0378df20u, self, 0u);
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, 0x1032da64u);
        }
        if (target == nullptr || vcallAt<s32>(target, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            target = nullptr;
        }
    }

    if (target != nullptr) {
        botw::GuestLocal<std::array<u8, 12>> handleBuf{};
        resolveGuardedActorHandle(self, handleBuf.ptr()->data(), 0x1032da64u);
        if (notifyFlag != 0) {
            u8* const namePtr = callPtr(0x030e0414u, handleBuf.ptr()->data());
            callVoid(0x031ca12cu, readGuestPtr(0x1046d3acu), namePtr, 0x0080000fu, 0u);
        }
        writeU32(target + 0xfcu, 0u);
        callVoid(0x0378da14u, self);
        callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
    }

    for (u32 idx = 0u; idx < 4u; ++idx) {
        writeU32(self + 0x10u + idx * 8u, 0u);
    }
    writeU8(self + 0x0cu, 0u);
}

u32 hasMatchingActorInSlots_03292880(const u8* self) {
    const u8* const baseSlots = self + 0x08u;
    for (u32 slotIdx = 0u; slotIdx < 3u; ++slotIdx) {
        const u8* const curSlot = (slotIdx < 6u) ? (baseSlots + slotIdx * 0x0cu) : baseSlots;
        if (callS32(0x0378da88u, curSlot) != 0) {
            botw::GuestLocal<std::array<u8, 12>> handleBuf{};
            resolveSlotHandleUnchecked(baseSlots, slotIdx, self + 0x0cu, handleBuf.ptr()->data());
            const s32 res = callS32(0x0328c7f4u, handleBuf.ptr()->data(), guestPtr(0x1054ccc8u));
            callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
            if (res > 0) {
                return 1u;
            }
        }
    }
    return 0u;
}

u8* constructWorldMapMgr_0397625c(u8* self) {
    if (self == nullptr) {
        self = callPtr(kOperatorNewAddr, 0x3150u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x314cu, 0x1034828cu);
    u8* flagA = self;
    if (flagA != nullptr || (flagA = callPtr(kOperatorNewAddr, 1u)) != nullptr) {
        writeU8(flagA, 0u);
    }
    u8* flagB = self + 1u;
    if (flagB != nullptr || (flagB = callPtr(kOperatorNewAddr, 1u)) != nullptr) {
        writeU8(flagB, 0u);
    }
    u8* wordC = self + 4u;
    if (wordC != nullptr || (wordC = callPtr(kOperatorNewAddr, 4u)) != nullptr) {
        writeU32(wordC, 0u);
    }

    callVoid(kGhsArrayConstructAddr, self + 0x08u, 2u, 0x92cu, 0x03979024u);
    callVoid(kGhsArrayConstructAddr, self + 0x1260u, 5u, 0x174u, 0x039761bcu);
    callVoid(0x03a83618u, self + 0x19a4u);
    callVoid(0x03a7732cu, self + 0x19d0u);
    callVoid(0x03a7732cu, self + 0x1b28u);
    callVoid(0x03a777d8u, self + 0x1c80u);

    u8* vec4 = self + 0x1decu;
    if (vec4 != nullptr || (vec4 = callPtr(kOperatorNewAddr, 0x10u)) != nullptr) {
        const u32 c0 = readGuestU32(0x1027b338u);
        writeU32(vec4 + 0x00u, c0);
        writeU32(vec4 + 0x04u, c0);
        writeU32(vec4 + 0x08u, c0);
        writeU32(vec4 + 0x0cu, readGuestU32(0x1027b334u));
    }

    callVoid(kGhsArrayConstructAddr, self + 0x1e10u, 6u, 0x174u, 0x039761bcu);
    callVoid(kGhsArrayConstructAddr, self + 0x26c8u, 6u, 0x180u, 0x0397616cu);
    callVoid(0x03a82f34u, self + 0x2fc8u);

    writeU8(self + 0x3148u, 0xffu);
    writeU32(self + 0x3144u, 0u);
    for (u32 i = 0u; i < 4u; ++i) {
        writeU8(self + 0x1dfcu + i, 0xffu);
    }
    return self;
}

u32 allActorSlotsReady_0328e9f0(const u8* self) {
    const u8* const baseSlots = self + 0x08u;
    for (u32 slotIdx = 0u; slotIdx < 3u; ++slotIdx) {
        const u8* const curSlot = (slotIdx < 6u) ? (baseSlots + slotIdx * 0x0cu) : baseSlots;
        if (callS32(0x0378da88u, curSlot) != 0) {
            botw::GuestLocal<std::array<u8, 12>> handleBuf{};
            resolveSlotHandleUnchecked(baseSlots, slotIdx, self + 0x0cu, handleBuf.ptr()->data());
            const s32 ready = callS32(0x0328baa4u, handleBuf.ptr()->data());
            callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
            if (ready == 0) {
                return 0u;
            }
        }
    }
    return 1u;
}

u32 anyActorSlotActive_032923c4(const u8* self) {
    const u8* const baseSlots = self + 0x08u;
    for (u32 slotIdx = 0u; slotIdx < 3u; ++slotIdx) {
        const u8* const curSlot = (slotIdx < 6u) ? (baseSlots + slotIdx * 0x0cu) : baseSlots;
        if (callS32(0x0378da88u, curSlot) != 0) {
            botw::GuestLocal<std::array<u8, 12>> handleBuf{};
            resolveSlotHandleUnchecked(baseSlots, slotIdx, self + 0x0cu, handleBuf.ptr()->data());
            const s32 active = callS32(0x0328c05cu, handleBuf.ptr()->data());
            callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
            if (active != 0) {
                return 1u;
            }
        }
    }
    return 0u;
}

void dispatchActionSlot_0317e358(u8* self, u32 slotIdx, u32 val_2, u8* actorPtr, u32 val_4,
                                 u32 val_5) {
    if (((readU8(self + 0x26cu) >> 5u) & 1u) != 0u) {
        return;
    }

    u8* const slotArr = self + 0x1c4u;
    u8* const slotObj = (slotIdx < 4u) ? readPtr(slotArr + slotIdx * 4u) : readPtr(slotArr);
    if (slotObj == nullptr || readU8(slotObj + 0x34u) == 0u) {
        return;
    }
    if (callS32(0x0317e284u, self, slotIdx, actorPtr) != 0) {
        return;
    }

    if (val_5 == 0u && slotIdx == 0u) {
        val_5 = ((readU32(self + 0x260u) & readU32(actorPtr + 0x38u)) == 0u) ? 1u : 0u;
    }
    vcallAt<void>(actorPtr, 0x00u, 0x24u, slotIdx);

    u8* const targetPtr = (slotIdx < 4u) ? readPtr(slotArr + slotIdx * 4u) : readPtr(slotArr);
    const u8 condFlag =
        (slotIdx < 4u) ? readU8(self + slotIdx * 0x54u + 0x74u) : readU8(self + 0x74u);
    u8* const paramPtr =
        (condFlag == 0u) ? (self + 0x194u) : (self + 0x24u + (slotIdx < 4u ? slotIdx * 0x54u : 0u));
    callVoid(0x031814a8u, targetPtr, actorPtr, val_2, paramPtr, val_4, self + 0x208u, val_5);
}

void destroyAudioSourceGroup_035de924(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    u8* arrPtr = readPtr(self + 0x340u);
    u32 count = readU32(self + 0x33cu);
    writeU32(self + 0x238u, 0x102ef418u);
    writeU32(self + 0x18cu, 0x102ef408u);
    writeU32(self + 0x220u, 0x102ef428u);
    writeU32(self + 0x20u, 0x102ef370u);

    for (s32 idx = 0; idx < static_cast<s32>(count); ++idx) {
        const u32 off = (static_cast<u32>(idx) < count) ? (static_cast<u32>(idx) * 4u) : 0u;
        u8* const elem = readPtr(arrPtr + off);
        if (elem != nullptr) {
            vcallAt<void>(elem, 0x48u, 0x1cu, 3u);
            count = readU32(self + 0x33cu);
            arrPtr = readPtr(self + 0x340u);
            u8* const slot =
                (static_cast<u32>(idx) < count) ? (arrPtr + static_cast<u32>(idx) * 4u) : arrPtr;
            writePtr(slot, nullptr);
            count = readU32(self + 0x33cu);
            arrPtr = readPtr(self + 0x340u);
        }
    }

    if (arrPtr != nullptr) {
        u8* const heap = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
        vcallAt<void>(heap, 0x0cu, 0x3cu, readPtr(self + 0x340u));
        writeU32(self + 0x33cu, 0u);
        writeU32(self + 0x340u, 0u);
    }

    callVoid(0x037e58bcu, self + 0x220u, 0u);
    writeU32(self + 0x18cu, 0x102ef02cu);
    if ((flags & 1u) != 0u) {
        callVoid(kOperatorDeleteAddr, self);
    }
}

void destroyUiScreenContext_038a8a5c(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x00u, 0x10330adcu);
    for (u32 idx = 0u; idx < 3u; ++idx) {
        u8* item = readPtr(self + 0x1b4cu);
        if (idx < readU32(self + 0x1b48u)) {
            item += idx * 0x0cu;
        }
        callVoid(0x03a4fb18u, item);
    }

    if (readPtr(self + 0x1b4cu) != nullptr) {
        u8* const heap = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
        vcallAt<void>(heap, 0x0cu, 0x3cu, readPtr(self + 0x1b4cu));
        writeU32(self + 0x1b48u, 0u);
        writeU32(self + 0x1b4cu, 0u);
    }

    if (readU32(self + 0x264u) != 0u) {
        callVoid(0x039854c4u);
        writeU32(self + 0x264u, 0u);
    }
    if (readU32(self + 0x270u) != 0u) {
        callVoid(0x0399f68cu);
        writeU32(self + 0x270u, 0u);
    }

    if (readPtr(self + 0x1b44u) != nullptr) {
        u8* const heap = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
        vcallAt<void>(heap, 0x0cu, 0x3cu, readPtr(self + 0x1b44u));
        writeU32(self + 0x1b40u, 0u);
        writeU32(self + 0x1b44u, 0u);
    }

    callVoid(kGhsArrayDestroyAddr, self + 0x318u, 3u, 0x2b0u, 0x038ad448u, 0u, 0u);
    callVoid(0x0399e498u, self + 0x30cu, 2u);
    callVoid(0x0399cc74u, self + 0x2e4u, 2u);
    callVoid(kGhsArrayDestroyAddr, self + 0x278u, 3u, 0x24u, 0x03999afcu, 0u, 0u);

    if ((flags & 1u) != 0u) {
        callVoid(kOperatorDeleteAddr, self);
    }
}

u8* constructStringWrapperA_0377a0a4(u8* self, u8* srcStr) {
    return constructFixedStringWrapper(self, srcStr, 0x10317914u, 0x10317944u);
}

u8* constructStringWrapperB_0393a604(u8* self, u8* srcStr) {
    return constructFixedStringWrapper(self, srcStr, 0x1033c4a8u, 0x1033c4d8u);
}

} // namespace ksys

BOTW_EXPORT(0x036c15b4, &ksys::constructRenderManager_036c15b4);
BOTW_EXPORT(0x033386c0, &ksys::constructActorPhysicsSub_033386c0);
BOTW_EXPORT(0x0330b474, &ksys::checkActorPlacementNear_0330b474);
BOTW_EXPORT(0x036cc900, &ksys::drawModelShadowPass_036cc900);
BOTW_EXPORT(0x0359230c, &ksys::syncSceneSubResources_0359230c);
BOTW_EXPORT(0x03717628, &ksys::initSoundDeviceMgr_03717628);
BOTW_EXPORT(0x0388fc28, &ksys::releaseAudioSlotTarget_0388fc28);
BOTW_EXPORT(0x03292880, &ksys::hasMatchingActorInSlots_03292880);
BOTW_EXPORT(0x0397625c, &ksys::constructWorldMapMgr_0397625c);
BOTW_EXPORT(0x0328e9f0, &ksys::allActorSlotsReady_0328e9f0);
BOTW_EXPORT(0x032923c4, &ksys::anyActorSlotActive_032923c4);
BOTW_EXPORT(0x0317e358, &ksys::dispatchActionSlot_0317e358);
BOTW_EXPORT(0x035de924, &ksys::destroyAudioSourceGroup_035de924);
BOTW_EXPORT(0x038a8a5c, &ksys::destroyUiScreenContext_038a8a5c);
BOTW_EXPORT(0x0377a0a4, &ksys::constructStringWrapperA_0377a0a4);
BOTW_EXPORT(0x0393a604, &ksys::constructStringWrapperB_0393a604);
