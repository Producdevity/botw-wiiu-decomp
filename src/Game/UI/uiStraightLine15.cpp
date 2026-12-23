#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"
#include "botw/types.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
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

[[maybe_unused]] inline u64 readGuestU64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u64>(*botw::guest_to_host<be<u64>>(addr));
#else
    (void)addr;
    return 0ull;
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

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline u8 readU8(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *p;
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*reinterpret_cast<const be<u16>*>(p));
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(p));
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(p));
#else
    (void)p;
    return 0;
#endif
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(p));
#else
    (void)p;
    return 0.0f;
#endif
}

[[maybe_unused]] inline u8* readPtr(const u8* p) { return guestPtr(readU32(p)); }

[[maybe_unused]] inline void writeU8(u8* p, u8 val) {
#if BOTW_GUEST_LAYOUT
    *p = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU16(u8* p, u16 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u16>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU32(u8* p, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeS32(u8* p, s32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<s32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU64(u8* p, u64 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u64>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeF32(u8* p, f32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<f32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writePtr(u8* p, const u8* val) {
#if BOTW_GUEST_LAYOUT
    writeU32(p, botw::host_to_guest(val));
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline bool hasSubObj(const u8* self, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(botw::host_to_guest(self) + offset) != 0u;
#else
    return (self + offset) != nullptr;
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

template <typename... Args> [[maybe_unused]] inline f64 callF64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0;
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

[[maybe_unused]] inline f64 packedUintToDouble(u32 lowWord) {
    const u64 bits = (0x43300000ull << 32) | static_cast<u64>(lowWord);
    return std::bit_cast<f64>(bits);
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

[[maybe_unused]] inline void clearUiIconTextureCommon(u8* obj, u32 fieldOff, u32 ptrOff) {
    u8* holder = readPtr(obj + fieldOff);
    if (holder != nullptr && readPtr(holder + ptrOff) != nullptr) {
        botw::GuestLocal<std::array<u8, 92>> buf;
        u8* base = buf.ptr()->data();
        u8* keySafe = base + 0x00u;
        u8* outSafe = base + 0x08u;
        u8* bssSafe = base + 0x10u;
        u8* charBuf = base + 0x1cu;

        callVoid(0x03a38bf4u, outSafe);
        writePtr(keySafe + 0x00u, readPtr(readPtr(obj + fieldOff) + ptrOff));
        writeU32(keySafe + 0x04u, 0x10263910u);
        if (callS32(0x03083a6cu, keySafe, outSafe) == 0) {
            writePtr(bssSafe + 0x00u, charBuf);
            writeU32(bssSafe + 0x04u, 0x10263950u);
            writeU32(bssSafe + 0x08u, 0x40u);
            callVoid(0x030b0fbcu, bssSafe);
            writeU8(readPtr(bssSafe + 0x00u), readGuestU8(0x10263a00u));
            writeU32(bssSafe + 0x04u, 0x10218dfcu);
            callVoid(0x0361e830u, bssSafe, outSafe);
        }
    }
}

[[maybe_unused]] inline f32 getActorScaleParamCommon(const u8* obj, u32 lowModeOff,
                                                     u32 highModeOff) {
    const u32 mode = readU32(obj + 0xb4u);
    const u8* sub = readPtr(readPtr(readPtr(obj + 0x00u) + 0x39cu) + 0x78u);
    const u8* arr = readPtr(sub + 0x244u);
    if (readU32(sub + 0x240u) > 4u) {
        arr += 0x10u;
    }
    const u32 off = (mode == 0u || mode > 3u) ? lowModeOff : highModeOff;
    return static_cast<f32>(packedUintToDouble(readU32(readPtr(arr) + off) ^ 0x80000000u) -
                            readGuestF64(0x101ab0a8u));
}

[[maybe_unused]] inline void bindMapOverlayPaneCommon(u8* overlay, u8* pane, u32 xAddr, u32 yAddr,
                                                      u32 keyAddr, u32 lookupFn) {
    writePtr(overlay + 0x00u, pane);
    if (pane != nullptr) {
        writeU8(pane + 0x44u, static_cast<u8>(readU8(pane + 0x44u) & 0xfeu));
    }
    u8* curPane = readPtr(overlay + 0x00u);
    const f32 valX = readGuestF32(xAddr);
    const f32 valY = readGuestF32(yAddr);
    if (curPane != nullptr) {
        writeF32(curPane + 0x1cu, valX);
        writeF32(curPane + 0x20u, valY);
        writeU8(curPane + 0x44u, static_cast<u8>(readU8(curPane + 0x44u) | 0x10u));
        writeF32(curPane + 0x24u, valX);
        if (readPtr(overlay + 0x00u) != nullptr) {
            botw::GuestLocal<std::array<u8, 8>> keySafe;
            u8* keyPtr = keySafe.ptr()->data();
            writeU32(keyPtr + 0x00u, keyAddr);
            writeU32(keyPtr + 0x04u, 0x10263910u);
            writePtr(overlay + 0x0cu, callPtr(lookupFn, overlay, keyPtr));
        }
    }
}

} // namespace

namespace uking::ui {

void cleanupUiSession_02c233b0(u8* ctx) {
    if (callU32(0x037d36acu) != 0u) {
        callVoid(0x033907acu, readGuestPtr(0x1046e12cu));
    }
    callVoid(0x032c2b58u, readPtr(ctx + 0x1f0u));
    u8* mgr = readGuestPtr(0x1046d6d8u);
    if (mgr != nullptr) {
        callVoid(0x032c2e9cu, mgr, readPtr(ctx + 0x1f0u));
        callVoid(0x032c2c90u, mgr, readPtr(ctx + 0x1f0u));
    }
    callVoid(0x02dbfe04u, readGuestPtr(0x10464064u));
    callVoid(0x02e4e1e4u, readGuestPtr(0x10467cacu));
    callVoid(0x02e38d60u, readGuestPtr(0x10467c3cu));
    callVoid(0x029f98f0u, readGuestPtr(0x104634e0u));
    u8* subMgr = readGuestPtr(0x1046378cu);
    if (subMgr != nullptr) {
        callVoid(0x02a2a920u, subMgr, readPtr(ctx + 0x1f0u));
    }
    callVoid(0x035f8b18u, readGuestPtr(0x1047b04cu), readPtr(ctx + 0x1f0u));
}

void resolveActorBoneHandle_02d64740(u8* actor) {
    const s32 mode = readS32(actor + 0x16fcu);
    if (mode == 1) {
        writeU64(actor + 0x1d54u, callU64(0x031abb78u, actor, guestPtr(0x101e5720u)));
        return;
    }
    if (mode == 2) {
        writeU64(actor + 0x1d54u, callU64(0x031abb78u, actor, guestPtr(0x101e5734u)));
        return;
    }
    if (mode == 3) {
        writeU64(actor + 0x1d54u, callU64(0x031abb78u, actor, guestPtr(0x101e5748u)));
    }
}

void classifyPackedSample_02d69e08(u8* unusedCtx, const u8* packedPtr, u8* outClass) {
    (void)unusedCtx;
    const u32 packed = readU32(packedPtr);
    const u32 entryOff = (packed >> 20) & 0xff0u;
    const f32 frac =
        static_cast<f32>(packedUintToDouble(packed & 0xffffffu) - readGuestF64(0x101e4cc0u));
    const f32 scale = readGuestF32(0x101e4cb8u);
    const u32 entryAddr = 0x10261368u + entryOff;
    const f32 y =
        std::fmaf(readGuestF32(entryAddr + 0x0cu) * frac, scale, readGuestF32(entryAddr + 0x08u));
    const f32 x =
        std::fmaf(readGuestF32(entryAddr + 0x04u) * frac, scale, readGuestF32(entryAddr + 0x00u));

    if (y < readGuestF32(0x101e58a0u)) {
        if (y < readGuestF32(0x101e58a4u)) {
            *outClass = 1u;
            return;
        }
        const f32 threshX = readGuestF32(0x101e5360u);
        if (x > threshX) {
            *outClass = 2u;
        } else if (x < threshX) {
            *outClass = 3u;
        }
        return;
    }
    *outClass = 0u;
}

u32 getUiDefaultColor_030adcf0() {
    u8* cfg = readGuestPtr(0x1046c8e8u);
    if (cfg != nullptr && readU8(cfg + 0x20u) != 0u) {
        return readU32(cfg + 0x10u);
    }

    botw::GuestLocal<std::array<u8, 28>> buf;
    u8* base = buf.ptr()->data();
    writeU32(base + 0x00u, 0u);
    const u32 valA = callU32(0x030ac9c4u);
    const u32 valB = callU32(0x030acb24u);
    writeU32(base + 0x08u, valB);
    writeU32(base + 0x04u, valA);
    if (callU32(0x030ad79cu, base + 0x00u, base + 0x04u, base + 0x08u) != 0u) {
        return readU32(base + 0x00u);
    }

    writeU32(base + 0x0cu, valA);
    writeU32(base + 0x14u, valA);
    const u32 valC = callU32(0x030acabcu, base + 0x14u);
    writeU32(base + 0x18u, valC);
    writeU32(base + 0x10u, valC);
    callVoid(0x030ad79cu, base + 0x00u, base + 0x0cu, base + 0x10u);
    return readU32(base + 0x00u);
}

u32 matchActorTagOrName_02b76388(const u8* actor, const u8* name) {
    const u8* sub = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    const u8* arr = readPtr(sub + 0x244u);
    if (readU32(sub + 0x240u) > 0x2eu) {
        arr += 0x2eu * 4u;
    }
    const u8* entry = readPtr(arr);
    const u32 hash = callU32(0x030e0578u, name);
    if (readU8(readPtr(entry + 0x40u)) != readGuestU8(0x10263a00u) &&
        callS32(0x03395380u, name, entry + 0x40u) != 0) {
        return 1u;
    }
    if (callS32(0x036297a0u, hash, entry + 0x2cu, 0x2cu) != 0) {
        return 1u;
    }
    return 0u;
}

s32 setHomeButtonMenuEnabled_02e25ab0(u8* mgr, s32 enable) {
    u8* mutex = mgr + 0x14u;
    callVoid(0x030bb668u, mutex);
    writeU8(mgr + 0x10u, static_cast<u8>(enable));
    if (readGuestU32(0x1046ff74u) == 0u) {
        const u32 cur = callU32(0x04005128u);
        writeU8(mgr + 0x10u, cur == 1u ? 1u : 0u);
        callVoid(0x030bb69cu, mutex);
        return 1;
    }

    s32 ok = 1;
    if (enable == 0) {
        ok = callS32(0x034ed980u);
        if (ok == 0) {
            writeU8(mgr + 0x10u, 0u);
        }
    } else {
        callVoid(0x034eda78u);
    }
    callVoid(0x030bb69cu, mutex);
    return ok;
}

void dispatchInputNotification_02e314fc(u8* listener) {
    botw::GuestLocal<std::array<u8, 12>> buf;
    u8* base = buf.ptr()->data();

    const s32 countA = callS32(0x02e19854u, 0u);
    writeS32(base + 0x00u, countA);
    const s32 countB = callS32(0x02e19784u, 0u);
    writeS32(base + 0x04u, countB);
    const s32 countC = callS32(0x02e196d4u, 0u);
    writeS32(base + 0x08u, countC);

    if (countA > 0) {
        callVoid(0x02e31408u, listener, base + 0x00u);
        return;
    }
    if (countB > 0) {
        callVoid(0x02e31454u, listener, base + 0x04u);
        return;
    }
    if (countC > 0) {
        callVoid(0x02e314a0u, listener, base + 0x08u);
        return;
    }
    callVoid(0x02e314ecu, listener);
}

u8* normalizeAngleTriple_02e554ac(u8* vec) {
    if (readF32(vec + 0x00u) < readGuestF32(0x10216154u)) {
        writeF32(vec + 0x00u, -readF32(vec + 0x00u));
        writeF32(vec + 0x04u,
                 static_cast<f32>(callF64(0x02e5527cu, static_cast<f64>(-readF32(vec + 0x04u)))));
        const f64 zVal = callF64(0x02e553f8u, vec + 0x08u);
        writeF32(vec + 0x08u, static_cast<f32>(callF64(0x02e5527cu, zVal)));
    }
    const f32 pitch = readF32(vec + 0x04u);
    const f32 pi2 = readGuestF32(0x10216148u);
    if (pitch < readGuestF32(0x10216158u)) {
        writeF32(vec + 0x04u, static_cast<f32>(callF64(
                                  0x02e5527cu, static_cast<f64>(static_cast<f32>(pitch + pi2)))));
        const f64 zVal = callF64(0x02e553f8u, vec + 0x08u);
        writeF32(vec + 0x08u, static_cast<f32>(callF64(0x02e5527cu, zVal)));
    } else if (readGuestF32(0x1021615cu) < pitch) {
        const f64 normPi2 = callF64(0x02e5527cu, static_cast<f64>(pi2));
        writeF32(vec + 0x04u,
                 static_cast<f32>(callF64(0x02e5527cu, static_cast<f64>(static_cast<f32>(
                                                           normPi2 - static_cast<f64>(pitch))))));
        const f64 zVal = callF64(0x02e553f8u, vec + 0x08u);
        writeF32(vec + 0x08u, static_cast<f32>(callF64(0x02e5527cu, zVal)));
    }
    return vec;
}

u32 disposeUiNodeA_03072a38() {
    u8* node = readGuestPtr(0x105491b4u);
    const u32 tag = readGuestU32(0x105491b8u);
    if (node == nullptr || readU32(node + 0x0cu) != tag) {
        return 0u;
    }
    if (readU32(node + 0x0cu) == tag) {
        u8* target = readPtr(node + 0x10u);
        callVoid(0x03b9f470u, target, guestPtr(0x1025cd40u), readU32(readPtr(node + 0x14u)));
        node = readGuestPtr(0x105491b4u);
        callVoid(0x03ba12a8u, target, node, guestPtr(0x1025cd40u), readU32(readPtr(node + 0x14u)));
        callVoid(0x03b95ad8u, readGuestPtr(0x105491b4u), 0xffffffffu);
    }
    return 1u;
}

void initMenuController_02dc6e1c(u8* obj, u8* heap) {
    u8* mgr = readGuestPtr(0x1046d3acu);
    if (mgr != nullptr) {
        u8* allocA = callPtr(0x0308e5a0u, 0x2cu, heap, 4u);
        u8* subA = nullptr;
        if (allocA != nullptr) {
            subA = callPtr(0x037d6948u, allocA, obj + 0x04u);
        }
        writePtr(obj + 0xd8u, subA);

        botw::GuestLocal<std::array<u8, 12>> cbBuf;
        u8* cb = cbBuf.ptr()->data();
        writePtr(cb + 0x00u, obj + 0x44u);
        writeU32(cb + 0x04u, 0x101eba10u);
        callVoid(0x02db0884u, obj + 0x3cu, cb);

        u8* allocB = callPtr(0x0308e5a0u, 4u, heap, 4u);
        if (allocB != nullptr) {
            writeU32(allocB + 0x00u, 0x101ec058u);
        }
        writePtr(mgr + 0x175b8u, allocB);
        callVoid(0x032bd71cu, 0x02dcbaa8u);
    }
}

u32 updateCaptureOverlay_02f570d0(u8* obj) {
    u8* target = readPtr(readGuestPtr(0x1046f428u) + 0x1ecu);
    if (target == nullptr) {
        return 0u;
    }
    u8* paneA = readPtr(obj + 0x1c14u);
    if (paneA == nullptr) {
        return 0u;
    }
    u8* paneB = readPtr(obj + 0x1c18u);
    if (paneB == nullptr) {
        return 0u;
    }
    const s32 width = ppcFctiwz(static_cast<f64>(readF32(paneA + 0x3cu) * readF32(paneB + 0x34u)));
    const s32 height = ppcFctiwz(static_cast<f64>(readF32(paneA + 0x40u) * readF32(paneB + 0x38u)));
    callVoid(0x033e5638u, target, width, height);
    callVoid(0x033e564cu, static_cast<f64>(readF32(obj + 0x1c34u)), target, obj + 0x1c50u);
    return 1u;
}

void updateClockDisplay_02f676f4(u8* screen) {
    writeU8(screen + 0x2192u, 0u);
    const f64 curHour = callF64(0x0307be74u);
    s32 hourInt = ppcFctiwz(curHour);
    const f64 bias = readGuestF64(0x1022f8d0u);
    f32 hourF =
        static_cast<f32>(packedUintToDouble(static_cast<u32>(hourInt) ^ 0x80000000u) - bias);
    if (static_cast<f64>(hourF) != curHour &&
        curHour < static_cast<f64>(readGuestF32(0x1022f87cu))) {
        hourInt -= 1;
        hourF =
            static_cast<f32>(packedUintToDouble(static_cast<u32>(hourInt) ^ 0x80000000u) - bias);
    }
    if (hourF != readF32(screen + 0x218cu)) {
        writeF32(screen + 0x218cu, hourF);
        writeU8(screen + 0x2192u, 1u);
    }
    callVoid(0x02f6758cu, screen);
}

u8* createScreenWidget_0305c4b8(u8* unusedCtx, u8* heapArg, u8* allocMode) {
    (void)unusedCtx;
    u8* heap = callPtr(0x037d36f8u, heapArg);
    u32 prevHeap = 1u;
    if (heap != nullptr) {
        prevHeap = callU32(0x030aa420u, readGuestPtr(0x1046c8b0u), heap);
    }
    botw::GuestLocal<std::array<u8, 8>> infoBuf;
    u8* obj = callPtr(0x0308e5f8u, 0x174u, heap, allocMode, infoBuf.ptr()->data());
    if (obj != nullptr) {
        callVoid(0x04211384u, obj, 0x174u);
        callVoid(0x02f3743cu, obj);
        writeU32(obj + 0x00u, 0x1022a6bcu);
        writeU32(obj + 0x18u, 0x1022a734u);
    }
    if (prevHeap != 1u) {
        callVoid(0x030aa420u, readGuestPtr(0x1046c8b0u), prevHeap);
    }
    return obj;
}

s32 getPouchCategoryCapacity_03061178(s32 cat) {
    if (static_cast<u32>(cat - 3) < 4u) {
        return 20;
    }
    if (cat == 0) {
        return callS32(0x02e1af7cu, 0u);
    }
    if (cat == 1) {
        const s32 baseCap = callS32(0x02e17774u, 0u);
        const s32 bonusCap = callS32(0x02eaf744u, readGuestPtr(0x10469978u), 2u, 0u);
        return baseCap + bonusCap;
    }
    if (cat == 2) {
        return callS32(0x02e1a9acu, 0u);
    }
    return 0;
}

u32 queryActorResourceInfo_02b63a3c(u8* actor, u8* keyA, u8* keyB, u8* outInfo) {
    if (callS32(0x034cc2ccu, actor, 0u) == 0) {
        return 0u;
    }
    if (keyA != nullptr) {
        callVoid(0x034c9f68u, actor, keyA);
    }
    if (keyB != nullptr) {
        callVoid(0x034ca034u, actor, keyB);
    }
    if (outInfo != nullptr) {
        writeU32(outInfo + 0x00u, readU32(actor + 0x58u));
        writeU32(outInfo + 0x04u, 0u);
    }
    return 1u;
}

u32 checkActorSensorCondition_02d72a38(u8* actor, u32 key, u32 subKey) {
    if (callS32(0x02da2328u, actor) == 0) {
        botw::GuestLocal<std::array<u8, 8>> safeStrBuf;
        u8* safeStr = safeStrBuf.ptr()->data();
        writeU32(safeStr + 0x00u, readGuestU32(0x101e4cf0u));
        writeU32(safeStr + 0x04u, readGuestU32(0x101e4cf4u));
        if (callS32(0x0370f324u, readPtr(actor + 0x394u), 0x31u, 0u, key, subKey, safeStr, 1u) !=
                0 ||
            callS32(0x0370e3bcu, readPtr(actor + 0x394u), key, subKey) != 0) {
            return 1u;
        }
    }
    return 0u;
}

f32 getActorSensorRange_02d73ce4(u8* actor) {
    const u32 flags = readU32(callPtr(0x03290c40u, actor + 0x1d94u));
    if (((flags >> 10) & 1u) != 0u) {
        const u8* sub = readPtr(readPtr(actor + 0x39cu) + 0x78u);
        const u8* arr = readPtr(sub + 0x244u);
        if (readU32(sub + 0x240u) > 0x15u) {
            arr += 0x15u * 4u;
        }
        return readF32(readPtr(arr) + 0x8ecu);
    }
    if (callS32(0x0329222cu, actor + 0x1d94u) == 0) {
        return readGuestF32(0x101e5364u);
    }
    const u8* sub = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    const u8* arr = readPtr(sub + 0x244u);
    if (readU32(sub + 0x240u) > 0x15u) {
        arr += 0x15u * 4u;
    }
    return readF32(readPtr(arr) + 0x95cu);
}

void updateUiDialogState_02e8b3a0(u8* dialog) {
    if (callS32(0x02e89ab4u, dialog) == 0) {
        return;
    }
    if (readU8(dialog + 0x36u) != 0u) {
        callVoid(0x02e89ce0u, dialog);
        return;
    }
    const s32 state = readS32(dialog + 0x28u);
    if (state == 0xf) {
        callVoid(0x02e89c48u, dialog);
        writeU16(dialog + 0x24u, static_cast<u16>(readU16(dialog + 0x24u) | 0x2000u));
        callVoid(0x02e8ab28u, dialog);
        callVoid(0x02e8afccu, dialog);
    } else if (state == 0xd) {
        callVoid(0x02e89f44u, dialog);
        callVoid(0x02e8ab28u, dialog);
        callVoid(0x02e8afccu, dialog);
    } else {
        callVoid(0x02e8a158u, dialog);
        callVoid(0x02e8ab28u, dialog);
        callVoid(0x02e8afccu, dialog);
    }
}

u32 applyPouchSlotDelta_0306c6ec(u8* slot) {
    const u32 kind = readU32(slot + 0x00u);
    if (kind < 1u) {
        callVoid(0x02e17f58u, -readS32(slot + 0xf4u), 0u);
        return 1u;
    }
    if (kind == 1u) {
        callVoid(0x02e17f58u, -readS32(slot + 0xf4u), 0u);
        u8* mgr = readGuestPtr(0x10469978u);
        if (mgr == nullptr) {
            return 0u;
        }
        callVoid(0x02ebc224u, mgr, slot + 0x04u, 1u, 0u);
        return 1u;
    }
    if (kind == 2u) {
        callVoid(0x02e17f08u, -readS32(slot + 0xf4u), 0u);
    }
    return 1u;
}

u32 initActorModelBinding_02b0afd8(u8* binding, u8* heap) {
    u8* res = callPtr(0x03798d08u, readPtr(binding + 0x00u));
    if (res != nullptr) {
        callVoid(0x03812e08u, static_cast<f64>(readGuestF32(0x101aaf60u)), res);
        u8* mem = callPtr(0x0308e5a0u, 0xb4u, heap, 4u);
        u8* model = nullptr;
        if (mem != nullptr) {
            model = callPtr(0x0333c018u, mem);
        }
        writePtr(binding + 0x04u, model);
        if (model == nullptr ||
            callS32(0x0333c448u, model, readPtr(binding + 0x00u), res, heap) == 0) {
            return 0u;
        }
    }
    return 1u;
}

void updateEnemyTargetLink_02bb9b98(u8* ctrl) {
    if (readU8(readPtr(ctrl + 0x250u)) != 0u &&
        readF32(ctrl + 0x1e8u) < readGuestF32(0x101b6e80u)) {
        callVoid(0x02bb9b1cu, ctrl, 0u);
        return;
    }
    callVoid(0x02bb9b1cu, ctrl, readU8(ctrl + 0x29bu));
    u8* actor = callPtr(0x02c0378cu, ctrl + 0x10u);
    if (actor != nullptr) {
        const u32 idx = static_cast<u32>(readU8(actor + 0xcceu));
        u8* target = actor + 0xc7cu;
        if (idx < 2u) {
            target += idx * 0xcu;
        }
        const u32 handle = callU32(0x02bb7634u, ctrl);
        callVoid(0x0378dc60u, target, handle);
    }
}

void clampWidgetMetrics_02bf81e0(u8* widget) {
    const f32 thresh0 = readGuestF32(0x101bcec4u);
    f32 v0 = callF32(0x02e58aacu, static_cast<f64>(readF32(readPtr(widget + 0x8cu))));
    if (!(thresh0 < v0)) {
        v0 = readGuestF32(0x101bcec8u);
    }
    writeF32(widget + 0xacu, v0);

    f32 v1 = readF32(readPtr(widget + 0x90u));
    v1 = (v1 >= 0.0f) ? v1 : thresh0;
    if (!(v1 < readGuestF32(0x101bceccu))) {
        v1 = readGuestF32(0x101bced0u);
    }
    writeF32(widget + 0xb0u, v1);

    const f32 defVal = readGuestF32(0x101bced4u);
    f32 v2 = readF32(readPtr(widget + 0x94u));
    if (!(thresh0 < v2)) {
        v2 = defVal;
    }
    writeF32(widget + 0xb4u, v2);

    f32 v3 = readF32(readPtr(widget + 0x98u));
    if (!(thresh0 < v3)) {
        v3 = defVal;
    }
    writeF32(widget + 0xb8u, v3);

    const f32 v4 = callF32(0x02e58b34u, static_cast<f64>(readF32(readPtr(widget + 0xa8u))));
    writeF32(widget + 0xbcu, v4);
}

u32 tryTriggerActorAction_02da0d9c(u8* actor) {
    if (callS32(0x02d9f494u, actor) != 0) {
        const u8* sub = readPtr(readPtr(actor + 0x39cu) + 0x78u);
        const u8* arr = readPtr(sub + 0x244u);
        if (readU32(sub + 0x240u) > 0x15u) {
            arr += 0x15u * 4u;
        }
        if (readF32(readPtr(arr) + 0x47cu) < readF32(actor + 0x1ae4u)) {
            const f32 val = readGuestF32(0x101e86a8u);
            writeU32(actor + 0x16a8u, readU32(actor + 0x169cu));
            callVoid(0x02d4ad40u, static_cast<f64>(val), actor, guestPtr(0x101e8710u), 1u);
            if (callS32(0x02d9f648u, actor) == 0) {
                callVoid(0x02d4b3d4u, actor, 1u);
            }
            return 1u;
        }
    }
    return 0u;
}

u32 getPlayerInputPriority_02da6180() {
    if (callS32(0x02e1adccu, 0u) != 0) {
        return 5u;
    }
    if (callS32(0x02e1adbcu, 0u) != 0) {
        return 4u;
    }
    if (callS32(0x02e1adacu, 0u) != 0) {
        return 3u;
    }
    if (callS32(0x02e1ad9cu, 0u) != 0) {
        return 2u;
    }
    return callU32(0x02e1ad8cu, 0u);
}

u32 updateQuestMarkerTarget_02e3f94c(u8* mgr, const u8* info) {
    if (info != nullptr && readPtr(info + 0x4fcu) != nullptr) {
        botw::GuestLocal<std::array<u8, 12>> buf;
        u8* base = buf.ptr()->data();
        writeU32(base + 0x00u, 0u);
        writeU32(base + 0x04u, 0x10214be8u);
        writeU32(base + 0x08u, 0x10263910u);
        callVoid(0x03420c1cu, readPtr(info + 0x4fcu) + 0x1cu, base + 0x00u, base + 0x04u);

        const u32 targetId = readU32(base + 0x00u);
        if (readU32(mgr + 0x1950u) == targetId &&
            readGuestF32(0x102148bcu) < readF32(mgr + 0x1944u)) {
            return 0u;
        }
        writeU32(mgr + 0x1950u, targetId);
    }
    u8* sub = callPtr(0x02e3f90cu, mgr);
    return callU32(0x02e3eddcu, sub, 0u, 1u);
}

u32 readActorWorldPosition_02e5aa84(u8* actorHandle, u8* outVec) {
    u8* posPtr;
    if (callS32(0x030e01e4u, actorHandle) == 0) {
        posPtr = callPtr(0x030e3c50u, actorHandle);
    } else {
        botw::GuestLocal<std::array<u8, 12>> accBuf;
        u8* acc = accBuf.ptr()->data();
        writeU8(acc + 0x00u, 0u);
        writeU32(acc + 0x04u, 0u);
        writeU8(acc + 0x08u, 0u);
        callVoid(0x030dffc0u, acc, actorHandle);
        posPtr = callPtr(0x02d3c9d4u, acc);
        callVoid(0x031f9d70u, acc, 2u);
    }
    const u32 err = callU32(0x037d1604u, posPtr);
    if (err == 0u) {
        writeU32(outVec + 0x00u, readU32(posPtr + 0x00u));
        writeU32(outVec + 0x04u, readU32(posPtr + 0x04u));
        writeU32(outVec + 0x08u, readU32(posPtr + 0x08u));
    }
    return (err ^ 1u) & 0xffu;
}

void clearUiIconTextureA_02e93348(u8* obj) { clearUiIconTextureCommon(obj, 0x44u, 0x04u); }

void destroyUiNodeSlot_02e95764(u8* obj, u32 flags) {
    if (obj != nullptr) {
        writeU32(obj + 0x3cu, 0x1021a568u);
        if (callS32(0x0378da88u, obj + 0x4cu) != 0) {
            callVoid(0x0378da14u, obj + 0x4cu);
        }
        botw::GuestLocal<std::array<u8, 8>> emptySafe;
        u8* safePtr = emptySafe.ptr()->data();
        writeU32(safePtr + 0x00u, 0x10263a00u);
        writeU32(safePtr + 0x04u, 0x10263910u);
        callVoid(0x030b0cb8u, obj + 0x58u, safePtr);
        writeU32(obj + 0x64u, 0xffffffffu);
        writeU8(obj + 0x68u, 0u);
        writeU8(obj + 0x69u, 1u);
        writeU32(obj + 0x60u, 0xffffffffu);
        callVoid(0x0378da14u, obj + 0x4cu);
        callVoid(0x02e92c40u, obj, 0u);
        if ((flags & 1u) != 0u) {
            callVoid(0x0308e6d0u, obj);
        }
    }
}

void clearUiIconTextureB_02e9970c(u8* obj) { clearUiIconTextureCommon(obj, 0x40u, 0x08u); }

void destroyShopScreen_02fa56fc(u8* screen, u32 flags) {
    if (screen != nullptr) {
        writeU32(screen + 0x0cu, 0x1023dbc0u);
        writeU32(screen + 0x10u, 0x1023e0a8u);
        writeU32(screen + 0xa8u, 0x1023e0b8u);
        writeU32(screen + 0xa4u, 0x1023e0d0u);
        writeU32(screen + 0x1b68u, 0x1023e0e8u);
        u8* mgr = readGuestPtr(0x10469a78u);
        if (mgr != nullptr && callS32(0x02ec9a6cu, mgr) == 0) {
            callVoid(0x02ec999cu, mgr);
        }
        callVoid(0x03008534u, screen, 0u);
        if ((flags & 1u) != 0u) {
            callVoid(0x0308e6d0u, screen);
        }
    }
}

void updateGameOverOptionStates_02fc2884(u8* screen) {
    u8* mgr = readGuestPtr(0x10463798u);
    const bool bit4 = ((readU32(mgr + 0x4cu) >> 4) & 1u) != 0u;
    bool available = false;
    if (bit4 && callS32(0x02a2d920u, mgr, 5u) != 0) {
        available = true;
    } else if (((readU32(readGuestPtr(0x10463798u) + 0x4cu) >> 5) & 1u) != 0u) {
        available = true;
    }
    const u32 disabled = available ? 0u : 1u;

    const u32 resA = callU32(0x03089fdcu, readPtr(screen + 0x1eb4u), disabled) & 0xffu;
    const u32 resB = callU32(0x03089fdcu, readPtr(screen + 0x1eb8u), disabled);
    const u32 resC = callU32(0x03089fdcu, readPtr(screen + 0x20e0u), disabled);
    if ((resA | resB | resC) != 0u) {
        callVoid(0x03a3fd18u, screen);
    }
}

void tickCooldownTimer_02b50928(u8* timer) {
    if (readPtr(timer + 0x00u) != nullptr && readPtr(timer + 0x28u) != nullptr) {
        callVoid(0x02b4f034u, timer);
        u8* timeMgr = readGuestPtr(0x1047c258u);
        const u32 coreId = callU32(0x04005070u);
        const u32 slot = readGuestU32(0x1054aba0u + coreId * 4u);
        u8* dtPtrArr = timeMgr + 0xd8u;
        if (slot < 3u) {
            dtPtrArr += slot * 4u;
        }
        const f32 dt = readF32(readPtr(dtPtrArr));
        const f32 nextTime = readF32(timer + 0x14u) - dt;
        writeF32(timer + 0x14u, nextTime);
        if (nextTime <= readGuestF32(0x101aeefcu)) {
            writeF32(timer + 0x14u, readF32(timer + 0x10u));
            callVoid(0x02b50008u, timer);
        }
    }
}

void clearPauseMenuInputs_02c5713c(s32 mode, u32 arg) {
    if (mode != 3 && mode != 5) {
        callVoid(0x037b5cb8u, readGuestPtr(0x1047c2b8u), guestPtr(0x101c6cc4u), arg, 0u, 0u, 0u);
        callVoid(0x037b5cb8u, readGuestPtr(0x1047c2b8u), guestPtr(0x101c6cb4u), arg, 0u, 0u, 0u);
        callVoid(0x037b5cb8u, readGuestPtr(0x1047c2b8u), guestPtr(0x101c6cd4u), arg, 0u, 0u, 0u);
        u8* sub = readGuestPtr(0x10467bfcu);
        if (sub != nullptr) {
            callVoid(0x02e2c5f0u, sub, arg);
        }
    }
}

void destroyPictureBookScreen_02f5d3a8(u8* screen, u32 flags) {
    if (screen != nullptr) {
        writeU32(screen + 0x0cu, 0x102302acu);
        writeU32(screen + 0x10u, 0x1023025cu);
        writeU32(screen + 0xa8u, 0x1023026cu);
        writeU32(screen + 0xa4u, 0x10230284u);
        u8* g = readGuestPtr(0x104698f8u);
        if (g != nullptr) {
            callVoid(0x02ea35a8u, g);
        }
        callVoid(0x02f5d354u, screen + 0x2000u, 2u);
        callVoid(0x03a774c4u, screen + 0x1cfcu, 2u);
        callVoid(0x03a75b14u, screen + 0x1cbcu, 2u);
        callVoid(0x03008534u, screen, 0u);
        if ((flags & 1u) != 0u) {
            callVoid(0x0308e6d0u, screen);
        }
    }
}

void selectShopTabCategory_02ff1ccc(u8* screen, const u8* tabInfo) {
    const u32 tabIdx = callU32(0x03088a48u, readU32(tabInfo + 0x08u));
    u8* arrA = readPtr(screen + 0x1f0cu);
    if (tabIdx < readU32(screen + 0x1f08u)) {
        arrA += tabIdx * 8u;
    }
    writeU32(arrA + 0x00u, 0u);

    u8* arrB = readPtr(screen + 0x1f0cu);
    if (tabIdx < readU32(screen + 0x1f08u)) {
        arrB += tabIdx * 8u;
    }
    writeU8(arrB + 0x04u, 1u);

    u8* sub = readGuestPtr(0x10467bfcu);
    if (sub != nullptr) {
        const u32 arg = callU32(0x02eb68e4u, readPtr(screen + 0x1b68u), readU32(tabInfo + 0x08u));
        callVoid(0x02e32828u, sub, arg, 0xffffffffu, 1u);
    }
}

u8* constructShopSubWidget_02bfdc24(u8* widget, u8* arg) {
    if (widget == nullptr) {
        widget = callPtr(0x0308e578u, 0x40u);
        if (widget == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x02bfbc78u, widget, arg);
    writeU32(widget + 0x0cu, 0x101be00cu);
    writeU32(widget + 0x24u, 0x101be1b4u);
    u8* sub = hasSubObj(widget, 0x28u) ? (widget + 0x28u) : callPtr(0x0308e578u, 0xcu);
    if (sub != nullptr) {
        callVoid(0x0378dca0u, sub);
    }
    writeU8(widget + 0x34u, 1u);
    writeU32(widget + 0x38u, 2u);
    callVoid(0x02bfdb64u, widget + 0x3cu);
    callVoid(0x02bfdbc4u, widget + 0x3du);
    writeU8(widget + 0x3eu, 0u);
    writeU8(widget + 0x3fu, 0u);
    return widget;
}

void refreshUiPanelVisibility_02ed74ec(u8* panel) {
    u8* pane = readPtr(panel + 0x00u);
    if (pane != nullptr) {
        u8* holder = readPtr(panel + 0x08u);
        if (holder != nullptr && (readU32(holder + 0x2cu) & 1u) != 0u) {
            if (callS32(0x02ed73b0u, panel) == 0) {
                callVoid(0x03a31b10u, readPtr(panel + 0x00u), 0u, 1u);
                callVoid(0x02ed7414u, panel);
                return;
            }
            callVoid(0x03a31898u, readPtr(panel + 0x00u), 0u, 1u, 1u);
            callVoid(0x02ed7414u, panel);
            return;
        }
        callVoid(0x03a31b10u, pane, 0u, 1u);
    }
}

void bindMapOverlayPaneA_03023a84(u8* overlay, u8* pane) {
    bindMapOverlayPaneCommon(overlay, pane, 0x10254860u, 0x10254864u, 0x10254888u, 0x030236c4u);
}

void bindMapOverlayPaneB_0302a434(u8* overlay, u8* pane) {
    bindMapOverlayPaneCommon(overlay, pane, 0x102556d0u, 0x102556d4u, 0x102556f8u, 0x0302a074u);
}

u32 enqueuePlayerAlert_0307d504(u32 kind, u8 flagA, u8 flagB) {
    if (callS32(0x03070ebcu) == 0 || kind > 7u || readGuestPtr(0x104698d0u) == nullptr) {
        return 0u;
    }
    callVoid(0x02e8ed94u, readGuestPtr(0x104698d0u), 0u, 1u, 0u);
    botw::GuestLocal<std::array<u8, 8>> msgBuf;
    u8* msg = msgBuf.ptr()->data();
    callVoid(0x02f8297cu, msg);
    writeU32(msg + 0x00u, kind);
    writeU8(msg + 0x04u, flagA);
    writeU8(msg + 0x05u, flagB);
    callVoid(0x02f7ef90u, msg);
    return 1u;
}

u8* constructStringTaskA_030b8868(u8* task, const u8* args, u32 priority, u32 flags) {
    if (task == nullptr) {
        task = callPtr(0x0308e578u, 0x24u);
        if (task == nullptr) {
            return nullptr;
        }
    }
    u8* baseObj = task;
    if (baseObj == nullptr) {
        baseObj = callPtr(0x0308e578u, 0x10u);
    }
    if (baseObj != nullptr) {
        callVoid(0x030b932cu, baseObj);
        writeU32(baseObj + 0x0cu, 0x1027a770u);
    }
    writeU32(task + 0x0cu, 0x1027a7c0u);
    callVoid(0x030b8674u, task + 0x10u, readU32(args + 0x04u), priority, flags);
    writePtr(task + 0x04u, task + 0x10u);
    callVoid(0x030b9384u, task, readU32(args + 0x00u));
    callVoid(0x030b93dcu, task, readU32(args + 0x08u));
    return task;
}

u8* constructStringTaskB_030b8cbc(u8* task, u32 arg, u32 flags) {
    if (task == nullptr) {
        task = callPtr(0x0308e578u, 0x54u);
        if (task == nullptr) {
            return nullptr;
        }
    }
    u8* baseObj = task;
    if (baseObj == nullptr) {
        baseObj = callPtr(0x0308e578u, 0x10u);
    }
    if (baseObj != nullptr) {
        callVoid(0x030b932cu, baseObj);
        writeU32(baseObj + 0x0cu, 0x1027a7d0u);
    }
    writeU32(task + 0x0cu, 0x1027a840u);
    callVoid(0x030b8a7cu, task + 0x10u, arg);
    writePtr(task + 0x04u, task + 0x10u);
    callVoid(0x030b938cu, task, flags);
    return task;
}

BOTW_EXPORT(0x02c233b0, &uking::ui::cleanupUiSession_02c233b0);
BOTW_EXPORT(0x02d64740, &uking::ui::resolveActorBoneHandle_02d64740);
BOTW_EXPORT(0x02d69e08, &uking::ui::classifyPackedSample_02d69e08);
BOTW_EXPORT(0x030adcf0, &uking::ui::getUiDefaultColor_030adcf0);
BOTW_EXPORT(0x02b76388, &uking::ui::matchActorTagOrName_02b76388);
BOTW_EXPORT(0x02e25ab0, &uking::ui::setHomeButtonMenuEnabled_02e25ab0);
BOTW_EXPORT(0x02e314fc, &uking::ui::dispatchInputNotification_02e314fc);
BOTW_EXPORT(0x02e554ac, &uking::ui::normalizeAngleTriple_02e554ac);
BOTW_EXPORT(0x03072a38, &uking::ui::disposeUiNodeA_03072a38);
BOTW_EXPORT(0x02dc6e1c, &uking::ui::initMenuController_02dc6e1c);
BOTW_EXPORT(0x02f570d0, &uking::ui::updateCaptureOverlay_02f570d0);
BOTW_EXPORT(0x02f676f4, &uking::ui::updateClockDisplay_02f676f4);
BOTW_EXPORT(0x0305c4b8, &uking::ui::createScreenWidget_0305c4b8);
BOTW_EXPORT(0x03061178, &uking::ui::getPouchCategoryCapacity_03061178);
BOTW_EXPORT(0x02b63a3c, &uking::ui::queryActorResourceInfo_02b63a3c);
BOTW_EXPORT(0x02d72a38, &uking::ui::checkActorSensorCondition_02d72a38);
BOTW_EXPORT(0x02d73ce4, &uking::ui::getActorSensorRange_02d73ce4);
BOTW_EXPORT(0x02e8b3a0, &uking::ui::updateUiDialogState_02e8b3a0);
BOTW_EXPORT(0x0306c6ec, &uking::ui::applyPouchSlotDelta_0306c6ec);
BOTW_EXPORT(0x02b0afd8, &uking::ui::initActorModelBinding_02b0afd8);
BOTW_EXPORT(0x02bb9b98, &uking::ui::updateEnemyTargetLink_02bb9b98);
BOTW_EXPORT(0x02bf81e0, &uking::ui::clampWidgetMetrics_02bf81e0);
BOTW_EXPORT(0x02da0d9c, &uking::ui::tryTriggerActorAction_02da0d9c);
BOTW_EXPORT(0x02da6180, &uking::ui::getPlayerInputPriority_02da6180);
BOTW_EXPORT(0x02e3f94c, &uking::ui::updateQuestMarkerTarget_02e3f94c);
BOTW_EXPORT(0x02e5aa84, &uking::ui::readActorWorldPosition_02e5aa84);
BOTW_EXPORT(0x02e93348, &uking::ui::clearUiIconTextureA_02e93348);
BOTW_EXPORT(0x02e95764, &uking::ui::destroyUiNodeSlot_02e95764);
BOTW_EXPORT(0x02e9970c, &uking::ui::clearUiIconTextureB_02e9970c);
BOTW_EXPORT(0x02fa56fc, &uking::ui::destroyShopScreen_02fa56fc);
BOTW_EXPORT(0x02fc2884, &uking::ui::updateGameOverOptionStates_02fc2884);
BOTW_EXPORT(0x02b50928, &uking::ui::tickCooldownTimer_02b50928);
BOTW_EXPORT(0x02c5713c, &uking::ui::clearPauseMenuInputs_02c5713c);
BOTW_EXPORT(0x02f5d3a8, &uking::ui::destroyPictureBookScreen_02f5d3a8);
BOTW_EXPORT(0x02ff1ccc, &uking::ui::selectShopTabCategory_02ff1ccc);
BOTW_EXPORT(0x02bfdc24, &uking::ui::constructShopSubWidget_02bfdc24);
BOTW_EXPORT(0x02ed74ec, &uking::ui::refreshUiPanelVisibility_02ed74ec);
BOTW_EXPORT(0x03023a84, &uking::ui::bindMapOverlayPaneA_03023a84);
BOTW_EXPORT(0x0302a434, &uking::ui::bindMapOverlayPaneB_0302a434);
BOTW_EXPORT(0x0307d504, &uking::ui::enqueuePlayerAlert_0307d504);
BOTW_EXPORT(0x030b8868, &uking::ui::constructStringTaskA_030b8868);
BOTW_EXPORT(0x030b8cbc, &uking::ui::constructStringTaskB_030b8cbc);

} // namespace uking::ui
