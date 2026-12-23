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

[[maybe_unused]] inline s32 readGuestS32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*botw::guest_to_host<be<s32>>(addr));
#else
    (void)addr;
    return 0;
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

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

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
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestS32(u32 addr, s32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<s32>>(addr) = val;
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

[[maybe_unused]] inline void bindUiHudPartCommon(u8* mgr, u8* part, u8* layoutPane, u32 tag,
                                                 u32 kind, u32 str1Addr, u32 str2Addr, u32 str3Addr,
                                                 u32 str3Off, u32 str4Addr, u32 str4Off,
                                                 u32 listOff) {
    if (part == nullptr || layoutPane == nullptr) {
        return;
    }
    writeU32(part + 0x10u, kind);
    callVoid(readGuestU32(readU32(part + 0x18u) + 0x34u), part, layoutPane);
    writeU32(part + 0x04u, tag);
    writeU32(part + 0x08u, 0u);
    if (str1Addr != 0u) {
        writePtr(part + 0x1cu, callPtr(0x03a2f710u, layoutPane, guestPtr(str1Addr), 1u));
    } else {
        writeU32(part + 0x1cu, 0u);
    }
    u8* pane2 = callPtr(0x03a2f710u, layoutPane, guestPtr(str2Addr), 1u);
    callVoid(0x02ed708cu, part, pane2);
    if (str3Off != 0u) {
        if (str3Off != 0x24u) {
            writeU32(part + 0x24u, 0u);
        }
        writePtr(part + str3Off, callPtr(0x03a2f710u, layoutPane, guestPtr(str3Addr), 1u));
        if (str4Off != 0u) {
            writePtr(part + str4Off, callPtr(0x03a2f710u, layoutPane, guestPtr(str4Addr), 1u));
        }
    } else {
        writeU32(part + 0x24u, 0u);
    }
    callVoid(0x0308ec60u, mgr + listOff, 0u, part);
}

[[maybe_unused]] inline void startWorkerThreadGroupA(u8* task, u32 entryFnAddr) {
    callVoid(0x040050e8u, guestPtr(0x1054aa74u));
    const u32 flags = (callU32(0x030c8f34u, task) & 0xffffu) | 8u;
    const u32 waitArg = callU32(0x030c8f5cu, task);
    const u32 stackSize = readU32(task + 0xe8u);
    const u32 stackTop = readU32(task + 0xe4u) + stackSize;
    callVoid(0x04005008u, readPtr(task + 0xe0u), entryFnAddr, 0u, task, stackTop, stackSize,
             readU32(task + 0xecu), flags);
    u8* nameSafe = guestPtr(0x1054aa6cu);
    callVoid(readGuestU32(readU32(nameSafe + 0x04u) + 0x1cu), nameSafe);
    callVoid(0x040051a8u, readPtr(task + 0xe0u), readPtr(nameSafe + 0x00u));
    callVoid(0x04005170u, readPtr(task + 0xe0u));
    callVoid(0x04005200u, guestPtr(0x1054aa74u), waitArg);
}

[[maybe_unused]] inline void startWorkerThreadGroupB(u8* task, u32 entryFnAddr) {
    const u32 flags = (callU32(0x030d785cu, task) & 0xffffu) | 8u;
    const u32 waitArg = callU32(0x030d7880u, task);
    callVoid(0x040050e8u, guestPtr(0x1054ac34u));
    const u32 stackSize = readU32(task + 0x6cu);
    const u32 stackTop = readU32(task + 0x68u) + stackSize;
    callVoid(0x04005008u, readPtr(task + 0x64u), entryFnAddr, 0u, task, stackTop, stackSize,
             readU32(task + 0x70u), flags);
    u8* nameSafe = guestPtr(0x1054ac2cu);
    callVoid(readGuestU32(readU32(nameSafe + 0x04u) + 0x1cu), nameSafe);
    callVoid(0x040051a8u, readPtr(task + 0x64u), readPtr(nameSafe + 0x00u));
    callVoid(0x04005170u, readPtr(task + 0x64u));
    callVoid(0x04005200u, guestPtr(0x1054ac34u), waitArg);
}

[[maybe_unused]] inline void clearActorFormFlagsCommon(u8* unit, u32 strAddr, u32 flagA,
                                                       u32 flagB) {
    u8* actor = readPtr(unit + 0x30u);
    u8* nameSafe = callPtr(0x033a430cu);
    callVoid(readGuestU32(readU32(nameSafe + 0x04u) + 0x1cu), nameSafe);

    botw::GuestLocal<std::array<u8, 16>> buf;
    u8* base = buf.ptr()->data();
    u8* subA = callPtr(0x037a7f44u, actor, readPtr(nameSafe + 0x00u), guestPtr(strAddr));
    if (subA != nullptr) {
        writeU32(base + 0x00u, flagA);
        callVoid(0x03487360u, subA, base + 0x00u);
    }

    writeU32(base + 0x08u, strAddr);
    writeU32(base + 0x0cu, 0x10263910u);
    u8* subB = callPtr(0x0339e57cu, readPtr(unit + 0x30u), base + 0x08u);
    if (subB != nullptr) {
        writeU32(base + 0x04u, flagB);
        callVoid(0x03487360u, subB, base + 0x04u);
    }
}

} // namespace

namespace uking::ui {

void resetUiActorOverlay_02d8afb8(u8* actor) {
    writeU32(actor + 0x83cu, readU32(actor + 0x83cu) & 0xfffffbffu);
    u8* vtblRes = callPtr(readGuestU32(readU32(actor + 0xe8u) + 0x314u), actor);
    writeU8(vtblRes + 0x2cu, 1u);
    callVoid(0x03572cfcu, readGuestPtr(0x10470628u), 0u);
    if (callS32(0x0294d88cu, actor, 2u) != 0) {
        botw::GuestLocal<std::array<u8, 0x40>> paramsBuf;
        u8* params = paramsBuf.ptr()->data();
        writeU32(params + 0x00u, 0xffffffffu);
        writeU32(params + 0x04u, 0u);
        const f32 valA = readGuestF32(0x101e7598u);
        writeF32(params + 0x1cu, valA);
        writeF32(params + 0x14u, valA);
        writeF32(params + 0x08u, valA);
        writeF32(params + 0x18u, valA);
        writeF32(params + 0x10u, valA);
        writeF32(params + 0x0cu, valA);
        callVoid(0x0378dca0u, params + 0x20u);
        writeU32(params + 0x3cu, 0u);
        writeU8(params + 0x38u, 0u);
        const f32 valB = readGuestF32(0x101e7594u);
        writeF32(params + 0x2cu, valB);
        writeU32(params + 0x00u, 5u);
        writeU32(params + 0x34u, 0xffffffffu);
        writeF32(params + 0x30u, valB);
        callVoid(0x0294caa0u, actor, 2u, params);
        callVoid(0x0378da14u, params + 0x20u);
    }
}

void setShopPaneText_02fa5a18(u8* widget, const u8* text) {
    if (text == nullptr) {
        return;
    }
    botw::GuestLocal<std::array<u8, 160>> buf;
    u8* base = buf.ptr()->data();
    u8* srcStr = base + 0x00u;
    u8* paneKey = base + 0x08u;
    u8* dstStr = base + 0x10u;
    u8* charBuf = base + 0x1cu;

    writePtr(dstStr + 0x00u, charBuf);
    writeU32(dstStr + 0x04u, 0x10263950u);
    writeU32(dstStr + 0x08u, 0x80u);
    callVoid(0x030b0fbcu, dstStr);
    writeU8(readPtr(dstStr + 0x00u), readGuestU8(0x10263a00u));
    writePtr(srcStr + 0x00u, text);
    writeU32(dstStr + 0x04u, 0x1023da14u);
    writeU32(srcStr + 0x04u, 0x10263930u);
    callVoid(0x030b0fbcu, dstStr);
    u8* dstBuf = readPtr(dstStr + 0x00u);
    callVoid(readGuestU32(readU32(srcStr + 0x04u) + 0x1cu), srcStr);
    callVoid(0x030b45d4u, dstBuf, readU32(dstStr + 0x08u), readPtr(srcStr + 0x00u), 0xffffffffu);
    writeU32(paneKey + 0x00u, 0x1023db80u);
    writeU32(paneKey + 0x04u, 0x10263910u);
    callVoid(0x03082e18u, readPtr(widget + 0x18u), paneKey, dstStr);
}

u32 loadUiResourcePath_02ddfbd4(u8* safeStr) {
    u8* mgr = readGuestPtr(0x1046d3acu);
    if (readU8(readPtr(safeStr + 0x00u)) == readGuestU8(0x10263a00u)) {
        return 0u;
    }
    callVoid(readGuestU32(readU32(safeStr + 0x04u) + 0x1cu), safeStr);
    botw::GuestLocal<std::array<u8, 344>> buf;
    u8* req = buf.ptr()->data();
    u8* pathObj = req + 0x40u;
    callVoid(0x031cf5fcu, pathObj, readPtr(safeStr + 0x00u), guestPtr(0x101edf4cu),
             guestPtr(0x101edf50u));
    writeU8(req + 0x46u, 1u);
    writeU8(req + 0x30u, 0u);
    writeU8(req + 0x33u, 0u);
    writeU32(req + 0x3cu, 0u);
    writeU8(req + 0x32u, 0u);
    writeU32(req + 0x38u, 0u);
    writePtr(req + 0x34u, pathObj);
    writeU8(req + 0x31u, 0u);
    const u32 result = callU32(0x031ca008u, mgr, req);
    callVoid(0x031cf8d0u, pathObj, 2u);
    return result;
}

void bindUiHudPart2_02edbacc(u8* mgr, u8* part, u8* layoutPane, u32 tag) {
    bindUiHudPartCommon(mgr, part, layoutPane, tag, 2u, 0x1021f638u, 0x1021f630u, 0x1021f628u,
                        0x24u, 0u, 0u, 0xbcu);
}

void bindUiHudPart17_02edbbb0(u8* mgr, u8* part, u8* layoutPane, u32 tag) {
    bindUiHudPartCommon(mgr, part, layoutPane, tag, 0x11u, 0x1021f654u, 0x1021f64cu, 0x1021f644u,
                        0x24u, 0u, 0u, 0xc8u);
}

void bindUiHudPart3_02edbc94(u8* mgr, u8* part, u8* layoutPane, u32 tag) {
    bindUiHudPartCommon(mgr, part, layoutPane, tag, 3u, 0x1021f670u, 0x1021f668u, 0x1021f660u,
                        0x24u, 0u, 0u, 0xd4u);
}

void bindUiHudPart4_02edbd78(u8* mgr, u8* part, u8* layoutPane, u32 tag) {
    bindUiHudPartCommon(mgr, part, layoutPane, tag, 4u, 0x1021f68cu, 0x1021f684u, 0x1021f67cu,
                        0x24u, 0u, 0u, 0xe0u);
}

void bindUiHudPart7_02edbfcc(u8* mgr, u8* part, u8* layoutPane, u32 tag) {
    bindUiHudPartCommon(mgr, part, layoutPane, tag, 7u, 0x1021f6d0u, 0x1021f6c8u, 0x1021f6c0u,
                        0x24u, 0u, 0u, 0x104u);
}

void bindUiHudPart8_02edc0b0(u8* mgr, u8* part, u8* layoutPane, u32 tag) {
    bindUiHudPartCommon(mgr, part, layoutPane, tag, 8u, 0x1021f6ecu, 0x1021f6e4u, 0x1021f6dcu,
                        0x24u, 0u, 0u, 0x110u);
}

void bindUiHudPart9_02edc194(u8* mgr, u8* part, u8* layoutPane, u32 tag) {
    bindUiHudPartCommon(mgr, part, layoutPane, tag, 9u, 0x1021f708u, 0x1021f700u, 0x1021f6f8u,
                        0x24u, 0u, 0u, 0x11cu);
}

void bindUiHudPart10_02edc278(u8* mgr, u8* part, u8* layoutPane, u32 tag) {
    bindUiHudPartCommon(mgr, part, layoutPane, tag, 10u, 0x1021f724u, 0x1021f71cu, 0x1021f714u,
                        0x24u, 0u, 0u, 0x128u);
}

void bindUiHudPart16_02edc6f4(u8* mgr, u8* part, u8* layoutPane, u32 tag) {
    bindUiHudPartCommon(mgr, part, layoutPane, tag, 0x10u, 0x1021f7a4u, 0x1021f79cu, 0x1021f794u,
                        0x24u, 0u, 0u, 0x170u);
}

void setScreenLabel_0301d53c(u8* screen, const u8* text) {
    if (readPtr(screen + 0x1b98u) == nullptr) {
        return;
    }
    botw::GuestLocal<std::array<u8, 64>> buf;
    u8* base = buf.ptr()->data();
    u8* keySafe = base + 0x00u;
    u8* dstStr = base + 0x08u;
    u8* charBuf = base + 0x14u;

    writePtr(dstStr + 0x00u, charBuf);
    writeU32(dstStr + 0x04u, 0x10263950u);
    writeU32(dstStr + 0x08u, 0x20u);
    callVoid(0x030b0fbcu, dstStr);
    writeU8(readPtr(dstStr + 0x00u), readGuestU8(0x10263a00u));
    writeU32(dstStr + 0x04u, 0x10252c6cu);
    callVoid(0x030b0e10u, dstStr, guestPtr(0x10252f20u), text);
    writeU32(keySafe + 0x00u, 0x10252f24u);
    writeU32(keySafe + 0x04u, 0x10263910u);
    callVoid(0x03082e18u, readPtr(screen + 0x1b98u), keySafe, dstStr);
    u8* ctrl = readPtr(screen + 0x1b9cu);
    if (ctrl != nullptr) {
        callVoid(readGuestU32(readU32(ctrl + 0x14u) + 0xccu), ctrl);
    }
}

void initStaticMessageBuffer_030aa57c(u8* outPtrSlot, u8* heap, u32 param3, u32 param4) {
    if (readPtr(outPtrSlot) != nullptr) {
        return;
    }
    const u32 bufSize = callU32(0x030aa888u, param3);
    u8* rawMem = callPtr(readGuestU32(readU32(heap + 0x0cu) + 0x34u), heap, bufSize, 4u);
    botw::GuestLocal<std::array<u8, 8>> nameSafe;
    u8* namePtr = nameSafe.ptr()->data();
    writeU32(namePtr + 0x00u, 0x102611a0u);
    writeU32(namePtr + 0x04u, 0x10263910u);
    u8* msgObj = callPtr(0x030aa83cu, namePtr, rawMem, bufSize, 0xa0000000u, 0x1c000000u, param4);
    writePtr(outPtrSlot, msgObj);
    const s32 count = readGuestS32(0x1054977cu);
    const s32 cap = readGuestS32(0x10549780u);
    if (count < cap) {
        u8* arr = readGuestPtr(0x10549784u);
        writePtr(arr + static_cast<u32>(count) * 4u, msgObj);
        writeGuestS32(0x1054977cu, count + 1);
    }
}

void showDebugBanner_02b418c4(const u8* strPtrSlot, u32 arg) {
    botw::GuestLocal<std::array<u8, 152>> buf;
    u8* base = buf.ptr()->data();
    u8* safeStr = base + 0x00u;
    u8* dstStr = base + 0x08u;
    u8* charBuf = base + 0x14u;

    writePtr(safeStr + 0x00u, readPtr(strPtrSlot));
    writeU32(safeStr + 0x04u, 0x10263910u);
    callVoid(0x0339c5c4u, safeStr);
    writePtr(dstStr + 0x00u, charBuf);
    writeU32(dstStr + 0x04u, 0x10263950u);
    writeU32(dstStr + 0x08u, 0x80u);
    callVoid(0x030b0fbcu, dstStr);
    writeU8(readPtr(dstStr + 0x00u), readGuestU8(0x10263a00u));
    writeU32(dstStr + 0x04u, 0x101adf60u);
    callVoid(readGuestU32(readU32(safeStr + 0x04u) + 0x1cu), safeStr);
    callVoid(0x030b0e10u, dstStr, guestPtr(0x101ae1fcu), readPtr(safeStr + 0x00u));
    u8* mgr = readGuestPtr(0x1046d5b0u);
    callVoid(0x0320fa14u, readPtr(readPtr(mgr + 0x710u)), arg, dstStr, readU8(mgr + 0x714u), 0u);
}

void clearActorFormFlagsA_02b43f28(u8* unit) {
    clearActorFormFlagsCommon(unit, 0x101ae6acu, 0x35u, 0x35u);
}

u32 lookupPouchTagOrDefault_0306ce04(const u8* key) {
    botw::GuestLocal<std::array<u8, 80>> buf;
    u8* base = buf.ptr()->data();
    u8* dstStr = base + 0x00u;
    u8* charBuf = base + 0x0cu;

    writePtr(dstStr + 0x00u, charBuf);
    writeU32(dstStr + 0x04u, 0x10263950u);
    writeU32(dstStr + 0x08u, 0x40u);
    callVoid(0x030b0fbcu, dstStr);
    writeU8(readPtr(dstStr + 0x00u), readGuestU8(0x10263a00u));
    writeU32(dstStr + 0x04u, 0x1025c614u);
    const s32 ok = callS32(0x0306cda4u, dstStr, key);
    u8* tbl = readGuestPtr(0x1046ca84u);
    if (ok == 0 || tbl == nullptr) {
        return readU32(callPtr(0x02b69f74u, key));
    }
    callVoid(readGuestU32(readU32(dstStr + 0x04u) + 0x1cu), dstStr);
    return callU32(0x0310d998u, tbl, readPtr(dstStr + 0x00u));
}

void startPlayerSubAction_02c747b0(const u8* action) {
    u8* actor = readPtr(action);
    if (readU32(actor + 0x914u) != 0u) {
        return;
    }
    botw::GuestLocal<std::array<u8, 76>> buf;
    u8* base = buf.ptr()->data();
    u8* dstStr = base + 0x00u;
    u8* charBuf = base + 0x0cu;

    writePtr(dstStr + 0x00u, charBuf);
    writeU32(dstStr + 0x04u, 0x10263950u);
    writeU32(dstStr + 0x08u, 0x40u);
    callVoid(0x030b0fbcu, dstStr);
    writeU8(readPtr(dstStr + 0x00u), readGuestU8(0x10263a00u));
    writeU32(dstStr + 0x04u, 0x101cb260u);
    u8* curActor = readPtr(action);
    const u32 fmtAddr = (readU8(curActor + 0x12a9u) != 0u) ? 0x101cb2e0u : 0x101cb2f0u;
    const s32 index = readS32(curActor + 0x19bcu) + 1;
    callVoid(0x030b0e10u, dstStr, guestPtr(fmtAddr), index);
    callVoid(readGuestU32(readU32(dstStr + 0x04u) + 0x1cu), dstStr);
    callVoid(0x0383e968u, readPtr(action), readPtr(dstStr + 0x00u), 0u, action + 0x38u);
}

u8* getUiActiveLabel_02e3feec(u8* mgr) {
    if (callS32(0x02e3fe48u) != 0) {
        return callPtr(0x02e3fe64u);
    }
    botw::GuestLocal<be<s32>> idx;
    *idx.ptr() = 0;
    if (callS32(0x02e3fe70u, mgr, idx.ptr()) == 0) {
        return guestPtr(0x10549fecu);
    }
    u8* nameSafe = callPtr(0x02e3fee0u, mgr);
    callVoid(readGuestU32(readU32(nameSafe + 0x04u) + 0x1cu), nameSafe);
    callVoid(0x030b0e10u, mgr + 0x1becu, guestPtr(0x10214c28u), readPtr(nameSafe + 0x00u),
             static_cast<s32>(*idx.ptr()) + 1);
    return mgr + 0x1becu;
}

void bindUiHudPart29_02edd134(u8* mgr, u8* part, u8* layoutPane, u32 tag) {
    bindUiHudPartCommon(mgr, part, layoutPane, tag, 0x1du, 0u, 0x1021f894u, 0x1021f8a0u, 0x28u,
                        0x1021f89cu, 0x2cu, 0x218u);
}

void updateUiMarkerLabel_02e99b40(u8* pane, const u8* posVec) {
    callVoid(0x02e923ecu, pane, posVec);
    if (((readU32(pane + 0x2cu) >> 13) & 1u) != 0u && readPtr(pane + 0x38u) != nullptr) {
        botw::GuestLocal<std::array<u8, 272>> buf;
        u8* base = buf.ptr()->data();
        u8* dstStr = base + 0x00u;
        u8* charBuf = base + 0x0cu;

        writePtr(dstStr + 0x00u, charBuf);
        writeU32(dstStr + 0x04u, 0x10263950u);
        writeU32(dstStr + 0x08u, 0x100u);
        callVoid(0x030b0fbcu, dstStr);
        writeU8(readPtr(dstStr + 0x00u), readGuestU8(0x10263a00u));
        writeU32(dstStr + 0x04u, 0x10218e64u);
        u8* prefixSafe = guestPtr(0x1052bcbcu);
        callVoid(readGuestU32(readU32(prefixSafe + 0x04u) + 0x1cu), prefixSafe);
        callVoid(0x030b0e10u, dstStr, guestPtr(0x102195c0u), readPtr(prefixSafe + 0x00u),
                 readPtr(pane + 0x38u));
        callVoid(0x02e1a95cu, dstStr, 0u);
    }
}

void bindUiHudPart19A_02edc900(u8* mgr, u8* part, u8* layoutPane, u32 tag) {
    bindUiHudPartCommon(mgr, part, layoutPane, tag, 0x13u, 0x1021f7c0u, 0x1021f7b8u, 0x1021f7b0u,
                        0x28u, 0u, 0u, 0x194u);
}

void bindUiHudPart19B_02edc9d0(u8* mgr, u8* part, u8* layoutPane, u32 tag) {
    bindUiHudPartCommon(mgr, part, layoutPane, tag, 0x13u, 0x1021f7dcu, 0x1021f7d4u, 0x1021f7ccu,
                        0x28u, 0u, 0u, 0x1a0u);
}

void bindUiHudPart19C_02edcaa0(u8* mgr, u8* part, u8* layoutPane, u32 tag) {
    bindUiHudPartCommon(mgr, part, layoutPane, tag, 0x13u, 0x1021f7f8u, 0x1021f7f0u, 0x1021f7e8u,
                        0x28u, 0u, 0u, 0x1acu);
}

void bindUiHudPart26_02edcefc(u8* mgr, u8* part, u8* layoutPane, u32 tag) {
    bindUiHudPartCommon(mgr, part, layoutPane, tag, 0x1au, 0x1021f86cu, 0x1021f85cu, 0x1021f864u,
                        0x30u, 0u, 0u, 0x1f4u);
}

void bindUiHudPart27_02edcfcc(u8* mgr, u8* part, u8* layoutPane, u32 tag) {
    bindUiHudPartCommon(mgr, part, layoutPane, tag, 0x1bu, 0x1021f888u, 0x1021f880u, 0x1021f878u,
                        0x28u, 0u, 0u, 0x200u);
}

void updateShopPreviewCamera_02fb2598(u8* screen) {
    callVoid(readGuestU32(readU32(screen + 0x0cu) + 0x104u), screen);
    callVoid(0x02e83b0cu, screen + 0x22e8u);
    if (readPtr(screen + 0x2358u) == nullptr && readPtr(screen + 0x241cu) == nullptr) {
        botw::GuestLocal<std::array<u8, 32>> buf;
        u8* base = buf.ptr()->data();
        u8* vecA = base + 0x00u;
        u8* vecOut = base + 0x0cu;
        u8* vecB = base + 0x14u;

        callVoid(0x02fb2014u, vecA, screen);
        callVoid(0x02fb2468u, screen, vecOut, vecA, 1u, readGuestF32(0x1046acfcu),
                 readGuestF32(0x102412b4u));
        callVoid(0x02e8410cu, screen + 0x22e8u, vecOut);
        writeU32(vecB + 0x00u, readU32(vecA + 0x00u));
        writeU32(vecB + 0x04u, readU32(vecA + 0x04u));
        writeU32(vecB + 0x08u, readU32(vecA + 0x08u));
        callVoid(0x02fb23d4u, screen, vecB, readGuestF32(0x1046acecu), readGuestF32(0x1046ace8u));
        callVoid(0x02e8421cu, screen + 0x22e8u);
    }
}

void startWorkerThreadA0_030c90b4(u8* task) { startWorkerThreadGroupA(task, 0x030c900cu); }

void startWorkerThreadA1_030c94c0(u8* task) { startWorkerThreadGroupA(task, 0x030c9418u); }

void startWorkerThreadA2_030c9904(u8* task) { startWorkerThreadGroupA(task, 0x030c985cu); }

void startWorkerThreadB0_030d78e0(u8* task) { startWorkerThreadGroupB(task, 0x030d78a4u); }

void startWorkerThreadB1_030d7e0c(u8* task) { startWorkerThreadGroupB(task, 0x030d7dc0u); }

void startWorkerThreadB2_030d8598(u8* task) { startWorkerThreadGroupB(task, 0x030d854cu); }

void dispatchUiScreenName_02ec9aec(u8* screen) {
    botw::GuestLocal<std::array<u8, 84>> buf;
    u8* base = buf.ptr()->data();
    u8* srcSafe = base + 0x00u;
    u8* dstStr = base + 0x08u;
    u8* charBuf = base + 0x14u;

    writePtr(dstStr + 0x00u, charBuf);
    writeU32(dstStr + 0x04u, 0x10263950u);
    writeU32(dstStr + 0x08u, 0x40u);
    callVoid(0x030b0fbcu, dstStr);
    writeU8(readPtr(dstStr + 0x00u), readGuestU8(0x10263a00u));
    writeU32(dstStr + 0x04u, 0x1021c094u);
    writePtr(srcSafe + 0x00u, screen + 0x10u);
    writeU32(srcSafe + 0x04u, 0x10263930u);
    callVoid(0x030b0fbcu, dstStr);
    u8* dstBuf = readPtr(dstStr + 0x00u);
    callVoid(readGuestU32(readU32(srcSafe + 0x04u) + 0x1cu), srcSafe);
    callVoid(0x030b45d4u, dstBuf, readU32(dstStr + 0x08u), readPtr(srcSafe + 0x00u), 0xffffffffu);
    callVoid(0x02e1915cu, dstStr, 0u);
    callVoid(0x02e190f4u, 1u, 0u);
}

u32 getSaveFileStat_030957bc(u8* mgr, u8* outSize, u8* pathSafe) {
    botw::GuestLocal<std::array<u8, 2792>> buf;
    u8* base = buf.ptr()->data();
    u8* statBuf = base + 0x00u;
    u8* cmdBlock = base + 0x64u;

    callVoid(0x04004ed8u, cmdBlock);
    u8* client = callPtr(0x0309519cu, mgr);
    callVoid(readGuestU32(readU32(pathSafe + 0x04u) + 0x1cu), pathSafe);
    const s32 rc = callS32(0x04004c50u, client, cmdBlock, readU8(mgr + 0x6cu),
                           readPtr(pathSafe + 0x00u), statBuf, 0x88u);
    writeS32(mgr + 0x54u, rc);
    if (rc == 0) {
        writeU32(outSize, readU32(statBuf + 0x10u));
        return 1u;
    }
    return 0u;
}

u32 shrinkLastHeapAlloc_030a6bc0(u8* heap) {
    u8* block = callPtr(0x030a6a98u, heap);
    if (block != nullptr) {
        const u32 freeSize = readU32(heap + 0x20u) - (static_cast<u32>(readU16(block + 0x0au)) +
                                                      readU32(block + 0x0cu) + 0x10u);
        callVoid(0x0308e808u, block + readU32(heap + 0xa4u));
        writeS32(heap + 0xa0u, readS32(heap + 0xa0u) - 1);
        u8* subHeap = readPtr(heap + 0x24u);
        u8* newPtr = callPtr(readGuestU32(readU32(subHeap + 0x0cu) + 0x44u), subHeap,
                             readPtr(heap + 0x1cu), freeSize);
        if (newPtr != nullptr) {
            writeU32(heap + 0x20u, freeSize);
            callVoid(0x04005140u);
            writePtr(heap + 0x1cu, newPtr);
            return freeSize;
        }
    }
    return readU32(heap + 0x20u);
}

void dispatchUiActionEvent_030dca5c(u8* target, u32 eventId, const u8* eventName) {
    botw::GuestLocal<std::array<u8, 48>> msgBuf;
    u8* msg = msgBuf.ptr()->data();
    writeU32(msg + 0x00u, 0x10263a00u);
    writeU32(msg + 0x04u, 0x10263910u);
    writeU32(msg + 0x28u, 0u);
    writeU32(msg + 0x18u, 0u);
    writeU32(msg + 0x14u, 0u);
    writeU32(msg + 0x1cu, 0u);
    writeU8(msg + 0x21u, 1u);
    writeU32(msg + 0x08u, 0u);
    writeU8(msg + 0x20u, 1u);
    writeU32(msg + 0x24u, 0u);
    writeU8(msg + 0x2cu, 0u);
    writeU32(msg + 0x0cu, 0u);
    writeU32(msg + 0x10u, 0u);
    callVoid(0x030b0cb8u, msg, eventName);
    writeU32(msg + 0x10u, eventId);
    writeU32(msg + 0x14u, 0x20u);
    u8* res = callPtr(0x03098e20u, readGuestPtr(0x1046c86cu), msg);
    callVoid(readGuestU32(readU32(target) + 0x0cu), target, eventId, res, readU32(msg + 0x24u));
}

void clearActorFormFlagsB_02b443d4(u8* unit) {
    clearActorFormFlagsCommon(unit, 0x101ae6f8u, 0x23u, 0x29u);
}

void updateUiTimerOverlay_02e8580c(u8* overlay) {
    if (readGuestU8(0x10469876u) == 0u) {
        return;
    }
    const f64 val = callF64(readGuestU32(readU32(overlay + 0x74u) + 0x34u), overlay);
    if (!(val > static_cast<f64>(readGuestF32(0x10469870u)))) {
        writeGuestU8(0x10469876u, 0u);
        return;
    }
    writeGuestU8(0x10469875u, 1u);
    writeU32(overlay + 0x78u, 0u);
    writeU16(overlay + 0x68u, 0u);
    writeU32(overlay + 0x6cu, 0x02e84b2cu);
    writePtr(overlay + 0x70u, overlay + 0x7cu);
    writeU16(overlay + 0x6au, 0xffffu);
    callVoid(0x02e83ee0u, overlay, 0u);
}

void bindUiPaneEntry_02e92d2c(u8* pane, u8* entry) {
    botw::GuestLocal<std::array<u8, 8>> pairBuf;
    u8* pair = pairBuf.ptr()->data();
    const u32 handle = callU32(0x02e92cacu, readGuestPtr(0x104698f8u), readU32(entry + 0x30u));
    writeU32(pair + 0x04u, handle);
    writeU32(pair + 0x00u, handle);
    callVoid(0x02e92268u, pane, pair);
    writeU32(pane + 0x10u, callU32(0x02e92cb4u, readGuestPtr(0x104698f8u), readU32(entry + 0x30u)));
    writeU32(pane + 0x14u, callU32(0x02e92cf4u, readGuestPtr(0x104698f8u), readU32(entry + 0x30u)));
    callVoid(readGuestU32(readU32(pane + 0x3cu) + 0xbcu), pane, entry + 0x20u);
    writePtr(pane + 0x44u, entry);
    if (readU32(entry + 0x04u) == 0u) {
        writeU32(pane + 0x2cu, readU32(pane + 0x2cu) & 0xfffff7ffu);
    } else {
        writeU32(pane + 0x2cu, readU32(pane + 0x2cu) | 0x800u);
    }
}

void bindPictureBookText_02f72750(const u8* screen, u32 entryId) {
    u8* prefixSafe = guestPtr(0x10534460u);
    callVoid(readGuestU32(readU32(prefixSafe + 0x04u) + 0x1cu), prefixSafe);

    botw::GuestLocal<std::array<u8, 228>> buf;
    u8* base = buf.ptr()->data();
    u8* outSafe = base + 0x00u;
    u8* fmtA = base + 0x08u;
    u8* fmtB = base + 0x54u;

    callVoid(0x02f79ea4u, fmtA, guestPtr(0x102316d8u), readPtr(prefixSafe + 0x00u));
    callVoid(0x02f79b34u, fmtB, guestPtr(0x102316d0u), entryId);
    callVoid(0x03a38bf4u, outSafe);
    if (callS32(0x03082c70u, fmtA, fmtB, outSafe) == 0) {
        callVoid(0x03082d88u, readPtr(screen), guestPtr(0x10534430u), outSafe);
    }
}

void dispatchActorMessage60_02b60d20(const u8* actor, u32 argA, u32 argB) {
    const u8* sub = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    const u8* arr = readPtr(sub + 0x244u);
    if (readU32(sub + 0x240u) > 0x3cu) {
        arr += 0xf0u;
    }
    u8* entry = readPtr(arr);
    u8* strSafe = entry + 0x4cu;
    if (readU8(readPtr(strSafe + 0x00u)) != readGuestU8(0x10263a00u)) {
        callVoid(readGuestU32(readU32(strSafe + 0x04u) + 0x1cu), strSafe);
        callVoid(0x037b5e8cu, readGuestPtr(0x1047c2b8u), readPtr(strSafe + 0x00u),
                 readPtr(readGuestPtr(0x10463f6cu) + 0x10u), argA, argB, 0u, 1u);
    }
}

void bindUiHudPart1_02edba14(u8* mgr, u8* part, u8* layoutPane, u32 tag) {
    bindUiHudPartCommon(mgr, part, layoutPane, tag, 1u, 0x1021f61cu, 0x1021f614u, 0u, 0u, 0u, 0u,
                        0xb0u);
}

void bindUiHudPart5_02edbe5c(u8* mgr, u8* part, u8* layoutPane, u32 tag) {
    bindUiHudPartCommon(mgr, part, layoutPane, tag, 5u, 0x1021f6a0u, 0x1021f698u, 0u, 0u, 0u, 0u,
                        0xecu);
}

void bindUiHudPart6_02edbf14(u8* mgr, u8* part, u8* layoutPane, u32 tag) {
    bindUiHudPartCommon(mgr, part, layoutPane, tag, 6u, 0x1021f6b4u, 0x1021f6acu, 0u, 0u, 0u, 0u,
                        0xf8u);
}

void bindUiHudPart11_02edc35c(u8* mgr, u8* part, u8* layoutPane, u32 tag) {
    bindUiHudPartCommon(mgr, part, layoutPane, tag, 0x0bu, 0x1021f738u, 0x1021f730u, 0u, 0u, 0u, 0u,
                        0x134u);
}

void bindUiHudPart12_02edc414(u8* mgr, u8* part, u8* layoutPane, u32 tag) {
    bindUiHudPartCommon(mgr, part, layoutPane, tag, 0x0cu, 0x1021f74cu, 0x1021f744u, 0u, 0u, 0u, 0u,
                        0x140u);
}

void bindUiHudPart13_02edc4cc(u8* mgr, u8* part, u8* layoutPane, u32 tag) {
    bindUiHudPartCommon(mgr, part, layoutPane, tag, 0x0du, 0x1021f760u, 0x1021f758u, 0u, 0u, 0u, 0u,
                        0x14cu);
}

u32 tryGetActorPosById_02e5a7a0(u32 actorId, u8* outVec3) {
    u8* actor = callPtr(0x0378de50u, actorId, 0u, 0u);
    if (readGuestS32(0x10485cd8u) == 0) {
        writeGuestS32(0x10485cd8u, 1);
        writeGuestU32(0x10485cdcu, 0x102161d8u);
    }
    if (actor == nullptr ||
        callS32(readGuestU32(readU32(actor + 0xe8u) + 0x0cu), actor, guestPtr(0x10485cdcu)) == 0) {
        return 0u;
    }
    writeF32(outVec3 + 0x00u, readF32(actor + 0x2c8u));
    writeF32(outVec3 + 0x04u, readF32(actor + 0x2ccu));
    writeF32(outVec3 + 0x08u, readF32(actor + 0x2d0u));
    return 1u;
}

BOTW_EXPORT(0x02d8afb8, &uking::ui::resetUiActorOverlay_02d8afb8);
BOTW_EXPORT(0x02fa5a18, &uking::ui::setShopPaneText_02fa5a18);
BOTW_EXPORT(0x02ddfbd4, &uking::ui::loadUiResourcePath_02ddfbd4);
BOTW_EXPORT(0x02edbacc, &uking::ui::bindUiHudPart2_02edbacc);
BOTW_EXPORT(0x02edbbb0, &uking::ui::bindUiHudPart17_02edbbb0);
BOTW_EXPORT(0x02edbc94, &uking::ui::bindUiHudPart3_02edbc94);
BOTW_EXPORT(0x02edbd78, &uking::ui::bindUiHudPart4_02edbd78);
BOTW_EXPORT(0x02edbfcc, &uking::ui::bindUiHudPart7_02edbfcc);
BOTW_EXPORT(0x02edc0b0, &uking::ui::bindUiHudPart8_02edc0b0);
BOTW_EXPORT(0x02edc194, &uking::ui::bindUiHudPart9_02edc194);
BOTW_EXPORT(0x02edc278, &uking::ui::bindUiHudPart10_02edc278);
BOTW_EXPORT(0x02edc6f4, &uking::ui::bindUiHudPart16_02edc6f4);
BOTW_EXPORT(0x0301d53c, &uking::ui::setScreenLabel_0301d53c);
BOTW_EXPORT(0x030aa57c, &uking::ui::initStaticMessageBuffer_030aa57c);
BOTW_EXPORT(0x02b418c4, &uking::ui::showDebugBanner_02b418c4);
BOTW_EXPORT(0x0306ce04, &uking::ui::lookupPouchTagOrDefault_0306ce04);
BOTW_EXPORT(0x02c747b0, &uking::ui::startPlayerSubAction_02c747b0);
BOTW_EXPORT(0x02e3feec, &uking::ui::getUiActiveLabel_02e3feec);
BOTW_EXPORT(0x02edd134, &uking::ui::bindUiHudPart29_02edd134);
BOTW_EXPORT(0x02e99b40, &uking::ui::updateUiMarkerLabel_02e99b40);
BOTW_EXPORT(0x02edc900, &uking::ui::bindUiHudPart19A_02edc900);
BOTW_EXPORT(0x02edc9d0, &uking::ui::bindUiHudPart19B_02edc9d0);
BOTW_EXPORT(0x02edcaa0, &uking::ui::bindUiHudPart19C_02edcaa0);
BOTW_EXPORT(0x02edcefc, &uking::ui::bindUiHudPart26_02edcefc);
BOTW_EXPORT(0x02edcfcc, &uking::ui::bindUiHudPart27_02edcfcc);
BOTW_EXPORT(0x02fb2598, &uking::ui::updateShopPreviewCamera_02fb2598);
BOTW_EXPORT(0x030c90b4, &uking::ui::startWorkerThreadA0_030c90b4);
BOTW_EXPORT(0x030c94c0, &uking::ui::startWorkerThreadA1_030c94c0);
BOTW_EXPORT(0x030c9904, &uking::ui::startWorkerThreadA2_030c9904);
BOTW_EXPORT(0x030d78e0, &uking::ui::startWorkerThreadB0_030d78e0);
BOTW_EXPORT(0x030d7e0c, &uking::ui::startWorkerThreadB1_030d7e0c);
BOTW_EXPORT(0x030d8598, &uking::ui::startWorkerThreadB2_030d8598);
BOTW_EXPORT(0x02ec9aec, &uking::ui::dispatchUiScreenName_02ec9aec);
BOTW_EXPORT(0x030957bc, &uking::ui::getSaveFileStat_030957bc);
BOTW_EXPORT(0x030a6bc0, &uking::ui::shrinkLastHeapAlloc_030a6bc0);
BOTW_EXPORT(0x030dca5c, &uking::ui::dispatchUiActionEvent_030dca5c);
BOTW_EXPORT(0x02b43f28, &uking::ui::clearActorFormFlagsA_02b43f28);
BOTW_EXPORT(0x02b443d4, &uking::ui::clearActorFormFlagsB_02b443d4);
BOTW_EXPORT(0x02e8580c, &uking::ui::updateUiTimerOverlay_02e8580c);
BOTW_EXPORT(0x02e92d2c, &uking::ui::bindUiPaneEntry_02e92d2c);
BOTW_EXPORT(0x02f72750, &uking::ui::bindPictureBookText_02f72750);
BOTW_EXPORT(0x02b60d20, &uking::ui::dispatchActorMessage60_02b60d20);
BOTW_EXPORT(0x02edba14, &uking::ui::bindUiHudPart1_02edba14);
BOTW_EXPORT(0x02edbe5c, &uking::ui::bindUiHudPart5_02edbe5c);
BOTW_EXPORT(0x02edbf14, &uking::ui::bindUiHudPart6_02edbf14);
BOTW_EXPORT(0x02edc35c, &uking::ui::bindUiHudPart11_02edc35c);
BOTW_EXPORT(0x02edc414, &uking::ui::bindUiHudPart12_02edc414);
BOTW_EXPORT(0x02edc4cc, &uking::ui::bindUiHudPart13_02edc4cc);
BOTW_EXPORT(0x02e5a7a0, &uking::ui::tryGetActorPosById_02e5a7a0);

} // namespace uking::ui
