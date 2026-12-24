#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <type_traits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;

[[maybe_unused]] constexpr u32 kGx2DrawIndexedEx2Addr = 0x040045f0u;
[[maybe_unused]] constexpr u32 kGx2QueryBeginAddr = 0x040046e0u;
[[maybe_unused]] constexpr u32 kGx2QueryEndAddr = 0x040046f0u;
[[maybe_unused]] constexpr u32 kGx2SetGeometryUniformBlockAddr = 0x04004818u;
[[maybe_unused]] constexpr u32 kGx2SetPixelUniformBlockAddr = 0x04004848u;
[[maybe_unused]] constexpr u32 kGx2SetVertexUniformBlockAddr = 0x04004918u;

struct GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};
BOTW_CHECK_SIZE(GuestSafeString, 0x08);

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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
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

[[maybe_unused]] inline s8 readS8(const u8* p) { return static_cast<s8>(*p); }

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<botw::be<u64>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<botw::gptr<u8>*>(p) = v; }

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

template <typename... Args> [[maybe_unused]] inline f32 callF32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0f;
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

[[maybe_unused]] inline f32 rsqrtFast(f32 x, u32 threeAddr, u32 halfAddr) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 halfEst = est * readGuestF32(halfAddr);
    const f32 sq = est * est;
    const f32 nr = std::fmaf(-sq, x, readGuestF32(threeAddr));
    return nr * halfEst;
}

[[maybe_unused]] inline void initZeroPair(u8* pair) {
    writeU32(pair + 0x04u, 0u);
    writeU32(pair + 0x00u, 0u);
}

[[maybe_unused]] inline void initZeroTriple(u8* triple) {
    writeU32(triple + 0x04u, 0u);
    writeU32(triple + 0x00u, 0u);
    writeU32(triple + 0x08u, 0u);
}

[[maybe_unused]] inline void initSafeString(u8* buf, u32 cstrAddr) {
    writeU32(buf + 0x00u, cstrAddr);
    writeU32(buf + 0x04u, kSafeStringVtblAddr);
}

[[maybe_unused]] inline void initZeroHandle(u8* handleBuf) {
    writeU8(handleBuf + 0x00u, 0u);
    writeU32(handleBuf + 0x04u, 0u);
    writeU8(handleBuf + 0x08u, 0u);
}

[[maybe_unused]] inline u8* getGuardedRtti(u32 guardAddr, u32 slotAddr, u32 rttiAddr) {
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(guardAddr, 1u);
        writeGuestU32(slotAddr, rttiAddr);
    }
    return guestPtr(slotAddr);
}

[[maybe_unused]] inline void initFixedSafeString(u8* strObj, u32 bufSize, u32 innerVtbl,
                                                 u32 outerVtbl) {
    writePtr(strObj + 0x00u, strObj + 0x0cu);
    writeU32(strObj + 0x04u, kSafeStringVtblAddr);
    writeU32(strObj + 0x08u, bufSize);
    writeU32(strObj + 0x04u, kBufferedSafeStringVtblAddr);
    callVoid(0x030b0fbcu, strObj);
    writeU32(strObj + 0x04u, innerVtbl);
    writeU8(readPtr(strObj + 0x00u), readGuestU8(kNullCharAddr));
    writeU32(strObj + 0x04u, outerVtbl);
}

[[maybe_unused]] inline void initHeapRingBuffer(u8* ring, u32 cap) {
    initZeroTriple(ring);
    callVoid(0x0308ea24u, ring, cap, ring + 0x0cu);
}

[[maybe_unused]] inline void bindUniformBlockEntry(const u8* entry, u32 bufPtr, u32 bufSize) {
    if (readS32(entry) == -1) {
        return;
    }
    const s32 pixelLoc = static_cast<s32>(readS8(entry + 0x01u));
    if (pixelLoc != -1) {
        callVoid(kGx2SetPixelUniformBlockAddr, pixelLoc, bufSize, bufPtr);
    }
    const s32 vertexLoc = static_cast<s32>(readS8(entry + 0x00u));
    if (vertexLoc != -1) {
        callVoid(kGx2SetVertexUniformBlockAddr, vertexLoc, bufSize, bufPtr);
    }
    const s32 geomLoc = static_cast<s32>(readS8(entry + 0x02u));
    if (geomLoc != -1) {
        callVoid(kGx2SetGeometryUniformBlockAddr, geomLoc, bufSize, bufPtr);
    }
}

[[maybe_unused]] inline u8* balanceRbTreeNode(u8* node) {
    u8* right = readPtr(node + 0x04u);
    u8* left = readPtr(node + 0x00u);
    if (right != nullptr && (readU32(right + 0x08u) & 1u) != 1u &&
        (left == nullptr || (readU32(left + 0x08u) & 1u) == 1u)) {
        writePtr(node + 0x04u, readPtr(right + 0x00u));
        writePtr(right + 0x00u, node);
        writeU32(right + 0x08u, readU32(node + 0x08u));
        writeU32(node + 0x08u, 0u);
        left = readPtr(right + 0x00u);
        node = right;
    }
    u8* checkLeft = left;
    if (left != nullptr && (readU32(left + 0x08u) & 1u) != 1u) {
        u8* const leftLeft = readPtr(left + 0x00u);
        if (leftLeft != nullptr && (readU32(leftLeft + 0x08u) & 1u) != 1u) {
            writePtr(node + 0x00u, readPtr(left + 0x04u));
            writePtr(left + 0x04u, node);
            writeU32(left + 0x08u, readU32(node + 0x08u));
            writeU32(node + 0x08u, 0u);
            checkLeft = readPtr(left + 0x00u);
            node = left;
        }
    }
    if (checkLeft != nullptr && (readU32(checkLeft + 0x08u) & 1u) != 1u) {
        u8* const rightChild = readPtr(node + 0x04u);
        if (rightChild != nullptr && (readU32(rightChild + 0x08u) & 1u) != 1u) {
            u8* const leftChild = readPtr(node + 0x00u);
            writeU32(node + 0x08u, readU32(node + 0x08u) ^ 1u);
            writeU32(leftChild + 0x08u, readU32(leftChild + 0x08u) ^ 1u);
            writeU32(rightChild + 0x08u, readU32(rightChild + 0x08u) ^ 1u);
        }
    }
    return node;
}

[[maybe_unused]] inline u8* insertRbTreeNodeByKey(u32 selfAddr, u8* tree, u8* node, u8* insertNode,
                                                  u32 keyOff, u32 vtblOff) {
    if (node == nullptr) {
        writePtr(insertNode + 0x00u, nullptr);
        writeU32(insertNode + 0x08u, 0u);
        writePtr(insertNode + 0x04u, nullptr);
        return insertNode;
    }
    const u32 nodeKey = readU32(node + keyOff);
    const u32 insKey = readU32(insertNode + keyOff);
    if (nodeKey < insKey) {
        writePtr(node + 0x04u, callPtr(selfAddr, tree, readPtr(node + 0x04u), insertNode));
    } else if (insKey < nodeKey) {
        writePtr(node + 0x00u, callPtr(selfAddr, tree, readPtr(node + 0x00u), insertNode));
    } else {
        if (node != insertNode) {
            writePtr(insertNode + 0x04u, readPtr(node + 0x04u));
            writePtr(insertNode + 0x00u, readPtr(node + 0x00u));
            writeU32(insertNode + 0x08u, readU32(node + 0x08u));
            vcallAt<void>(node, vtblOff, 0x14u);
        }
        node = insertNode;
    }
    return balanceRbTreeNode(node);
}

[[maybe_unused]] inline void resolveActorHandleCommon(const u8* handleSpec, u8* handleBuf,
                                                      u32 rttiAddr) {
    initZeroHandle(handleBuf);
    const s32 id = readS32(handleSpec + 0x04u);
    if (id == -1) {
        callVoid(0x031f9dc0u, handleBuf, nullptr);
        return;
    }
    u8* const lock = callPtr(0x0378d87cu, readPtr(handleSpec + 0x00u));
    u8* actor = callPtr(0x0378d8dcu, readPtr(handleSpec + 0x00u), id, readU8(handleSpec + 0x08u));
    if (actor != nullptr) {
        u8* const rtti = getGuardedRtti(0x10485cd8u, 0x10485cdcu, rttiAddr);
        if (vcallAt<u32>(actor, 0xe8u, 0x0cu, rtti) == 0u) {
            actor = nullptr;
        }
        callVoid(0x031f9dc0u, handleBuf, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
}

[[maybe_unused]] inline void initTriggerActionNodeBase(u8* obj, const u8* params, u32 strVtbl,
                                                       u32 vtbl0, u32 vtblC) {
    writePtr(obj + 0x08u, readPtr(params + 0x00u));
    writeU8(obj + 0x04u, 0u);
    writeU32(obj + 0x00u, strVtbl);
    botw::GuestLocal<std::array<u8, 4>> strArg;
    writePtr(strArg.ptr()->data(), readPtr(params + 0x04u));
    callVoid(0x03548524u, obj + 0x0cu, strArg.ptr()->data());
    writeU32(obj + 0x00u, vtbl0);
    writeU32(obj + 0x0cu, vtblC);
}

[[maybe_unused]] inline u8* createActionWrapperBase(u8* heapArg, u8* allocArg, u32 allocSize,
                                                    u32 strAddr, u32& outLockState) {
    u8* const resolved = callPtr(0x037d36f8u, heapArg);
    outLockState = 1u;
    if (resolved != nullptr) {
        outLockState = callU32(0x030aa420u, readGuestPtr(0x1046c8b0u), resolved);
    }
    botw::GuestLocal<std::array<u8, 4>> outFlag;
    u8* const mem = callPtr(0x0308e5f8u, allocSize, resolved, allocArg, outFlag.ptr()->data());
    if (mem == nullptr) {
        return nullptr;
    }
    botw::GuestLocal<GuestSafeString> nameStr;
    nameStr->cstr = strAddr;
    nameStr->vtbl = kSafeStringVtblAddr;
    callVoid(0x03ad3140u, mem, nameStr.ptr(), 0u);
    writeU32(mem + 0x190u, 0x1cu);
    writeU32(mem + 0x20u, 0x1030c550u);
    writeU32(mem + 0x18cu, 0x1030beb8u);
    initFixedSafeString(mem + 0x194u, 0x80u, 0x1030bd08u, 0x1030bd38u);
    return mem;
}

[[maybe_unused]] inline u32 checkGdtFlagById(const u8* gdtMgr, u32 tablePtrOff, u32 boolOff,
                                             u32 flagId) {
    botw::GuestLocal<std::array<u8, 4>> outVal{};
    const u32 modeBits = readU32(gdtMgr + 0x730u);
    if (((modeBits >> 0xfu) & 1u) == 1u || flagId == 0xffffffffu) {
        if ((flagId >> 0x18u) == readU32(gdtMgr + 0x740u)) {
            callVoid(0x0320f994u, readPtr(readPtr(gdtMgr + tablePtrOff)), outVal.ptr()->data(),
                     flagId & 0xffffffu, readU8(gdtMgr + boolOff));
        }
    } else {
        callVoid(0x0320f994u, readPtr(readPtr(gdtMgr + tablePtrOff)), outVal.ptr()->data(), flagId,
                 readU8(gdtMgr + boolOff));
    }
    return static_cast<u32>(readU8(outVal.ptr()->data()));
}

} // namespace

namespace ksys {

void computeBandValue031a2a5c() {
    static constexpr std::array<u32, 16> kThresholdAddrs = {
        0x1028d1a0u, 0x1028d1a4u, 0x1028d1a8u, 0x1028d1acu, 0x1028d1b0u, 0x1028d1b4u,
        0x1028d1b8u, 0x1028d19cu, 0x1028d16cu, 0x1028d1bcu, 0x1028d1c0u, 0x1028d1c4u,
        0x1028d1c8u, 0x1028d1ccu, 0x1028d1d0u, 0x1028d1d4u,
    };

    const f32 baseArg = readGuestF32(0x1028d1dcu);
    f32 val = callF32(0x042108d8u);
    for (size_t i = 0; i < kThresholdAddrs.size(); ++i) {
        const f32 thresh = readGuestF32(kThresholdAddrs[i]);
        if (thresh < val) {
            if (i == 8u) {
                callVoid(0x0421067cu, baseArg, val);
                return;
            }
            callVoid(0x0421067cu, baseArg, val - thresh);
            return;
        }
    }
    const f32 lastThresh = readGuestF32(0x1028d1d8u);
    if (lastThresh < val) {
        val -= lastThresh;
    }
    callVoid(0x0421067cu, baseArg, val);
}

u8* lookupBandEntry031a2d2c() {
    static constexpr std::array<u32, 17> kThresholdAddrs = {
        0x1028d1a0u, 0x1028d1a4u, 0x1028d1a8u, 0x1028d1acu, 0x1028d1b0u, 0x1028d1b4u,
        0x1028d1b8u, 0x1028d19cu, 0x1028d16cu, 0x1028d1bcu, 0x1028d1c0u, 0x1028d1c4u,
        0x1028d1c8u, 0x1028d1ccu, 0x1028d1d0u, 0x1028d1d4u, 0x1028d1d8u,
    };
    const f32 val = callF32(0x042108d8u);
    for (size_t i = 0; i < kThresholdAddrs.size(); ++i) {
        if (readGuestF32(kThresholdAddrs[i]) < val) {
            return guestPtr(0x1028d1e0u + static_cast<u32>(i) * 2u);
        }
    }
    return guestPtr(0x1028d202u);
}

void updateSkyColorCurve0365aa10() {
    const u8* const mgr = readGuestPtr(0x1047be88u);
    u8* val_0 = nullptr;
    if (readU32(mgr + 0x45cu) != 0u) {
        val_0 = readPtr(readPtr(mgr + 0x464u));
    }
    const f32 rawTime = callF32(0x03661b00u, val_0);
    f32 phase = (rawTime / readGuestF32(0x103013c0u)) * readGuestF32(0x10301424u);

    const f32 cZero = readGuestF32(0x10300dbcu);
    const f32 cOne = readGuestF32(0x10300db8u);
    const f32 cWrap = readGuestF32(0x10300db4u);
    const f32 cPeriod = readGuestF32(0x10301424u);

    botw::GuestLocal<std::array<u8, 12>> colorBuf;
    u8* const outColor = colorBuf.ptr()->data();

    auto writeClampedPair = [&](f32 centerAddrVal, f32 spanVal) {
        f32 c0 = (centerAddrVal - phase) / spanVal;
        if (c0 < cZero) {
            c0 = cZero;
        } else if (cOne < c0) {
            c0 = cOne;
        }
        writeF32(outColor + 0x00u, c0);
        f32 c2 = (phase - centerAddrVal) / spanVal;
        if (c2 < cZero) {
            c2 = cZero;
        } else if (cOne < c2) {
            c2 = cOne;
        }
        writeF32(outColor + 0x04u, cOne - (c0 + c2));
        writeF32(outColor + 0x08u, c2);
        callVoid(0x0340a728u, readGuestPtr(0x1046f428u), outColor);
    };

    if (phase < readGuestF32(0x10301428u)) {
        if (readGuestF32(0x1030142cu) <= phase) {
            writeClampedPair(readGuestF32(0x10301430u), readGuestF32(0x10301434u));
            return;
        }
    } else if (phase < readGuestF32(0x10301438u)) {
        writeF32(outColor + 0x00u, cZero);
        writeF32(outColor + 0x04u, cZero);
        writeF32(outColor + 0x08u, cOne);
        callVoid(0x0340a728u, readGuestPtr(0x1046f428u), outColor);
        return;
    }

    if (phase < cWrap) {
        phase += cPeriod;
        writeClampedPair(readGuestF32(0x10301440u), readGuestF32(0x10301444u));
        return;
    }
    if (phase < readGuestF32(0x1030143cu)) {
        writeF32(outColor + 0x00u, cZero);
        writeF32(outColor + 0x04u, cZero);
        writeF32(outColor + 0x08u, cOne);
        callVoid(0x0340a728u, readGuestPtr(0x1046f428u), outColor);
        return;
    }
    if (phase < readGuestF32(0x10301438u)) {
        writeF32(outColor + 0x00u, cOne);
        writeF32(outColor + 0x04u, cZero);
        writeF32(outColor + 0x08u, cZero);
        callVoid(0x0340a728u, readGuestPtr(0x1046f428u), outColor);
        return;
    }
    writeClampedPair(readGuestF32(0x10301440u), readGuestF32(0x10301444u));
}

u8* createActionWrapperC03724c74(u8* unused, u8* heapArg, u8* allocArg) {
    (void)unused;
    u32 lockState = 1u;
    u8* const mem = createActionWrapperBase(heapArg, allocArg, 0x2ecu, 0x1030c174u, lockState);
    u8* result = nullptr;
    if (mem != nullptr) {
        u8* const inner = mem + 0x220u;
        callVoid(0x037e591cu, inner);
        writeU32(mem + 0x20u, 0x102eee38u);
        writeU32(mem + 0x238u, 0x102eeef0u);
        writeU32(mem + 0x18cu, 0x102eeee0u);
        writeU32(mem + 0x220u, 0x102eef00u);
        callVoid(0x03ad417cu, mem + 0x240u);
        writeU32(mem + 0x260u, 0x1030c508u);
        callVoid(0x03ad4ed0u, mem + 0x264u);
        writeU32(mem + 0x27cu, 0x1030c5c0u);
        callVoid(0x035e0dc8u, mem + 0x280u);
        callVoid(0x03acfe58u, mem + 0x2d4u);
        writeU32(mem + 0x2dcu, 0x1030c1a8u);
        initZeroPair(mem + 0x2e4u);
        result = inner;
    }
    if (lockState != 1u) {
        callVoid(0x030aa420u, readGuestPtr(0x1046c8b0u), lockState);
    }
    return result;
}

u8* createActionWrapperD0372de64(u8* unused, u8* heapArg, u8* allocArg) {
    (void)unused;
    u32 lockState = 1u;
    u8* const mem = createActionWrapperBase(heapArg, allocArg, 0x248u, 0x1030c140u, lockState);
    u8* result = nullptr;
    if (mem != nullptr) {
        u8* const inner = mem + 0x220u;
        callVoid(0x037e591cu, inner);
        writeU32(mem + 0x20u, 0x103169c0u);
        writeU32(mem + 0x238u, 0x10316a70u);
        writeU32(mem + 0x18cu, 0x10316a60u);
        writeU32(mem + 0x220u, 0x10316a80u);
        initZeroPair(mem + 0x240u);
        writeU32(mem + 0x20u, 0x10316af0u);
        writeU32(mem + 0x18cu, 0x10316b90u);
        writeU32(mem + 0x238u, 0x10316ba0u);
        writeU32(mem + 0x220u, 0x10316bb0u);
        result = inner;
    }
    if (lockState != 1u) {
        callVoid(0x030aa420u, readGuestPtr(0x1046c8b0u), lockState);
    }
    return result;
}

u8* insertRbTreeNodeCmp03860298(u8* tree, u8* node, u8* insertNode) {
    if (node == nullptr) {
        writePtr(insertNode + 0x00u, nullptr);
        writeU32(insertNode + 0x08u, 0u);
        writePtr(insertNode + 0x04u, nullptr);
        return insertNode;
    }
    const s32 cmp = callS32(0x0385f89cu, insertNode + 0x0cu, node + 0x0cu);
    if (cmp < 1) {
        if (cmp < 0) {
            writePtr(node + 0x00u, callPtr(0x03860298u, tree, readPtr(node + 0x00u), insertNode));
        } else {
            if (node != insertNode) {
                writePtr(insertNode + 0x04u, readPtr(node + 0x04u));
                writePtr(insertNode + 0x00u, readPtr(node + 0x00u));
                writeU32(insertNode + 0x08u, readU32(node + 0x08u));
                vcallAt<void>(node, 0x10u, 0x14u);
            }
            node = insertNode;
        }
    } else {
        writePtr(node + 0x04u, callPtr(0x03860298u, tree, readPtr(node + 0x04u), insertNode));
    }
    return balanceRbTreeNode(node);
}

u8* constructTriggerActionA0352ca90(u8* self, const u8* params) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1e4u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initTriggerActionNodeBase(self, params, 0x102d891cu, 0x102d8994u, 0x102d8a0cu);
    writeU32(self + 0x134u, 0u);
    writeU32(self + 0x00u, 0x102d8b5cu);
    writeU32(self + 0x0cu, 0x102d8bf4u);
    initZeroTriple(self + 0x138u);
    writeU32(self + 0x144u, 0u);
    botw::GuestLocal<std::array<u8, 4>> zeroArg{};
    callVoid(0x03bb5df0u, self + 0x148u, zeroArg.ptr()->data(), readGuestF32(0x102d8afcu));
    u8* const sub = self + 0x16cu;
    writeU32(sub + 0x00u, 0u);
    writeU32(sub + 0x08u, 0u);
    writeU32(sub + 0x04u, 0u);
    writeU8(sub + 0x0du, 0u);
    writeU8(sub + 0x0cu, 0u);
    writeU8(sub + 0x0fu, 0u);
    writeU8(sub + 0x0eu, 0u);
    writeU8(self + 0x18cu, 0u);
    const u32 defaultFloatBits = readGuestU32(0x102d8ae8u);
    writeU32(self + 0x184u, 0u);
    writeU32(self + 0x188u, defaultFloatBits);
    writeU32(self + 0x180u, defaultFloatBits);
    writeU32(self + 0x17cu, defaultFloatBits);
    initZeroPair(self + 0x190u);
    writeU8(self + 0x1a8u, 0u);
    writeU32(self + 0x198u, 0u);
    writeU32(self + 0x1acu, 0xffffffffu);
    writeU32(self + 0x1bcu, 0u);
    writeU32(self + 0x1a4u, 0u);
    writeU32(self + 0x1c0u, 0u);
    writeU32(self + 0x1a0u, 0u);
    writeU32(self + 0x19cu, 0u);
    writeU32(self + 0x1b8u, 0u);
    writeU32(self + 0x1c4u, 0u);
    writeU32(self + 0x1b4u, 0u);
    writeU32(self + 0x1b0u, 0u);
    initZeroTriple(self + 0x1c8u);
    writeU32(self + 0x1d4u, 0u);
    writeU8(self + 0x1e0u, 0u);
    writeU32(self + 0x1dcu, 0u);
    writeU32(self + 0x1d8u, 0u);
    callVoid(0x0352a748u, self, params);
    return self;
}

u8* insertRbTreeNodeU32At0c03136f30(u8* tree, u8* node, u8* insertNode) {
    return insertRbTreeNodeByKey(0x03136f30u, tree, node, insertNode, 0x0cu, 0x10u);
}

u8* insertRbTreeNodeU32At100317b670(u8* tree, u8* node, u8* insertNode) {
    return insertRbTreeNodeByKey(0x0317b670u, tree, node, insertNode, 0x10u, 0x14u);
}

u8* insertRbTreeNodeU32At0cVtbl14034fa934(u8* tree, u8* node, u8* insertNode) {
    return insertRbTreeNodeByKey(0x034fa934u, tree, node, insertNode, 0x0cu, 0x14u);
}

void switchActiveSubSlot03524818(u8* self) {
    const u32 nextIdx = callU32(0x03521ef8u, self);
    u8* const slots = self + 0x10u;
    auto readSlot = [&](u32 idx) -> u8* {
        return (idx < 2u) ? readPtr(slots + idx * 4u) : readPtr(slots);
    };
    auto writeSlot = [&](u32 idx, u8* val) {
        if (idx < 2u) {
            writePtr(slots + idx * 4u, val);
        } else {
            writePtr(slots, val);
        }
    };

    if (readSlot(readU32(self + 0x20u)) != nullptr) {
        callVoid(0x035247d0u, readSlot(readU32(self + 0x20u)));
        callVoid(0x03548838u, readSlot(readU32(self + 0x20u)));
        callVoid(0x035487d8u, readSlot(readU32(self + 0x20u)));
        u8* const cur = readSlot(readU32(self + 0x20u));
        if (cur != nullptr) {
            vcallAt<void>(cur, 0x00u, 0x4cu, 3u);
        }
        writeSlot(readU32(self + 0x20u), nullptr);
    }

    if (readSlot(nextIdx) == nullptr) {
        botw::GuestLocal<std::array<u8, 4>> idxBuf;
        writeU32(idxBuf.ptr()->data(), nextIdx);
        writeSlot(nextIdx, callPtr(0x0352471cu, self, idxBuf.ptr()->data()));
    }
    callVoid(0x03524658u, readSlot(nextIdx));
    writeU32(self + 0x20u, nextIdx);
    writeU32(self + 0x24u, readGuestU32(0x102d7408u));
    writeU32(self + 0x1cu, 1u);
}

u8* constructTriggerActionB03531b58(u8* self, const u8* params) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x208u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initTriggerActionNodeBase(self, params, 0x102d9380u, 0x102d93f8u, 0x102d9470u);
    writeU32(self + 0x134u, 0u);
    writeU32(self + 0x138u, 0u);
    writeU32(self + 0x13cu, 0u);
    writeU32(self + 0x00u, 0x102d9548u);
    writeU32(self + 0x0cu, 0x102d95d0u);
    callVoid(0x03531a00u, self + 0x140u);
    callVoid(0x03531a00u, self + 0x180u);
    writeU32(self + 0x1c0u, 0u);
    writeU32(self + 0x1c4u, readGuestU32(0x102d94f8u));
    writeU32(self + 0x1ccu, 0u);
    writeU32(self + 0x1d0u, 0u);
    writeU32(self + 0x1c8u, 0u);
    writeU32(self + 0x1d4u, 0u);
    initFixedSafeString(self + 0x1d8u, 0x20u, 0x102d92ccu, 0x102d92fcu);
    writeU16(self + 0x204u, 0u);
    callVoid(0x03531aa0u, self, params);
    return self;
}

u32 checkMultiGameDataFlags0365ef90(const u8* self) {
    const u8* const mgr = readGuestPtr(0x1047be88u);
    const u8* const gdtMgr = readGuestPtr(0x1046d5b0u);
    u32 anySet = 0u;
    if (gdtMgr != nullptr) {
        if (checkGdtFlagById(gdtMgr, 0x710u, 0x714u, readU32(self + 0x110u)) != 0u) {
            anySet = 1u;
        }
        if (checkGdtFlagById(gdtMgr, 0x710u, 0x714u, readU32(self + 0x114u)) != 0u) {
            anySet = 1u;
        }
        if (checkGdtFlagById(gdtMgr, 0x710u, 0x714u, readU32(self + 0x118u)) != 0u) {
            anySet = 1u;
        }
    }
    u8* arg = nullptr;
    if (readU32(mgr + 0x45cu) > 6u) {
        arg = readPtr(readPtr(mgr + 0x464u) + 0x18u);
    }
    if (callS32(0x0364be98u, arg) != 0) {
        anySet = 1u;
    }
    return anySet;
}

void syncTargetTransformToResource0356e93c(u8* self, u8* handle, u8* target, u8* nameObj) {
    if (target == nullptr || handle == nullptr) {
        return;
    }
    u8* node = readPtr(handle + 0x00u);
    u32 expectedId = 0u;
    if (readS32(target + 0x58u) < 1) {
        if (node == nullptr) {
            return;
        }
        expectedId = readU32(handle + 0x04u);
        if (readU32(node + 0x0cu) == expectedId) {
            const u32 ownerPtr = readU32(node + 0x10u);
            callVoid(0x03b9f470u, ownerPtr, guestPtr(0x102e3808u), readU32(readPtr(node + 0x14u)));
            u8* const curNode = readPtr(handle + 0x00u);
            callVoid(0x03ba12a8u, ownerPtr, curNode, guestPtr(0x102e3808u),
                     readU32(readPtr(curNode + 0x14u)));
            callVoid(0x03b95ad8u, readPtr(handle + 0x00u), 0xffffffffu);
            node = readPtr(handle + 0x00u);
            if (node == nullptr) {
                return;
            }
            expectedId = readU32(handle + 0x04u);
        }
    } else {
        if (node != nullptr && readU32(node + 0x0cu) == readU32(handle + 0x04u)) {
            expectedId = readU32(handle + 0x04u);
        } else {
            vcallAt<void>(nameObj, 0x04u, 0x1cu);
            const u64 pair = callU64(0x0359baa8u, readPtr(self + 0x0cu), readPtr(nameObj), 0u);
            writeU64(handle, pair);
            node = readPtr(handle + 0x00u);
            if (node == nullptr) {
                return;
            }
            expectedId = readU32(handle + 0x04u);
            if (readU32(node + 0x0cu) == expectedId) {
                writeU32(node + 0x00u, readU32(node + 0x00u) & 0xfffffffdu);
                node = readPtr(handle + 0x00u);
                if (node == nullptr) {
                    return;
                }
                expectedId = readU32(handle + 0x04u);
            }
        }
    }
    if (readU32(node + 0x0cu) == expectedId) {
        u8* const subObj = callPtr(0x03b8f1e0u, node);
        if (subObj != nullptr && toGuestAddr(subObj) + 0x34u != 0u) {
            u8* const resObj = callPtr(0x03baa330u, subObj + 0x34u);
            if (resObj != nullptr && callS32(0x03bd767cu, target, resObj) != 0) {
                callVoid(0x03bd76bcu, target, resObj);
                callVoid(0x03bd77f0u, target, readU32(resObj + 0x138u));
                callVoid(0x03bd7994u, target,
                         (static_cast<u32>(readU16(resObj + 0x148u)) >> 5u) & 1u);
            }
        }
    }
}

void selectActorInteractionTag0330c4dc(u8* outStr, const u8* actorA, u8* actorB) {
    if (actorB != nullptr) {
        const u8* const info = vcallAt<const u8*>(actorB, 0xe8u, 0x41cu);
        if (info != nullptr && ((readU32(info) >> 9u) & 1u) != 0u) {
            initSafeString(outStr, 0x102adf04u);
            return;
        }
        const u8* const sub = readPtr(readPtr(actorB + 0x39cu) + 0x78u);
        u8* slot = readPtr(sub + 0x244u);
        if (readU32(sub + 0x240u) > 0x34u) {
            slot += 0xd0u;
        }
        const u8* const bounds = readPtr(slot);
        if (bounds != nullptr &&
            readF32(bounds + 0x4cu) < (readF32(actorA + 0x214u) - readF32(actorB + 0x214u))) {
            const f32 dz = readF32(actorA + 0x224u) - readF32(actorB + 0x224u);
            const f32 dx = readF32(actorA + 0x204u) - readF32(actorB + 0x204u);
            const f32 maxR = readF32(bounds + 0x5cu);
            if (std::fmaf(dx, dx, dz * dz) < maxR * maxR) {
                initSafeString(outStr, 0x102adf14u);
                return;
            }
        }
    }
    initSafeString(outStr, 0x102adef4u);
}

u8* createTerrainParamObj0392dd90(u16 id, const u8* desc) {
    u8* const obj = callPtr(0x0308e5a0u, 0xacu, readPtr(desc + 0x04u), 4u);
    if (obj == nullptr) {
        return nullptr;
    }
    writeU16(obj + 0x02u, static_cast<u16>(readU32(desc + 0x0cu)));
    writeU16(obj + 0x00u, id);
    writeU32(obj + 0x54u, 0x1033ac54u);
    callVoid(0x03ad417cu, obj + 0x04u);
    writeU32(obj + 0x24u, 0x1033ac0cu);
    callVoid(0x03ad417cu, obj + 0x28u);
    writeU32(obj + 0x48u, 0x1033ac0cu);
    initZeroPair(obj + 0x4cu);
    writeU32(obj + 0x54u, 0x1033ade0u);
    initZeroPair(obj + 0x58u);
    writeU32(obj + 0x54u, 0x1033aed0u);
    callVoid(0x03ad4ed0u, obj + 0x60u);
    writeU32(obj + 0x78u, 0x1033abc4u);
    callVoid(0x03acfe58u, obj + 0x7cu);
    writeU32(obj + 0x84u, 0x1033a984u);
    callVoid(0x03acfe58u, obj + 0x8cu);
    writeU32(obj + 0x94u, 0x1033a984u);
    callVoid(0x03acfe58u, obj + 0x9cu);
    writeU32(obj + 0xa4u, 0x1033aaa4u);
    return obj;
}

u8* constructFilterNamePair03893f74(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xa8u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0xa4u, 0x1032e0f4u);
    initFixedSafeString(self + 0x00u, 0x40u, 0x1032e068u, 0x1032e098u);
    initFixedSafeString(self + 0x4cu, 0x40u, 0x1032e068u, 0x1032e098u);
    writeU32(self + 0xa0u, 0u);
    callVoid(0x03893f58u, self);
    return self;
}

u8* constructEffectTaskNode03995094(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x104u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x039e4230u, self);
    writeU32(self + 0x74u, 0x1034ab98u);
    writeU32(self + 0x78u, 0x1034ae58u);
    writeU32(self + 0x7cu, 0x1034ae70u);
    writeU8(self + 0x80u, 4u);
    writeU32(self + 0x84u, 0u);
    writeU32(self + 0xb8u, 0u);
    writeU32(self + 0xbcu, 0u);
    writeU32(self + 0xb4u, 0u);
    writeU32(self + 0xb0u, 0u);
    writeU32(self + 0xacu, 0u);
    writeU8(self + 0xc4u, 0u);
    writeU8(self + 0xc5u, 0u);
    writeU8(self + 0xc7u, 0u);
    writeU8(self + 0xc6u, 2u);
    writeU8(self + 0xc8u, 0xffu);
    writeU32(self + 0xccu, 0u);
    writeU32(self + 0xd8u, 0u);
    writeU32(self + 0xd0u, 0u);
    writeU32(self + 0xd4u, 0u);
    writeU32(self + 0xe0u, 0u);
    writeU32(self + 0xdcu, 0u);
    writeU32(self + 0xecu, 1u);
    writeU32(self + 0xe8u, 0x1034ab48u);
    initZeroTriple(self + 0xf8u);
    writeU16(self + 0x0au, static_cast<u16>(readU16(self + 0x0au) | 6u));
    return self;
}

u8* constructFourRingContainer039021d4(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1bcu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0x10337708u);
    writeU32(self + 0x04u, 0x10337748u);
    initHeapRingBuffer(self + 0x08u, 0x20u);
    initHeapRingBuffer(self + 0x94u, 0x20u);
    initHeapRingBuffer(self + 0x120u, 0x10u);
    initHeapRingBuffer(self + 0x16cu, 0x10u);
    writeU32(self + 0x1b8u, 0u);
    return self;
}

u8* constructDualStringPair0357625c(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x9cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initFixedSafeString(self + 0x00u, 0x40u, 0x102e3d20u, 0x102e3d50u);
    initFixedSafeString(self + 0x4cu, 0x40u, 0x102e3d20u, 0x102e3d50u);
    return self;
}

u8* constructFourLargeRingContainer0398f998(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x2b4u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    initHeapRingBuffer(self + 0x00u, 0x20u);
    initHeapRingBuffer(self + 0x8cu, 0x20u);
    initHeapRingBuffer(self + 0x118u, 0x20u);
    initHeapRingBuffer(self + 0x1a4u, 0x20u);
    writeU32(self + 0x2b0u, 0u);
    return self;
}

u32 isPlayerInSpecialZone03518f20(const u8* self) {
    botw::GuestLocal<std::array<u8, 12>> posBuf;
    u8* const pos = posBuf.ptr()->data();
    const s32 hasPos = callS32(0x0314fc14u, readGuestPtr(0x1046cd00u), pos);
    if (hasPos != 0 && callS32(0x033a0978u, pos) != 0) {
        const u8* const gdtMgr = readGuestPtr(0x1046d5b0u);
        if (checkGdtFlagById(gdtMgr, 0x710u, 0x714u, readU32(self + 0x18u)) != 0u) {
            return 1u;
        }
    }
    const u8* const worldMgr = readGuestPtr(0x1047c390u);
    const u8* const subMgr = readPtr(worldMgr + 0x64u);
    if (subMgr != nullptr && vcallAt<s32>(subMgr, 0x00u, 0x3cu) != 0) {
        return 1u;
    }
    if (hasPos != 0) {
        const u8* const mapData = readGuestPtr(0x1046d6acu);
        const s32 zone = callS32(0x032af85cu, mapData, mapData + 0x114u, readF32(pos + 0x00u),
                                 readF32(pos + 0x08u));
        if (zone == 0x23 || zone == 0x4c || zone == 0x4f) {
            return 1u;
        }
    }
    if (readGuestU8(0x1046ffeau) != 0u) {
        return 1u;
    }
    return 0u;
}

u8* constructFiveSlotHeader03688154(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x60u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 1u);
    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x10u, 1u);
    writeU32(self + 0x0cu, 0x10303ef4u);
    writeU32(self + 0x20u, 1u);
    writeU32(self + 0x1cu, 0x10303f24u);
    writeU32(self + 0x30u, 1u);
    writeU32(self + 0x2cu, 0x10303f54u);
    writeU32(self + 0x40u, 1u);
    writeU32(self + 0x3cu, 0x10303f84u);
    writeU32(self + 0x50u, 1u);
    writeU32(self + 0x4cu, 0x10303fb4u);
    writeU32(self + 0x5cu, 0u);
    return self;
}

u32 initSubAudioHandle034bd924(u8* self, u8* heap, u8* param2) {
    u8* const sub = readPtr(readPtr(self + 0x0cu) + 0x34u);
    if (sub == nullptr || readU8(readPtr(sub + 0x50u)) == readGuestU8(kNullCharAddr)) {
        return 0u;
    }
    u8* const memA = callPtr(0x0308e5a0u, 0x88u, heap, 4u);
    if (memA == nullptr) {
        writeU32(self + 0x58u, 0u);
    } else {
        writePtr(self + 0x58u, callPtr(0x0380d644u, memA, readU32(self + 0xd0u)));
    }
    u8* const memB = callPtr(0x0308e5a0u, 0x30u, heap, 4u);
    u8* created = nullptr;
    if (memB != nullptr) {
        created = callPtr(0x037e5ec0u, memB);
    }
    writePtr(self + 0x68u, created);
    vcallAt<void>(sub + 0x50u, 0x04u, 0x1cu);
    botw::GuestLocal<std::array<u8, 144>> pathBuf;
    callVoid(0x034c50f0u, pathBuf.ptr()->data(), guestPtr(0x102cc5b4u), readPtr(sub + 0x50u));
    callVoid(0x034c6268u, readPtr(self + 0x68u), pathBuf.ptr()->data(), param2, self + 0x04u, 1u);
    return 1u;
}

void updateIndexedSubObject0348352c(u8* self, s32 index, u8* val_2) {
    if (readU8(self + 0x174u) != 0u) {
        return;
    }
    callVoid(0x030bb668u, self + 0x118u);
    if (readU32(self + 0x08u) != 0u && readU32(self + 0x15cu) == 0u &&
        readU32(self + 0x160u) == 0u) {
        u8* const res = callPtr(0x037e61a8u, readPtr(self + 0x08u));
        u8* const rtti = getGuardedRtti(0x10493c74u, 0x10493c80u, 0x102c9978u);
        if (res != nullptr && vcallAt<s32>(res, 0x00u, 0x0cu, rtti) != 0 && index >= 0) {
            const u32 count = readU32(res + 0x20u);
            const u32 slotIdx = static_cast<u32>(index + 1);
            if (static_cast<s32>(slotIdx) < static_cast<s32>(count)) {
                u8* const entry =
                    (slotIdx < count) ? (readPtr(res + 0x24u) + index * 0x6c + 0x6c) : nullptr;
                if (readU32(entry) != 0u) {
                    u8* const targetEntry =
                        (slotIdx < count) ? (readPtr(res + 0x24u) + index * 0x6c + 0x6c) : nullptr;
                    callVoid(0x038ce204u, targetEntry, val_2);
                }
            }
        }
    }
    callVoid(0x030bb69cu, self + 0x118u);
}

u32 resetActorLinkState033b5ba4(u8* self, const u8* vec3) {
    callVoid(0x030bb668u, self + 0x53cu);
    callVoid(0x0378da14u, self + 0x578u);
    writeU32(self + 0x5f4u, 0xffffffffu);
    writeU8(self + 0x5f8u, 2u);
    writeU32(self + 0x5e8u, readGuestU32(0x10549dd0u));
    writeU32(self + 0x5ecu, readGuestU32(0x10549dd4u));
    writeU8(self + 0x5fau, 0u);
    writeU32(self + 0x5f0u, readGuestU32(0x10549dd8u));
    writeU8(self + 0x5fbu, 0u);
    writeU8(self + 0x5fcu, 0u);
    writeU32(self + 0x600u, readU32(vec3 + 0x00u));
    writeU32(self + 0x604u, readU32(vec3 + 0x04u));
    writeU8(self + 0x60cu, 1u);
    writeU32(self + 0x608u, readU32(vec3 + 0x08u));
    if (callS32(0x0378da88u, self + 0x628u) != 0) {
        u8* const actor = callPtr(0x0378de50u, self + 0x628u, 0u, 0u);
        u8* const rtti = getGuardedRtti(0x1048823cu, 0x10488240u, 0x102ba8e8u);
        if (actor != nullptr && vcallAt<s32>(actor, 0xe8u, 0x0cu, rtti) != 0) {
            callVoid(0x033af364u, actor);
        }
        callVoid(0x0378da14u, self + 0x584u);
    }
    callVoid(0x030bb69cu, self + 0x53cu);
    return 1u;
}

void initMessageListeners032e669c(u8* self, u8* heap) {
    if (readU32(self + 0x798u) != 0u) {
        return;
    }
    u8* const listenerA = callPtr(0x0308e5a0u, 0xacu, heap, 4u);
    if (listenerA == nullptr) {
        writePtr(self + 0x798u, nullptr);
    } else {
        callVoid(0x03625fa0u, listenerA);
        writeU32(listenerA + 0x00u, 0x102ab768u);
        u8* const sub = listenerA + 0x04u;
        writeU32(sub + 0x00u, 0x102ab7e0u);
        writeU32(sub + 0x04u, 0xffffffffu);
        callVoid(0x0420cbd8u, sub + 0x08u, 10u, 0x10u, 0x032f0f68u);
        writePtr(self + 0x798u, listenerA);
    }
    botw::GuestLocal<std::array<u8, 8>> msgSpec;
    writeU32(msgSpec.ptr()->data() + 0x00u, 0x102ab788u);
    writeU32(msgSpec.ptr()->data() + 0x04u, 1u);
    vcallAt<void>(listenerA, 0x00u, 0x14u, msgSpec.ptr()->data());

    u8* const listenerB = callPtr(0x0308e5a0u, 0x64u, heap, 4u);
    if (listenerB == nullptr) {
        writeU32(self + 0x7acu, 0u);
    } else {
        callVoid(0x030bb49cu, listenerB);
        callVoid(0x04211384u, listenerB + 0x3cu, 0x28u);
        callVoid(0x0420cbd8u, listenerB + 0x3cu, 10u, 4u, 0x032f0f2cu);
        writePtr(self + 0x7acu, listenerB);
    }
}

u32 dispatchActorHandleCheckA03290868(u8* self) {
    u8* const handleSpec = self + 0x08u;
    if (callS32(0x0378da88u, handleSpec) == 0) {
        return 0u;
    }
    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    resolveActorHandleCommon(handleSpec, handleBuf.ptr()->data(), 0x102a22b0u);
    const u32 result = callU32(0x0328bbc0u, handleBuf.ptr()->data());
    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
    return result;
}

u32 dispatchActorHandleCheckB03290af8(u8* self) {
    u8* const handleSpec = self + 0x14u;
    if (callS32(0x0378da88u, handleSpec) == 0) {
        return 0u;
    }
    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    resolveActorHandleCommon(handleSpec, handleBuf.ptr()->data(), 0x102a22b0u);
    const u32 result = callU32(0x0328be24u, handleBuf.ptr()->data());
    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
    return result;
}

u32 resetAndNotifyLinkedActor033af364(u8* self) {
    callVoid(0x030bb668u, self + 0x584u);
    u8* const handleSpec = self + 0x5c0u;
    callVoid(0x0378da14u, self + 0x5ccu);
    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    resolveActorHandleCommon(handleSpec, handleBuf.ptr()->data(), 0x102ba314u);
    if (callS32(0x030e45d8u, handleBuf.ptr()->data()) != 0) {
        callVoid(0x0379aa84u, self);
    }
    callVoid(0x0378da14u, handleSpec);
    writeU8(self + 0x5d8u, 1u);
    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
    callVoid(0x030bb69cu, self + 0x584u);
    return 1u;
}

void syncStateFlagBits03201e3c(u8* self) {
    const u8* const stateObj = readPtr(self + 0x7c0u);
    if (stateObj == nullptr) {
        return;
    }
    const s32 mode = vcallAt<s32>(stateObj, 0x00u, 0x0cu);
    u32 flags = readU32(self + 0x738u);
    if (mode == 2) {
        if (((flags >> 2u) & 1u) != 1u) {
            u8* const target = readPtr(self + 0x724u);
            writeU8(target + 0x2f8u, static_cast<u8>(readU8(target + 0x2f8u) | 2u));
            writeU32(self + 0x738u, readU32(self + 0x738u) | 4u);
        }
    } else if (mode == 1) {
        if (((flags >> 1u) & 1u) != 1u) {
            u8* const target = readPtr(self + 0x724u);
            writeU8(target + 0x2f8u, static_cast<u8>(readU8(target + 0x2f8u) | 1u));
            flags = readU32(self + 0x738u) | 2u;
            writeU32(self + 0x738u, flags);
        }
        if (((flags >> 2u) & 1u) != 0u) {
            u8* const target = readPtr(self + 0x724u);
            writeU8(target + 0x2f8u, static_cast<u8>(readU8(target + 0x2f8u) & 0xfdu));
            writeU32(self + 0x738u, readU32(self + 0x738u) & 0xfffffffbu);
        }
    } else {
        if (((flags >> 2u) & 1u) != 0u) {
            u8* const target = readPtr(self + 0x724u);
            writeU8(target + 0x2f8u, static_cast<u8>(readU8(target + 0x2f8u) & 0xfdu));
            flags = readU32(self + 0x738u) & 0xfffffffbu;
            writeU32(self + 0x738u, flags);
        }
        if (((flags >> 1u) & 1u) != 0u) {
            u8* const target = readPtr(self + 0x724u);
            writeU8(target + 0x2f8u, static_cast<u8>(readU8(target + 0x2f8u) & 0xfeu));
            writeU32(self + 0x738u, readU32(self + 0x738u) & 0xfffffffdu);
        }
    }
}

u32 updateCameraTargetBox03636e48(u8* unused, u8* param) {
    (void)unused;
    vcallAt<void>(param, 0x04u, 0x1cu);
    if (callS32(0x0310e844u, readGuestPtr(0x1046ca84u), readPtr(param), 0xe91ea5f6u) == 0 ||
        readU8(param + 0x6cu) == 0u || readGuestF32(0x10558a00u) != readF32(param + 0x10u) ||
        readGuestF32(0x10558a04u) != readF32(param + 0x14u) ||
        readGuestF32(0x10558a08u) != readF32(param + 0x18u)) {
        return 0u;
    }
    if (readU32(param + 0x68u) != 0u) {
        const f32 cHalf = readGuestF32(0x102fe890u);
        const f32 dx = (readF32(param + 0x60u) - readF32(param + 0x54u)) * cHalf;
        const f32 dy = (readF32(param + 0x5cu) - readF32(param + 0x50u)) * cHalf;
        const f32 dz = (readF32(param + 0x64u) - readF32(param + 0x58u)) * cHalf;
        const f32 dist = callF32(0x04210488u, std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
        botw::GuestLocal<std::array<u8, 12>> scaleVec;
        writeF32(scaleVec.ptr()->data() + 0x00u, dist);
        writeF32(scaleVec.ptr()->data() + 0x04u, dist);
        writeF32(scaleVec.ptr()->data() + 0x08u, dist);
        botw::GuestLocal<std::array<u8, 48>> mtxBuf;
        callVoid(0x02523e94u, mtxBuf.ptr()->data(), scaleVec.ptr()->data(), param + 0x10u);
        callVoid(0x0383c93cu, readGuestPtr(0x1047c6e0u), readPtr(param + 0x68u),
                 mtxBuf.ptr()->data(), 1u);
    }
    return 1u;
}

u32 isSecondaryActorAlive033af068(u8* self) {
    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    resolveActorHandleCommon(self + 0x5ccu, handleBuf.ptr()->data(), 0x102ba314u);
    const s32 ok = callS32(0x033bb4ecu, handleBuf.ptr()->data());
    u32 result = 0u;
    if (ok != 0 && readU8(self + 0x5d8u) == 0u) {
        result = 1u;
    }
    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
    return result;
}

u32 checkActorHandleMatch03397e18(u8* unused, const u8* handleSpec) {
    (void)unused;
    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    resolveActorHandleCommon(handleSpec, handleBuf.ptr()->data(), 0x102b9304u);
    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = 0x102b9850u;
    keyStr->vtbl = kSafeStringVtblAddr;
    const u32 result = callU32(0x030e70e0u, handleBuf.ptr()->data(), keyStr.ptr());
    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
    return result;
}

void forwardToLinkedActor033ba3e0(u8* self, u8* val_1) {
    callVoid(0x0379c048u, self);
    u8* const handleSpec = self + 0x628u;
    if (callS32(0x0378da88u, handleSpec) == 0) {
        return;
    }
    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    resolveActorHandleCommon(handleSpec, handleBuf.ptr()->data(), 0x102ba8c8u);
    callVoid(0x030e0bd0u, handleBuf.ptr()->data(), val_1);
    callVoid(0x031f9d70u, handleBuf.ptr()->data(), 2u);
}

} // namespace ksys

BOTW_EXPORT(0x031a2a5c, &ksys::computeBandValue031a2a5c);
BOTW_EXPORT(0x031a2d2c, &ksys::lookupBandEntry031a2d2c);
BOTW_EXPORT(0x0365aa10, &ksys::updateSkyColorCurve0365aa10);
BOTW_EXPORT(0x03724c74, &ksys::createActionWrapperC03724c74);
BOTW_EXPORT(0x0372de64, &ksys::createActionWrapperD0372de64);
BOTW_EXPORT(0x03860298, &ksys::insertRbTreeNodeCmp03860298);
BOTW_EXPORT(0x0352ca90, &ksys::constructTriggerActionA0352ca90);
BOTW_EXPORT(0x03136f30, &ksys::insertRbTreeNodeU32At0c03136f30);
BOTW_EXPORT(0x0317b670, &ksys::insertRbTreeNodeU32At100317b670);
BOTW_EXPORT(0x034fa934, &ksys::insertRbTreeNodeU32At0cVtbl14034fa934);
BOTW_EXPORT(0x03524818, &ksys::switchActiveSubSlot03524818);
BOTW_EXPORT(0x03531b58, &ksys::constructTriggerActionB03531b58);
BOTW_EXPORT(0x0365ef90, &ksys::checkMultiGameDataFlags0365ef90);
BOTW_EXPORT(0x0356e93c, &ksys::syncTargetTransformToResource0356e93c);
BOTW_EXPORT(0x0330c4dc, &ksys::selectActorInteractionTag0330c4dc);
BOTW_EXPORT(0x0392dd90, &ksys::createTerrainParamObj0392dd90);
BOTW_EXPORT(0x03893f74, &ksys::constructFilterNamePair03893f74);
BOTW_EXPORT(0x03995094, &ksys::constructEffectTaskNode03995094);
BOTW_EXPORT(0x039021d4, &ksys::constructFourRingContainer039021d4);
BOTW_EXPORT(0x0357625c, &ksys::constructDualStringPair0357625c);
BOTW_EXPORT(0x0398f998, &ksys::constructFourLargeRingContainer0398f998);
BOTW_EXPORT(0x03518f20, &ksys::isPlayerInSpecialZone03518f20);
BOTW_EXPORT(0x03688154, &ksys::constructFiveSlotHeader03688154);
BOTW_EXPORT(0x034bd924, &ksys::initSubAudioHandle034bd924);
BOTW_EXPORT(0x0348352c, &ksys::updateIndexedSubObject0348352c);
BOTW_EXPORT(0x033b5ba4, &ksys::resetActorLinkState033b5ba4);
BOTW_EXPORT(0x032e669c, &ksys::initMessageListeners032e669c);
BOTW_EXPORT(0x03290868, &ksys::dispatchActorHandleCheckA03290868);
BOTW_EXPORT(0x03290af8, &ksys::dispatchActorHandleCheckB03290af8);
BOTW_EXPORT(0x033af364, &ksys::resetAndNotifyLinkedActor033af364);
BOTW_EXPORT(0x03201e3c, &ksys::syncStateFlagBits03201e3c);
BOTW_EXPORT(0x03636e48, &ksys::updateCameraTargetBox03636e48);
BOTW_EXPORT(0x033af068, &ksys::isSecondaryActorAlive033af068);
BOTW_EXPORT(0x03397e18, &ksys::checkActorHandleMatch03397e18);
BOTW_EXPORT(0x033ba3e0, &ksys::forwardToLinkedActor033ba3e0);
