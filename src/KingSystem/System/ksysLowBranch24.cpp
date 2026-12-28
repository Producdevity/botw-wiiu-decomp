#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;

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

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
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

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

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

[[maybe_unused]] inline s32 ppcFctiwz(f32 value) {
    if (std::isnan(value) || value <= -2147483648.0f) {
        return INT32_MIN;
    }
    if (value >= 2147483648.0f) {
        return INT32_MAX;
    }
    return static_cast<s32>(value);
}

[[maybe_unused]] inline void copyVec3(u8* dst, u32 srcAddr) {
    writeU32(dst + 0x00u, readGuestU32(srcAddr + 0x00u));
    writeU32(dst + 0x04u, readGuestU32(srcAddr + 0x04u));
    writeU32(dst + 0x08u, readGuestU32(srcAddr + 0x08u));
}

[[maybe_unused]] inline void copyVec3FromPtr(u8* dst, const u8* src) {
    writeU32(dst + 0x00u, readU32(src + 0x00u));
    writeU32(dst + 0x04u, readU32(src + 0x04u));
    writeU32(dst + 0x08u, readU32(src + 0x08u));
}

[[maybe_unused]] inline void initSafeString(u8* strObj, u32 cstrGuestAddr) {
    writeU32(strObj + 0x00u, cstrGuestAddr);
    writeU32(strObj + 0x04u, kSafeStringVtblAddr);
}

[[maybe_unused]] inline void initSafeStringPtr(u8* strObj, const u8* cstrPtr) {
    writePtr(strObj + 0x00u, cstrPtr);
    writeU32(strObj + 0x04u, kSafeStringVtblAddr);
}

[[maybe_unused]] inline void initFixedSafeString(u8* strObj, u32 bufSize, u32 innerVtbl,
                                                 u32 outerVtbl) {
    writePtr(strObj + 0x00u, strObj + 0x0cu);
    writeU32(strObj + 0x04u, kSafeStringVtblAddr);
    writeU32(strObj + 0x08u, bufSize);
    writeU32(strObj + 0x04u, innerVtbl);
    callVoid(0x030b0fbcu, strObj);
    writeU8(strObj + 0x0cu, readGuestU8(kNullCharAddr));
    writeU32(strObj + 0x04u, outerVtbl);
}

[[maybe_unused]] inline u8* acquireActorLinkHandle(u8* handleBuf, const u8* linkBase,
                                                   u32 rttiTargetAddr) {
    writeU32(handleBuf + 0x04u, 0u);
    writeU8(handleBuf + 0x00u, 0u);
    writeU8(handleBuf + 0x08u, 0u);
    if (readS32(linkBase + 0x04u) == -1) {
        return callPtr(0x031f9dc0u, handleBuf, nullptr);
    }
    u8* const holder = callPtr(0x0378d87cu, readPtr(linkBase + 0x00u));
    u8* actor = callPtr(0x0378d8dcu, readPtr(linkBase + 0x00u), readU32(linkBase + 0x04u),
                        readU8(linkBase + 0x08u));
    u8* result = nullptr;
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cdcu, rttiTargetAddr);
            writeGuestU32(0x10485cd8u, 1u);
        }
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            actor = nullptr;
        }
        result = callPtr(0x031f9dc0u, handleBuf, actor);
    }
    if (holder != nullptr) {
        callVoid(0x030bb69cu, holder);
    }
    return result;
}

[[maybe_unused]] inline void applyStaticActorRttiCheck(u8*& actor, u32 flagAddr, u32 cacheAddr,
                                                       u32 rttiAddr, u32 vptrOff, u32 slotOff) {
    if (readGuestU32(flagAddr) == 0u) {
        writeGuestU32(cacheAddr, rttiAddr);
        writeGuestU32(flagAddr, 1u);
    }
    if (actor != nullptr && vcallAt<s32>(actor, vptrOff, slotOff, guestPtr(cacheAddr)) == 0) {
        actor = nullptr;
    }
}

[[maybe_unused]] inline u8* getIndexedSlot(const u8* arrBase, u32 index) {
    u8* ptr = readPtr(arrBase + 0x04u);
    if (index < readU32(arrBase + 0x00u)) {
        ptr += index * 4u;
    }
    return ptr;
}

} // namespace

namespace ksys {

u8* constructColorParamHolder_033e3090(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x280u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x039a4430u, self);
    writeU32(self + 0x18u, 0x102bdfacu);
    writeU32(self + 0x1cu, 0x102be094u);
    callVoid(0x030bb49cu, self + 0x1b4u);
    writeU32(self + 0x1f0u, 0u);

    u8* listHdr = self + 0x1f4u;
    if (listHdr != nullptr || (listHdr = callPtr(0x0308e578u, 0x10u)) != nullptr) {
        u8* listNode = listHdr;
        if (listNode != nullptr || (listNode = callPtr(0x0308e578u, 0x0cu)) != nullptr) {
            writePtr(listNode + 0x04u, listNode);
            writeU32(listNode + 0x08u, 0u);
            writePtr(listNode + 0x00u, listNode);
        }
        writeU32(listHdr + 0x0cu, 0xffffffffu);
    }

    botw::GuestLocal<std::array<u8, 0x9cu>> strStorage;
    u8* const s = strStorage.ptr()->data();

    initSafeString(s + 0x00u, 0x102bde80u);
    initSafeString(s + 0x08u, 0x102bde04u);
    u8* p0 = self + 0x204u;
    if (p0 != nullptr || (p0 = callPtr(0x0308e578u, 0x10u)) != nullptr) {
        callVoid(0x03acfe58u, p0);
        writeU32(p0 + 0x08u, 0x102bdc34u);
        initSafeString(s + 0x90u, 0x102bdaa1u);
        callVoid(0x03acfdfcu, p0, s + 0x00u, s + 0x08u, s + 0x90u, self);
        writeU32(p0 + 0x0cu, 0u);
    }

    initSafeString(s + 0x10u, 0x102bddf4u);
    initSafeString(s + 0x18u, 0x102bde14u);
    u8* p1 = self + 0x214u;
    if (p1 != nullptr || (p1 = callPtr(0x0308e578u, 0x1cu)) != nullptr) {
        callVoid(0x03acfe58u, p1);
        writeU32(p1 + 0x08u, 0x102bdd54u);
        u8* colorVal = p1 + 0x0cu;
        if (colorVal != nullptr || (colorVal = callPtr(0x0308e578u, 0x10u)) != nullptr) {
            const u32 c0 = readGuestU32(0x1027b338u);
            writeU32(colorVal + 0x00u, c0);
            writeU32(colorVal + 0x04u, c0);
            writeU32(colorVal + 0x08u, c0);
            writeU32(colorVal + 0x0cu, readGuestU32(0x1027b334u));
        }
        initSafeString(s + 0x94u, 0x102bdaa2u);
        callVoid(0x03acfdfcu, p1, s + 0x10u, s + 0x18u, s + 0x94u, self);
        writeU32(p1 + 0x0cu, readGuestU32(0x1054a52cu));
        writeU32(p1 + 0x10u, readGuestU32(0x1054a530u));
        writeU32(p1 + 0x14u, readGuestU32(0x1054a534u));
        writeU32(p1 + 0x18u, readGuestU32(0x1054a538u));
    }

    initSafeString(s + 0x20u, 0x102bde8cu);
    initSafeString(s + 0x28u, 0x102bde98u);
    initSafeString(s + 0x30u, 0x102bddfcu);
    u8* p2 = self + 0x230u;
    if (p2 != nullptr || (p2 = callPtr(0x0308e578u, 0x10u)) != nullptr) {
        callVoid(0x03acfe58u, p2);
        writeU32(p2 + 0x08u, 0x102bdcc4u);
        callVoid(0x03acfdfcu, p2, s + 0x20u, s + 0x28u, s + 0x30u, self);
        writeU32(p2 + 0x0cu, readGuestU32(0x102bdde4u));
    }

    initSafeString(s + 0x38u, 0x102bde74u);
    initSafeString(s + 0x40u, 0x102bdee8u);
    initSafeString(s + 0x48u, 0x102bddfcu);
    u8* p3 = self + 0x240u;
    if (p3 != nullptr || (p3 = callPtr(0x0308e578u, 0x10u)) != nullptr) {
        callVoid(0x03acfe58u, p3);
        writeU32(p3 + 0x08u, 0x102bdcc4u);
        callVoid(0x03acfdfcu, p3, s + 0x38u, s + 0x40u, s + 0x48u, self);
        writeU32(p3 + 0x0cu, readGuestU32(0x102bdde8u));
    }

    initSafeString(s + 0x50u, 0x102bdeb0u);
    initSafeString(s + 0x58u, 0x102bdec4u);
    u8* p4 = self + 0x250u;
    if (p4 != nullptr || (p4 = callPtr(0x0308e578u, 0x10u)) != nullptr) {
        callVoid(0x03acfe58u, p4);
        writeU32(p4 + 0x08u, 0x102bdba4u);
        initSafeString(s + 0x88u, 0x102bdaa0u);
        callVoid(0x03acfdfcu, p4, s + 0x50u, s + 0x58u, s + 0x88u, self);
        writeU8(p4 + 0x0cu, 0u);
    }

    initSafeString(s + 0x60u, 0x102bde3cu);
    initSafeString(s + 0x68u, 0x102bde54u);
    initSafeString(s + 0x70u, 0x102bddfcu);
    u8* p5 = self + 0x260u;
    if (p5 != nullptr || (p5 = callPtr(0x0308e578u, 0x10u)) != nullptr) {
        callVoid(0x03acfe58u, p5);
        writeU32(p5 + 0x08u, 0x102bdcc4u);
        callVoid(0x03acfdfcu, p5, s + 0x60u, s + 0x68u, s + 0x70u, self);
        writeU32(p5 + 0x0cu, readGuestU32(0x102bddecu));
    }

    initSafeString(s + 0x78u, 0x102bde64u);
    initSafeString(s + 0x80u, 0x102bded8u);
    initSafeString(s + 0x70u, 0x102bddfcu);
    u8* p6 = self + 0x270u;
    if (p6 != nullptr || (p6 = callPtr(0x0308e578u, 0x10u)) != nullptr) {
        callVoid(0x03acfe58u, p6);
        writeU32(p6 + 0x08u, 0x102bdcc4u);
        callVoid(0x03acfdfcu, p6, s + 0x78u, s + 0x80u, s + 0x70u, self);
        writeU32(p6 + 0x0cu, readGuestU32(0x102bddf0u));
    }

    writeU32(self + 0x200u, 0x0cu);
    return self;
}

u8* constructPhysicsSceneMgr_034662d8(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x298u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x08u, 0u);
    writeU32(self + 0x00u, 0x102c8ce8u);
    writeU32(self + 0x04u, 0u);

    u8* slot4 = self + 0x10u;
    if (slot4 != nullptr || (slot4 = callPtr(0x0308e578u, 4u)) != nullptr) {
        writeU32(slot4, 0u);
    }
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x18u, 0u);

    u8* hook = self + 0x1cu;
    if (hook == nullptr) {
        u8* const sysPtr = callPtr(0x04005288u, guestPtr(0x1045cc14u));
        u8* const alloc = readPtr(readPtr(sysPtr) + 0x2cu);
        hook = vcallAt<u8*>(alloc, 0x00u, 0x14u, 0x10u);
    }
    if (hook != nullptr) {
        u8* inner = hook;
        if (inner != nullptr || (inner = callPtr(0x03f922f0u, 8u)) != nullptr) {
            writeU32(inner + 0x00u, 0x103fe8a4u);
            writeU32(inner + 0x04u, 0xffff0001u);
        }
        writePtr(hook + 0x0cu, self);
        writeU32(hook + 0x08u, 0x102c8facu);
        writeU32(hook + 0x00u, 0x102c8f6cu);
    }

    writeU32(self + 0x2cu, 0u);
    writeU32(self + 0x30u, 0u);
    callVoid(0x030bb49cu, self + 0x34u);
    callVoid(kGhsArrayPreInitAddr, self + 0x70u, 0x28u);

    u8* slot26 = self + 0x98u;
    if (slot26 != nullptr || (slot26 = callPtr(0x0308e578u, 4u)) != nullptr) {
        writeU32(slot26, 0u);
    }

    callVoid(kGhsArrayPreInitAddr, self + 0x9cu, 0xc0u);
    callVoid(kGhsArrayConstructAddr, self + 0x9cu, 0x10u, 0x0cu, 0x03469bc8u);

    copyVec3(self + 0x15cu, 0x10549dd0u);
    copyVec3(self + 0x168u, 0x10549dd0u);
    copyVec3(self + 0x174u, 0x10549dd0u);
    copyVec3(self + 0x180u, 0x10549dd0u);

    u8* slot99 = self + 0x18cu;
    if (slot99 != nullptr || (slot99 = callPtr(0x0308e578u, 8u)) != nullptr) {
        writeU32(slot99 + 0x04u, 0u);
        writeU32(slot99 + 0x00u, 0u);
    }

    writeU8(self + 0x196u, 0u);
    writeU8(self + 0x197u, 0u);
    writeU8(self + 0x195u, 4u);
    writeU8(self + 0x194u, 4u);
    callVoid(0x030bb49cu, self + 0x198u);

    u8* slot75 = self + 0x1d4u;
    if (slot75 != nullptr || (slot75 = callPtr(0x0308e578u, 4u)) != nullptr) {
        writeU32(slot75, 0u);
    }

    copyVec3(self + 0x1d8u, 0x10549dd0u);
    copyVec3(self + 0x1e4u, 0x10549dd0u);
    copyVec3(self + 0x1f0u, 0x10549dd0u);
    copyVec3(self + 0x1fcu, 0x10549df4u);
    copyVec3(self + 0x208u, 0x10549dd0u);
    copyVec3(self + 0x214u, 0x10549df4u);
    copyVec3(self + 0x220u, 0x10549dd0u);
    copyVec3(self + 0x22cu, 0x10549df4u);
    copyVec3(self + 0x238u, 0x10549dd0u);
    writeU32(self + 0x244u, 0u);
    writeU8(self + 0x248u, 0u);

    u8* flagByte = self + 0x249u;
    if ((flagByte != nullptr || (flagByte = callPtr(0x0308e578u, 1u)) != nullptr) &&
        (flagByte != nullptr || (flagByte = callPtr(0x0308e578u, 1u)) != nullptr)) {
        writeU8(flagByte, 0u);
    }

    copyVec3FromPtr(self + 0x24cu, self + 0x208u);
    writeU8(self + 0x24bu, 0u);
    writeU8(self + 0x24au, 0u);

    u8* slot96 = self + 0x258u;
    if (slot96 != nullptr || (slot96 = callPtr(0x0308e578u, 4u)) != nullptr) {
        writeU32(slot96, 0x30017u);
    }

    const u32 c0 = readGuestU32(0x102c8c78u);
    const u32 c1 = readGuestU32(0x102c8c7cu);
    const u32 c2 = readGuestU32(0x102c8c80u);
    const u32 c3 = readGuestU32(0x102c8c84u);
    const u32 c4 = readGuestU32(0x102c8c88u);

    writeU32(self + 0x294u, 0u);
    writeU32(self + 0x26cu, c2);
    writeU32(self + 0x264u, c1);
    writeU32(self + 0x28cu, c0);
    writeU32(self + 0x278u, c3);
    writeU32(self + 0x290u, c0);
    writeU32(self + 0x268u, c2);
    writeU32(self + 0x288u, c0);
    writeU32(self + 0x270u, c0);
    writeU32(self + 0x284u, c4);
    writeU32(self + 0x274u, c0);
    writeU32(self + 0x25cu, c0);
    writeU32(self + 0x280u, c0);
    writeU32(self + 0x260u, c1);
    writeU32(self + 0x27cu, c1);
    return self;
}

void updatePauseMenuVisibility_03574248(const u8* self, s32 pauseMode) {
    if (readU8(self + 0x4f4u) != 0u) {
        return;
    }

    u8* const uiRoot = readGuestPtr(0x1047c390u);
    const s32 uiState = readS32(uiRoot + 0x74u);
    if (uiState == 2 || uiState == 3) {
        return;
    }

    u8* const screenList = readPtr(uiRoot + 0x40u);
    s32 screenActive = 1;
    u8* slot15 = readPtr(screenList + 0x08u);
    if (readU32(screenList + 0x04u) > 0x0fu) {
        slot15 += 0x960u;
    }
    if (vcallAt<s32>(slot15, 0x00u, 0x14u) == 0) {
        u8* slot16 = readPtr(screenList + 0x08u);
        if (readU32(screenList + 0x04u) > 0x10u) {
            slot16 += 0xa00u;
        }
        if (vcallAt<s32>(slot16, 0x00u, 0x14u) == 0) {
            screenActive = 0;
        }
    }

    u8* const ctrl = readPtr(readGuestPtr(0x1047c390u) + 0x18u);
    const u8 ctrlFlags = readU8(ctrl + 0x50u);
    const u32 checkRes = callU32(0x03527a6cu, readPtr(ctrl + 0x48u));
    u32 mergedFlag = 1u;
    if ((ctrlFlags & 1u) == 0u && checkRes == 0u) {
        mergedFlag = checkRes;
    }

    botw::GuestLocal<std::array<u8, 0x24u>> idsBuf;
    u8* const ids = idsBuf.ptr()->data();

    writeU32(ids + 0x00u, 0x18u);
    callVoid(0x0357a9ccu, screenList, ids + 0x00u, (mergedFlag & 0xffu) ^ 1u);

    const u32 flag23 = ((mergedFlag & 0xffu) != 0u && screenActive == 0) ? 0u : 1u;
    writeU32(ids + 0x04u, 0x17u);
    callVoid(0x0357a9ccu, screenList, ids + 0x04u, flag23);

    writeU32(ids + 0x08u, 0x19u);
    callVoid(0x0357a9ccu, screenList, ids + 0x08u, screenActive);

    writeU32(ids + 0x0cu, 0x1au);
    callVoid(0x0357a9ccu, screenList, ids + 0x0cu, 0u);

    writeU32(ids + 0x10u, 0x20u);
    callVoid(0x0357a9ccu, screenList, ids + 0x10u, 0u);

    writeU32(ids + 0x14u, 0x30u);
    callVoid(0x0357a9ccu, screenList, ids + 0x14u, 0u);

    writeU32(ids + 0x18u, 0x31u);
    callVoid(0x0357a9ccu, screenList, ids + 0x18u, 0u);

    u8* const overlayMgr = readGuestPtr(0x104722a8u);
    callVoid(0x03587750u, overlayMgr);
    callVoid(0x035876c8u, overlayMgr, 0u);
    callVoid(0x0358778cu, overlayMgr, 0u);

    if (callS32(0x03527b1cu, readPtr(ctrl + 0x48u)) == 0) {
        if (pauseMode != 0) {
            writeU8(ctrl + 0x50u, static_cast<u8>(readU8(ctrl + 0x50u) | 6u));
            return;
        }
        writeU32(ids + 0x1cu, 0u);
        callVoid(0x03513210u, ctrl, ids + 0x1cu);
        writeU32(ids + 0x20u, 0u);
        callVoid(0x035132ccu, ctrl, ids + 0x20u);
    } else {
        if (pauseMode != 0) {
            writeU8(ctrl + 0x50u, static_cast<u8>(readU8(ctrl + 0x50u) | 4u));
            return;
        }
        writeU32(ids + 0x20u, 0u);
        callVoid(0x035132ccu, ctrl, ids + 0x20u);
    }
}

void releaseLinkedHorseActors_03319604(u8* self, s32 mode) {
    if (mode != 2) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x10u>> buf;
    u8* const handle = buf.ptr()->data();
    writeU32(handle + 0x04u, 0u);
    writeU8(handle + 0x00u, 0u);
    writeU8(handle + 0x08u, 0u);

    auto resolveIntoHandle = [&](const u8* linkBase) -> u8* {
        u8* const holder = callPtr(0x0378d87cu, readPtr(linkBase + 0x00u));
        u8* actor = callPtr(0x0378d8dcu, readPtr(linkBase + 0x00u), readU32(linkBase + 0x04u),
                            readU8(linkBase + 0x08u));
        u8* res = nullptr;
        if (actor != nullptr) {
            if (readGuestU32(0x10485cd8u) == 0u) {
                writeGuestU32(0x10485cdcu, 0x102ae000u);
                writeGuestU32(0x10485cd8u, 1u);
            }
            if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
                actor = nullptr;
            }
            res = callPtr(0x031f9dc0u, handle, actor);
        }
        if (holder != nullptr) {
            callVoid(0x030bb69cu, holder);
        }
        return res;
    };

    if (readS32(self + 0x14u) == -1) {
        callVoid(0x031f9dc0u, handle, nullptr);
    } else {
        if (resolveIntoHandle(self + 0x10u) != nullptr) {
            callVoid(0x030e0bd0u, handle, 0u);
        }
    }

    if (callS32(0x0378daccu, self + 0x1cu, self + 0x10u) == 0) {
        if (readS32(self + 0x20u) == -1) {
            callVoid(0x031f9dc0u, handle, nullptr);
            writeU16(self + 0x180u, static_cast<u16>(readU16(self + 0x180u) | 0x10u));
            callVoid(0x031f9d70u, handle, 2u);
            return;
        }
        if (resolveIntoHandle(self + 0x1cu) != nullptr) {
            callVoid(0x030e0bd0u, handle, 0u);
        }
    }

    writeU16(self + 0x180u, static_cast<u16>(readU16(self + 0x180u) | 0x10u));
    callVoid(0x031f9d70u, handle, 2u);
}

void updateWorldTimePhase_034e2b88(u8* self) {
    if (readGuestU8(0x1046ff40u) != 0u) {
        return;
    }

    s32 phase = readS32(self + 0x18u);
    if (phase == 0) {
        callVoid(0x034e2b64u, self);
        phase = readS32(self + 0x18u);
        writeS32(self + 0x1cu, readS32(self + 0x1cu) + 1);
    }
    if (phase == 1) {
        const s32 next = callS32(0x034e11a0u, self);
        if (next == 5) {
            phase = readS32(self + 0x18u);
            writeS32(self + 0x1cu, readS32(self + 0x1cu) + 1);
        } else {
            writeU32(self + 0x14u, readU32(self + 0x18u));
            writeU32(self + 0x1cu, 0u);
            writeS32(self + 0x18u, next);
            phase = next;
        }
    }
    if (phase == 2) {
        const s32 next = callS32(0x034e1228u, self);
        if (next == 5) {
            phase = readS32(self + 0x18u);
            writeS32(self + 0x1cu, readS32(self + 0x1cu) + 1);
        } else {
            writeU32(self + 0x14u, readU32(self + 0x18u));
            writeU32(self + 0x1cu, 0u);
            writeS32(self + 0x18u, next);
            phase = next;
        }
    }
    if (phase == 3) {
        const s32 next = callS32(0x034e1bbcu, self);
        if (next == 5) {
            writeS32(self + 0x1cu, readS32(self + 0x1cu) + 1);
        } else {
            writeU32(self + 0x14u, readU32(self + 0x18u));
            writeS32(self + 0x18u, next);
            writeU32(self + 0x1cu, 0u);
        }
    }

    if (readU8(self + 0x41u) != 0u) {
        u8* const mgr = readGuestPtr(0x1046d618u);
        if (mgr != nullptr) {
            u8* const sub = readPtr(mgr + 0xaccu);
            if (sub != nullptr) {
                vcallAt<void>(sub, 0x00u, 0x0cu, readGuestF32(0x102ceac0u));
            }
        }
        writeGuestU32(0x1046e200u, 2u);
    }

    if (readU8(self + 0x42u) != 0u) {
        u8* const mgr = readGuestPtr(0x1046d618u);
        if (mgr != nullptr) {
            u8* const sub = readPtr(mgr + 0xac8u);
            if (sub != nullptr) {
                vcallAt<void>(sub, 0x00u, 0x0cu, 1u, 1u);
            }
        }
    }

    u8* const sysPtr = readGuestPtr(0x1046d3acu);
    if (sysPtr == nullptr || callS32(0x031ca674u, sysPtr) == 0) {
        writeU8(self + 0x41u, 0u);
    }
    writeU8(self + 0x43u, 0u);
    writeU8(self + 0x44u, 0u);
    writeU8(self + 0x42u, 0u);
    writeU8(self + 0x47u, 0u);
}

void setupClothEventCallbacks_033d9788(u8* self) {
    u8* const modelComp = readPtr(readPtr(self + 0x48u) + 0x3f64u);
    u8* clothA = readPtr(modelComp + 0x18u);
    applyStaticActorRttiCheck(clothA, 0x10486724u, 0x10493a70u, 0x102bd060u, 0x00u, 0x14u);

    u8* const cbA = clothA + 0xd4u;
    if (cbA != nullptr) {
        u8* inner = cbA;
        if (inner != nullptr || (inner = callPtr(0x0308e578u, 0x10u)) != nullptr) {
            writePtr(inner + 0x04u, self);
            writeU32(inner + 0x00u, 0x102bd1d0u);
            writeU32(inner + 0x08u, 0xffffu);
            writeU32(inner + 0x0cu, 0x033de1a4u);
        }
        writeU32(cbA + 0x00u, 0x102bd1e8u);
    }
    writePtr(clothA + 0xd0u, cbA);

    u8* clothB = readPtr(readPtr(readPtr(self + 0x48u) + 0x3f64u) + 0x1cu);
    applyStaticActorRttiCheck(clothB, 0x10486728u, 0x10493a74u, 0x102bd070u, 0x00u, 0x14u);

    u8* const cbB = clothB + 0xd8u;
    if (cbB != nullptr) {
        u8* inner = cbB;
        if (inner != nullptr || (inner = callPtr(0x0308e578u, 0x10u)) != nullptr) {
            writePtr(inner + 0x04u, self);
            writeU32(inner + 0x00u, 0x102bd200u);
            writeU32(inner + 0x08u, 0xffffu);
            writeU32(inner + 0x0cu, 0x033de548u);
        }
        writeU32(cbB + 0x00u, 0x102bd218u);
    }
    writePtr(clothB + 0xd4u, cbB);

    u8* const target = readPtr(readPtr(self + 0x48u) + 0x3f64u);
    writeU32(target + 0x834u, 0x40u);
    writeU32(target + 0x830u, 0x40u);
    writeU32(target + 0x04u, readU32(target + 0x04u) | 0x200000u);
}

void initWorldScreenEffect_0358bce8(u8* self, u8* compA, u8* compB, u8* heap) {
    if (readU8(self + 0x6cu) != 0u) {
        return;
    }

    applyStaticActorRttiCheck(compA, 0x104940bcu, 0x104953fcu, 0x102e5ce4u, 0x00u, 0x0cu);
    applyStaticActorRttiCheck(compB, 0x104940c0u, 0x10495400u, 0x102e5cf4u, 0x04u, 0x0cu);

    writePtr(self + 0xacu, callPtr(0x0308e5b4u, 8u, heap, 4u));
    writePtr(self + 0xb0u, callPtr(0x0308e5b4u, 8u, heap, 4u));
    writePtr(self + 0xb4u, callPtr(0x0308e5b4u, 0x10u, heap, 4u));
    writePtr(self + 0xb8u, callPtr(0x0308e5b4u, 8u, heap, 4u));
    writePtr(self + 0xd4u, callPtr(0x0308e5b4u, 8u, heap, 4u));
    writePtr(self + 0xd8u, callPtr(0x0308e5b4u, 8u, heap, 4u));

    u8* const rawObj = callPtr(0x0308e5a0u, 0x14u, heap, 4u);
    u8* obj = nullptr;
    if (rawObj != nullptr) {
        obj = callPtr(0x03bb5748u, rawObj, readGuestF32(0x102e5dd0u));
    }
    writePtr(self + 0x124u, obj);

    callVoid(0x0358ae64u, self, compA);
    callVoid(0x0358b2f4u, self, compB);
    callVoid(0x0358b330u, self, heap);
    callVoid(0x0358b5e0u, self);
    callVoid(0x0358bc24u, self, compB);
    writeU8(self + 0x6cu, 1u);
}

void destroyAudioEmitterMgr_03662ebc(u8* self, u32 freeFlag) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x08u, 0x10301da4u);

    if (readPtr(self + 0x30u) != nullptr) {
        callVoid(0x0348d58cu, readPtr(self + 0x30u));
        u8* const p = readPtr(self + 0x30u);
        if (p != nullptr) {
            vcallAt<void>(p, 0x0cu, 0x0cu, 3u);
        }
        writeU32(self + 0x30u, 0u);
    }

    if (readPtr(self + 0x34u) != nullptr) {
        if (callS32(0x03485c18u, readPtr(self + 0x34u)) != 0) {
            callVoid(0x034868c0u, readPtr(self + 0x34u), 0u);
        }
        u8* const p = readPtr(self + 0x34u);
        if (p != nullptr) {
            vcallAt<void>(p, 0x0cu, 0x0cu, 3u);
        }
        writeU32(self + 0x34u, 0u);
    }

    if (readPtr(self + 0x38u) != nullptr) {
        callVoid(0x034ced48u, readPtr(self + 0x38u));
        writeU32(self + 0x38u, 0u);
    }

    if (((readU8(self + 0x74u) >> 1u) & 1u) != 1u) {
        u8* const itemA = readPtr(self + 0x3cu);
        if (itemA != nullptr && readU32(itemA + 0x0cu) == readU32(self + 0x40u)) {
            const u32 arg = readU32(itemA + 0x10u);
            callVoid(0x03b9f470u, arg, guestPtr(0x10301c24u), readU32(readPtr(itemA + 0x14u)));
            callVoid(0x03ba12a8u, arg, readPtr(self + 0x3cu), guestPtr(0x10301c24u),
                     readU32(readPtr(readPtr(self + 0x3cu) + 0x14u)));
            callVoid(0x03b95ad8u, readPtr(self + 0x3cu), 0xffffffffu);
        }

        u8* const itemB = readPtr(self + 0x44u);
        if (itemB != nullptr && readU32(itemB + 0x0cu) == readU32(self + 0x48u)) {
            const u32 arg = readU32(itemB + 0x10u);
            callVoid(0x03b9f470u, arg, guestPtr(0x10301c24u), readU32(readPtr(itemB + 0x14u)));
            callVoid(0x03ba12a8u, arg, readPtr(self + 0x44u), guestPtr(0x10301c24u),
                     readU32(readPtr(readPtr(self + 0x44u) + 0x14u)));
            callVoid(0x03b95ad8u, readPtr(self + 0x44u), 0xffffffffu);
        }
    }

    callVoid(0x0378c734u, self + 0x78u);
    callVoid(0x0329ef80u, self, 0u);
    if ((freeFlag & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void updateRadarTerrainBounds_039796c0(u8* self) {
    u8* const mgr = readGuestPtr(0x1047ec78u);
    u8* const comp = readPtr(self + 0x1a4u);
    u8* const viewRect = readPtr(readPtr(readPtr(mgr + 0x1cu)) + 0x7b4u);
    if (comp != nullptr && readU8(comp + 0x6b8u) != 0u) {
        const s32 w = ppcFctiwz(readF32(viewRect + 0x10u) - readF32(viewRect + 0x08u));
        const s32 h = ppcFctiwz(readF32(viewRect + 0x14u) - readF32(viewRect + 0x0cu));
        callVoid(0x03ac9128u, comp, w, h);
    }

    if (readPtr(self + 0x1a0u) != nullptr && readU32(self + 0x1acu) == 0u) {
        botw::GuestLocal<std::array<u8, 0x10u>> buf;
        u8* const b = buf.ptr()->data();
        u8* const deltaVec = b + 0x00u;
        u8* const rectOut = b + 0x08u;

        callVoid(0x030c4448u, self + 0x30u, rectOut,
                 readPtr(readPtr(readPtr(mgr + 0x1cu)) + 0x7b4u));

        s32 idx = static_cast<s32>(static_cast<s8>(readU8(self + 0x59u)));
        if (idx == -1) {
            idx = static_cast<s32>(static_cast<s8>(readU8(self + 0x58u)));
        }
        u8* const viewSlot = readPtr(getIndexedSlot(mgr + 0x18u, static_cast<u32>(idx)));
        u8* target = readPtr(viewSlot + 0x08u);
        applyStaticActorRttiCheck(target, 0x10486378u, 0x104973b0u, 0x10348348u, 0x18u, 0x0cu);

        writeF32(deltaVec + 0x00u, readF32(self + 0x38u) - readF32(self + 0x30u));
        writeF32(deltaVec + 0x04u, readF32(self + 0x3cu) - readF32(self + 0x34u));

        const u32 flag = (readU16(self + 0x998u) >> 6u) & 1u;
        if (target == nullptr) {
            callVoid(0x0397b1a0u, self + 0x36cu, rectOut, deltaVec, flag, 0x1du);
        } else {
            u8* const info = callPtr(0x02f4c3bcu, readPtr(target + 0x1cu));
            callVoid(0x0397b1a0u, self + 0x36cu, rectOut, deltaVec, flag, readU16(info + 0x98u));
        }
    }

    vcallAt<void>(self, 0x0cu, 0xacu);
}

u32 addNamedCounterEntry_03126af4(u8* list, u8* strObj, u8* heap) {
    u8* const existing = callPtr(0x03126a74u, list, strObj, heap);
    if (existing != nullptr) {
        writeS32(existing + 0x1cu, readS32(existing + 0x1cu) + 1);
        return 1u;
    }

    u8* const entry = callPtr(0x0308e5a0u, 0x24u, heap, 4u);
    if (entry == nullptr) {
        return 0u;
    }

    u8* listNode = entry;
    if (listNode != nullptr || (listNode = callPtr(0x0308e578u, 0x10u)) != nullptr) {
        writeU32(listNode + 0x04u, 0u);
        writePtr(listNode + 0x08u, entry);
        writeU32(listNode + 0x00u, 0u);
        writeU32(listNode + 0x0cu, 0u);
    }

    u8* nameStr = entry + 0x10u;
    if (nameStr == nullptr && callPtr(0x0308e578u, 0x0cu) == nullptr) {
        writeGuestU32(0x0000000cu, 1u);
        writeGuestU32(0x00000010u, 0xffffffffu);
        vcallAt<void>(strObj, 0x04u, 0x1cu);
        writeGuestU32(0x00000010u, callU32(0x030c5d30u, readPtr(strObj)));
        u8* const prevOwner = readGuestPtr(0xfffffffcu);
        if (prevOwner != nullptr) {
            writeU32(entry + 0x0cu, 0u);
            callVoid(0x0308e808u, entry);
            writeS32(prevOwner + 0x08u, readS32(prevOwner + 0x08u) - 1);
        }
    } else {
        callVoid(0x0378dca0u, nameStr);
        writeU32(entry + 0x1cu, 1u);
        writeU32(entry + 0x20u, 0xffffffffu);
        vcallAt<void>(strObj, 0x04u, 0x1cu);
        writeU32(entry + 0x20u, callU32(0x030c5d30u, readPtr(strObj)));
        u8* const prevOwner = readPtr(entry + 0x0cu);
        if (prevOwner != nullptr) {
            writeU32(entry + 0x0cu, 0u);
            callVoid(0x0308e808u, entry);
            writeS32(prevOwner + 0x08u, readS32(prevOwner + 0x08u) - 1);
        }
    }

    writePtr(entry + 0x0cu, list);
    callVoid(0x0308e7e8u, list, entry);
    writeS32(list + 0x08u, readS32(list + 0x08u) + 1);
    return 1u;
}

void calcRideHorseForEventAction_032d63d0(u8* self) {
    u8* const eventData = readGuestPtr(0x1046d780u);
    if (eventData != nullptr) {
        u8* const link = eventData + 0x40u;
        if (callS32(0x0378da88u, link) != 0) {
            if (readS32(eventData + 0x44u) == -1) {
                botw::GuestLocal<std::array<u8, 0x0cu>> handleBuf;
                u8* const handle = handleBuf.ptr()->data();
                writeU32(handle + 0x04u, 0u);
                writeU8(handle + 0x00u, 0u);
                writeU8(handle + 0x08u, 0u);
                callVoid(0x031f9dc0u, handle, nullptr);
                callVoid(0x031f9d70u, handle, 2u);
            } else {
                botw::GuestLocal<std::array<u8, 0x10u>> buf;
                u8* const handle = buf.ptr()->data();
                u8* const msgTag = handle + 0x0cu;
                u8* const linkRes = acquireActorLinkHandle(handle, link, 0x102a9c0cu);
                if (linkRes != nullptr) {
                    callVoid(0x030e895cu, handle, readPtr(self));
                    u8* const riderState = vcallAt<u8*>(readPtr(self), 0xe8u, 0x414u);
                    if (riderState != nullptr && (readU16(riderState + 0x18u) & 1u) == 0u) {
                        callVoid(0x033053bcu, riderState, link);
                    }
                    writeU32(msgTag, 0x03800016u);
                    const u32 targetId = callU32(0x030e0414u, handle);
                    callVoid(0x030e9a28u, self, targetId, msgTag, 0u);
                }
                callVoid(0x031f9d70u, handle, 2u);
            }
        }
    }
    callVoid(0x030ea2ccu, self);
}

void updatePadHoldState_035ee5f0(u8* self, const u8* pad) {
    callVoid(0x035ee59cu, self);
    u8* const target = readPtr(readGuestPtr(0x1047e650u) + 0x320u);
    if (pad == nullptr || target == nullptr) {
        return;
    }

    const u32 holdMask = readU32(pad + 0x10cu) & 0x8000u;
    const bool isHeld = (holdMask != 0u);
    u32 flags18 = readU32(self + 0x18u);

    if (!isHeld) {
        if (((flags18 >> 2u) & 1u) == 0u &&
            (((flags18 >> 1u) & 1u) != 0u ||
             ((readU32(pad) | readU32(pad + 0x08u)) & 0xff0000u) != 0u) &&
            (readU32(self + 0x1cu) & 1u) == 0u) {
            callVoid(0x035ee4b8u, self, 1u);
            flags18 = readU32(self + 0x18u);
        }
    } else {
        if (((flags18 >> 2u) & 1u) == 0u && (readU32(self + 0x1cu) & 1u) != 0u) {
            callVoid(0x035ee4b8u, self, 0u);
            flags18 = readU32(self + 0x18u);
        }
    }

    botw::GuestLocal<std::array<u8, 0x08u>> dummyOut;
    if ((flags18 & 1u) == 0u || (isHeld && ((flags18 >> 2u) & 1u) != 0u)) {
        writeU32(dummyOut.ptr()->data() + 0x00u, 0u);
        vcallAt<void>(target, 0x14u, 0x24u, dummyOut.ptr()->data() + 0x00u);
    } else {
        callVoid(0x03a2ee1cu, target, pad);
    }

    u32 mask20 = readU32(self + 0x20u);
    if (mask20 != 0u) {
        mask20 ^= readU32(pad + 0x04u) & mask20;
        writeU32(self + 0x20u, mask20);
        const u32 mode = readU32(target + 0x04u);
        if (mode > 2u && mode < 7u && (mask20 & readGuestU32(0x102f361cu + mode * 4u)) != 0u) {
            writeU32(dummyOut.ptr()->data() + 0x04u, 0u);
            vcallAt<void>(target, 0x14u, 0x24u, dummyOut.ptr()->data() + 0x04u);
            mask20 = readU32(self + 0x20u);
        }
        if ((mask20 & readU32(pad + 0x10cu)) == 0u) {
            writeU32(self + 0x20u, 0u);
        }
    }
}

void attachTargetLookAt_038df940(u8* self, u8* strObj) {
    u8* const mgr = readGuestPtr(0x1046cd60u);
    if ((mgr == nullptr || readPtr(mgr + 0x78u) == nullptr) && readU8(self + 0x11u) != 0u) {
        return;
    }
    if (callS32(0x0378da88u, self) == 0) {
        return;
    }

    u8* const actor = callPtr(0x0378df20u, self, 0u);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, 0x103341dcu);
    }
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0 ||
        actor == nullptr) {
        return;
    }

    u8* comp = readPtr(actor + 0x404u);
    if (comp == nullptr) {
        return;
    }
    if (readU32(self + 0x1cu) != 0u) {
        callVoid(0x0396bf1cu, comp + 0x94u, readU32(self + 0x1cu));
        comp = readPtr(actor + 0x404u);
    }
    vcallAt<void>(strObj, 0x04u, 0x1cu);
    callVoid(0x030ee170u, comp, readU32(self + 0x24u), readPtr(strObj), 0u);

    u8* const compAfter = readPtr(actor + 0x404u);
    writeU32(compAfter + 0x1b4u, readU32(self + 0x0cu));
    writeU8(compAfter + 0xb6u, 1u);
    callVoid(0x0339bf38u, actor);

    if (readU8(self + 0x10u) != 0u) {
        writeU32(actor + 0x364u, readU32(actor + 0x364u) | 0x100u);
    } else {
        writeU32(actor + 0x364u, readU32(actor + 0x364u) & 0xfffffeffu);
    }
}

u32 getTargetActorIdOrSlot_03369efc(const u8* self) {
    const u8* const linkBase = readPtr(self + 0x04u);
    if (linkBase == nullptr) {
        u8* const owner = readPtr(self);
        if (owner == nullptr) {
            return 0u;
        }
        u8* const sub = vcallAt<u8*>(owner, 0xe8u, 0x30cu);
        if (sub == nullptr) {
            return 0u;
        }
        return static_cast<u32>(readU8(sub + 0x88u));
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> buf;
    u8* const handle = buf.ptr()->data();
    acquireActorLinkHandle(handle, linkBase, 0x102b5d9cu);
    const u32 result = callU32(0x030e67d0u, handle, 0xffffffffu);
    callVoid(0x031f9d70u, handle, 2u);
    return result;
}

u32 dispatchUiPadEvent_03591ff4(u8* self, u32 val_1, u32 val_2) {
    if (callS32(0x03591df4u, self, val_1, val_2) != 0) {
        return 1u;
    }

    u8* const mgr = readPtr(readGuestPtr(0x1047c390u) + 0x30u);
    if (callS32(0x037e6128u, mgr + 0xdfcu) != 0) {
        u8* handler = callPtr(0x037e61a8u, mgr + 0xdfcu);
        applyStaticActorRttiCheck(handler, 0x10486c60u, 0x10495410u, 0x102e6a7cu, 0x00u, 0x0cu);
        if (handler != nullptr && vcallAt<s32>(handler, 0x00u, 0x74u, val_1, val_2) != 0) {
            return 1u;
        }
    }

    u8* const baseMgr = callPtr(0x03591ba0u);
    if (callS32(0x03591df4u, baseMgr + 0x14u, val_1, val_2) != 0 ||
        callS32(0x03591efcu, mgr + 0xe2cu, val_1, val_2) != 0 ||
        callS32(0x03591efcu, mgr + 0xe5cu, val_1, val_2) != 0 ||
        callS32(0x03591efcu, mgr + 0xf58u, val_1, val_2) != 0 ||
        callS32(0x03591efcu, mgr + 0xf88u, val_1, val_2) != 0) {
        return 1u;
    }
    return 0u;
}

void wakeLinkedActors_031c0bf4(u8* self) {
    u8* const actorA = callPtr(0x0378df20u, self, 0u);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cdcu, 0x1028f8f8u);
        writeGuestU32(0x10485cd8u, 1u);
    }
    if (actorA != nullptr && vcallAt<s32>(actorA, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0 &&
        actorA != nullptr) {
        callVoid(0x0378a540u, actorA, 0u);
        if (readPtr(actorA + 0x4fcu) == nullptr) {
            u8* const statePtr = readPtr(actorA + 0x390u);
            if (readS32(statePtr + 0xacu) != 5) {
                writeU32(statePtr + 0xacu, 1u);
            }
        }
        if (readU8(self + 0x169u) != 0u && callS32(0x031bc2ccu, self) != 0) {
            callVoid(0x0379760cu, actorA, readU32(readPtr(self + 0xd0u) + 0x10u), 0u);
        }
    }

    writeU8(self + 0x169u, 0u);

    u8* const actorB = callPtr(0x0378df20u, self, 0u);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cdcu, 0x1028f8f8u);
        writeGuestU32(0x10485cd8u, 1u);
    }
    if (actorB != nullptr && vcallAt<s32>(actorB, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0 &&
        actorB != nullptr) {
        if (readU32(actorB + 0x1f4u) != 0u || readU32(actorB + 0x1f0u) != 0u) {
            botw::GuestLocal<std::array<u8, 0x04u>> flagBuf;
            writeU32(flagBuf.ptr()->data(), 5u);
            callVoid(0x03155ebcu, readPtr(readGuestPtr(0x1047c318u) + 0x130u), actorB,
                     flagBuf.ptr()->data());
        }
        callVoid(0x0379a8f8u, actorB, 0u);
        callVoid(0x0379a8f8u, actorB, 1u);
    }
}

void updatePadRumbleFadeState_03414690() {
    const u32 curState = readGuestU32(0x1046f564u);
    u8* const padMgr = readGuestPtr(0x1047bf14u);
    if (curState < 2u) {
        if (curState == 1u) {
            writeGuestU32(0x1046f564u, 2u);
        }
    } else if (curState == 2u) {
        if (callS32(0x036f5270u, padMgr, 0x1eu, 1u) != 1) {
            writeGuestU32(0x1046f564u, readGuestU32(0x1046f564u) + 1u);
        }
    } else if (curState != 7u) {
        if (curState == 8u) {
            if (callS32(0x036fb81cu, padMgr) == 0) {
                writeGuestU32(0x1046f564u, 7u);
            }
        } else {
            writeGuestU32(0x1046f564u, curState + 1u);
        }
    }

    u8* const lockMgr = readGuestPtr(0x1047aff0u);
    bool allowZero = true;
    if (lockMgr != nullptr && readU32(lockMgr + 0x1cu) != 0u) {
        allowZero = false;
    }

    u8* const padMgrNow = readGuestPtr(0x1047bf14u);
    if (padMgrNow != nullptr) {
        if (callS32(0x036fb81cu, padMgrNow) != 0) {
            writeGuestU32(0x1046f564u, 8u);
        }
        if (allowZero || callS32(0x03414668u) == 0) {
            vcallAt<void>(padMgrNow, 0x0cu, 0x24u, guestPtr(0x10549dd0u));
            if (allowZero) {
                u8* const worldMgr = readGuestPtr(0x1046f428u);
                u8* target = nullptr;
                if (readU32(worldMgr + 0xbcu) != 0u) {
                    target = readPtr(readPtr(worldMgr + 0xc4u));
                }
                vcallAt<void>(padMgrNow, 0x0cu, 0x2cu, readF32(target + 0x4700u));
            }
        }
    }
}

void computeActorSparkOffset_0310b834(u8* outMtx, u8* actor, s32 mode) {
    if (mode == 1) {
        callVoid(0x03c6fe5cu, actor + 0x1f8u, outMtx);
        return;
    }

    u8* const rng = readGuestPtr(0x1046c948u);
    const u32 r0 = callU32(0x030c499cu, rng);
    if (mode == 2) {
        callVoid(0x0205497cu, outMtx, 0u, r0, 0u);
    } else {
        const u32 r1 = callU32(0x030c499cu, rng);
        const u32 r2 = callU32(0x030c499cu, rng);
        callVoid(0x0205497cu, outMtx, r0, r1, r2);
    }

    u8* const modelComp = readPtr(actor + 0x390u);
    bool useBonePos = false;
    botw::GuestLocal<std::array<u8, 0x1cu>> buf;
    u8* const b = buf.ptr()->data();
    u8* const boneVecPtr = b + 0x00u;
    u8* const boneStr = b + 0x04u;
    u8* const fallbackPos = b + 0x0cu;

    if (modelComp != nullptr) {
        initSafeString(boneStr, 0x1027f734u);
        if (callS32(0x0315bdc4u, modelComp, boneVecPtr, boneStr) != 0) {
            u8* const sub = vcallAt<u8*>(actor, 0xe8u, 0x434u);
            if (vcallAt<s32>(sub, 0x04u, 0x34u) != 0) {
                useBonePos = true;
            }
        }
    }

    if (useBonePos) {
        u8* const boneVec = readPtr(boneVecPtr);
        writeU32(outMtx + 0x0cu, readU32(boneVec + 0x00u));
        writeU32(outMtx + 0x1cu, readU32(boneVec + 0x04u));
        writeU32(outMtx + 0x2cu, readU32(boneVec + 0x08u));
        return;
    }

    callVoid(0x037988c4u, actor, fallbackPos);
    writeU32(outMtx + 0x2cu, readU32(fallbackPos + 0x08u));
    writeU32(outMtx + 0x1cu, readU32(fallbackPos + 0x04u));
    writeU32(outMtx + 0x0cu, readU32(fallbackPos + 0x00u));
}

u32 openUiMessageDialog_03599928(u8* a0, u32 a1) {
    u8* const dlg = callPtr(0x035994c0u, a0, a1);
    if (dlg != nullptr && callS32(0x037e72a8u, dlg + 0x34u) == 0) {
        if (callS32(0x037e7300u, dlg + 0x34u) == 0 || callS32(0x037e6bb0u, dlg + 0x34u, 0u) == 0) {
            return 0u;
        }
        u8* handler = callPtr(0x037e61a8u, dlg + 0x34u);
        applyStaticActorRttiCheck(handler, 0x10486c60u, 0x10495410u, 0x102e80d0u, 0x00u, 0x0cu);
        if (callS32(0x037e6128u, dlg + 0x34u) != 0 && handler != nullptr) {
            botw::GuestLocal<std::array<u8, 0x4cu>> fmtBuf;
            u8* const str = fmtBuf.ptr()->data();
            initFixedSafeString(str, 0x40u, kBufferedSafeStringVtblAddr, 0x102e8120u);
            vcallAt<void>(dlg, 0x04u, 0x1cu);
            callVoid(0x030b0e10u, str, guestPtr(0x102e81f4u), readPtr(dlg));
            callVoid(0x03592204u, handler, str);
        }
    }
    return 1u;
}

u32 drawDebugTextWide_036c9440(u8* a0, u8* a1, u8* a2, const u8* targetPair, u8* a4, u32 a5,
                               u8* a6) {
    (void)a5;
    u8* const mgr = readGuestPtr(0x1047bf14u);
    u8* target = (((readU32(readPtr(mgr + 0x940u) + 0x0cu) >> 0x1au) & 1u) == 0u)
                     ? readPtr(targetPair + 0x00u)
                     : readPtr(targetPair + 0x04u);

    if (readGuestU32(0x10495d60u) == 0u) {
        writeGuestU32(0x10495d60u, 1u);
        writeGuestU32(0x10495d5cu, 0x10305a94u);
    }
    if (target != nullptr && vcallAt<s32>(target, 0x20u, 0x0cu, guestPtr(0x10495d5cu)) != 0 &&
        target != nullptr) {
        return callU32(0x036d2710u, a0, a1, a2, target, a4, a6, guestPtr(0x10305d0cu), 0x0cu);
    }

    if (readGuestU32(0x10495d68u) == 0u) {
        writeGuestU32(0x10495d68u, 1u);
        writeGuestU32(0x10495d64u, 0x10305cbcu);
    }
    if (target == nullptr || vcallAt<s32>(target, 0x20u, 0x0cu, guestPtr(0x10495d64u)) == 0 ||
        target == nullptr) {
        return callU32(0x036d2b50u, a0, a1, a2, target, a4, a6, guestPtr(0x10305d0cu), 0x0cu);
    }
    return callU32(0x036d2930u, a0, a1, a2, target, a4, a6, guestPtr(0x10305d0cu), 0x0cu);
}

u32 drawDebugTextNarrow_036c9628(u8* a0, u8* a1, u8* a2, const u8* targetPair, u8* a4, u32 a5,
                                 u8* a6) {
    (void)a5;
    u8* const mgr = readGuestPtr(0x1047bf14u);
    u8* target = (((readU32(readPtr(mgr + 0x940u) + 0x0cu) >> 0x1au) & 1u) == 0u)
                     ? readPtr(targetPair + 0x00u)
                     : readPtr(targetPair + 0x04u);

    if (readGuestU32(0x10495d60u) == 0u) {
        writeGuestU32(0x10495d60u, 1u);
        writeGuestU32(0x10495d5cu, 0x10305a94u);
    }
    if (target != nullptr && vcallAt<s32>(target, 0x20u, 0x0cu, guestPtr(0x10495d5cu)) != 0 &&
        target != nullptr) {
        return callU32(0x036d2710u, a0, a1, a2, target, a4, a6, guestPtr(0x10305cfcu), 4u);
    }

    if (readGuestU32(0x10495d68u) == 0u) {
        writeGuestU32(0x10495d68u, 1u);
        writeGuestU32(0x10495d64u, 0x10305cbcu);
    }
    if (target == nullptr || vcallAt<s32>(target, 0x20u, 0x0cu, guestPtr(0x10495d64u)) == 0 ||
        target == nullptr) {
        return callU32(0x036d2b50u, a0, a1, a2, target, a4, a6, guestPtr(0x10305cfcu), 4u);
    }
    return callU32(0x036d2930u, a0, a1, a2, target, a4, a6, guestPtr(0x10305cfcu), 4u);
}

void updateUiScreenTextAndTimer_038ffe48(u8* self) {
    u8* const handle = self + 0x9cu;
    if (callS32(0x037e5f50u, handle) != 0 && callS32(0x037e7300u, handle) != 0 &&
        callS32(0x037e6bb0u, handle, 0u) != 0) {
        u8* target = callPtr(0x037e61a8u, handle);
        applyStaticActorRttiCheck(target, 0x10486c60u, 0x10495410u, 0x10336db4u, 0x00u, 0x0cu);
        if (callS32(0x037e6128u, handle) != 0 && target != nullptr) {
            botw::GuestLocal<std::array<u8, 0x4cu>> fmtBuf;
            u8* const str = fmtBuf.ptr()->data();
            writePtr(str + 0x00u, str + 0x0cu);
            writeU32(str + 0x04u, kSafeStringVtblAddr);
            writeU32(str + 0x08u, 0x40u);
            writeU32(str + 0x04u, kBufferedSafeStringVtblAddr);
            callVoid(0x030b0fbcu, str);
            const u8 nullCh = readGuestU8(kNullCharAddr);
            writeU8(str + 0x0cu, nullCh);
            writeU32(str + 0x04u, 0x10336d6cu);
            vcallAt<void>(self + 0x04u, 0x04u, 0x1cu);
            callVoid(0x030b0e10u, str, guestPtr(0x10336e44u), readPtr(self + 0x04u));
            callVoid(0x03592204u, target, str);
            if (readU8(readPtr(self + 0x50u)) != nullCh) {
                writeU32(self + 0x00u, 1u);
            }
        }
    }
    callVoid(0x0379241cu, self + 0xccu, readGuestF32(0x10336e40u));
}

void updateQuestStepState_031a8020(u8* self) {
    u8* const step = callPtr(0x031a78b0u, self);
    if (step == nullptr) {
        callVoid(0x031a7be8u, self);
        return;
    }

    botw::GuestLocal<std::array<u8, 0x04u>> flagBuf;
    u8* const flagPtr = flagBuf.ptr()->data();

    writeU32(self + 0x10cu, readU32(step + 0x08u));
    writeU32(self + 0x118u, readU32(step + 0x20u));
    writeU32(self + 0x11cu, readU32(step + 0x24u));
    writeU32(self + 0x120u, readU32(step + 0x28u));
    writeU32(self + 0x124u, readU32(step + 0x2cu));
    writeU32(self + 0x128u, readU32(step + 0x0cu));
    writeU32(self + 0x12cu, readU32(step + 0x10u));
    writeU32(self + 0x180u, readU32(step + 0x1cu));
    writeU32(self + 0x17cu, readU32(step + 0x18u));
    writeU8(flagPtr, static_cast<u8>((readU32(step + 0x04u) >> 1u) & 1u));

    if (readS32(step + 0x1cu) != 0) {
        u8* const pair = callPtr(0x031a8bfcu, step);
        writeU32(self + 0x110u, readU32(pair + 0x00u));
        writeU32(self + 0x114u, readU32(pair + 0x04u));
    }

    u32 modeFlags = readU32(self + 0x164u);
    if ((modeFlags & 1u) != 0u) {
        callVoid(0x031a8c2cu, step, self + 0x10cu);
        modeFlags = readU32(self + 0x164u);
    }
    if (((modeFlags >> 1u) & 1u) != 0u) {
        callVoid(0x031a8ca4u, step, self + 0x10cu, flagPtr, self + 0x110u, self + 0x180u,
                 self + 0x17cu);
    }

    if (readU8(flagPtr) == 0u) {
        writeU32(self + 0x0cu, readU32(self + 0x0cu) & 0xfffffffeu);
    } else {
        writeU32(self + 0x0cu, readU32(self + 0x0cu) | 1u);
    }
    vcallAt<void>(self, 0x130u, 0x54u);

    if (readS32(self + 0x180u) == 2) {
        callVoid(0x031a8294u, readGuestPtr(0x1046c928u));
    }
}

u8* findActiveControllerInterface_0351a430() {
    u8* const info = callPtr(0x03519688u);
    botw::GuestLocal<std::array<u8, 0x08u>> idBuf;
    u8* const idSlot = idBuf.ptr()->data();

    if (info != nullptr && readU32(info + 0x68u) <= 3u) {
        const u32 mapped = static_cast<u32>(readGuestU8(0x102d5870u + readU32(info + 0x68u)));
        writeU32(idSlot + 0x00u, mapped);
        if (mapped != 0x29u) {
            u8* const obj = callPtr(0x035194e0u, idSlot + 0x00u);
            if (readGuestU32(0x1049406cu) == 0u) {
                writeGuestU32(0x10494204u, 0x102d5718u);
                writeGuestU32(0x1049406cu, 1u);
            }
            if (obj != nullptr && vcallAt<s32>(obj, 0x00u, 0x14u, guestPtr(0x10494204u)) != 0) {
                return obj;
            }
            return nullptr;
        }
    }

    if (callS32(0x03519980u) != 0) {
        writeU32(idSlot + 0x04u, 0x22u);
        u8* const obj = callPtr(0x035194e0u, idSlot + 0x04u);
        if (readGuestU32(0x1049406cu) == 0u) {
            writeGuestU32(0x10494204u, 0x102d5718u);
            writeGuestU32(0x1049406cu, 1u);
        }
        if (obj != nullptr && vcallAt<s32>(obj, 0x00u, 0x14u, guestPtr(0x10494204u)) != 0) {
            return obj;
        }
    }
    return nullptr;
}

void cleanupActorAttachmentBuffers_038ad63c(u8* self) {
    if ((readU16(self + 0xc4u) & 1u) == 0u) {
        return;
    }

    callVoid(0x03a4d6dcu, readPtr(self + 0xc8u));
    const u16 flags = readU16(self + 0xc4u);
    u8* obj = readPtr(self + 0xc8u);
    if (((flags >> 5u) & 1u) == 0u) {
        writeU16(self + 0xc4u, static_cast<u16>(flags & 0xfefeu));
    } else {
        writeU16(self + 0xc4u, static_cast<u16>((flags & 0xfeffu) | 5u));
    }

    if (readPtr(obj + 0x22cu) != nullptr) {
        u8* const alloc = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u), readPtr(obj + 0x22cu));
        vcallAt<void>(alloc, 0x0cu, 0x3cu, readPtr(obj + 0x22cu));
        writeU32(obj + 0x22cu, 0u);
        writeU32(obj + 0x228u, 0u);
        obj = readPtr(self + 0xc8u);
    }

    if (readPtr(obj + 0x234u) != nullptr) {
        u8* const alloc = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u), readPtr(obj + 0x234u));
        vcallAt<void>(alloc, 0x0cu, 0x3cu, readPtr(obj + 0x234u));
        writeU32(obj + 0x234u, 0u);
        writeU32(obj + 0x230u, 0u);
        obj = readPtr(self + 0xc8u);
    }

    callVoid(0x03abdcd4u, obj + 0x238u);
    obj = readPtr(self + 0xc8u);
    if (obj != nullptr) {
        u8* const sub = obj + 0x238u;
        if (sub != nullptr) {
            writeU32(obj + 0x244u, 0x10330ba0u);
            writeU32(obj + 0x248u, 0x10330bb0u);
            callVoid(0x03abdcd4u, sub);
            callVoid(0x030a5ab4u, sub, 0u);
        }
        callVoid(0x0308e6d0u, obj);
    }
    writeU32(self + 0xc8u, 0u);
}

void updateWorldLightProbe_03100fe4(u8* self) {
    u8* const actor = callPtr(0x0378de50u, self + 0x30cu, 0u, 0u);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cdcu, 0x1027ed40u);
        writeGuestU32(0x10485cd8u, 1u);
    }

    if (actor != nullptr && vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0 &&
        actor != nullptr) {
        if (readU32(readGuestPtr(0x1047ec78u) + 0x36cu) != 0u) {
            u8* target = callPtr(0x0378de50u, self + 0x30cu, 0u, 0u);
            if (readGuestU32(0x10485cd8u) == 0u) {
                writeGuestU32(0x10485cdcu, 0x1027ed40u);
                writeGuestU32(0x10485cd8u, 1u);
            }
            if (target == nullptr ||
                vcallAt<s32>(target, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
                callVoid(0x03100ea4u, self, nullptr, 0u);
            } else {
                callVoid(0x03100ea4u, self, target, 0u);
            }
        } else {
            callVoid(0x0378da14u, self + 0x30cu);
        }
    }

    const s32 mode = readS32(self + 0x350u);
    if (mode == 1) {
        writeU32(self + 0x350u, 0u);
    } else if (mode == 2) {
        callVoid(0x0341ea70u, 0u, guestPtr(0x10549fecu), 0u, guestPtr(0x10549dd0u), 0u);
        writeU32(self + 0x350u, 0u);
    }

    callVoid(0x03122b04u, readPtr(self + 0x250u));
}

void bindModelBoneSearch_03863ed0(u8* self, u8* val_1, const u8* modelWrap, u8* boneStr, u32 val_4,
                                  const u8* matList) {
    u8* const model = readPtr(modelWrap + 0xa4u);
    if (model == nullptr) {
        writeU16(self + 0x0cu, 0xffffu);
        writeU16(self + 0x0eu, 0xffffu);
        return;
    }

    u8* matEntry = nullptr;
    if (matList != nullptr) {
        const u32 slotIdx = vcallAt<u32>(self, 0x00u, 0x34u);
        matEntry = readPtr(getIndexedSlot(matList + 0x240u, slotIdx));
        u8* castEntry = matEntry;
        applyStaticActorRttiCheck(castEntry, 0x10489e8cu, 0x10496664u, 0x10328798u, 0x54u, 0x0cu);
        if (castEntry != nullptr) {
            boneStr = castEntry + 0x80u;
        }
    }

    const u32 handleVal = callU32(0x03989c10u, model, boneStr);
    writeU32(self + 0x0cu, handleVal);
    if (readS16(self + 0x0cu) != -1 && readS16(self + 0x0eu) != -1 && readS32(model + 0x28u) > 0) {
        callVoid(0x03863a14u, self, model, matEntry);
        u8* const owner = callPtr(0x03798754u, val_1);
        if (owner != nullptr) {
            callVoid(0x0385fe1cu, owner + 0x114u, self + 0x10u, self + 0x0cu, modelWrap, val_1,
                     val_4);
        }
    }
}

void assignActorChildSlot_03156f50(u8* self, u32 unusedArg1, u32 slotIdx, u8* paramArg) {
    (void)unusedArg1;
    if (static_cast<s32>(slotIdx) >= readS32(self + 0x20u)) {
        return;
    }

    u8* child = vcallAt<u8*>(self, 0x0cu, 0xf4u);
    if (readGuestU32(0x10485ed4u) == 0u) {
        writeGuestU32(0x10485ed4u, 1u);
        writeGuestU32(0x10486d3cu, 0x102873dcu);
    }
    if (child != nullptr && vcallAt<s32>(child, 0x0cu, 0x0cu, guestPtr(0x10486d3cu)) != 0 &&
        child != nullptr) {
        const u32 factory = callU32(0x03792364u, readGuestPtr(0x1047c250u));
        u8* const instance = callPtr(0x03795274u, child, factory);
        if (instance != nullptr) {
            callVoid(0x03156ec4u, self, getIndexedSlot(self + 0x20u, slotIdx));
            writePtr(getIndexedSlot(self + 0x20u, slotIdx), instance);

            botw::GuestLocal<std::array<u8, 0x08u>> strBuf;
            u8* const strBox = strBuf.ptr()->data();
            u8* const targetPtr = readPtr(getIndexedSlot(self + 0x20u, slotIdx));
            writeU32(strBox + 0x00u, callU32(0x030ea5e4u, self));
            writeU32(strBox + 0x04u, kSafeStringVtblAddr);
            callVoid(0x030ea83cu, targetPtr, paramArg, strBox);
        }
    }
}

void bindModelParamSearch_03862ddc(u8* self, u8* unusedArg1, const u8* modelWrap, u8* paramStr,
                                   u32 unusedArg4, const u8* matList) {
    (void)unusedArg1;
    (void)unusedArg4;
    u8* const model = readPtr(modelWrap + 0xa4u);
    if (model == nullptr) {
        writeU16(self + 0x0cu, 0xffffu);
        writeU16(self + 0x0eu, 0xffffu);
        return;
    }

    u8* matEntry = nullptr;
    if (matList != nullptr) {
        const u32 slotIdx = vcallAt<u32>(self, 0x00u, 0x34u);
        matEntry = readPtr(getIndexedSlot(matList + 0x240u, slotIdx));
        // Only the name comes from the checked cast; the call at the end gets the entry as it is.
        u8* checkedEntry = matEntry;
        applyStaticActorRttiCheck(checkedEntry, 0x10489e88u, 0x10496660u, 0x10328568u, 0x54u,
                                  0x0cu);
        paramStr = checkedEntry != nullptr ? checkedEntry + 0x80u : guestPtr(0x80u);
    }

    const u32 handleVal = callU32(0x0398a7bcu, model, readU32(self + 0x10u), paramStr);
    writeU32(self + 0x0cu, handleVal);
    if (readS16(self + 0x0cu) != -1 && readS16(self + 0x0eu) != -1 && readS32(model + 0x30u) > 0) {
        callVoid(0x0386288cu, self, model, matEntry);
    }
}

} // namespace ksys

BOTW_EXPORT(0x033e3090, &ksys::constructColorParamHolder_033e3090);
BOTW_EXPORT(0x034662d8, &ksys::constructPhysicsSceneMgr_034662d8);
BOTW_EXPORT(0x03574248, &ksys::updatePauseMenuVisibility_03574248);
BOTW_EXPORT(0x03319604, &ksys::releaseLinkedHorseActors_03319604);
BOTW_EXPORT(0x034e2b88, &ksys::updateWorldTimePhase_034e2b88);
BOTW_EXPORT(0x033d9788, &ksys::setupClothEventCallbacks_033d9788);
BOTW_EXPORT(0x0358bce8, &ksys::initWorldScreenEffect_0358bce8);
BOTW_EXPORT(0x03662ebc, &ksys::destroyAudioEmitterMgr_03662ebc);
BOTW_EXPORT(0x039796c0, &ksys::updateRadarTerrainBounds_039796c0);
BOTW_EXPORT(0x03126af4, &ksys::addNamedCounterEntry_03126af4);
BOTW_EXPORT(0x032d63d0, &ksys::calcRideHorseForEventAction_032d63d0);
BOTW_EXPORT(0x035ee5f0, &ksys::updatePadHoldState_035ee5f0);
BOTW_EXPORT(0x038df940, &ksys::attachTargetLookAt_038df940);
BOTW_EXPORT(0x03369efc, &ksys::getTargetActorIdOrSlot_03369efc);
BOTW_EXPORT(0x03591ff4, &ksys::dispatchUiPadEvent_03591ff4);
BOTW_EXPORT(0x031c0bf4, &ksys::wakeLinkedActors_031c0bf4);
BOTW_EXPORT(0x03414690, &ksys::updatePadRumbleFadeState_03414690);
BOTW_EXPORT(0x0310b834, &ksys::computeActorSparkOffset_0310b834);
BOTW_EXPORT(0x03599928, &ksys::openUiMessageDialog_03599928);
BOTW_EXPORT(0x036c9440, &ksys::drawDebugTextWide_036c9440);
BOTW_EXPORT(0x036c9628, &ksys::drawDebugTextNarrow_036c9628);
BOTW_EXPORT(0x038ffe48, &ksys::updateUiScreenTextAndTimer_038ffe48);
BOTW_EXPORT(0x031a8020, &ksys::updateQuestStepState_031a8020);
BOTW_EXPORT(0x0351a430, &ksys::findActiveControllerInterface_0351a430);
BOTW_EXPORT(0x038ad63c, &ksys::cleanupActorAttachmentBuffers_038ad63c);
BOTW_EXPORT(0x03100fe4, &ksys::updateWorldLightProbe_03100fe4);
BOTW_EXPORT(0x03863ed0, &ksys::bindModelBoneSearch_03863ed0);
BOTW_EXPORT(0x03156f50, &ksys::assignActorChildSlot_03156f50);
BOTW_EXPORT(0x03862ddc, &ksys::bindModelParamSearch_03862ddc);
