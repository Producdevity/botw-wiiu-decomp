#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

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
    return *botw::guest_to_host<be<u32>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<f32>>(addr);
#else
    (void)addr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<f64>>(addr);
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

[[maybe_unused]] inline u32 guestAddrOf(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(p);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(p));
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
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

[[maybe_unused]] inline s16 readS16(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *reinterpret_cast<const be<s16>*>(p);
#else
    (void)p;
    return 0;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *reinterpret_cast<const be<u32>*>(p);
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *reinterpret_cast<const be<s32>*>(p);
#else
    (void)p;
    return 0;
#endif
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *reinterpret_cast<const be<f32>*>(p);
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

[[maybe_unused]] inline void writeS16(u8* p, s16 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<s16>*>(p) = val;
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

struct GuestSafeString {
    be<u32> cstr;
    be<u32> vtable;
};
BOTW_CHECK_SIZE(GuestSafeString, 0x08);

template <size_t N> struct GuestBufferedSafeString {
    be<u32> cstr;
    be<u32> vtable;
    be<u32> bufferSize;
    std::array<u8, N> buf;
};

struct GuestLayoutLoadFlags {
    be<u8> flag0;
    be<u8> flag1;
};
BOTW_CHECK_SIZE(GuestLayoutLoadFlags, 0x02);

struct GuestVector3f {
    be<f32> x;
    be<f32> y;
    be<f32> z;
};
BOTW_CHECK_SIZE(GuestVector3f, 0x0c);

struct GuestActorLinkHandle {
    be<u8> flag0;
    std::array<u8, 3> pad1;
    be<u32> actorPtr;
    be<u8> flag8;
    std::array<u8, 3> pad9;
};
BOTW_CHECK_SIZE(GuestActorLinkHandle, 0x0c);

struct GuestActorSearchArgs {
    be<u32> outActor;
    be<s16> tagA;
    be<s16> tagB;
    be<u32> helperFnA;
    be<u32> outFlag;
    GuestSafeString nameStr;
    be<u32> keyTag;
    be<u32> bufPtr;
    be<s16> pairA;
    be<s16> pairB;
    be<u32> helperFnB;
    std::array<u8, 52> workBuf;
};
BOTW_CHECK_OFFSET(GuestActorSearchArgs, outFlag, 0x0c);
BOTW_CHECK_OFFSET(GuestActorSearchArgs, nameStr, 0x10);
BOTW_CHECK_OFFSET(GuestActorSearchArgs, keyTag, 0x18);
BOTW_CHECK_OFFSET(GuestActorSearchArgs, workBuf, 0x28);

template <size_t N>
[[maybe_unused]] inline void
initBufferedSafeString(botw::GuestLocal<GuestBufferedSafeString<N>>& str, u32 customVtable) {
#if BOTW_GUEST_LAYOUT
    str->cstr = botw::host_to_guest(str->buf.data());
#else
    str->cstr = 0u;
#endif
    str->vtable = 0x10263950u;
    str->bufferSize = static_cast<u32>(N);
    callVoid(0x030b0fbcu, str.ptr());
    writeU8(guestPtr(static_cast<u32>(str->cstr)), readGuestU8(0x10263a00u));
    str->vtable = customVtable;
}

[[maybe_unused]] inline f64 packedUintToDouble(u32 val) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | static_cast<u64>(val);
    return std::bit_cast<f64>(bits);
}

[[maybe_unused]] inline s32 floatToIntTrunc(f32 val) {
    if (std::isnan(val) || val < -2147483648.0f) {
        return static_cast<s32>(0x80000000u);
    }
    if (val >= 2147483648.0f) {
        return 0x7fffffff;
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] inline void loadUiScreenLayout(u8* screen, u8* nameStr, u8* argObj, u32 vtableAddr,
                                                u32 getterFnAddr) {
    botw::GuestLocal<std::array<be<u32>, 4>> handler;
    callVoid(0x02f878ccu, handler.ptr()->data(), readPtr(screen + 0x1cu), screen + 0x20u,
             screen + 0x2cu);
    (*handler.ptr())[0] = vtableAddr;

    botw::GuestLocal<GuestSafeString> layoutName;
    layoutName->cstr = callU32(readGuestU32(readU32(screen + 0x0cu) + 0x84u), screen);
    layoutName->vtable = 0x10263910u;

    u8* foundInfo = callPtr(0x03a37ec0u, readGuestPtr(0x1047e628u), layoutName.ptr());
    botw::GuestLocal<std::array<u8, 16>> resHandle;
    callVoid(0x03a3b2f4u, resHandle.ptr()->data(), foundInfo, readPtr(screen + 0x40u));

    callVoid(readGuestU32(readU32(nameStr + 4u) + 0x1cu), nameStr);

    botw::GuestLocal<GuestLayoutLoadFlags> flags;
    flags->flag0 = 1u;
    flags->flag1 = 0u;

    callVoid(0x03c543b8u, readPtr(screen + 0x18u), readPtr(nameStr), argObj, handler.ptr()->data(),
             resHandle.ptr()->data(), flags.ptr());

    u8* layoutObj = callPtr(getterFnAddr, handler.ptr()->data());
    callVoid(0x03607a34u, screen, layoutObj);
    callVoid(0x02f87950u, handler.ptr()->data(), 0u);
}

[[maybe_unused]] inline u8* resolveActorLink(u8* linkRef, u32 rttiStringAddr,
                                             botw::GuestLocal<GuestActorLinkHandle>& handle) {
    u8* lockObj = callPtr(0x0378d87cu, readPtr(linkRef));
    u8* actor = callPtr(0x0378d8dcu, readPtr(linkRef), readU32(linkRef + 4u), readU8(linkRef + 8u));
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, rttiStringAddr);
        }
        if (callU32(readGuestU32(readU32(actor + 0xe8u) + 0x0cu), actor, guestPtr(0x10485cdcu)) ==
            0u) {
            actor = nullptr;
        }
        callVoid(0x031f9dc0u, handle.ptr(), actor);
    }
    return lockObj;
}

[[maybe_unused]] inline void applyMasterSwordEquip(u8* action, u32 rttiStringAddr) {
    u8* player = readPtr(action);
    writeU32(player + 0x844u, readU32(player + 0x844u) | 0x02000000u);
    callVoid(0x0200816cu, player, 0u);

    u8* equipMgr = callPtr(readGuestU32(readU32(player + 0xe8u) + 0x314u), player);
    u8* sword = callPtr(0x033bccd8u, equipMgr, 3u);

    if (readGuestU32(0x10486440u) == 0u) {
        writeGuestU32(0x10486440u, 1u);
        writeGuestU32(0x104864a4u, rttiStringAddr);
    }
    if (sword == nullptr ||
        callU32(readGuestU32(readU32(sword + 0xe8u) + 0x0cu), sword, guestPtr(0x104864a4u)) == 0u) {
        sword = nullptr;
    }

    callVoid(0x020081acu, readPtr(action), 3u, guestPtr(0x10549dd0u), 0u, 0u, 0u, 0u);
    u8* curEquipMgr =
        callPtr(readGuestU32(readU32(readPtr(action) + 0xe8u) + 0x314u), readPtr(action));
    writeU8(curEquipMgr + 0x3cu, 1u);

    if (sword != nullptr) {
        callVoid(readGuestU32(readU32(readPtr(action) + 0xe8u) + 0x524u), readPtr(action), 0u,
                 sword, 1u, 1u);
        writeU32(readPtr(action) + 0x914u, readU32(sword + 0x938u));
        callVoid(0x02d98c1cu, readPtr(action), 1u);
        u8* subObj = readPtr(readPtr(action) + 0x394u);
        callVoid(0x03713120u, subObj, 0x42u, 0x24u, 0u, 0u);
        callVoid(0x03713120u, readPtr(readPtr(action) + 0x394u), 0x42u, 0x25u, 1u, 0u);
    }
}

[[maybe_unused]] inline s32 setUiGameDataValue(u32 value, u8* flagName, u32 recordFlag,
                                               u32 fallbackFnAddr, u32 setterFnAddr,
                                               u32 tagStrAddr) {
    u8* mgr = readGuestPtr(0x1046d5b0u);
    if (mgr == nullptr) {
        return 0;
    }
    if (recordFlag == 0u) {
        return callS32(fallbackFnAddr, mgr, value, flagName);
    }

    botw::GuestLocal<GuestSafeString> tagStr;
    tagStr->cstr = tagStrAddr;
    tagStr->vtable = 0x10263910u;
    callVoid(0x032002d4u, mgr, 1u, tagStr.ptr());

    writeU32(mgr + 0x730u, readU32(mgr + 0x730u) | 0x800u);
    if (readU8(mgr + 0x706u) != 0u) {
        return 0;
    }

    const s32 ok =
        callS32(setterFnAddr, readPtr(mgr + 0x6fcu), value, flagName, readU8(mgr + 0x704u), 1u, 1u);
    if (ok != 0 && readU8(mgr + 0x705u) != 0u) {
        callVoid(setterFnAddr, readPtr(mgr + 0x700u), value, flagName, readU8(mgr + 0x704u), 1u,
                 1u);
    }
    return ok;
}

} // namespace

namespace uking::ui {

void loadUiScreenLayoutG(u8* screen, u8* nameStr, u8* argObj) {
    loadUiScreenLayout(screen, nameStr, argObj, 0x10243908u, 0x02fc77e4u);
}

void loadUiScreenLayoutH(u8* screen, u8* nameStr, u8* argObj) {
    loadUiScreenLayout(screen, nameStr, argObj, 0x10244d6cu, 0x02fcec9cu);
}

void loadUiScreenLayoutI(u8* screen, u8* nameStr, u8* argObj) {
    loadUiScreenLayout(screen, nameStr, argObj, 0x102490b8u, 0x02fe0a60u);
}

void loadUiScreenLayoutJ(u8* screen, u8* nameStr, u8* argObj) {
    loadUiScreenLayout(screen, nameStr, argObj, 0x1024aaf4u, 0x02febe20u);
}

void loadUiScreenLayoutK(u8* screen, u8* nameStr, u8* argObj) {
    loadUiScreenLayout(screen, nameStr, argObj, 0x10250bbcu, 0x03010980u);
}

void loadUiScreenLayoutL(u8* screen, u8* nameStr, u8* argObj) {
    loadUiScreenLayout(screen, nameStr, argObj, 0x10252b68u, 0x0301bd34u);
}

void loadUiScreenLayoutM(u8* screen, u8* nameStr, u8* argObj) {
    loadUiScreenLayout(screen, nameStr, argObj, 0x10253544u, 0x030202c8u);
}

void loadUiScreenLayoutN(u8* screen, u8* nameStr, u8* argObj) {
    loadUiScreenLayout(screen, nameStr, argObj, 0x10253c40u, 0x030217d4u);
}

void initUiStaticStringGlobals() {
    writeGuestU32(0x10528bf0u, 0u);
    writeGuestU32(0x10528bdcu, 0x10263910u);
    writeGuestU32(0x10528bd8u, 0x101ee190u);
    writeGuestU32(0x10528bf4u, readGuestU32(0x101ee188u));
    writeGuestU32(0x10528becu, 0x10263910u);
    writeGuestU32(0x10528be4u, 0x10263910u);
    writeGuestU32(0x10528be0u, 0x101ee1b8u);
    writeGuestU32(0x10528be8u, 0x101ee1d8u);
    writeGuestU32(0x10528bfcu, 0x008004efu);
    writeGuestU32(0x10528c00u, 0x10528c0cu);
    writeGuestU32(0x10528c04u, 0x10263950u);
    writeGuestU32(0x10528c08u, 0x100u);
    writeGuestU32(0x10528bf8u, readGuestU32(0x101ee18cu));

    callVoid(0x030b0fbcu, guestPtr(0x10528c00u));
    writeU8(readGuestPtr(0x10528c00u), readGuestU8(0x10263a00u));
    writeGuestU32(0x10528c04u, 0x101ee0e4u);
    callVoid(0x0420ce6cu, guestPtr(0x104640b4u));
}

void resetUiShopEntryInfo(u8* entry) {
    const u8 nul = readGuestU8(0x10263a00u);
    writeU8(readPtr(entry + 0x000u), nul);
    writeU8(readPtr(entry + 0x04cu), nul);
    writeU8(readPtr(entry + 0x098u), nul);
    callVoid(0x030b0e10u, entry + 0x0e4u, guestPtr(0x10217bc4u));
    writeU8(readPtr(entry + 0x130u), nul);
    writeU8(readPtr(entry + 0x17cu), nul);
    writeU32(entry + 0x1c8u, 0u);
    writeU8(readPtr(entry + 0x1ccu), nul);
    writeU32(entry + 0x220u, 1u);
    writeU32(entry + 0x218u, 3u);
    writeU32(entry + 0x21cu, 0u);
    writeU32(entry + 0x224u, 1u);
    writeU32(entry + 0x228u, readGuestU32(0x1052b028u));
    writeU32(entry + 0x22cu, readGuestU32(0x1052b02cu));
    const u32 defaultA = readGuestU32(0x10549db0u);
    const u32 defaultB = readGuestU32(0x10549db4u);
    writeU32(entry + 0x230u, defaultA);
    writeU32(entry + 0x234u, defaultB);
    writeU32(entry + 0x238u, defaultA);
    writeU32(entry + 0x23cu, defaultB);
    writeU32(entry + 0x240u, defaultA);
    writeU8(entry + 0x24cu, 0u);
    writeU8(entry + 0x24du, 1u);
    writeU8(entry + 0x249u, 0u);
    writeU8(entry + 0x24bu, 1u);
    writeU8(entry + 0x248u, 0u);
    writeU8(entry + 0x24au, 1u);
    writeU32(entry + 0x250u, 0u);
    writeU32(entry + 0x244u, defaultB);
}

void syncUiShopEntryByName(u8* self, u8* nameStr) {
    callVoid(readGuestU32(readU32(nameStr + 4u) + 0x1cu), nameStr);
    if (callU32(0x0310e844u, readGuestPtr(0x1046ca84u), readPtr(nameStr), 0x30a3552eu) == 0u) {
        return;
    }

    callVoid(0x030bb668u, self + 0x10u);

    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = 0x1021b6a0u;
    keyStr->vtable = 0x10263910u;
    callVoid(0x034de3d0u, readGuestPtr(0x1046fefcu), keyStr.ptr(), nameStr);

    u8* entryData = callPtr(0x02eae914u, nameStr, 0u);
    callVoid(0x02eb3df0u, self, nameStr, entryData, self + 0x4cu, 1u, 0u, 0u, 0u);
    callVoid(0x02eb58a8u, self, nameStr);
    callVoid(0x02eb3764u, self, self + 0x4cu);
    callVoid(0x030bb69cu, self + 0x10u);
}

void getUiBoneWorldPosition(u8* outPos, u8* actorObj, u8* suffixArg) {
    botw::GuestLocal<GuestBufferedSafeString<32>> boneName;
    initBufferedSafeString(boneName, 0x101ac4c0u);
    callVoid(0x030b0e10u, boneName.ptr(), guestPtr(0x101ac558u), suffixArg);

    u8* prefixStr = callPtr(0x033a430cu);
    callVoid(readGuestU32(readU32(prefixStr + 4u) + 0x1cu), prefixStr);
    callVoid(readGuestU32(static_cast<u32>(boneName->vtable) + 0x1cu), boneName.ptr());

    u8* boneObj = callPtr(0x037a7f44u, actorObj, readPtr(prefixStr),
                          guestPtr(static_cast<u32>(boneName->cstr)));
    if (boneObj != nullptr) {
        botw::GuestLocal<GuestVector3f> pos;
        callVoid(0x034895d0u, pos.ptr(), boneObj);
        writeF32(outPos + 0u, static_cast<f32>(pos->x));
        writeF32(outPos + 4u, static_cast<f32>(pos->y));
        writeF32(outPos + 8u, static_cast<f32>(pos->z));
    }
}

void enterUiPauseOverlayState() {
    callVoid(0x02daae94u, readGuestPtr(0x10463fe8u));
    callVoid(0x037ffec0u, readGuestPtr(0x1047c3d8u), 1u, 0u);
    callVoid(0x03179ea4u, readGuestPtr(0x1046ce60u), 1u);
    callVoid(0x031755a4u, readGuestPtr(0x1046ce48u), 1u);
    writeU8(readGuestPtr(0x1047b444u) + 0x6b4u, 1u);
    callVoid(0x0378f1b0u, readGuestPtr(0x1047c244u), 0x7fu);
    writeU8(readGuestPtr(0x1047c244u) + 0x113u, 1u);

    u8* eventMgr = readGuestPtr(0x1046d3acu);
    if (eventMgr != nullptr) {
        writeU32(eventMgr + 0x1752cu, readU32(eventMgr + 0x1752cu) | 2u);
    }

    callVoid(0x02e2a248u, readGuestPtr(0x10467be0u), 1u);

    u8* pauseObj = readGuestPtr(0x1047bf14u);
    if (pauseObj != nullptr && ((readU32(pauseObj + 0x944u) >> 1) & 1u) != 0u) {
        callVoid(0x036f4f2cu, pauseObj, 1u);
    }

    u8* hudTarget = readPtr(readGuestPtr(0x1046f428u) + 0x1f0u);
    writeU32(hudTarget + 4u, readU32(hudTarget + 4u) | 1u);
}

void drawUiMinimapMarker(u8* self, u8* markerInfo) {
    if (markerInfo == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<be<u32>, 2>> pos;
    (*pos.ptr())[0] = readU32(markerInfo + 0x24u);
    (*pos.ptr())[1] = readU32(markerInfo + 0x28u);

    botw::GuestLocal<std::array<be<f32>, 4>> color;
    if (callPtr(0x02edb66cu, self) == markerInfo) {
        (*color.ptr())[0] = readGuestF32(0x1054a53cu);
        (*color.ptr())[1] = readGuestF32(0x1054a540u);
        (*color.ptr())[2] = readGuestF32(0x1054a544u);
        (*color.ptr())[3] = readGuestF32(0x1054a548u);
    } else {
        (*color.ptr())[0] = readGuestF32(0x1054a52cu);
        (*color.ptr())[1] = readGuestF32(0x1054a530u);
        (*color.ptr())[2] = readGuestF32(0x1054a534u);
        (*color.ptr())[3] = readGuestF32(0x1054a538u);
    }

    botw::GuestLocal<std::array<be<f32>, 2>> size;
    const f32 markerSize = readGuestF32(0x1021fc68u);
    (*size.ptr())[0] = markerSize;
    (*size.ptr())[1] = markerSize;

    callVoid(0x0308a4ecu, pos.ptr()->data(), readPtr(self + 0xa0u), color.ptr()->data(), 1u, 0u,
             size.ptr()->data(), readGuestF32(0x1021fc5cu), readGuestF32(0x1021fdb4u));
}

u32 execPlayerMasterSwordEquip(u8* action) {
    u8* player = readPtr(action);
    writeU32(player + 0x844u, readU32(player + 0x844u) | 0x02000000u);
    callVoid(0x02e1af8cu, 1u, 0u);
    applyMasterSwordEquip(action, 0x101d43bcu);
    return 1u;
}

void enterPlayerEquipHaveMasterSword(u8* action) {
    callVoid(0x02c64378u, action);
    applyMasterSwordEquip(action, 0x101ce36cu);
    callVoid(0x030ea2ccu, action);
}

u32 checkActorReactionThreshold(u8* actor, u8* eventArg) {
    u8* mgr = readGuestPtr(0x1046fe50u);
    if (mgr == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12>> handle;
    botw::GuestLocal<std::array<u8, 16>> queryBuf;
    callVoid(0x0347d69cu, mgr, handle.ptr()->data(), queryBuf.ptr()->data(), eventArg);

    if (callU32(0x03473414u, handle.ptr()->data()) == 0u) {
        callVoid(0x0347339cu, handle.ptr()->data(), 2u);
        return 0u;
    }

    u8* comp = callPtr(readGuestU32(readU32(actor + 0xe8u) + 0x16cu), actor);
    if (comp == nullptr) {
        callVoid(0x0347339cu, handle.ptr()->data(), 2u);
        return 0u;
    }

    const u8 modeByte = readU8(comp + 0x194u);
    u8* handlerObj = readPtr(comp + 0x2cu);
    u8* ctx = callPtr(0x03473bc0u, handle.ptr()->data());

    if (handlerObj == nullptr) {
        botw::GuestLocal<be<u32>> modeArg;
        *modeArg.ptr() = static_cast<u32>(modeByte);
        const f64 dist = callF64(0x03465f94u, modeArg.ptr(), ctx);
        const f64 limit = static_cast<f64>(readGuestF32(0x101b0200u));
        callVoid(0x0347339cu, handle.ptr()->data(), 2u);
        return (limit < std::fabs(dist)) ? 0u : 1u;
    }

    botw::GuestLocal<be<u32>> outParam;
    *outParam.ptr() = 0u;
    const u32 result = callU32(readGuestU32(readU32(handlerObj) + 0x24u), handlerObj, comp, ctx, 0u,
                               outParam.ptr());
    callVoid(0x0347339cu, handle.ptr()->data(), 2u);
    return result;
}

void getLinkedActorPosition(u8* outVec, u8* linkRef) {
    botw::GuestLocal<GuestActorLinkHandle> handle;
    handle->flag0 = 0u;
    handle->actorPtr = 0u;
    handle->flag8 = 0u;

    if (readS32(linkRef + 4u) == -1) {
        callVoid(0x031f9dc0u, handle.ptr(), 0u);
    } else {
        u8* lockObj = resolveActorLink(linkRef, 0x101afe98u, handle);
        if (lockObj != nullptr) {
            callVoid(0x030bb69cu, lockObj);
        }
    }

    u8* vecPtr = callPtr(0x030e3b74u, handle.ptr());
    const u32 x = readU32(vecPtr + 0u);
    const u32 y = readU32(vecPtr + 4u);
    const u32 z = readU32(vecPtr + 8u);
    callVoid(0x031f9d70u, handle.ptr(), 2u);

    writeU32(outVec + 0u, x);
    writeU32(outVec + 4u, y);
    writeU32(outVec + 8u, z);
}

void setUiInventoryTabIndex(u8* self, u32 tabIdx) {
    writeU8(self + 0x118u, (tabIdx != 4u) ? 1u : 0u);
    if (tabIdx >= readGuestU32(0x105302ecu)) {
        return;
    }

    if (readU32(self + 0xa4u) != tabIdx) {
        callVoid(0x03060cd0u, self + 0x100u);
        for (u32 off = 0xd0u; off <= 0xe4u; off += 4u) {
            u8* pane = readPtr(self + off);
            callVoid(readGuestU32(readU32(pane + 0x14u) + 0xccu), pane);
        }
    }

    writeU32(self + 0xa4u, tabIdx);

    u8* gaugePane = readPtr(self + 0xe8u);
    u8* firstTabPane = readPtr(self + 0xd0u);
    if (gaugePane == nullptr || firstTabPane == nullptr) {
        return;
    }

    const u32 totalTabs = callU32(0x03c457dcu, firstTabPane);
    const f32 tabPos =
        static_cast<f32>(packedUintToDouble(tabIdx ^ 0x80000000u) - readGuestF64(0x10228290u));
    const f32 maxTab = static_cast<f32>(packedUintToDouble(totalTabs) - readGuestF64(0x10228288u));
    const f32 minTab = readGuestF32(0x10228280u);

    f32 clamped = tabPos;
    if (tabPos < minTab) {
        clamped = minTab;
    } else if (tabPos > maxTab) {
        clamped = maxTab;
    }

    callVoid(readGuestU32(readU32(gaugePane + 0x14u) + 0xbcu), gaugePane, clamped);
}

u32 createLinkedUiActor(u8* self, u32 unusedArg, u8* nameStr, u32 enable) {
    (void)unusedArg;
    if (enable == 0u) {
        return 1u;
    }

    botw::GuestLocal<GuestSafeString> actorName;
    actorName->cstr = 0x10263a00u;
    actorName->vtable = 0x10263910u;

    if (readU8(readPtr(nameStr)) == readGuestU8(0x10263a00u)) {
        u8* subInfo = readPtr(readPtr(readPtr(self) + 0x39cu) + 0x78u);
        u8* arrBase = readPtr(subInfo + 0x244u);
        u8* slot = (readU32(subInfo + 0x240u) > 0x3eu) ? (arrBase + 0x3eu * 4u) : arrBase;
        callVoid(0x030b0cb8u, actorName.ptr(), readPtr(slot) + 0x2cu);
    } else {
        callVoid(0x030b0cb8u, actorName.ptr(), nameStr);
    }

    botw::GuestLocal<be<u32>> transformArg;
    *transformArg.ptr() = 0u;
    botw::GuestLocal<std::array<u8, 200>> reqBuf;
    callVoid(0x031f9818u, reqBuf.ptr()->data());
    writeU32(reqBuf.ptr()->data() + 0xc4u, 0x101ade94u);
    callVoid(0x037b55fcu, transformArg.ptr(), readPtr(self));

    botw::GuestLocal<GuestSafeString> groupName;
    groupName->cstr = 0x101adea8u;
    groupName->vtable = 0x10263910u;
    callVoid(0x031f9870u, reqBuf.ptr()->data(), readPtr(self) + 0x1f8u, groupName.ptr(), 0x30u, 7u);

    callVoid(readGuestU32(static_cast<u32>(actorName->vtable) + 0x1cu), actorName.ptr());

    u8* ctxMgr = readGuestPtr(0x10463f6cu);
    u8* created =
        callPtr(0x037b5cb8u, readGuestPtr(0x1047c2b8u), guestPtr(static_cast<u32>(actorName->cstr)),
                readPtr(ctxMgr + 0x10u), transformArg.ptr(), 1u, 0u);
    if (created == nullptr) {
        return 0u;
    }

    callVoid(0x0378dce8u, self + 0x0cu, created, 0u);
    callVoid(0x02b3e61cu, self, created);
    return 1u;
}

void bindUiHeartGaugePanes(u8* self, u8* layoutObj) {
    if (layoutObj == nullptr) {
        return;
    }

    writePtr(self + 0x00u, layoutObj);
    botw::GuestLocal<be<u32>> animCount;
    *animCount.ptr() = 4u;
    callVoid(0x03a2cae0u, layoutObj, animCount.ptr());

    u8* rootPane = readPtr(readPtr(self + 0x00u) + 0x0cu);
    u8* paneA = callPtr(0x03a2fe80u, rootPane, guestPtr(0x1021cf68u), 1u);
    u8* prevPaneB = readPtr(self + 0x08u);
    writePtr(self + 0x04u, paneA);
    if (prevPaneB != nullptr) {
        callVoid(readGuestU32(readU32(prevPaneB + 0x14u) + 0xccu), prevPaneB);
    }

    u8* paneB = callPtr(0x03a2fe80u, rootPane, guestPtr(0x1021cf70u), 0u);
    writePtr(self + 0x08u, paneB);
    if (paneB != nullptr) {
        callVoid(readGuestU32(readU32(paneB + 0x14u) + 0xccu), paneB);
    }

    u8* paneC = callPtr(0x03a2fe80u, rootPane, guestPtr(0x1021cf78u), 1u);
    writePtr(self + 0x0cu, paneC);
    if (paneC != nullptr) {
        callVoid(readGuestU32(readU32(paneC + 0x14u) + 0xccu), paneC);
    }

    u8* paneD = callPtr(0x03a2fe80u, rootPane, guestPtr(0x1021cf60u), 1u);
    writePtr(self + 0x10u, paneD);
    if (paneD != nullptr) {
        callVoid(readGuestU32(readU32(paneD + 0x14u) + 0xd4u), paneD);
    }

    u8* animA = callPtr(0x03a307b8u, rootPane, guestPtr(0x1021cf8cu));
    callVoid(0x02f0974cu, self + 0x14u, animA);

    u8* animB = callPtr(0x03a307b8u, rootPane, guestPtr(0x1021cf98u));
    callVoid(0x02ecfbf0u, self + 0x24u, animB);

    u8* animC = callPtr(0x03a307b8u, rootPane, guestPtr(0x1021cf80u));
    callVoid(0x02ed0df4u, self + 0x30u, animC);
}

void resetActorPreviewState(u8* self) {
    const f32 valA = readGuestF32(0x101adea4u);
    const f32 valB = readGuestF32(0x101adeacu);
    const f32 valC = readGuestF32(0x101ade10u);

    writeU8(self + 0x09u, 0u);
    writeF32(self + 0xc0u, valC);
    writeF32(self + 0xdcu, valC);
    writeF32(self + 0xccu, valC);
    writeF32(self + 0xc4u, valC);
    writeF32(self + 0xc8u, valA);
    writeF32(self + 0xd4u, valA);
    writeF32(self + 0xd8u, valC);
    writeF32(self + 0x04u, valB);
    writeU32(self + 0x18u, 0u);
    writeF32(self + 0xe0u, valA);
    writeF32(self + 0xd0u, valC);

    if (callU32(0x0378da88u, self + 0x0cu) == 0u) {
        return;
    }

    botw::GuestLocal<GuestActorLinkHandle> handle;
    handle->flag0 = 0u;
    handle->actorPtr = 0u;
    handle->flag8 = 0u;

    if (readS32(self + 0x10u) == -1) {
        callVoid(0x031f9dc0u, handle.ptr(), 0u);
    } else {
        u8* lockObj = resolveActorLink(self + 0x0cu, 0x101ade24u, handle);
        if (lockObj != nullptr) {
            callVoid(0x030bb69cu, lockObj);
        }
    }

    callVoid(0x030e0c88u, handle.ptr(), 0u);
    callVoid(0x031f9d70u, handle.ptr(), 2u);
}

void updateUiGaugeValuePane(u8* self, s32 value) {
    if (value < 0) {
        u8* pane = readPtr(self + 0x08u);
        if (pane != nullptr && readF32(pane + 0x0cu) != readGuestF32(0x1021cfb0u)) {
            callVoid(readGuestU32(readU32(pane + 0x14u) + 0xccu), pane);
        }
        return;
    }

    botw::GuestLocal<GuestBufferedSafeString<32>> numStr;
    initBufferedSafeString(numStr, 0x1021cf28u);
    callVoid(0x030b0e10u, numStr.ptr(), guestPtr(0x1021cfbcu), value);

    botw::GuestLocal<GuestSafeString> paneKey;
    paneKey->cstr = 0x1021cfc0u;
    paneKey->vtable = 0x10263910u;
    callVoid(0x03082e18u, readPtr(readPtr(self) + 0x0cu), paneKey.ptr(), numStr.ptr());

    u8* pane = readPtr(self + 0x08u);
    if (pane != nullptr) {
        const u32 count = callU32(0x03c457dcu, pane);
        const f32 targetFrame =
            static_cast<f32>(packedUintToDouble(count) - readGuestF64(0x1021cfa8u));
        if (readF32(pane + 0x0cu) != targetFrame) {
            callVoid(readGuestU32(readU32(pane + 0x14u) + 0xd4u), pane);
        }
    }
}

u32 hasActorTagFlagBit(u8* actor, u32 bitIdx) {
    u8* mgr = readGuestPtr(0x1046d5b0u);
    if (mgr == nullptr || actor == nullptr) {
        return 0u;
    }
    u8* actorData = readPtr(actor + 0x4fcu);
    if (actorData == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 140>> keyBuf;
    u8* customSource = readPtr(mgr + 0x7c4u);
    if (customSource == nullptr) {
        const u32 tagId = readU32(actorData + 0x34u);
        callVoid(readGuestU32(readGuestU32(0x10549ff0u) + 0x1cu), guestPtr(0x10549fecu));
        callVoid(0x02b7c6dcu, keyBuf.ptr()->data(), guestPtr(0x101b03c8u),
                 readGuestPtr(0x10549fecu), tagId);
    } else {
        u8* nameStr = callPtr(readGuestU32(readU32(customSource) + 0x0cu), customSource);
        const u32 tagId = readU32(actorData + 0x34u);
        callVoid(readGuestU32(readU32(nameStr + 4u) + 0x1cu), nameStr);
        callVoid(0x02b7c6dcu, keyBuf.ptr()->data(), guestPtr(0x101b03c8u), readPtr(nameStr), tagId);
    }

    botw::GuestLocal<be<u32>> maskOut;
    *maskOut.ptr() = 0u;
    callVoid(0x0320fadcu, readPtr(readPtr(mgr + 0x710u)), maskOut.ptr(), keyBuf.ptr()->data(),
             readU8(mgr + 0x714u), 0u);

    const u32 maskVal = static_cast<u32>(*maskOut.ptr());
    if (maskVal == 0u) {
        return 0u;
    }

    const u32 shift = bitIdx & 0x3fu;
    const u32 bit = (shift < 32u) ? (1u << shift) : 0u;
    return ((maskVal & 0xffu) & (bit & 0xffu)) != 0u ? 1u : 0u;
}

void updateUiCounterDisplay(u8* self) {
    if (callU32(0x0307bf34u, self) == 0u) {
        u8* pane = readPtr(self + 0x21a4u);
        callVoid(readGuestU32(readU32(pane + 0x14u) + 0xccu), pane);
    } else {
        u8* pane = readPtr(self + 0x21a4u);
        callVoid(readGuestU32(readU32(pane + 0x14u) + 0xd4u), pane);
    }

    if (callU32(0x02f67584u, self) == 0u) {
        return;
    }

    const f32 fVal = readF32(self + 0x218cu);
    s32 intVal = floatToIntTrunc(fVal);
    const f32 truncAsFloat = static_cast<f32>(
        packedUintToDouble(static_cast<u32>(intVal) ^ 0x80000000u) - readGuestF64(0x1022f8d0u));
    if (truncAsFloat != fVal && fVal < readGuestF32(0x1022f87cu)) {
        intVal -= 1;
    }

    botw::GuestLocal<GuestBufferedSafeString<16>> numStr;
    initBufferedSafeString(numStr, 0x1022f490u);
    callVoid(0x030b0e10u, numStr.ptr(), guestPtr(0x1022fb38u), intVal);

    botw::GuestLocal<GuestSafeString> paneKey;
    paneKey->cstr = 0x1022fb3cu;
    paneKey->vtable = 0x10263910u;
    callVoid(0x03082e18u, readPtr(self + 0x21a0u), paneKey.ptr(), numStr.ptr());
}

u32 stepUiFadeOverlay(u8* self) {
    if (readU32(self + 0x10u) == 0u) {
        return 1u;
    }

    const u32 state = readU32(self + 0x78u);
    u32 done = 0u;
    if (state == 0u) {
        botw::GuestLocal<GuestSafeString> bgmName;
        bgmName->cstr = 0x1021835cu;
        bgmName->vtable = 0x10263910u;
        callVoid(0x0359bd24u, bgmName.ptr(), 0u);
        callVoid(readGuestU32(readU32(self + 0x74u) + 0x3cu), self);
        callVoid(0x02e83bd4u, self);
        callVoid(readGuestU32(readU32(self + 0x74u) + 0x34u), self);
        callVoid(0x02e83554u, self);
        callVoid(0x02e835e0u, self, readGuestF32(0x10469870u));
        callVoid(0x02e84080u, self, 0u);

        u8* fadePane = readPtr(self + 0x10u);
        callVoid(readGuestU32(readU32(fadePane + 0x14u) + 0xacu), fadePane,
                 readGuestF32(0x10218290u));
        writeU32(self + 0x78u, 1u);
    } else if (state == 1u) {
        writeU32(self + 0x78u, 2u);
        callVoid(0x02e84080u, self, 1u);
    } else if (state == 2u) {
        if (callU32(0x02e840bcu, self) != 0u) {
            writeU32(self + 0x78u, 3u);
        }
    } else {
        done = 1u;
        writeU8(guestPtr(0x10469876u), 0u);
    }
    return done;
}

void updateActorAttachmentState(u8* self, u8* targetArg, u32 countVal) {
    writeU32(self + 0x40u, 1u);

    if (callU32(0x0378db34u, self) != 0u) {
        botw::GuestLocal<GuestActorLinkHandle> handle;
        handle->flag0 = 0u;
        handle->actorPtr = 0u;
        handle->flag8 = 0u;

        if (readS32(self + 4u) == -1) {
            callVoid(0x031f9dc0u, handle.ptr(), 0u);
        } else {
            u8* lockObj = resolveActorLink(self, 0x101b0de8u, handle);
            if (lockObj != nullptr) {
                callVoid(0x030bb69cu, lockObj);
            }
        }

        callVoid(0x030e0bd0u, handle.ptr(), 0u);
        callVoid(0x031f9d70u, handle.ptr(), 2u);
    }

    callVoid(0x03c6fe5cu, targetArg, self + 0x10u);
    const f32 countFloat =
        static_cast<f32>(packedUintToDouble(countVal ^ 0x80000000u) - readGuestF64(0x101b0e18u));
    writeF32(self + 0x0cu, countFloat);
}

BOTW_EXPORT(0x02fca4a8, &loadUiScreenLayoutG);
BOTW_EXPORT(0x02fd0314, &loadUiScreenLayoutH);
BOTW_EXPORT(0x02fe46f4, &loadUiScreenLayoutI);
BOTW_EXPORT(0x02ff4714, &loadUiScreenLayoutJ);
BOTW_EXPORT(0x03011380, &loadUiScreenLayoutK);
BOTW_EXPORT(0x0301d770, &loadUiScreenLayoutL);
BOTW_EXPORT(0x030204e4, &loadUiScreenLayoutM);
BOTW_EXPORT(0x03021e50, &loadUiScreenLayoutN);
BOTW_EXPORT(0x02de1acc, &initUiStaticStringGlobals);
BOTW_EXPORT(0x02e74f68, &resetUiShopEntryInfo);
BOTW_EXPORT(0x02eb5ab8, &syncUiShopEntryByName);
BOTW_EXPORT(0x02b2a040, &getUiBoneWorldPosition);
BOTW_EXPORT(0x02e350fc, &enterUiPauseOverlayState);
BOTW_EXPORT(0x02ee4050, &drawUiMinimapMarker);
BOTW_EXPORT(0x02cb1880, &execPlayerMasterSwordEquip);
BOTW_EXPORT(0x02c8abb0, &enterPlayerEquipHaveMasterSword);
BOTW_EXPORT(0x02b6733c, &checkActorReactionThreshold);
BOTW_EXPORT(0x02b723d4, &getLinkedActorPosition);
BOTW_EXPORT(0x02f283f4, &setUiInventoryTabIndex);
BOTW_EXPORT(0x02b3e6b8, &createLinkedUiActor);
BOTW_EXPORT(0x02ecfe38, &bindUiHeartGaugePanes);
BOTW_EXPORT(0x02b3e830, &resetActorPreviewState);
BOTW_EXPORT(0x02ed023c, &updateUiGaugeValuePane);
BOTW_EXPORT(0x02b6bb78, &hasActorTagFlagBit);
BOTW_EXPORT(0x02f6758c, &updateUiCounterDisplay);
BOTW_EXPORT(0x02e85b20, &stepUiFadeOverlay);
BOTW_EXPORT(0x02b85eb4, &updateActorAttachmentState);

} // namespace uking::ui
