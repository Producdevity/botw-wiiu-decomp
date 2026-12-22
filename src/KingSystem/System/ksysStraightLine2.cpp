#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u32>>(addr);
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

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) { return *reinterpret_cast<const be<u32>*>(p); }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }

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

[[maybe_unused]] inline void initFixedSafeString(u32 strAddr, u32 dtorNodeAddr) {
    writeGuestU32(strAddr + 0x8u, 0x80u);
    writeGuestU32(strAddr + 0x4u, 0x10263950u);
    writeGuestU32(strAddr + 0x0u, strAddr + 0xcu);
    callVoid(0x030b0fbcu, guestPtr(strAddr));
    writeGuestU8(readGuestU32(strAddr + 0x0u), readGuestU8(0x10263a00u));
    writeGuestU32(strAddr + 0x4u, 0x10291ae4u);
    callVoid(0x0420ce6cu, guestPtr(dtorNodeAddr));
}

[[maybe_unused]] inline u32 getShaderParamFieldPtr(u8* paramHolder, u32 slotIndex) {
    const u32 mgr = readGuestU32(readGuestU32(readGuestU32(0x1047bf14u) + 0x2c0u) + 0x4a4cu);
    const u32 base = readGuestU32(readGuestU32(readU32(paramHolder) + 8u) + 4u);
    const u32 idx = callU32(readGuestU32(readGuestU32(mgr + 0xcf4u) + 0x2cu),
                            guestPtr(mgr + 0xcf0u), slotIndex);
    return base + 0x94u + static_cast<u32>(idx << 2);
}

[[maybe_unused]] inline u32 queryShaderParamIndex(u32 slotIndex) {
    const u32 mgr = readGuestU32(readGuestU32(readGuestU32(0x1047bf14u) + 0x2c0u) + 0x4a4cu);
    return callU32(readGuestU32(readGuestU32(mgr + 0xcf4u) + 0x24u), guestPtr(mgr + 0xcf0u),
                   slotIndex);
}

} // namespace

namespace ksys {

u8* formatActiveSystemName() {
    constexpr u32 kPrimaryObjPtrAddr = 0x1046d3d4u;
    constexpr u32 kSecondaryObjPtrAddr = 0x1046d3d0u;
    constexpr u32 kPrimaryStrAddr = 0x1054c0e0u;
    constexpr u32 kSecondaryStrAddr = 0x1054c16cu;

    const u32 primaryObjInit = readGuestU32(kPrimaryObjPtrAddr);
    if (primaryObjInit != 0u) {
        if (readGuestU32(0x1054c1fcu) == 0u) {
            writeGuestU32(0x1054c1fcu, 1u);
            initFixedSafeString(kPrimaryStrAddr, 0x1046d3b8u);
        }
        const u32 primaryObjA = readGuestU32(kPrimaryObjPtrAddr);
        callVoid(readGuestU32(readGuestU32(primaryObjA + 0x10u) + 0x1cu),
                 guestPtr(primaryObjA + 0xcu));
        const u32 firstPart = readGuestU32(primaryObjA + 0xcu);
        const u32 primaryObjB = readGuestU32(kPrimaryObjPtrAddr);
        callVoid(readGuestU32(readGuestU32(primaryObjB + 0x5cu) + 0x1cu),
                 guestPtr(primaryObjB + 0x58u));
        const u32 secondPart = readGuestU32(primaryObjB + 0x58u);
        callVoid(0x030b0e10u, guestPtr(kPrimaryStrAddr), guestPtr(0x10291db4u), guestPtr(firstPart),
                 guestPtr(secondPart));
        callVoid(readGuestU32(readGuestU32(kPrimaryStrAddr + 0x4u) + 0x1cu),
                 guestPtr(kPrimaryStrAddr));
        return guestPtr(readGuestU32(kPrimaryStrAddr));
    }

    const u32 secondaryObjInit = readGuestU32(kSecondaryObjPtrAddr);
    if (secondaryObjInit == 0u) {
        return guestPtr(0x10291dc4u);
    }

    if (readGuestU32(0x1054c200u) == 0u) {
        writeGuestU32(0x1054c200u, 1u);
        initFixedSafeString(kSecondaryStrAddr, 0x1046d3c4u);
    }
    const u32 secondaryObjA = readGuestU32(kSecondaryObjPtrAddr);
    callVoid(readGuestU32(readGuestU32(secondaryObjA + 0xcu) + 0x1cu),
             guestPtr(secondaryObjA + 0x8u));
    const u32 firstPart = readGuestU32(secondaryObjA + 0x8u);
    const u32 secondaryObjB = readGuestU32(kSecondaryObjPtrAddr);
    callVoid(readGuestU32(readGuestU32(secondaryObjB + 0x58u) + 0x1cu),
             guestPtr(secondaryObjB + 0x54u));
    const u32 secondPart = readGuestU32(secondaryObjB + 0x54u);
    callVoid(0x030b0e10u, guestPtr(kSecondaryStrAddr), guestPtr(0x10291db4u), guestPtr(firstPart),
             guestPtr(secondPart));
    callVoid(readGuestU32(readGuestU32(kSecondaryStrAddr + 0x4u) + 0x1cu),
             guestPtr(kSecondaryStrAddr));
    return guestPtr(readGuestU32(kSecondaryStrAddr));
}

void setupShaderAssignDrawCallback(u8* self, u8* paramHolder, u32 callParam2, u32 callParam3) {
    if (readU32(self + 0x5320u) == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x74>> ctx;
    u8* ctxPtr = ctx.ptr()->data();

    writeU32(ctxPtr + 0x00u, readU32(paramHolder));
    writeU32(ctxPtr + 0x04u, callParam2);
    writeU32(ctxPtr + 0x08u, callParam3);
    writeU32(ctxPtr + 0x0cu, getShaderParamFieldPtr(paramHolder, 7u));
    writeU32(ctxPtr + 0x10u, getShaderParamFieldPtr(paramHolder, 8u));
    writeU32(ctxPtr + 0x14u, getShaderParamFieldPtr(paramHolder, 6u));
    writeU32(ctxPtr + 0x18u, getShaderParamFieldPtr(paramHolder, 10u));
    writeU32(ctxPtr + 0x1cu, toGuestAddr(ctxPtr + 0x24u));
    writeU32(ctxPtr + 0x20u, readGuestU32(readGuestU32(readU32(paramHolder)) + 0x14u));
    writeU32(ctxPtr + 0x24u, 0x10305cccu);
    writeU32(ctxPtr + 0x28u, toGuestAddr(ctxPtr + 0x34u));
    writeU32(ctxPtr + 0x2cu, 0x0000ffffu);
    writeU32(ctxPtr + 0x30u, 0x036d2560u);

    callVoid(0x04004fd8u, ctxPtr + 0x34u, 0u, 0x40u);

    const u32 slot9 = queryShaderParamIndex(9u);
    const u32 slot7 = queryShaderParamIndex(7u);
    const u32 slot8 = queryShaderParamIndex(8u);

    writeGuestU32(toGuestAddr(ctxPtr + 0x34u) + static_cast<u32>(slot9 << 2),
                  readU32(self + 4u) + 0x228u);

    callVoid(0x036cb998u, self, guestPtr(readU32(paramHolder + 0u)),
             guestPtr(readU32(paramHolder + 4u)), callParam3);
    callVoid(0x036cbb3cu, self, ctxPtr);

    u8* shaderRes = callPtr(0x0399e810u, guestPtr(readGuestU32(readU32(paramHolder) + 4u)));
    const u32 mgrData0 = readGuestU32(readGuestU32(0x1047bf14u) + 0x2c0u) + 0x4a54u;
    callVoid(0x03a64944u, shaderRes, slot9, guestPtr(mgrData0));
    const u32 mgrData1 = readGuestU32(readGuestU32(0x1047bf14u) + 0x2c0u) + 0x4a54u;
    callVoid(0x03a64944u, shaderRes, slot7, guestPtr(mgrData1));
    const u32 mgrData2 = readGuestU32(readGuestU32(0x1047bf14u) + 0x2c0u) + 0x4a54u;
    callVoid(0x03a64944u, shaderRes, slot8, guestPtr(mgrData2));
}

BOTW_EXPORT(0x031d3c64, &formatActiveSystemName);
BOTW_EXPORT(0x036cc360, &setupShaderAssignDrawCallback);

} // namespace ksys
