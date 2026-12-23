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

[[maybe_unused]] constexpr u32 kOSFastMutexInitAddr = 0x04005040u;
[[maybe_unused]] constexpr u32 kOSGetCoreIdAddr = 0x04005070u;
[[maybe_unused]] constexpr u32 kOSGetSystemTimeAddr = 0x040050a8u;
[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;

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

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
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

[[maybe_unused]] inline u8 readU8(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *p;
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
#else
    (void)p;
    return 0;
#endif
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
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

[[maybe_unused]] inline void writeU32(u8* p, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeS32(u8* p, s32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<s32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeF32(u8* p, f32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<f32>*>(p) = val;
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

[[maybe_unused]] inline void writeGuestSafeString(u8* p, u32 strAddr) {
    writeU32(p + 0x00u, strAddr);
    writeU32(p + 0x04u, kSafeStringVtblAddr);
}

[[maybe_unused]] inline f64 packedUintToDouble(u32 lowWord) {
    const u64 bits = (0x43300000ull << 32) | static_cast<u64>(lowWord);
    return std::bit_cast<f64>(bits);
}

[[maybe_unused]] inline u32 ppcSlw(u32 val, u32 shift) {
    const u32 masked = shift & 0x3fu;
    return (masked >= 32u) ? 0u : (val << masked);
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

[[maybe_unused]] inline void bindDialogAnimsCommon(u8* dlg, u32 fnA, u32 strA, u32 fnB, u32 strB,
                                                   u32 fnC, u32 strC) {
    botw::GuestLocal<std::array<u8, 8>> strBuf;
    u8* safeStr = strBuf.ptr()->data();
    writeGuestSafeString(safeStr, strA);
    callVoid(fnA, readPtr(dlg + 0x30u), safeStr);
    writeGuestSafeString(safeStr, strB);
    callVoid(fnB, readPtr(dlg + 0x30u), safeStr);
    writeGuestSafeString(safeStr, strC);
    callVoid(fnC, readPtr(dlg + 0x30u), safeStr);
}

[[maybe_unused]] inline void destroyLayoutPaneCommon(u8* obj, u32 flags, u32 vtblAddr) {
    if (obj != nullptr) {
        writeU32(obj + 0x3cu, vtblAddr);
        botw::GuestLocal<std::array<u8, 8>> strBuf;
        writeGuestSafeString(strBuf.ptr()->data(), 0x10263a00u);
        callVoid(0x030b0cb8u, obj + 0x4cu, strBuf.ptr()->data());
        writeU32(obj + 0x54u, 0xffffffffu);
        callVoid(0x02e92c40u, obj, 0u);
        if ((flags & 1u) != 0u) {
            callVoid(0x0308e6d0u, obj);
        }
    }
}

[[maybe_unused]] inline void setPaneGaugeProgressCommon(u8* obj, u32 val, u32 paneOff,
                                                        u32 initValAddr, u32 baseAddr,
                                                        u32 maxAddr) {
    u8* pane = readPtr(obj + paneOff);
    if (pane != nullptr) {
        botw::GuestLocal<std::array<u8, 4>> outBuf;
        u8* outPtr = outBuf.ptr()->data();
        writeF32(outPtr, readGuestF32(initValAddr));
        const f32 frac =
            static_cast<f32>(packedUintToDouble(val ^ 0x80000000u) - readGuestF64(baseAddr));
        callVoid(0x03089b44u, outPtr, static_cast<f64>(frac),
                 static_cast<f64>(readGuestF32(maxAddr)));
        const f32 clamped = readF32(outPtr);
        callVoid(0x03a2c254u, readPtr(obj + paneOff), static_cast<f64>(clamped));
        callVoid(0x03a2c2ccu, readPtr(obj + paneOff), static_cast<f64>(clamped));
    }
}

[[maybe_unused]] inline void bindIconPaneCommon(u8* obj, u8* itemKey, u32 keyAAddr, u32 keyBAddr) {
    botw::GuestLocal<std::array<u8, 8>> keyStrBuf;
    botw::GuestLocal<std::array<u8, 8>> valStrBuf;
    u8* keyStr = keyStrBuf.ptr()->data();
    u8* valStr = valStrBuf.ptr()->data();
    callVoid(0x03a38bf4u, valStr);
    callVoid(0x030833c0u, itemKey, valStr);
    writeGuestSafeString(keyStr, keyAAddr);
    callVoid(0x03082d88u, readPtr(obj + 0x0cu), keyStr, valStr);
    writeGuestSafeString(keyStr, keyBAddr);
    callVoid(0x03082e18u, readPtr(obj + 0x0cu), keyStr, guestPtr(0x10549fecu));
}

[[maybe_unused]] inline u8* createCriticalSectionCommon(u8* obj, u32 argA, u32 argB, u32 vtblAddr) {
    if (obj != nullptr || (obj = callPtr(0x0308e578u, 0x3cu), obj != nullptr)) {
        callVoid(0x030a59d4u, obj, argA, argB);
        writeU32(obj + 0x0cu, vtblAddr);
        callVoid(0x04211384u, obj + 0x10u, 0x2cu);
        callVoid(kOSFastMutexInitAddr, obj + 0x10u, 0u);
    }
    return obj;
}

} // namespace

namespace uking::ui {

void setFlagBitLocked_02b1ce30(u8* obj, u32 bitIdx, s32 enable) {
    u8* lock = obj + 0x24u;
    callVoid(0x030bb668u, lock);
    if (bitIdx < 5u) {
        const u32 mask = ppcSlw(1u, bitIdx);
        if (enable != 0) {
            writeU32(obj + 0x9cu, readU32(obj + 0x9cu) | mask);
            callVoid(0x030bb69cu, lock);
            return;
        }
        writeU32(obj + 0x9cu, readU32(obj + 0x9cu) & ~mask);
    }
    callVoid(0x030bb69cu, lock);
}

u32 getCoreSlotPtr_02c09a0c(u8* obj, u8* outPtr) {
    if (outPtr == nullptr) {
        return 0u;
    }
    const u32 coreId = callU32(kOSGetCoreIdAddr);
    const u32 slot = readGuestU32(readGuestU32(0x1054aba0u + coreId * 4u) * 4u + 0x1054ab20u);
    u8* dst = obj + 0xe6cu;
    if (slot < 3u) {
        dst += slot * 4u;
    }
    writePtr(outPtr, dst);
    return 1u;
}

void updateTimerAccum_02c0b174(u8* obj) {
    callVoid(0x02c0f4d8u, obj + 0x550u);
    u8* mgr = callPtr(0x02e5b520u);
    if (mgr == nullptr || ((readU32(mgr + 0x8dcu) >> 19) & 1u) == 0u) {
        botw::GuestLocal<std::array<u8, 4>> tmpBuf;
        u8* tmp = tmpBuf.ptr()->data();
        writeU32(tmp, readGuestU32(0x101bf8e0u));
        const f32 step = callF32(0x02e54fc4u);
        callVoid(0x02b8f350u, obj + 0xfc0u, tmp, static_cast<f64>(readF32(obj + 0x540u)),
                 static_cast<f64>(step));
        writeF32(obj + 0x7d8u, readF32(obj + 0x7d8u) + readF32(obj + 0xfc0u));
    } else {
        const f32 val = callF32(0x02e54fb8u);
        writeF32(obj + 0xfc0u, val);
        writeF32(obj + 0x7d8u, readF32(obj + 0x7d8u) + val);
    }
}

void updateSubItemState_02c570a8(u8* obj, const u8* info, u32 key, u32 flag) {
    u8* sub = obj + 0xb0u;
    callVoid(0x039be584u, sub, readU32(obj + 0x914u), 1u);
    callVoid(0x039c54b0u, sub, readU32(obj + 0x914u), readU32(info + 0x04u), readU32(info + 0x08u),
             flag);
    const s32 idx = callS32(0x039c61ecu, sub, key, 0u);
    if (idx != -1) {
        callVoid(0x039c5e68u, sub, idx, 1u, 0u);
    }
    callVoid(0x03a94388u, obj + 0x41f4u);
}

void applyPaneParamIfReady_02d4b3d4(u8* obj, u32 val) {
    botw::GuestLocal<std::array<u8, 8>> strBuf;
    u8* str = strBuf.ptr()->data();
    writeU32(str + 0x00u, readGuestU32(0x101e48acu));
    writeU32(str + 0x04u, readGuestU32(0x101e48b0u));
    if (static_cast<u8>(callU32(0x03712d8cu, readPtr(obj + 0x394u), 1u, 1u, str) & 0xffu) == 1u) {
        callVoid(0x0370d910u, readPtr(obj + 0x394u), 1u, 1u, val);
        callVoid(0x02d4b0d8u, obj, static_cast<f64>(readGuestF32(0x101e4b5cu)));
        callVoid(0x02d4b304u, obj);
    }
}

void applyCameraParamsIfInactive_02d648ec(u8* obj) {
    if (callS32(0x02d3369cu) == 0) {
        callVoid(0x02e1af6cu, 0u, static_cast<f64>(readF32(obj + 0x1844u)));
        callVoid(0x02e1affcu, 0u, static_cast<f64>(readF32(obj + 0x1820u)));
        callVoid(0x02e18ec4u, 0u, static_cast<f64>(readF32(obj + 0x182cu)));
        callVoid(0x02e1867cu, 0u, static_cast<f64>(readF32(obj + 0x1838u)));
        callVoid(0x02e1b01cu, readU32(obj + 0x16f4u), 0u);
        callVoid(0x02e1869cu, readU32(obj + 0x16f8u), 0u);
        callVoid(0x02e18ee4u, readU32(obj + 0x16fcu), 0u);
        callVoid(0x02e1a1d0u, 0u, static_cast<f64>(readF32(obj + 0x1850u)));
    }
}

void resetModeAndNotify_02dac63c(u8* flagPtr) {
    botw::GuestLocal<std::array<u8, 4>> modeBuf;
    if (readU8(flagPtr) == 0u) {
        writeU32(modeBuf.ptr()->data(), 3u);
        callVoid(0x02de21c0u, modeBuf.ptr()->data());
        writeGuestU32(0x10527970u, 3u);
    } else {
        writeU32(modeBuf.ptr()->data(), 2u);
        callVoid(0x02de21c0u, modeBuf.ptr()->data());
        writeGuestU32(0x10527970u, 2u);
    }
    writeU8(flagPtr, 0u);
}

void setOverlayModeFlag_02dd02ec(u8* obj, s32 enable) {
    callVoid(0x02dc70a4u, guestPtr(readGuestU32(0x1046407cu)));
    if (enable == 0) {
        writeU32(obj + 0x34u, 0u);
        writeU32(obj + 0x14u, readU32(obj + 0x14u) & 0xfffffffdu);
        return;
    }
    writeU32(obj + 0x28u, 0u);
    writeU32(obj + 0x14u, readU32(obj + 0x14u) | 2u);
    callVoid(0x037fff38u, guestPtr(readGuestU32(0x1047c3d8u)), 1u);
}

void initSubController_02e7015c(u8* obj, u32 heapArg, u8* target) {
    if (target != nullptr) {
        u8* alloc = callPtr(0x0308e5a0u, 0x5c4u, heapArg, 4u);
        u8* ctrl = nullptr;
        if (alloc != nullptr) {
            ctrl = callPtr(0x02e6e0e8u, alloc);
        }
        writePtr(obj + 0x00u, ctrl);
        callVoid(0x02e6e1d0u, ctrl, target, 0u);
        writeU8(readPtr(obj + 0x00u) + 0x5b4u, 1u);
        writeU32(obj + 0x04u, readGuestU32(0x1046989cu));
        callVoid(0x03a31b10u, target, 0u);
        callVoid(0x03060c94u, obj + 0x0cu, static_cast<f64>(readGuestF32(0x102177c0u)));
    }
}

void computeClipRect_02e90ea8(const u8* pane, u8* outRect) {
    botw::GuestLocal<std::array<u8, 8>> sizeBuf;
    u8* sizePtr = sizeBuf.ptr()->data();
    callVoid(0x02e90e64u, guestPtr(readGuestU32(0x104698f8u)), sizePtr);
    const f32 w = readF32(sizePtr + 0x00u);
    const f32 h = readF32(sizePtr + 0x04u);
    const f32 half = readGuestF32(0x1021953cu);
    const f32 zero = readGuestF32(0x1021952cu);
    f32 vertPad = -(h * half - std::fabs(readF32(pane + 0x8cu)));
    f32 horizPad = ((readF32(pane + 0x88u) - readF32(pane + 0x80u)) - w) * half;
    if (!(vertPad >= 0.0f)) {
        vertPad = zero;
    }
    if (!(horizPad >= 0.0f)) {
        horizPad = zero;
    }
    writeF32(outRect + 0x0cu, readGuestF32(0x10219530u));
    writeF32(outRect + 0x08u, horizPad);
    writeF32(outRect + 0x04u, -vertPad);
    writeF32(outRect + 0x00u, -horizPad);
}

void destroyAnimPreset_02e91254(u8* obj, u32 flags) {
    if (obj == nullptr) {
        return;
    }
    writeU32(obj + 0x10u, 0x19u);
    writeU32(obj + 0x3cu, 0x10219f58u);
    writeU32(obj + 0x00u, 0u);
    writeU32(obj + 0x08u, readGuestU32(0x10219540u));
    writeU32(obj + 0x0cu, 0x2du);
    writeU32(obj + 0x14u, 0x21u);
    writeU32(obj + 0x04u, 0u);
    writeU32(obj + 0x18u, readGuestU32(0x1052bef0u));
    writeU32(obj + 0x1cu, readGuestU32(0x1052bef4u));
    writeU32(obj + 0x20u, readGuestU32(0x1052bef8u));
    writeU32(obj + 0x24u, readGuestU32(0x1052bcdcu));
    writeU32(obj + 0x38u, 0u);
    writeU32(obj + 0x2cu, 0u);
    writeU32(obj + 0x28u, readGuestU32(0x1052bce0u));
    writeU32(obj + 0x34u, 0xffffffffu);
    writeU32(obj + 0x30u, 0xffffffffu);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, obj);
    }
}

void updateSlotLabel_02f0fc38(u8* obj, u32 argA, u32 argB) {
    botw::GuestLocal<std::array<u8, 12>> strBuf;
    u8* str = strBuf.ptr()->data();
    callVoid(0x03a38bf4u, str);
    if (callS32(0x02f0dea4u, obj, argA, argB, str) == 0) {
        callVoid(0x02f0ed40u, obj, 3u);
        return;
    }
    callVoid(0x02f0f388u, obj, 3u, str);
}

void bindIconPaneA_02f24c70(u8* obj, u8* itemKey) {
    bindIconPaneCommon(obj, itemKey, 0x10227158u, 0x10227168u);
}

void bindIconPaneB_02f24d04(u8* obj, u8* itemKey) {
    bindIconPaneCommon(obj, itemKey, 0x10227178u, 0x10227188u);
}

u32 applyRenderParam_02b1032c(u8* dst, const u8* src) {
    u8* target = readPtr(dst + 0x00u);
    if (target == nullptr) {
        return 0u;
    }
    writeU32(target + 0xe8u, readU32(target + 0xe8u) | 0x10u);
    writeU32(dst + 0x04u, readU32(src + 0x00u));
    writeU32(dst + 0x08u, readU32(src + 0x04u));
    writeU32(dst + 0x0cu, readU32(src + 0x08u));
    writeU32(dst + 0x1cu, readU32(src + 0x0cu));
    writeU32(dst + 0x10u, readU32(src + 0x10u));
    writeU32(dst + 0x14u, readU32(src + 0x14u));
    writeU32(dst + 0x18u, readU32(src + 0x18u));
    writeU32(dst + 0x20u, readU32(src + 0x1cu));
    if (readU8(src + 0x20u) == 0u) {
        writeU8(dst + 0x24u, readU8(dst + 0x24u) & 0xfeu);
        return 1u;
    }
    writeU8(dst + 0x24u, readU8(dst + 0x24u) | 1u);
    return 1u;
}

void updateTextEntry_02b397a0(u8* obj, const u8* strWrap) {
    if (readU8(readPtr(strWrap)) == readGuestU8(0x10263a00u)) {
        writeU8(obj + 0x08u, 0u);
        callVoid(0x03124a4cu, obj + 0x6cu);
        return;
    }
    writeU8(obj + 0x08u, 1u);
    callVoid(0x03124a4cu, obj + 0x6cu);
    callVoid(0x03c6fe5cu, guestPtr(0x10549864u), obj + 0xa4u);
    callVoid(0x0379888cu, readPtr(obj + 0x00u), obj + 0x6cu, 0u);
}

void applyDialogAction_02b44578(u8* dlg, u32 arg) {
    const s32 mode = callS32(0x02b43b14u);
    if (readS32(dlg + 0x2cu) != mode) {
        botw::GuestLocal<std::array<u8, 4>> argBuf;
        botw::GuestLocal<std::array<u8, 4>> resBuf;
        writeU32(argBuf.ptr()->data(), arg);
        const u32 flag = callU32(0x02b43bc4u, dlg);
        writeU32(resBuf.ptr()->data(), callU32(0x02b43f0cu, dlg, argBuf.ptr()->data(), flag));
        callVoid(0x02b43fe8u, dlg, resBuf.ptr()->data());
    }
}

void initAudioDebugTimer_02c02ac0() {
    writeGuestU64(0x1050fce8u, callU64(kOSGetSystemTimeAddr));
    writeGuestU32(0x1050fcf0u, 0u);
    writeGuestU32(0x1050fcf4u, 0u);
    writeGuestU32(0x10463d3cu, 1u);
    writeGuestU32(0x1050fcf8u, readGuestU32(0x101bee98u));
    writeGuestU32(0x1050fd00u, 0x008004efu);
    writeGuestU32(0x10463d50u, 2u);
    writeGuestU32(0x10463d64u, 3u);
    writeGuestU32(0x10463d78u, 4u);
    writeGuestU32(0x1050fcfcu, readGuestU32(0x101bee9cu));
}

void destroyCaptureMgr_02c1fb80(u8* obj, u32 flags) {
    if (obj != nullptr) {
        writeU32(obj + 0x20u, 0x101c1304u);
        callVoid(0x03ae44f4u, obj + 0x274u, 2u);
        callVoid(0x03ae44f4u, obj + 0x230u, 2u);
        callVoid(0x030bb614u, obj + 0xccu, 2u);
        callVoid(0x02c1fb54u, obj + 0xc8u, 2u);
        callVoid(0x0309d2e0u, obj, 0u);
        if ((flags & 1u) != 0u) {
            callVoid(0x0308e6d0u, obj);
        }
    }
}

u8* createAsyncTaskObj_02daa3a0(u8* obj) {
    if (obj != nullptr || (obj = callPtr(0x0308e578u, 0x80u), obj != nullptr)) {
        writeU32(obj + 0x00u, 0x101e8f20u);
        callVoid(0x02daa004u, obj + 0x18u);
        writeU32(obj + 0x38u, 0u);
        callVoid(0x030bb6a4u, obj + 0x3cu);
        callVoid(0x04211384u, obj + 0x78u, 3u);
        callVoid(0x0420cbd8u, obj + 0x78u, 3u, 1u, 0x02dabe30u);
        callVoid(0x02daa364u, obj + 0x7bu);
    }
    return obj;
}

void destroyPopupState_02e497d4(u8* obj, u32 flags) {
    if (obj != nullptr) {
        u8* mgr = guestPtr(readGuestU32(0x1046d618u));
        writeU8(mgr + 0xaecu, readU8(mgr + 0xaecu) & 0xfbu);
        callVoid(0x030b0cb8u, mgr + 0xadcu, guestPtr(0x10549fecu));
        callVoid(0x03098f98u, guestPtr(readGuestU32(0x1046c86cu)), readPtr(obj + 0x00u));
        if ((flags & 1u) != 0u) {
            callVoid(0x0308e6d0u, obj);
        }
    }
}

void selectClampedListItem_02e7d254(u8* list, s32 idx, u32 arg) {
    botw::GuestLocal<std::array<u8, 4>> outABuf;
    botw::GuestLocal<std::array<u8, 4>> outBBuf;
    u8* outA = outABuf.ptr()->data();
    u8* outB = outBBuf.ptr()->data();
    writeS32(outA, -1);
    writeS32(outB, -1);
    const s32 maxIdx = readS32(list + 0x238u) - 1;
    if (idx < 0) {
        u8* item = callPtr(0x02e7d1f8u, list, 0, outA, outB);
        callVoid(0x02e7c678u, item, readU32(outA), readU32(outB), arg);
        return;
    }
    if (maxIdx < idx) {
        idx = maxIdx;
    }
    u8* item = callPtr(0x02e7d1f8u, list, idx, outA, outB);
    callVoid(0x02e7c678u, item, readU32(outA), readU32(outB), arg);
}

void updateTextMetrics_02e8b79c(u8* obj, u32 argA, u32 argB) {
    const s32 h = callS32(0x02e8b6e4u, obj, argB);
    writeS32(obj + 0x48u, h);
    const s32 w = callS32(0x02e8b72cu, obj, argA);
    writeS32(obj + 0x44u, w);
    const s32 curH = readS32(obj + 0x48u);
    const s32 pad = readS32(obj + 0x40u);
    if (pad == 0) {
        writeS32(obj + 0x44u, w + curH);
        writeU8(obj + 0x4cu, 1u);
    } else {
        s32 curW = w;
        s32 adjH = curH;
        if (curH != 0) {
            curW = readS32(obj + 0x44u);
            adjH = curH - pad;
            writeS32(obj + 0x48u, adjH);
        }
        writeS32(obj + 0x44u, curW + adjH);
        writeU8(obj + 0x4cu, 1u);
    }
}

void bindPaneParts_02f0b0ac(u8* obj, u8* pane) {
    if (pane != nullptr) {
        writePtr(obj + 0x00u, pane);
        writePtr(obj + 0x04u, callPtr(0x03a2fe80u, pane, guestPtr(0x10223004u), 0u));
        writePtr(obj + 0x08u,
                 callPtr(0x03a2fe80u, readPtr(obj + 0x00u), guestPtr(0x10222fe8u), 0u));
        writePtr(obj + 0x0cu,
                 callPtr(0x03a2fe80u, readPtr(obj + 0x00u), guestPtr(0x10222ff0u), 0u));
        writePtr(obj + 0x10u,
                 callPtr(0x03a2fe80u, readPtr(obj + 0x00u), guestPtr(0x10222ff8u), 0u));
    }
}

void updatePaneParts_02f0b558(u8* obj, u32 a, u32 b, u32 c, u32 d, u32 e) {
    if (readPtr(obj + 0x00u) != nullptr) {
        callVoid(0x02f0b13cu, obj, a, 1u);
        callVoid(0x02f0b1f8u, obj, b, 1u);
        callVoid(0x02f0b3acu, obj, d, 1u);
        callVoid(0x02f0b1f8u, obj, c, 0u);
        callVoid(0x02f0b3acu, obj, e, 0u);
    }
}

void updateHintIconText_02f9f3dc(u8* obj) {
    botw::GuestLocal<std::array<u8, 12>> outStrBuf;
    botw::GuestLocal<std::array<u8, 8>> keyStrBuf;
    botw::GuestLocal<std::array<u8, 8>> prefixStrBuf;
    u8* outStr = outStrBuf.ptr()->data();
    u8* keyStr = keyStrBuf.ptr()->data();
    u8* prefixStr = prefixStrBuf.ptr()->data();
    callVoid(0x03a38bf4u, outStr);
    writeGuestSafeString(prefixStr, 0x1023bd48u);
    writeGuestSafeString(keyStr, 0x1023bd64u);
    callVoid(0x03082c70u, prefixStr, keyStr, outStr);
    writeGuestSafeString(keyStr, 0x1023bd64u);
    callVoid(0x03082d88u, readPtr(obj + 0x18u), keyStr, outStr);
}

void bindTripleTextPanes_02fa0504(u8* obj, u8* strA, u8* strB, u8* strC) {
    botw::GuestLocal<std::array<u8, 8>> keyBuf;
    u8* key = keyBuf.ptr()->data();
    writeGuestSafeString(key, 0x1023c594u);
    callVoid(0x03082d88u, readPtr(obj + 0x1b84u), key, strA);
    writeGuestSafeString(key, 0x1023c5a0u);
    callVoid(0x03082d88u, readPtr(obj + 0x1b90u), key, strB);
    writeGuestSafeString(key, 0x1023c5a0u);
    callVoid(0x03082d88u, readPtr(obj + 0x1b8cu), key, strC);
}

void clearSubLayoutAnim_030125cc(u8* obj) {
    u8* sub = readPtr(obj + 0x1b68u);
    writeU8(obj + 0x1d54u, 0u);
    if (sub != nullptr) {
        const u32 target = readU32(sub + 0x270u);
        if (callS32(0x02e7ed40u, sub, target) == 0) {
            u8* mgr = guestPtr(readGuestU32(0x10469a30u));
            callVoid(0x02ec4abcu, mgr, target, 0u);
            writeU8(guestPtr(readGuestU32(0x10469a30u)) + 0x8cu, 1u);
        }
        callVoid(0x02e7d4d0u, readPtr(obj + 0x1b68u), 0u, target);
    }
}

void resetMapGuideState_0303c2dc(u8* obj) {
    const f32 timerVal = readGuestF32(0x102578f0u);
    writeGuestU8(0x1046bd31u, 0u);
    writeGuestU32(0x1046bd20u, 0xffffffffu);
    writeGuestU8(0x1046bd30u, 0u);
    writeGuestU32(0x1046bd24u, 0xffffffffu);
    writeU8(obj + 0x2e26u, 0u);
    writeU8(obj + 0x2e25u, 0u);
    callVoid(0x03060c94u, obj + 0x2e40u, static_cast<f64>(timerVal));
    callVoid(0x03a3fd18u, obj);
    if (readGuestU32(0x1046bd2cu) != 0u) {
        const u32 res = callU32(0x0303b508u, obj);
        writeU8(obj + 0x2e24u, static_cast<u8>((res ^ 1u) & 0xffu));
    }
}

u32 advanceRingShuffle_0306edc4(u8* state) {
    const s32 cur = readS32(state + 0x04u);
    const s32 count = readS32(state + 0x08u);
    const s32 inc = cur + 1;
    const s32 next = inc - (inc / count) * count;
    writeS32(state + 0x04u, next);
    if (static_cast<u32>(next) == readU32(state + 0x00u)) {
        const u32 cntU = readU32(state + 0x08u);
        const u32 rnd = callU32(0x030c499cu, guestPtr(readGuestU32(0x1046c948u)));
        const u32 picked = static_cast<u32>((static_cast<u64>(rnd) * static_cast<u64>(cntU)) >> 32);
        writeU32(state + 0x00u, picked);
        writeU32(state + 0x04u, picked);
    }
    return (cur == count - 1) ? 1u : 0u;
}

u8* createDefaultXmlNode_03093cd4(u8* obj) {
    if (obj != nullptr || (obj = callPtr(0x0308e578u, 0x70u), obj != nullptr)) {
        botw::GuestLocal<std::array<u8, 8>> strABuf;
        botw::GuestLocal<std::array<u8, 8>> strBBuf;
        writeGuestSafeString(strABuf.ptr()->data(), 0x1025f2b8u);
        writeGuestSafeString(strBBuf.ptr()->data(), 0x1025f2c0u);
        callVoid(0x03092adcu, obj, strABuf.ptr()->data(), strBBuf.ptr()->data());
        writeU32(obj + 0x50u, 0x1025f19cu);
        writeU32(obj + 0x1cu, 0x1025f0dcu);
    }
    return obj;
}

void initStaticDebugLogBuffer_030bae98() {
    writeGuestU32(0x1054a0a4u, 0x1054a0b0u);
    writeGuestU32(0x1054a0a8u, 0x10263950u);
    writeGuestU32(0x1054a0acu, 0x400u);
    callVoid(0x030b0fbcu, guestPtr(0x1054a0a4u));
    writeGuestU8(readGuestU32(0x1054a0a4u), readGuestU8(0x10263a00u));
    writeGuestU32(0x1054a0a8u, 0x1027a960u);
    callVoid(0x0420ce6cu, guestPtr(0x1046c908u));
    callVoid(0x030bb6a4u, guestPtr(0x1054a4b0u));
    callVoid(0x0420ce6cu, guestPtr(0x1046c914u));
}

void evalPackedColorCurve_02b32fb4(u8* outVec4, const u8* inColor3, u32 packed) {
    const u32 tableOff = (packed >> 21) & 0x7f0u;
    const f32 t = static_cast<f32>(packedUintToDouble((packed >> 1) & 0xffffffu) -
                                   readGuestF64(0x101acdd8u)) *
                  readGuestF32(0x101acde0u);
    const f32 a0 = readGuestF32(0x10261368u + tableOff);
    const f32 a1 = readGuestF32(0x1026136cu + tableOff);
    const f32 b0 = readGuestF32(0x10261370u + tableOff);
    const f32 b1 = readGuestF32(0x10261374u + tableOff);
    const f32 scale = a1 * t + a0;
    const f32 alpha = b1 * t + b0;
    const f32 c0 = readF32(inColor3 + 0x00u);
    const f32 c1 = readF32(inColor3 + 0x04u);
    const f32 c2 = readF32(inColor3 + 0x08u);
    writeF32(outVec4 + 0x0cu, alpha);
    writeF32(outVec4 + 0x00u, scale * c0);
    writeF32(outVec4 + 0x04u, scale * c1);
    writeF32(outVec4 + 0x08u, scale * c2);
}

void bindDialogAnimsShow_02b44050(u8* dlg) {
    bindDialogAnimsCommon(dlg, 0x0339bd18u, 0x101ae6c8u, 0x0339bd38u, 0x101ae6b8u, 0x0339bd38u,
                          0x101ae6c0u);
}

void bindDialogAnimsHide_02b44224(u8* dlg) {
    bindDialogAnimsCommon(dlg, 0x0339bd38u, 0x101ae6e8u, 0x0339bd18u, 0x101ae6d8u, 0x0339bd18u,
                          0x101ae6e0u);
}

void evalLayoutTransform_02bf3348(u8* obj) {
    writeF32(obj + 0x1b8u, callF32(0x02e58b64u, static_cast<f64>(readF32(readPtr(obj + 0x15cu)))));
    writeF32(obj + 0x1bcu, callF32(0x02e58b64u, static_cast<f64>(readF32(readPtr(obj + 0x160u)))));
    callVoid(0x02e58b94u, obj + 0x1c0u, obj + 0x1c4u,
             static_cast<f64>(readF32(readPtr(obj + 0x164u))),
             static_cast<f64>(readF32(readPtr(obj + 0x168u))));
    writeF32(obj + 0x1c8u,
             callF32(0x02bf3098u, obj, static_cast<f64>(readF32(readPtr(obj + 0x140u)))));
    writeF32(obj + 0x1ccu,
             callF32(0x02bf3098u, obj, static_cast<f64>(readF32(readPtr(obj + 0x144u)))));
}

void clampZoomAndUpdate_02bf9c8c(u8* obj) {
    writeF32(obj + 0xb0u, callF32(0x02e58b1cu, static_cast<f64>(readF32(readPtr(obj + 0x90u)))));
    const f32 val = callF32(0x02e58b34u, static_cast<f64>(readF32(readPtr(obj + 0xa8u))));
    f32 cur = readF32(obj + 0xb8u);
    const f32 minVal = readGuestF32(0x101bd0f8u);
    writeF32(obj + 0xb4u, val);
    if (!(cur < minVal)) {
        const f32 maxVal = readGuestF32(0x101bd0fcu);
        if (cur > maxVal) {
            cur = maxVal;
        }
        writeF32(obj + 0xb8u, cur);
        callVoid(0x02bf9c74u, obj);
    } else {
        writeF32(obj + 0xb8u, minVal);
        callVoid(0x02bf9c74u, obj);
    }
}

void updateAudioSubState_02c0a3ac(u8* obj) {
    if (callS32(0x02c0f17cu, obj + 0xcb8u, 1u) == 0) {
        u8* sub = obj + 0x550u;
        callVoid(0x02c0f6b0u, sub);
        callVoid(0x02c0f850u, sub);
        callVoid(0x02c0f898u, sub, obj);
        callVoid(0x02c0fa28u, sub, obj);
        callVoid(0x02c1128cu, sub);
        callVoid(0x02c0fc38u, sub);
        callVoid(0x02c103b8u, sub);
        callVoid(0x02c10474u, sub);
        writeU32(obj + 0xd44u, 1u);
    }
}

u32 isChannelBitEnabled_02c150dc(u8* obj) {
    if (obj != nullptr && callS32(0x03487148u, obj) < 31) {
        const u32 bit = callU32(0x03487148u, obj);
        return ((readGuestU32(0x1051044cu) & ppcSlw(1u, bit)) != 0u) ? 1u : 0u;
    }
    return 0u;
}

void pushRingQueueLocked_02c1ffc8(u8* queue, u32 val) {
    u8* lock = queue + 0xccu;
    callVoid(0x030bb668u, lock);
    const s32 count = readS32(queue + 0x114u);
    if (count < readS32(queue + 0x10cu)) {
        const s32 cap = readS32(queue + 0x10cu);
        s32 slot = readS32(queue + 0x110u) + count;
        writeS32(queue + 0x114u, count + 1);
        if (cap <= slot) {
            slot -= cap;
        }
        writeU32(readPtr(queue + 0x108u) + static_cast<u32>(slot) * 4u, val);
    }
    callVoid(0x030bb69cu, lock);
}

u8* createCameraCtrl_02d44c08(u8* obj, u32 arg) {
    if (obj != nullptr || (obj = callPtr(0x0308e578u, 0x1a4u), obj != nullptr)) {
        callVoid(0x02ae51ccu, obj, arg);
        writeU8(obj + 0x1a0u, 0u);
        writeU8(obj + 0x1a1u, 0u);
        writeU32(obj + 0x1cu, 0x101e3f98u);
        writeU8(obj + 0x1a2u, 0u);
        writeU32(obj + 0x20u, 0x101e4160u);
        writeU32(obj + 0x19cu, readGuestU32(0x101e3f78u));
    }
    return obj;
}

void rotateCameraSubMtx_02d69c5c(u8* obj, const u8* anglePtr) {
    botw::GuestLocal<std::array<u8, 48>> mtxABuf;
    botw::GuestLocal<std::array<u8, 48>> mtxBBuf;
    u8* mtxA = mtxABuf.ptr()->data();
    u8* mtxB = mtxBBuf.ptr()->data();
    callVoid(0x03161518u, readPtr(readPtr(obj + 0x394u) + 0x90u), mtxA, obj + 0x1444u);
    callVoid(0x0205497cu, mtxB, 0u, readU32(anglePtr), 0u);
    callVoid(0x03c6fe90u, mtxA, mtxB, mtxA);
    callVoid(0x031615a4u, readPtr(readPtr(obj + 0x394u) + 0x90u), mtxA, obj + 0x1444u);
}

u32 commitPopupReady_02e49554(u8* state) {
    if (readS32(state) == 3) {
        return 0u;
    }
    writeS32(state, 2);
    if (callS32(0x02e4943cu) == 0) {
        writeS32(state, 4);
        return 0u;
    }
    writeS32(state, 3);
    return 1u;
}

void destroyLayoutPaneA_02e94f6c(u8* obj, u32 flags) {
    destroyLayoutPaneCommon(obj, flags, 0x1021a460u);
}

void destroyLayoutPaneB_02e96e90(u8* obj, u32 flags) {
    destroyLayoutPaneCommon(obj, flags, 0x1021a670u);
}

s32 nextArchiveOffset_02eaf0cc(u8* stream) {
    const s32 pos = callS32(0x0308e924u, stream + 0x10u);
    if (pos == 0) {
        return 0;
    }
    const s32 diff = pos - readS32(stream + 0x1cu);
    if (diff == 0) {
        return 0;
    }
    callVoid(0x0308e7e8u, stream, diff + readS32(stream + 0x0cu));
    writeS32(stream + 0x08u, readS32(stream + 0x08u) + 1);
    return diff;
}

void setPaneGaugeProgressA_02f086d0(u8* obj, u32 val) {
    setPaneGaugeProgressCommon(obj, val, 0xb4u, 0x102225a0u, 0x10222598u, 0x102225a4u);
}

void setPaneGaugeProgressB_02f25290(u8* obj, u32 val) {
    setPaneGaugeProgressCommon(obj, val, 0xc4u, 0x102271a0u, 0x102271a8u, 0x102271b0u);
}

void selectPouchCategory_02f6b274(u8* obj, s32 cat) {
    if (cat == 7) {
        const u32 slot = callU32(0x02f61c14u, obj);
        if (slot != 0u) {
            callVoid(0x02f66c18u, obj, slot);
            return;
        }
        cat = -1;
    }
    callVoid(0x02f64368u, obj, cat);
    callVoid(0x02f639fcu, obj, cat);
}

void bindMessageByIndex_02f7cc5c(u8* obj, u32 index) {
    botw::GuestLocal<std::array<u8, 8>> outStrBuf;
    botw::GuestLocal<std::array<u8, 8>> keyStrBuf;
    botw::GuestLocal<std::array<u8, 76>> fmtStrBuf;
    u8* outStr = outStrBuf.ptr()->data();
    u8* keyStr = keyStrBuf.ptr()->data();
    u8* fmtStr = fmtStrBuf.ptr()->data();
    callVoid(0x02f7df8cu, fmtStr, guestPtr(0x10232c64u), index);
    callVoid(0x03a38bf4u, outStr);
    callVoid(0x03082c70u, guestPtr(0x1053f3e4u), fmtStr, outStr);
    if (readPtr(obj + 0x18u) != nullptr) {
        writeGuestSafeString(keyStr, 0x10232c6cu);
        callVoid(0x03082d88u, readPtr(obj + 0x18u), keyStr, outStr);
    }
}

void openPausePrompt_02f9b694(u8* obj) {
    const u32 mode = callU32(0x03037eacu);
    if (mode < 1u) {
        writeU8(obj + 0x1b68u, 1u);
        writeU32(obj + 0x1b6cu, 6u);
        callVoid(0x03625e5cu, obj + 0xd0u, guestPtr(0x10540b00u));
    } else if (mode == 1u) {
        callVoid(0x03a403fcu, obj, 0x79u);
        callVoid(0x03625e5cu, obj + 0xd0u, guestPtr(0x10540b00u));
    }
}

void updateToggleLabel_02fff080(u8* obj) {
    botw::GuestLocal<std::array<u8, 8>> strBuf;
    u8* str = strBuf.ptr()->data();
    if (readU32(obj + 0x1b8cu) == 0u) {
        writeGuestSafeString(str, callU32(0x02e1eb9cu));
        callVoid(0x02e1dba4u, obj + 0x1b70u, str);
        return;
    }
    writeGuestSafeString(str, callU32(0x02e1eb90u));
    callVoid(0x02e1dba4u, obj + 0x1b70u, str);
}

void lookupAndBindText_0303a200(u32 unused, u8* pane, u8* paneKey, u32 msgArg) {
    (void)unused;
    botw::GuestLocal<std::array<u8, 8>> outStrBuf;
    botw::GuestLocal<std::array<u8, 28>> fmtStrBuf;
    u8* outStr = outStrBuf.ptr()->data();
    u8* fmtStr = fmtStrBuf.ptr()->data();
    callVoid(0x03a38bf4u, outStr);
    callVoid(0x0303d668u, fmtStr, guestPtr(0x102578f8u), msgArg);
    if (callS32(0x03082c70u, guestPtr(0x10547a78u), fmtStr, outStr) == 0) {
        callVoid(0x03082d88u, pane, paneKey, outStr);
    }
}

u32 hasValidEntryHandle_0306d4d0(u32 key) {
    botw::GuestLocal<std::array<u8, 12>> handleABuf;
    botw::GuestLocal<std::array<u8, 12>> handleBBuf;
    botw::GuestLocal<std::array<u8, 4>> outBuf;
    u8* handleA = handleABuf.ptr()->data();
    u8* handleB = handleBBuf.ptr()->data();
    writeU8(handleA + 0x08u, 0u);
    writeU8(handleB + 0x08u, 0u);
    writeU32(handleA + 0x04u, 0u);
    writeU32(handleB + 0x04u, 0u);
    writeU8(handleA + 0x00u, 0u);
    writeU8(handleB + 0x00u, 0u);
    const s32 ok = callS32(0x0306d244u, handleA, handleB, outBuf.ptr()->data(), key);
    u32 result = 0u;
    if (ok != 0 && readS32(handleB + 0x04u) != 0) {
        result = 1u;
    }
    callVoid(0x031f9d70u, handleB, 2u);
    callVoid(0x031f9d70u, handleA, 2u);
    return result;
}

u32 queryActiveCount_03072bd4() {
    u8* mgr = guestPtr(readGuestU32(0x10469978u));
    if (mgr == nullptr) {
        return 0u;
    }
    if (callS32(0x030884bcu, 0u) != 0) {
        return 999u;
    }
    botw::GuestLocal<std::array<u8, 4>> outBuf;
    u8* outPtr = outBuf.ptr()->data();
    writeU32(outPtr, 0u);
    callVoid(0x02eb7534u, mgr, 0u, outPtr);
    return readU32(outPtr);
}

void initSeadTimeBase_030a9dc0() {
    writeGuestU32(0x10549710u, 0u);
    const u64 raw = readGuestU64(0x1054ab18u) * 10ull;
    const u64 q1 = callU64(0x04211df0u, raw, 1000ull);
    const u64 q2 = callU64(0x04211df0u, q1, 1000ull);
    writeGuestU64(0x10549700u, q2);
    callVoid(0x030a9d44u);
    writeGuestU32(0x1046c8b0u, 0x10549708u);
}

u8* createCriticalSectionA_030bb588(u8* obj, u32 argA, u32 argB) {
    return createCriticalSectionCommon(obj, argA, argB, 0x1027ab94u);
}

u8* createCriticalSectionB_030bb710(u8* obj, u32 argA, u32 argB) {
    return createCriticalSectionCommon(obj, argA, argB, 0x1027aba4u);
}

BOTW_EXPORT(0x02b1ce30, &uking::ui::setFlagBitLocked_02b1ce30);
BOTW_EXPORT(0x02c09a0c, &uking::ui::getCoreSlotPtr_02c09a0c);
BOTW_EXPORT(0x02c0b174, &uking::ui::updateTimerAccum_02c0b174);
BOTW_EXPORT(0x02c570a8, &uking::ui::updateSubItemState_02c570a8);
BOTW_EXPORT(0x02d4b3d4, &uking::ui::applyPaneParamIfReady_02d4b3d4);
BOTW_EXPORT(0x02d648ec, &uking::ui::applyCameraParamsIfInactive_02d648ec);
BOTW_EXPORT(0x02dac63c, &uking::ui::resetModeAndNotify_02dac63c);
BOTW_EXPORT(0x02dd02ec, &uking::ui::setOverlayModeFlag_02dd02ec);
BOTW_EXPORT(0x02e7015c, &uking::ui::initSubController_02e7015c);
BOTW_EXPORT(0x02e90ea8, &uking::ui::computeClipRect_02e90ea8);
BOTW_EXPORT(0x02e91254, &uking::ui::destroyAnimPreset_02e91254);
BOTW_EXPORT(0x02f0fc38, &uking::ui::updateSlotLabel_02f0fc38);
BOTW_EXPORT(0x02f24c70, &uking::ui::bindIconPaneA_02f24c70);
BOTW_EXPORT(0x02f24d04, &uking::ui::bindIconPaneB_02f24d04);
BOTW_EXPORT(0x02b1032c, &uking::ui::applyRenderParam_02b1032c);
BOTW_EXPORT(0x02b397a0, &uking::ui::updateTextEntry_02b397a0);
BOTW_EXPORT(0x02b44578, &uking::ui::applyDialogAction_02b44578);
BOTW_EXPORT(0x02c02ac0, &uking::ui::initAudioDebugTimer_02c02ac0);
BOTW_EXPORT(0x02c1fb80, &uking::ui::destroyCaptureMgr_02c1fb80);
BOTW_EXPORT(0x02daa3a0, &uking::ui::createAsyncTaskObj_02daa3a0);
BOTW_EXPORT(0x02e497d4, &uking::ui::destroyPopupState_02e497d4);
BOTW_EXPORT(0x02e7d254, &uking::ui::selectClampedListItem_02e7d254);
BOTW_EXPORT(0x02e8b79c, &uking::ui::updateTextMetrics_02e8b79c);
BOTW_EXPORT(0x02f0b0ac, &uking::ui::bindPaneParts_02f0b0ac);
BOTW_EXPORT(0x02f0b558, &uking::ui::updatePaneParts_02f0b558);
BOTW_EXPORT(0x02f9f3dc, &uking::ui::updateHintIconText_02f9f3dc);
BOTW_EXPORT(0x02fa0504, &uking::ui::bindTripleTextPanes_02fa0504);
BOTW_EXPORT(0x030125cc, &uking::ui::clearSubLayoutAnim_030125cc);
BOTW_EXPORT(0x0303c2dc, &uking::ui::resetMapGuideState_0303c2dc);
BOTW_EXPORT(0x0306edc4, &uking::ui::advanceRingShuffle_0306edc4);
BOTW_EXPORT(0x03093cd4, &uking::ui::createDefaultXmlNode_03093cd4);
BOTW_EXPORT(0x030bae98, &uking::ui::initStaticDebugLogBuffer_030bae98);
BOTW_EXPORT(0x02b32fb4, &uking::ui::evalPackedColorCurve_02b32fb4);
BOTW_EXPORT(0x02b44050, &uking::ui::bindDialogAnimsShow_02b44050);
BOTW_EXPORT(0x02b44224, &uking::ui::bindDialogAnimsHide_02b44224);
BOTW_EXPORT(0x02bf3348, &uking::ui::evalLayoutTransform_02bf3348);
BOTW_EXPORT(0x02bf9c8c, &uking::ui::clampZoomAndUpdate_02bf9c8c);
BOTW_EXPORT(0x02c0a3ac, &uking::ui::updateAudioSubState_02c0a3ac);
BOTW_EXPORT(0x02c150dc, &uking::ui::isChannelBitEnabled_02c150dc);
BOTW_EXPORT(0x02c1ffc8, &uking::ui::pushRingQueueLocked_02c1ffc8);
BOTW_EXPORT(0x02d44c08, &uking::ui::createCameraCtrl_02d44c08);
BOTW_EXPORT(0x02d69c5c, &uking::ui::rotateCameraSubMtx_02d69c5c);
BOTW_EXPORT(0x02e49554, &uking::ui::commitPopupReady_02e49554);
BOTW_EXPORT(0x02e94f6c, &uking::ui::destroyLayoutPaneA_02e94f6c);
BOTW_EXPORT(0x02e96e90, &uking::ui::destroyLayoutPaneB_02e96e90);
BOTW_EXPORT(0x02eaf0cc, &uking::ui::nextArchiveOffset_02eaf0cc);
BOTW_EXPORT(0x02f086d0, &uking::ui::setPaneGaugeProgressA_02f086d0);
BOTW_EXPORT(0x02f25290, &uking::ui::setPaneGaugeProgressB_02f25290);
BOTW_EXPORT(0x02f6b274, &uking::ui::selectPouchCategory_02f6b274);
BOTW_EXPORT(0x02f7cc5c, &uking::ui::bindMessageByIndex_02f7cc5c);
BOTW_EXPORT(0x02f9b694, &uking::ui::openPausePrompt_02f9b694);
BOTW_EXPORT(0x02fff080, &uking::ui::updateToggleLabel_02fff080);
BOTW_EXPORT(0x0303a200, &uking::ui::lookupAndBindText_0303a200);
BOTW_EXPORT(0x0306d4d0, &uking::ui::hasValidEntryHandle_0306d4d0);
BOTW_EXPORT(0x03072bd4, &uking::ui::queryActiveCount_03072bd4);
BOTW_EXPORT(0x030a9dc0, &uking::ui::initSeadTimeBase_030a9dc0);
BOTW_EXPORT(0x030bb588, &uking::ui::createCriticalSectionA_030bb588);
BOTW_EXPORT(0x030bb710, &uking::ui::createCriticalSectionB_030bb710);

} // namespace uking::ui
