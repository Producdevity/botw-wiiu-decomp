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

[[maybe_unused]] constexpr u32 kGX2DrawIndexedEx2Addr = 0x040045f0u;
[[maybe_unused]] constexpr u32 kOSGetThreadSpecificAddr = 0x040050c0u;
[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;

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

[[maybe_unused]] inline u8 readU8(const u8* ptr) { return *ptr; }

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
    return *reinterpret_cast<const botw::gptr<u8>*>(ptr);
}

[[maybe_unused]] inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
    *reinterpret_cast<botw::be<u16>*>(ptr) = val;
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) {
    *reinterpret_cast<botw::be<s32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) {
    *reinterpret_cast<botw::be<f32>*>(ptr) = val;
}

[[maybe_unused]] inline void writePtr(u8* ptr, const u8* val) {
    *reinterpret_cast<botw::gptr<const u8>*>(ptr) = val;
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

[[maybe_unused]] inline void notifyCameraThreadFlag(u8* self) {
    if (callU32(0x031a3fbcu, readPtr(self + 0x4cu), self) != 0u) {
        u8* mgr = readGuestPtr(0x1046d224u);
        if ((readU8(mgr + 0x64u) & 1u) != 0u) {
            callVoid(kOSGetThreadSpecificAddr, readGuestU32(readGuestU32(0x1046c920u) + 0x60u));
            u8* mgrAfter = readGuestPtr(0x1046d224u);
            if (self != mgrAfter) {
                writeU8(mgrAfter + 0x65u, 100u);
            }
        }
    }
}

[[maybe_unused]] inline void setCameraFlagBit(u8* self, u32 enabled, u8 mask) {
    notifyCameraThreadFlag(self);
    const u8 cur = readU8(self + 0x86u);
    writeU8(self + 0x86u, enabled == 0u ? static_cast<u8>(cur & static_cast<u8>(~mask))
                                        : static_cast<u8>(cur | mask));
}

[[maybe_unused]] inline u32 querySceneDataCommon(u8* outA, u8* outB, u8* sceneCtx, u8* outC,
                                                 u32 checkFlag, u32 calleeAddr) {
    if (readU32(sceneCtx + 0x04u) == 0u ||
        (readGuestU32(readGuestU32(0x1047bf14u) + 0x944u) & 6u) != 6u) {
        return 0u;
    }
    if (checkFlag != 0u) {
        if (((readU32(readPtr(readPtr(sceneCtx + 0xbcu)) + 0x29e0u) >> 5u) & 1u) == 0u) {
            checkFlag = 0u;
        }
    }
    u8* target = callPtr(0x036b6804u, sceneCtx);
    return callU32(calleeAddr, static_cast<f64>(readGuestF32(0x1030461cu)),
                   static_cast<f64>(readGuestF32(readGuestU32(0x1047bf14u) + 0x310u)), outA, outB,
                   target + 0x18u, target, outC, checkFlag);
}

[[maybe_unused]] inline u8* createGsysObjCommon(u8* mgr, u8* key, u8* extra, u32 allocSize,
                                                u32 ctorAddr) {
    botw::GuestLocal<std::array<u8, 24>> scratch{};
    writeU8(scratch.ptr()->data(), 0u);
    u8* mem = callPtr(0x03998180u, mgr, key, scratch.ptr()->data(), allocSize, extra);
    if (mem != nullptr) {
        u8* obj = callPtr(ctorAddr, mem);
        if (callU32(0x03998278u, mgr, obj, key, scratch.ptr()->data(), extra) != 0u) {
            return obj;
        }
    }
    return nullptr;
}

[[maybe_unused]] inline void drawMeshPassCommon(u8* self, u8* drawCtx, const u8* meshNode,
                                                u32 preDrawAddr) {
    if (((readU32(self + 0x4cu) >> 15u) & 1u) == 0u) {
        u8* nodeInfo = readPtr(meshNode + 0xbcu);
        if (nodeInfo != nullptr && ((readU8(nodeInfo) >> 3u) & 1u) != 0u) {
            callVoid(preDrawAddr, self, drawCtx, 1u);
            callVoid(0x03a84740u, self + 0xca4u, drawCtx);
            callVoid(0x03a549c4u, static_cast<f64>(readGuestF32(0x102bd3d4u)),
                     readGuestPtr(0x1047e660u), drawCtx);
            const u32 indexCount = readU32(self + 0xc98u);
            if (indexCount != 0u) {
                callVoid(kGX2DrawIndexedEx2Addr, readU32(self + 0xc88u), indexCount,
                         readU32(self + 0xc84u), readU32(self + 0xc8cu) + readU32(self + 0xc90u),
                         0u, 1u, 0u);
            }
        }
    }
}

[[maybe_unused]] inline u8* popPoolItemCommon(u8* self) {
    callVoid(0x030bb668u, self);
    const s32 count = readS32(self + 0x44u);
    if (count < 1) {
        callVoid(0x030bb69cu, self);
        return nullptr;
    }
    const s32 nextCount = count - 1;
    writeS32(self + 0x44u, nextCount);
    u8* item = readPtr(readPtr(self + 0x4cu) + static_cast<u32>(nextCount) * 4u);
    if (item != nullptr && readS32(self + 0x50u) < readS32(self + 0x54u)) {
        const s32 activeIdx = readS32(self + 0x50u);
        writePtr(readPtr(self + 0x58u) + static_cast<u32>(activeIdx) * 4u, item);
        writeS32(self + 0x50u, activeIdx + 1);
    }
    callVoid(0x030bb69cu, self);
    return item;
}

[[maybe_unused]] inline void setMaterialColorCommon(u8* handle, const u8* color, u32 labelAddr) {
    callVoid(0x0383e968u, readGuestPtr(readGuestU32(0x1046dd70u) + 0x14u), guestPtr(labelAddr), 2u,
             handle);
    callVoid(0x0383f3d8u, handle, color);
    u8* primary = readPtr(handle + 0x00u);
    if (primary != nullptr && readU32(primary + 0x0cu) == readU32(handle + 0x04u)) {
        if (readU32(primary + 0x0cu) != readU32(handle + 0x04u)) {
            return;
        }
        u8* sub = readPtr(primary + 0x144u);
        if (sub != nullptr) {
            writeU32(sub + 0x14u, readU32(sub + 0x14u) | 6u);
        }
    }
}

} // namespace

namespace ksys {

void syncGdtFlagOffset_03319868(u8* self, u32 offset, u32 useMember) {
    s32 flagIndex = 5;
    if (useMember != 0u) {
        flagIndex = readS32(self + 0x88u);
        if (flagIndex < 0) {
            return;
        }
    }
    botw::GuestLocal<std::array<u8, 20>> buf{};
    u8* raw = buf.ptr()->data();
    writeU32(raw + 0x00u, 0u);
    writeU32(raw + 0x04u, 0x102ae8e8u);
    writeU32(raw + 0x08u, kSafeStringVtblAddr);

    u8* gdtMgr = readGuestPtr(0x1046d5b0u);
    const u32 ok = callU32(0x0320fe64u, readPtr(readPtr(gdtMgr + 0x710u)), raw, raw + 0x04u,
                           static_cast<u32>(flagIndex), readU8(gdtMgr + 0x714u), 1u);
    if (ok != 0u) {
        writeU32(raw + 0x0cu, 0x102ae8e8u);
        writeU32(raw + 0x10u, kSafeStringVtblAddr);
        callVoid(0x03204564u, gdtMgr, readU32(raw) + offset, raw + 0x0cu,
                 static_cast<u32>(flagIndex));
    }
}

u32 querySceneDataA_036965bc(u8* outA, u8* outB, u8* sceneCtx, u8* outC, u32 checkFlag) {
    return querySceneDataCommon(outA, outB, sceneCtx, outC, checkFlag, 0x03695ed4u);
}

u32 querySceneDataB_03696d44(u8* outA, u8* outB, u8* sceneCtx, u8* outC, u32 checkFlag) {
    return querySceneDataCommon(outA, outB, sceneCtx, outC, checkFlag, 0x03696680u);
}

u8* createGsysObjA_036bafa8(u8* mgr, u8* key, u8* extra) {
    return createGsysObjCommon(mgr, key, extra, 0x128u, 0x0399e5d8u);
}

void applyColorToNodes_0383f3d8(u8* handle, const u8* color) {
    const u32 alphaDefault = readGuestU32(0x1032579cu);
    u8* primary = readPtr(handle + 0x00u);
    if (primary != nullptr && readU32(primary + 0x0cu) == readU32(handle + 0x04u)) {
        writeU32(primary + 0x64u, readU32(color + 0x00u));
        writeU32(primary + 0x68u, readU32(color + 0x04u));
        writeU32(primary + 0x6cu, readU32(color + 0x08u));
        writeU32(primary + 0x70u, alphaDefault);
        writeU32(primary + 0x74u, alphaDefault);
        writeU32(primary + 0x138u, readU32(primary + 0x138u) | 4u);
        writeU32(primary + 0x78u, alphaDefault);
    }
    u8* secondary = readPtr(handle + 0x08u);
    if (secondary != nullptr && readU32(secondary + 0x0cu) == readU32(handle + 0x0cu)) {
        writeU32(secondary + 0x7cu, readU32(color + 0x00u));
        writeU32(secondary + 0x80u, readU32(color + 0x04u));
        writeU16(secondary + 0x54u, static_cast<u16>(readU16(secondary + 0x54u) | 0x100u));
        writeU32(secondary + 0x84u, readU32(color + 0x08u));
        writeU16(secondary + 0x56u, static_cast<u16>(readU16(secondary + 0x56u) | 0x100u));
    }
}

void resetCameraTarget_03197c64(u8* self) {
    notifyCameraThreadFlag(self);
    const u32 defaultFov = readGuestU32(0x1028c564u);
    u8* cfg = readPtr(self + 0x14u);
    if (((readU32(cfg + 0x19cu) >> 4u) & 1u) != 0u) {
        writeU32(self + 0x08u, readU32(self + 0x08u) | 4u);
        writeU8(self + 0x89u, 4u);
        const u32 paramVal = readU32(readPtr(self + 0x14u) + 0x20cu);
        writeU32(self + 0x14cu, defaultFov);
        writeU32(self + 0x13cu, paramVal);
        writeU32(self + 0x140u, paramVal);
        writeU32(self + 0x144u, paramVal);
    }
}

void setCameraFlagBit3_031980b0(u8* self, u32 enabled) { setCameraFlagBit(self, enabled, 0x08u); }

void setCameraFlagBit4_03198170(u8* self, u32 enabled) { setCameraFlagBit(self, enabled, 0x10u); }

void setCameraFlagBit5_03198230(u8* self, u32 enabled) { setCameraFlagBit(self, enabled, 0x20u); }

void setCameraFlagBit6_031982f0(u8* self, u32 enabled) { setCameraFlagBit(self, enabled, 0x40u); }

u32 addOrderEntry_031d15d8(u8* self, const u8* target, const u8* name) {
    if (callU32(0x031d0ca8u, self, 5u, name, 0u) == 0u) {
        u8* entry = callPtr(0x031d0e20u, self, 5u, 0u, name);
        if (entry != nullptr) {
            u8* data = readPtr(entry + 0x08u);
            if (data != nullptr && callU32(0x0378dce8u, data, target, 0u) != 0u) {
                writeS32(self + 0x0cu, readS32(self + 0x0cu) + 1);
                return 1u;
            }
        }
    }
    return 0u;
}

void updateDemoSkipState_031de968(u8* self) {
    writeU32(self + 0x500u, readGuestU32(0x102931e4u));
    callVoid(0x03c650b8u, readPtr(self + 0x4fcu));
    u32 flags = readU32(self + 0x27cu);
    u32 prev = readU32(self + 0x278u);
    bool allowSkip = false;
    if ((flags & 0x20000u) == 0u) {
        const u32 forbid = callU32(0x031b8050u, readPtr(self + 0xe4u) + 0x0cu);
        prev = readU32(self + 0x278u);
        flags = readU32(self + 0x27cu);
        if (forbid == 0u) {
            allowSkip = true;
        }
    }
    if (allowSkip) {
        writeU32(self + 0x278u, prev);
        writeU32(self + 0x27cu, (flags & 0xffffdfffu) | 0x400u);
        return;
    }
    writeU32(self + 0x27cu, flags & 0xffffdbffu);
    writeU32(self + 0x278u, prev);
}

void notifyEventEnd_031eb9b0(u8* self, u8* emitter) {
    if (callU32(0x037e5f50u, emitter) != 0u) {
        return;
    }
    if (readPtr(self + 0xf4u) != nullptr && ((readU32(self + 0x10cu) >> 6u) & 1u) != 0u &&
        readPtr(self + 0xc8u) != nullptr) {
        botw::GuestLocal<std::array<u8, 32>> stackBuf{};
        u8* raw = stackBuf.ptr()->data();
        u8* eventArg = raw + 0x08u;
        callVoid(0x037e5e60u, eventArg);
        writeU32(raw + 0x00u, 0x10294654u);
        writeU32(raw + 0x04u, kSafeStringVtblAddr);
        callVoid(0x030b0cb8u, eventArg + 0x08u, raw);
        writePtr(eventArg + 0x14u, self + 0xc0u);
        callVoid(0x037e6210u, emitter, guestPtr(0x10549fecu), eventArg, 0u);
        callVoid(0x037e5be8u, eventArg, 0u);
    }
}

void updateActorState_03283d28(u8* self) {
    if (readU8(self + 0x568u) == 4u) {
        writeU8(self + 0x569u, 0u);
        return;
    }
    botw::GuestLocal<std::array<u8, 12>> ctx{};
    u8* raw = ctx.ptr()->data();
    callVoid(0x0339ba68u, raw, self);
    if (readU32(raw + 0x04u) == 0u) {
        u8 state = 3u;
        if (callS32(0x0339f6b8u, self) != -1) {
            state = 2u;
        }
        writeU8(self + 0x569u, state);
        callVoid(0x031f9d70u, raw, 2u);
    } else {
        writeU8(self + 0x569u, 1u);
        callVoid(0x031f9d70u, raw, 2u);
    }
}

s32 checkControllerInput_032f9420(u8* self) {
    if (((readU16(self + 0x36u) >> 1u) & 1u) == 0u) {
        botw::GuestLocal<std::array<u8, 16>> pairs{};
        u8* raw = pairs.ptr()->data();
        writeU32(raw + 0x00u, readGuestU32(0x102ac96cu));
        writeU32(raw + 0x04u, readGuestU32(0x102ac970u));
        if (callU32(0x03712d8cu, readPtr(self + 0x00u), 0u, 0u, raw) == 0u) {
            writeU32(raw + 0x08u, readGuestU32(0x102ac96cu));
            writeU32(raw + 0x0cu, readGuestU32(0x102ac970u));
            const s32 keyCode = static_cast<s8>(readU8(self + 0x22u));
            if (callU32(0x03712d8cu, readPtr(self + 0x00u), 0u, static_cast<u32>(keyCode),
                        raw + 0x08u) != 0u) {
                return static_cast<s8>(readU8(self + 0x22u));
            }
        }
    }
    return 0;
}

void setBoneTargets_0339c020(u8* self, u8* target) {
    if (self == nullptr) {
        return;
    }
    u8* boneMgr = readPtr(self + 0x3d0u);
    if (boneMgr == nullptr) {
        return;
    }
    botw::GuestLocal<std::array<u8, 8>> keyStr{};
    u8* raw = keyStr.ptr()->data();
    writeU32(raw + 0x00u, 0x102b9980u);
    writeU32(raw + 0x04u, kSafeStringVtblAddr);
    u8* entryA = callPtr(0x03171cd8u, boneMgr, raw);

    writeU32(raw + 0x00u, 0x102b9988u);
    writeU32(raw + 0x04u, kSafeStringVtblAddr);
    u8* entryB = callPtr(0x03171cd8u, readPtr(self + 0x3d0u), raw);

    if (entryA != nullptr) {
        callVoid(0x031707e4u, entryA, target);
        if (entryB != nullptr) {
            callVoid(0x031707e4u, entryB, target);
        }
    }
}

u16 lookupMaskShort_033d0764(const u8* self, u32 bitIndex) {
    if ((readU16(self + 0x04u) & 1u) == 0u) {
        const u8* maskObj = readPtr(self + 0x30u);
        const u32 hi = readU32(maskObj + 0x08u);
        const u32 lo = readU32(maskObj + 0x0cu);
        const u64 mask = (static_cast<u64>(hi) << 32u) | static_cast<u64>(lo);
        const u64 bit = 1ULL << (bitIndex & 0x3fu);
        if ((mask & bit) != 0ULL) {
            const u32 idx = callU32(0x030ac390u, hi, lo) - 1u;
            const u8* slot = self + 0x5cu;
            if (idx < 0x14u) {
                slot += idx * 2u;
            }
            return readU16(slot);
        }
    }
    return 0u;
}

void drawMeshPassA_033dca68(u8* self, u8* drawCtx, const u8* meshNode) {
    drawMeshPassCommon(self, drawCtx, meshNode, 0x033dc864u);
}

void drawMeshPassB_033dcd2c(u8* self, u8* drawCtx, const u8* meshNode) {
    drawMeshPassCommon(self, drawCtx, meshNode, 0x033dcb28u);
}

void destroyTerrainObj_03530530(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x00u, 0x102d9548u);
    writeU32(self + 0x0cu, 0x102d95d0u);
    u8* allocBuf = readPtr(self + 0x1c8u);
    if (allocBuf != nullptr) {
        writeU32(self + 0x1d4u, 0u);
        writeU32(self + 0x1d0u, 0u);
        callVoid(0x0308e6d4u, allocBuf);
        writeU32(self + 0x1c8u, 0u);
        writeU32(self + 0x1ccu, 0u);
        writeU32(self + 0x1d4u, 0u);
        writeU32(self + 0x1d0u, 0u);
    }
    writeU32(self + 0x0cu, 0x102d9470u);
    callVoid(0x035486b0u, self + 0x0cu, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void setPanelVisible_03589834(u8* self, u32 visible) {
    const f32 animTime = readGuestF32(0x102e5b38u);
    botw::GuestLocal<std::array<u8, 8>> str{};
    u8* raw = str.ptr()->data();
    if (visible == 0u) {
        writeU32(raw + 0x00u, 0x102e5bb8u);
        writeU32(raw + 0x04u, kSafeStringVtblAddr);
        callVoid(0x035896a8u, static_cast<f64>(animTime), self, raw);
        writeU8(self + 0x38u, 0u);
        callVoid(0x03589694u, self);
    } else {
        writeU32(raw + 0x00u, 0x102e5bc4u);
        writeU32(raw + 0x04u, kSafeStringVtblAddr);
        callVoid(0x035896a8u, static_cast<f64>(animTime), self, raw);
        writeU8(self + 0x38u, 1u);
        callVoid(0x03589694u, self);
    }
    u8* sub = readPtr(self + 0x28u);
    if (sub != nullptr) {
        callVoid(0x03595aa4u, sub);
    }
    writeU32(self + 0x70u, 0u);
}

u32 checkCondition_035d65d8(u8* self, u32 unusedR4, u8* strArg, u32 unusedR6, u32 unusedR7,
                            u32 unusedR8, u32 unusedR9, u32 flagR10) {
    (void)unusedR4;
    (void)unusedR6;
    (void)unusedR7;
    (void)unusedR8;
    (void)unusedR9;
    if (flagR10 == 0u || readPtr(self + 0x00u) == nullptr ||
        readU32(readPtr(self + 0x00u) + 0x244u) != 0x01800000u) {
        botw::GuestLocal<std::array<u8, 12>> ctx{};
        u8* raw = ctx.ptr()->data();
        writeU32(raw + 0x04u, 0u);
        writeU8(raw + 0x00u, 0u);
        callVoid(0x031f9dc0u, raw);
        writeU8(raw + 0x08u, 0u);
        const u32 result = callU32(0x0339c0e0u, static_cast<f64>(readF32(self + 0x58u)), raw,
                                   strArg, readU8(self + 0x68u));
        callVoid(0x031f9d70u, raw, 2u);
        return result;
    }
    return 1u;
}

u32 lookupEntry_0369eab4(u8* outIdx, u8* keyArg, u8* tagArg, const u8* context) {
    if (readU32(context + 0x04u) != 0u &&
        (readGuestU32(readGuestU32(0x1047bf14u) + 0x944u) & 6u) == 6u) {
        botw::GuestLocal<botw::be<u32>> tagOut{};
        const u32 res = callU32(0x0369e974u, tagOut.ptr(), tagArg, context);
        *tagOut.ptr() = static_cast<u32>(*tagOut.ptr()) >> 8u;
        if (res != 0u) {
            callVoid(0x0369ea04u, outIdx, keyArg);
            if (readS32(outIdx) != -1) {
                return res;
            }
        }
    }
    return 0u;
}

void setSubTaskActive_0379b85c(u8* self, u32 active) {
    u8* task = readPtr(readPtr(self + 0x4fcu) + 0x28u);
    if (task != nullptr) {
        const u32 hasFlag = callU32(0x03797790u, self, 0x10u);
        if (active == 0u) {
            if (hasFlag != 0u) {
                callVoid(0x03799cd4u, self, 0x10u);
                callVoid(0x0313e6fcu, task);
            }
        } else if (hasFlag == 0u) {
            callVoid(0x037978e4u, self, 0x10u);
            callVoid(0x0313e684u, task);
            callVoid(0x0379b6d4u, self, 0u);
        }
    }
}

void movePoolNode_037df13c(u8* self, u8* node) {
    u8* nodeA = node + readS32(self + 0x24u);
    if (readU32(nodeA + 0x04u) != 0u || readU32(nodeA + 0x00u) != 0u) {
        u8* lock = self + 0x38u;
        callVoid(0x030bb668u, lock);
        u8* nodeB = node + readS32(self + 0x34u);
        if (readU32(nodeB + 0x04u) != 0u || readU32(nodeB + 0x00u) != 0u) {
            callVoid(0x0308e808u, nodeB);
            writeS32(self + 0x30u, readS32(self + 0x30u) - 1);
            nodeB = node + readS32(self + 0x34u);
        }
        callVoid(0x0308e7e8u, self + 0x28u, nodeB);
        writeS32(self + 0x30u, readS32(self + 0x30u) + 1);
        callVoid(0x030bb69cu, lock);
    }
}

void setColorA_0387dd4c(u8* handle, const u8* color) {
    setMaterialColorCommon(handle, color, 0x1032b4c8u);
}

void setColorB_0387de0c(u8* handle, const u8* color) {
    setMaterialColorCommon(handle, color, 0x1032b4d8u);
}

void setColorC_0387decc(u8* handle, const u8* color) {
    setMaterialColorCommon(handle, color, 0x1032b4e8u);
}

void setColorD_0387df8c(u8* handle, const u8* color) {
    setMaterialColorCommon(handle, color, 0x1032b500u);
}

u8* createGsysObjB_0399a0c8(u8* mgr, u8* key, u8* extra) {
    return createGsysObjCommon(mgr, key, extra, 0x178u, 0x03999b10u);
}

u32 initAwarenessParts_03179dbc(u8* self, const u8* params, u8* heap) {
    writePtr(self + 0xc4u, heap);
    if (callU32(0x03178f48u, self) == 0u ||
        callU32(0x03179aecu, self + 0x14u, readPtr(params + 0x00u), heap) == 0u ||
        callU32(0x03179bb8u, self + 0x6cu, readPtr(params + 0x08u), heap) == 0u ||
        callU32(0x03179cd8u, self + 0x60u, readPtr(params + 0x04u), heap) == 0u) {
        return 0u;
    }
    return 1u;
}

void resetCameraAll_031998f0(u8* self) {
    notifyCameraThreadFlag(self);
    callVoid(0x031958d4u, self);
    callVoid(0x031959acu, self);
    callVoid(0x03195a74u, self);
    callVoid(0x03195a10u, self);
    callVoid(0x03195ac0u, self);
    callVoid(0x0319988cu, self);
    callVoid(0x031966b4u, self);
    callVoid(0x031966f8u, self);
}

u32 updateEventFinish_031d3ba8(u8* self) {
    u8* mgr = readPtr(self + 0xe4u);
    if (((readU32(mgr + 0x10cu) >> 11u) & 1u) != 0u) {
        return 1u;
    }
    if (callU32(0x031ea0dcu, mgr, 0u) == 0u) {
        return 0u;
    }
    mgr = readPtr(self + 0xe4u);
    if (((readU32(mgr + 0x10cu) >> 12u) & 1u) == 0u && readPtr(readPtr(mgr + 0x08u)) != nullptr) {
        callVoid(0x031eb9b0u, mgr, self + 0x244u);
        return 1u;
    }
    return 2u;
}

void destroySingletonObj_032c362c(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x0cu, 0x102a77acu);
    if (self == readGuestPtr(0x1046d6e4u)) {
        writeGuestU32(0x1046d6e4u, 0u);
        u8* inner = readGuestPtr(0x1046d6e0u);
        if (inner != nullptr) {
            callVoid(0x0420cd64u, inner + 0x10u, 8u, 0x54u, 0x032c2f68u, 0u, 0u);
        }
        writeGuestU32(0x1046d6e0u, 0u);
    }
    callVoid(0x030a5ab4u, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void clearBoneClients_0331e314(const u8* self) {
    u8* boneMgr = readPtr(readPtr(self + 0x0cu) + 0x3d0u);
    if (boneMgr == nullptr) {
        return;
    }
    botw::GuestLocal<std::array<u8, 24>> strs{};
    u8* raw = strs.ptr()->data();

    writeU32(raw + 0x00u, 0x102af0e8u);
    writeU32(raw + 0x04u, kSafeStringVtblAddr);
    u8* entryA = callPtr(0x03171cd8u, boneMgr, raw + 0x00u);
    if (entryA != nullptr) {
        callVoid(0x031707d8u, entryA);
    }

    writeU32(raw + 0x08u, 0x102af0e0u);
    writeU32(raw + 0x0cu, kSafeStringVtblAddr);
    u8* entryB = callPtr(0x03171cd8u, boneMgr, raw + 0x08u);
    if (entryB != nullptr) {
        callVoid(0x031707d8u, entryB);
    }

    writeU32(raw + 0x10u, 0x102af0f0u);
    writeU32(raw + 0x14u, kSafeStringVtblAddr);
    u8* entryC = callPtr(0x03171cd8u, boneMgr, raw + 0x10u);
    if (entryC != nullptr) {
        callVoid(0x031707d8u, entryC);
    }
}

void dispatchEffectCallback_0336f6dc(u8* self, u8* actor, u8* param3, u8* outMtx, u32 boneIdx) {
    if (actor == nullptr) {
        return;
    }
    botw::GuestLocal<std::array<u8, 12>> str{};
    u8* raw = str.ptr()->data();
    writeU32(raw + 0x00u, 0u);
    writeU8(raw + 0x04u, 0u);
    writeU32(raw + 0x08u, 0x102b627cu);

    u8* model = readPtr(actor + 0x398u);
    if (model == nullptr) {
        return;
    }
    u8* anim = readPtr(model + 0x44u);
    if (anim != nullptr && callU32(0x03b9f900u, anim, raw, boneIdx) != 0u) {
        callVoid(0x0336f5f8u, self, actor, param3);
        callVoid(0x03b911c4u, anim, raw, outMtx);
        callVoid(0x0359c0e8u, outMtx, param3);
        callVoid(0x0336f610u, self, outMtx, param3);
    }
}

void destroyMgrObj_033afb64(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x00u, 0x102ba810u);
    writeU32(self + 0xf0u, 0x102ba820u);
    writeU32(self + 0xecu, 0x102ba838u);
    callVoid(0x030bb614u, self + 0x620u, 2u);
    if (toGuestAddr(self) != 0xfffffa40u) {
        callVoid(0x0378da14u, self + 0x5ccu);
        callVoid(0x0378da14u, self + 0x5c0u);
    }
    callVoid(0x030bb614u, self + 0x584u, 2u);
    callVoid(0x0378da14u, self + 0x54cu);
    callVoid(0x0378da14u, self + 0x540u);
    callVoid(0x03796418u, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u8* findResourceEntry_034f602c(u8* self, const u8* keyStr) {
    u8* lock = self + 0x2cu;
    callVoid(0x030bb668u, lock);
    botw::GuestLocal<std::array<u8, 8>> keySafeStr{};
    u8* raw = keySafeStr.ptr()->data();
    writePtr(raw + 0x00u, keyStr);
    writeU32(raw + 0x04u, 0x102d0478u);

    u8* node = callPtr(0x034fa228u, self + 0xc0u, readPtr(self + 0xc0u), raw);
    if (node != nullptr) {
        node += 0x18u;
    }
    if (node == nullptr) {
        callVoid(0x030bb69cu, lock);
        return nullptr;
    }
    u8* res = readPtr(node);
    if (res == nullptr) {
        callVoid(0x030bb69cu, lock);
        return nullptr;
    }
    callVoid(0x030bb69cu, lock);
    return res;
}

void initTaskArg_03593374(const u8* self, u8* outArg, u32 useGlobalHeap, u32 setMode, u8* subArg) {
    botw::GuestLocal<std::array<u8, 8>> str{};
    u8* raw = str.ptr()->data();
    writeU32(raw + 0x00u, 0x102e7068u);
    writeU32(raw + 0x04u, kSafeStringVtblAddr);
    callVoid(0x030b0cb8u, outArg + 0x08u, raw);
    writePtr(outArg + 0x24u, subArg);
    writeU8(outArg + 0x16u, 1u);
    writeU32(outArg + 0x20u, 0x80u);
    if (useGlobalHeap == 0u) {
        writePtr(outArg + 0x38u, readPtr(self + 0x10u));
    } else {
        writePtr(outArg + 0x38u, callPtr(0x034ede6cu, readGuestPtr(0x1046ff74u)));
    }
    if (subArg != nullptr) {
        writeU8(outArg + 0x1bu, 0u);
    }
    if (setMode != 0u) {
        writeU32(outArg + 0x04u, 2u);
    }
}

void parseAnimSlot_03606e18(u8* self, u8* heap, u8* xmlNode) {
    if (xmlNode == nullptr) {
        return;
    }
    if (callU32(0x03a2f5e0u, xmlNode, guestPtr(0x102f9544u)) != 0u) {
        botw::GuestLocal<std::array<u8, 16>> strs{};
        u8* raw = strs.ptr()->data();
        writeU32(raw + 0x00u, 0x102f9544u);
        writeU32(raw + 0x04u, kSafeStringVtblAddr);
        const s32 count = callS32(0x03606ad0u, self, xmlNode, raw);
        if (count > 0) {
            callVoid(0x0308eaccu, self + 0x170u, static_cast<u32>(count), heap, 4u);
            writeU32(raw + 0x08u, 0x102f9544u);
            writeU32(raw + 0x0cu, kSafeStringVtblAddr);
            callVoid(0x03606c5cu, self, self + 0x170u, xmlNode, raw + 0x08u);
        }
    }
    callVoid(0x03a2f710u, xmlNode, guestPtr(0x102f9534u), 0u);
}

void updateBlinkTimer_0361bc80(u8* self) {
    const s32 prev = readS32(self + 0x74u);
    if (prev != 0) {
        const s32 count = prev + 1;
        writeS32(self + 0x74u, count);
        const u32 visible = ((count % 30) < 15 && count <= 60) ? 1u : 0u;
        callVoid(0x0361bbdcu, self, visible);
        if (count > 60) {
            writeU32(self + 0x64u, 0u);
            writeU32(self + 0x74u, 0u);
            writeU32(self + 0x58u, 0u);
            writeU32(self + 0x50u, 0u);
            writeU32(self + 0x54u, 0u);
        }
    }
}

} // namespace ksys

BOTW_EXPORT(0x03319868, &ksys::syncGdtFlagOffset_03319868);
BOTW_EXPORT(0x036965bc, &ksys::querySceneDataA_036965bc);
BOTW_EXPORT(0x03696d44, &ksys::querySceneDataB_03696d44);
BOTW_EXPORT(0x036bafa8, &ksys::createGsysObjA_036bafa8);
BOTW_EXPORT(0x0383f3d8, &ksys::applyColorToNodes_0383f3d8);
BOTW_EXPORT(0x03197c64, &ksys::resetCameraTarget_03197c64);
BOTW_EXPORT(0x031980b0, &ksys::setCameraFlagBit3_031980b0);
BOTW_EXPORT(0x03198170, &ksys::setCameraFlagBit4_03198170);
BOTW_EXPORT(0x03198230, &ksys::setCameraFlagBit5_03198230);
BOTW_EXPORT(0x031982f0, &ksys::setCameraFlagBit6_031982f0);
BOTW_EXPORT(0x031d15d8, &ksys::addOrderEntry_031d15d8);
BOTW_EXPORT(0x031de968, &ksys::updateDemoSkipState_031de968);
BOTW_EXPORT(0x031eb9b0, &ksys::notifyEventEnd_031eb9b0);
BOTW_EXPORT(0x03283d28, &ksys::updateActorState_03283d28);
BOTW_EXPORT(0x032f9420, &ksys::checkControllerInput_032f9420);
BOTW_EXPORT(0x0339c020, &ksys::setBoneTargets_0339c020);
BOTW_EXPORT(0x033d0764, &ksys::lookupMaskShort_033d0764);
BOTW_EXPORT(0x033dca68, &ksys::drawMeshPassA_033dca68);
BOTW_EXPORT(0x033dcd2c, &ksys::drawMeshPassB_033dcd2c);
BOTW_EXPORT(0x03530530, &ksys::destroyTerrainObj_03530530);
BOTW_EXPORT(0x03589834, &ksys::setPanelVisible_03589834);
BOTW_EXPORT(0x035d65d8, &ksys::checkCondition_035d65d8);
BOTW_EXPORT(0x0369eab4, &ksys::lookupEntry_0369eab4);
BOTW_EXPORT(0x0379b85c, &ksys::setSubTaskActive_0379b85c);
BOTW_EXPORT(0x037df13c, &ksys::movePoolNode_037df13c);
BOTW_EXPORT(0x0387dd4c, &ksys::setColorA_0387dd4c);
BOTW_EXPORT(0x0387de0c, &ksys::setColorB_0387de0c);
BOTW_EXPORT(0x0387decc, &ksys::setColorC_0387decc);
BOTW_EXPORT(0x0387df8c, &ksys::setColorD_0387df8c);
BOTW_EXPORT(0x0399a0c8, &ksys::createGsysObjB_0399a0c8);
BOTW_EXPORT(0x03179dbc, &ksys::initAwarenessParts_03179dbc);
BOTW_EXPORT(0x031998f0, &ksys::resetCameraAll_031998f0);
BOTW_EXPORT(0x031d3ba8, &ksys::updateEventFinish_031d3ba8);
BOTW_EXPORT(0x032c362c, &ksys::destroySingletonObj_032c362c);
BOTW_EXPORT(0x0331e314, &ksys::clearBoneClients_0331e314);
BOTW_EXPORT(0x0336f6dc, &ksys::dispatchEffectCallback_0336f6dc);
BOTW_EXPORT(0x033afb64, &ksys::destroyMgrObj_033afb64);
BOTW_EXPORT(0x034f602c, &ksys::findResourceEntry_034f602c);
BOTW_EXPORT(0x03593374, &ksys::initTaskArg_03593374);
BOTW_EXPORT(0x03606e18, &ksys::parseAnimSlot_03606e18);
BOTW_EXPORT(0x0361bc80, &ksys::updateBlinkTimer_0361bc80);
