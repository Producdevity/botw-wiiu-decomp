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

[[maybe_unused]] constexpr u32 kCafeOsBlockMoveAddr = 0x04004fd0u;
[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;

struct [[maybe_unused]] GuestVaList {
    u8 gpr;
    u8 fpr;
    std::array<u8, 2> pad;
    botw::be<u32> overflowArgArea;
    botw::be<u32> regSaveArea;
};

struct [[maybe_unused]] GuestRegSaveArea {
    std::array<botw::be<u32>, 8> gprs;
    std::array<botw::be<f64>, 8> fprs;
};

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
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline u32 toGuestAddr(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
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
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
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

[[maybe_unused]] inline void writeU16(u8* p, u16 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u16>*>(p) = val;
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

[[maybe_unused]] inline u32 queryActiveEntryValCommon(u32 queryFnAddr) {
    u8* mgr = callPtr(0x02e57cacu);
    if (mgr == nullptr) {
        return 0u;
    }
    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    u8* handle = handleBuf.ptr()->data();
    writeU8(handle + 0x00u, 0u);
    writeU8(handle + 0x08u, 0u);
    writeU32(handle + 0x04u, 0u);
    callVoid(0x02e57cb8u, mgr, handle);
    if (readU32(handle + 0x04u) == 0u) {
        callVoid(0x031f9d70u, handle, 2u);
        return 0u;
    }
    const u32 result = callU32(queryFnAddr, handle);
    callVoid(0x031f9d70u, handle, 2u);
    return result;
}

[[maybe_unused]] inline void updateMovieFadeCommon(u8* player, u32 strAddr, u32 clearMaskA,
                                                   u32 setMaskA, u32 clearMaskB, u32 setMaskB) {
    writeU32(player + 0x40810u, readU32(player + 0x40810u));
    writeU32(player + 0x40814u, (readU32(player + 0x40814u) & clearMaskA) | setMaskA);
    callVoid(0x0304e5d8u, player, guestPtr(strAddr));
    writeU32(player + 0x40814u, (readU32(player + 0x40814u) & clearMaskB) | setMaskB);
    writeU32(player + 0x40810u, readU32(player + 0x40810u));
    callVoid(0x0304e7a0u, player, guestPtr(strAddr));
    callVoid(0x0308a388u, readGuestF32(0x1025a8a8u));
}

} // namespace

namespace uking::ui {

void initUiResourceSubSystems_02ea58a8(u8* mgr) {
    constexpr std::array<u32, 17> kInitFns = {
        0x02ea52ecu, 0x02ea5350u, 0x02ea53b4u, 0x02ea5418u, 0x02ea5484u, 0x02ea54e8u,
        0x02ea554cu, 0x02ea55b0u, 0x02ea55c4u, 0x02ea55d8u, 0x02ea55ecu, 0x02ea5650u,
        0x02ea56b4u, 0x02ea5718u, 0x02ea577cu, 0x02ea57e0u, 0x02ea5844u,
    };
    for (u32 fnAddr : kInitFns) {
        callVoid(fnAddr, mgr);
    }
}

u32 dispatchArchiveBatch_02ebc2c0(u8* mgr, u8* srcArray, u32 val_2, u32 val_3) {
    botw::GuestLocal<std::array<u8, 240>> batchBuf;
    u8* batch = batchBuf.ptr()->data();
    callVoid(0x0420cbd8u, batch, 3u, 0x50u, 0x02ec27a8u);
    callVoid(0x0306c984u, batch, srcArray);
    const u32 result = callU32(0x02ebc224u, mgr, batch, val_2, val_3);
    callVoid(0x0420cd64u, batch, 3u, 0x50u, 0x02ec28c0u, 0u, 0u);
    return result;
}

void updateCraftIngredientSlot_02f0f8e4(u8* row, u8* recipeArg, u32 slotIdx) {
    u8* itemKey = callPtr(0x02f0d2e0u, row, recipeArg);
    u8* list = callPtr(0x02f0dd58u, row, itemKey);
    if (list != nullptr) {
        botw::GuestLocal<std::array<u8, 12>> strBuf;
        u8* labelStr = strBuf.ptr()->data();
        callVoid(0x03a38bf4u, labelStr);
        callVoid(0x02f0f8a4u, row, list, slotIdx, labelStr);
        if (readU32(labelStr) != 0u) {
            callVoid(0x02f0f388u, row, 1u, labelStr);
            return;
        }
        callVoid(0x02f0ed40u, row, 1u);
    }
}

void formatAndBindLocalizedText_02f73670(u8* self, u32 keyArg) {
    botw::GuestLocal<std::array<u8, 232>> stackBuf;
    u8* base = stackBuf.ptr()->data();
    u8* outVal = base + 0x00u;
    u8* wStr = base + 0x04u;
    u8* strA = base + 0x0cu;
    u8* strB = base + 0x58u;
    callVoid(0x0310f1a0u, readGuestPtr(0x1046ca84u), outVal, keyArg);
    callVoid(0x02f79ea4u, strA, guestPtr(0x10231768u), readU32(outVal));
    callVoid(0x02f79b34u, strB, guestPtr(0x10231778u), keyArg);
    callVoid(0x03a38bf4u, wStr);
    if (callS32(0x03082c70u, strA, strB, wStr) == 0) {
        callVoid(0x03082d88u, readPtr(self + 0x00u), guestPtr(0x10534410u), wStr);
    }
}

void updateUiSubScreenState_03002810(u8* screen) {
    writeU32(screen + 0x1bacu, 0u);
    if (callS32(0x02e44c8cu, screen + 0x1ba4u) == 0) {
        callVoid(0x02e1acbcu, readPtr(screen + 0x1bb8u), 0u);
        botw::GuestLocal<std::array<u8, 8>> strBuf;
        u8* str = strBuf.ptr()->data();
        writeGuestSafeString(str, 0x1024df10u);
        callVoid(0x030b0cb8u, screen + 0x1c34u, str);
        callVoid(0x03625e5cu, screen + 0xd0u, guestPtr(0x10545190u));
        return;
    }
    writeU32(screen + 0x1c3cu, readGuestU32(0x1024df08u));
    callVoid(0x03002304u, screen, 5u);
}

void resetScreenSubState_03050d94(u8* screen) {
    callVoid(0x03046a7cu, screen + 0x20u);
    writeU32(screen + 0x4075cu, 0u);
    writeU32(screen + 0x40760u, 0u);
    u8* globalObj = readGuestPtr(0x104698f8u);
    if (globalObj != nullptr) {
        callVoid(0x02ea36d0u, globalObj);
    }
    callVoid(0x03050ba8u, screen, guestPtr(0x105481c8u));
    const u32 flags = readU32(screen + 0x40758u) & 0xfffffffeu;
    writeU32(screen + 0x40758u, flags);
    writeU8(screen + 0x4082eu, 0u);
    if (readS32(screen + 0x40818u) == 7) {
        writeU32(screen + 0x40758u, flags | 2u);
    } else {
        writeU32(screen + 0x40758u, flags & 0xfffffffcu);
    }
}

u32 applyPouchSlotAction_0306d198(u8* paramA, u8* paramB, u8* paramC) {
    botw::GuestLocal<std::array<u8, 248>> buf;
    u8* slot = buf.ptr()->data();
    writeU32(slot + 0x00u, 0xffffffffu);
    callVoid(0x0420cbd8u, slot + 0x04u, 3u, 0x50u, 0x0306ec04u);
    writeU32(slot + 0xf4u, 0u);
    callVoid(0x0306cedcu, slot, paramA, paramB, paramC);
    const u32 result = callU32(0x0306c6ecu, slot);
    callVoid(0x0420cd64u, slot + 0x04u, 3u, 0x50u, 0x0306ed1cu, 0u, 0u);
    return result;
}

u32 lookupDagNodeEntry_030c86bc(u8* self, u32 keyA, u32 keyB, u32 keyC, u32 keyD) {
    botw::GuestLocal<botw::be<u32>> handleBuf;
    *handleBuf.ptr() = keyD;
    if (callS32(0x030c8138u, self) == 0 || callS32(0x030c8630u, self, handleBuf.ptr()) == 0) {
        return 0u;
    }
    return callU32(0x03c2bb64u, self + 0x0cu, keyA, static_cast<u32>(*handleBuf.ptr()), keyB, keyC);
}

u32 initAudioStreamState_02b31cd4(u8* self) {
    if (readU8(self + 0x3cu) != 0u) {
        return 1u;
    }
    if (callS32(0x02b31a88u, self) == 0) {
        return 0u;
    }
    callVoid(0x02b31b74u, self, self + 0x40u);
    const u32 arg = callU32(0x02b31cb0u, readU32(self + 0x60u));
    callVoid(0x0383ec68u, readPtr(self + 0x00u), arg, 1u, 0u);
    writeU8(self + 0x3cu, 1u);
    return 1u;
}

u32 checkActorSubMode_02d447f4(u8* self, s32 mode) {
    const u32 base = callU32(0x02ae3570u, self, mode);
    if (mode == 3) {
        return !(readF32(self + 0xe8u) > readGuestF32(0x101e3df0u)) ? 1u : 0u;
    }
    if (mode == 4) {
        return !(readF32(self + 0xe4u) > readGuestF32(0x101e3df0u)) ? 1u : 0u;
    }
    return base;
}

u32 checkPlayerWallTrace_02d857cc(u8* actor) {
    if (callS32(0x02d82148u, actor) == 0) {
        botw::GuestLocal<std::array<u8, 24>> ptsBuf;
        u8* pts = ptsBuf.ptr()->data();
        const u32 posX = readU32(actor + 0x1238u);
        const f32 posY = readF32(actor + 0x123cu);
        const u32 posZ = readU32(actor + 0x1240u);
        const f32 eps = readGuestF32(0x101e72e8u);
        writeU32(pts + 0x00u, posX);
        writeF32(pts + 0x04u, posY + eps);
        writeU32(pts + 0x08u, posZ);
        writeU32(pts + 0x0cu, posX);
        writeF32(pts + 0x10u, posY - eps);
        writeU32(pts + 0x14u, posZ);
        if (callS32(0x02d85374u, actor, pts + 0x00u, pts + 0x0cu, 0u, 0u) == 0) {
            return 0u;
        }
    }
    return 1u;
}

void bindPaneEntryIcon_02f1d69c(u8* self, u8* item) {
    u8* pane = callPtr(0x03a307b8u, readPtr(self + 0x0cu), guestPtr(0x10226138u));
    if (pane != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> keyBuf;
        u8* key = keyBuf.ptr()->data();
        writeGuestSafeString(key, 0x10226144u);
        callVoid(0x02f35714u, self + 0xd8u, item, pane, key);
        writeGuestSafeString(key, 0x10226130u);
        callVoid(0x02f357acu, self + 0xd8u, pane, key);
    }
}

u8* initResourceEntry_030a0b80(u8* entry, u8* pair) {
    if (entry != nullptr || (entry = callPtr(0x0308e578u, 0x80u), entry != nullptr)) {
        writeU32(entry + 0x00u, readU32(pair + 0x00u));
        writeU32(entry + 0x04u, readU32(pair + 0x04u));
        callVoid(0x0420cbd8u, entry + 0x08u, 4u, 0x14u, 0x030a0d44u);
        writeU32(entry + 0x6cu, 0u);
        writeU32(entry + 0x7cu, 0u);
        writeU32(entry + 0x78u, 1u);
        writeU32(entry + 0x58u, 0u);
        writeU32(entry + 0x74u, 0xffffffffu);
        writeU32(entry + 0x68u, 0u);
        writeU32(entry + 0x60u, 0u);
        writeU32(entry + 0x64u, 0u);
        writeU32(entry + 0x5cu, 0u);
        writeU32(entry + 0x70u, 0u);
    }
    return entry;
}

s32 computeActorStaminaCost_02d9035c(u8* actor) {
    u8* flagPtr = callPtr(0x03290c40u, actor + 0x1d94u);
    if (((readU32(flagPtr) >> 4) & 1u) != 0u) {
        return static_cast<s32>(readGuestF32(0x101e7954u));
    }
    s32 total = static_cast<s32>(static_cast<u32>(readS32(actor + 0x1a58u)) +
                                 static_cast<u32>(readS32(actor + 0x1a3cu)));
    if (2 < total) {
        total = 2;
    }
    return static_cast<s32>(static_cast<f32>(static_cast<f64>(total)));
}

void dispatchActorSoundEvent_02dac4bc(u8* emitter, u32 argA, u32 argB) {
    const u32 cond = callU32(0x02e199a4u, 0u);
    const u32 strAddr = (cond == 0u) ? 0x101e9200u : 0x101e9204u;
    callVoid(0x030be968u, emitter, 1u, guestPtr(strAddr), 0u);
    callVoid(0x030be7d8u, emitter, argA, argB);
}

u32 runAsyncTaskB_02e46394(u8* task) {
    if (readS32(task + 0x14u) == 3) {
        return 0u;
    }
    writeU32(task + 0x14u, 2u);
    if (callS32(0x02e46174u, task + 0x08u, task + 0x0cu, readU32(task + 0x00u),
                readU32(task + 0x04u), readU32(task + 0x10u), task + 0x18u) == 0) {
        writeU32(task + 0x14u, 4u);
        return 0u;
    }
    writeU32(task + 0x14u, 3u);
    return 1u;
}

void clearMovieRenderState_03055864(u8* player) {
    u8* mgr = readGuestPtr(0x1047e650u);
    u32 slotAddr = readU32(mgr + 0x18u);
    if (0x2bu < readU32(mgr + 0x14u)) {
        slotAddr += 0x2bu * 4u;
    }
    if (readGuestU32(slotAddr) == 0u) {
        writeU32(player + 0x40808u, 4u);
        writeU32(player + 0x40804u, readU32(player + 0x40800u));
        callVoid(0x03052d14u, player);
        callVoid(0x030891bcu);
        callVoid(0x031a7f98u, readU32(player + 0x40688u), 0xffffffffu);
        callVoid(0x0305571cu, player);
        writeU32(player + 0x40810u, readU32(player + 0x40810u));
        writeU32(player + 0x40814u, readU32(player + 0x40814u) & 0xfffffffcu);
    }
}

void formatToWriter_030b1cd4(u8* writer, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6,
                             u32 a7, f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                             f64 f8) {
    botw::GuestLocal<GuestRegSaveArea> regSave{};
    regSave.ptr()->gprs[0] = toGuestAddr(writer);
    regSave.ptr()->gprs[1] = toGuestAddr(fmt);
    regSave.ptr()->gprs[2] = a2;
    regSave.ptr()->gprs[3] = a3;
    regSave.ptr()->gprs[4] = a4;
    regSave.ptr()->gprs[5] = a5;
    regSave.ptr()->gprs[6] = a6;
    regSave.ptr()->gprs[7] = a7;
    regSave.ptr()->fprs[0] = f1;
    regSave.ptr()->fprs[1] = f2;
    regSave.ptr()->fprs[2] = f3;
    regSave.ptr()->fprs[3] = f4;
    regSave.ptr()->fprs[4] = f5;
    regSave.ptr()->fprs[5] = f6;
    regSave.ptr()->fprs[6] = f7;
    regSave.ptr()->fprs[7] = f8;

    botw::GuestLocal<std::array<botw::be<u32>, 8>> overflowArea{};
    botw::GuestLocal<GuestVaList> vaList{};
    vaList.ptr()->gpr = 2u;
    vaList.ptr()->fpr = 0u;
    vaList.ptr()->pad = {0u, 0u};
    vaList.ptr()->overflowArgArea = toGuestAddr(reinterpret_cast<const u8*>(overflowArea.ptr()));
    vaList.ptr()->regSaveArea = toGuestAddr(reinterpret_cast<const u8*>(regSave.ptr()));

    const u32 written =
        callU32(0x030b1c88u, readPtr(writer + 0x00u), readU32(writer + 0x08u), fmt, vaList.ptr());
    writeU32(writer + 0x04u, written);
}

void addDebugLineSegment_02b66bac(u8* drawer, const u8* ptA, const u8* ptB, u32 color, u32 val_4,
                                  u32 val_5, u32 val_6) {
    botw::GuestLocal<std::array<u8, 24>> ptsBuf;
    u8* pts = ptsBuf.ptr()->data();
    writeU32(pts + 0x00u, readU32(ptA + 0x00u));
    writeU32(pts + 0x04u, readU32(ptA + 0x04u));
    writeU32(pts + 0x08u, readU32(ptA + 0x08u));
    writeU32(pts + 0x0cu, readU32(ptB + 0x00u));
    writeU32(pts + 0x10u, readU32(ptB + 0x04u));
    writeU32(pts + 0x14u, readU32(ptB + 0x08u));
    callVoid(0x02b63a20u, pts + 0x00u, pts + 0x0cu);
    callVoid(0x02b3a7f8u, drawer);
    callVoid(0x02b3a4c0u, drawer, pts + 0x00u, pts + 0x0cu, color, val_4, val_5, val_6);
}

void updateBitFlagEntry_02de35dc(u8* self, const u8* indexPtr, s32 enabled) {
    const u32 idx = readU32(indexPtr);
    botw::GuestLocal<botw::be<u32>> idxLocal;
    *idxLocal.ptr() = idx;
    callVoid(0x02de33e8u, self, idxLocal.ptr());
    const u32 shift = idx & 0x3fu;
    const u32 bit = (shift < 32u) ? (1u << shift) : 0u;
    writeU32(self + 0x18u, readU32(self + 0x18u) | bit);
    *idxLocal.ptr() = idx;
    if (enabled == 0) {
        writeU32(self + 0x14u, readU32(self + 0x14u) & ~bit);
    } else {
        writeU32(self + 0x14u, readU32(self + 0x14u) | bit);
    }
    callVoid(0x02de33e8u, self, idxLocal.ptr());
}

u32 runAsyncTaskA_02e45f58(u8* task) {
    if (readS32(task + 0x0cu) == 3) {
        return 0u;
    }
    writeU32(task + 0x0cu, 2u);
    if (callS32(0x02e44d88u, task, task + 0x04u, readU32(task + 0x08u), task + 0x10u,
                task + 0x14u) == 0) {
        writeU32(task + 0x0cu, 4u);
        return 0u;
    }
    writeU32(task + 0x0cu, 3u);
    return 1u;
}

u32 runAsyncTaskC_02e4929c(u8* task) {
    if (readS32(task + 0x0cu) == 3) {
        return 0u;
    }
    writeU32(task + 0x0cu, 2u);
    if (callS32(0x02e47e3cu, readU32(task + 0x00u), readU32(task + 0x04u), readU32(task + 0x08u),
                task + 0x10u, task + 0x14u) == 0) {
        writeU32(task + 0x0cu, 4u);
        return 0u;
    }
    writeU32(task + 0x0cu, 3u);
    return 1u;
}

void selectTabOption_02f82668(u8* screen, u8* item) {
    if (callS32(0x03a268f0u, item) != 0) {
        callVoid(0x02f7f698u, screen, 0u);
        return;
    }
    callVoid(0x02f7f698u, screen, 1u);
    const u32 idx = callU32(0x02f82660u, readU32(item + 0x28u));
    u32 entryAddr = readU32(screen + 0x1b80u);
    if (idx < readU32(screen + 0x1b7cu)) {
        entryAddr += idx * 0x18u;
    }
    callVoid(0x02f80958u, screen, readGuestU32(entryAddr + 0x14u), 1u);
}

u32 readArchiveStream_0309637c(u8* stream, u8* outBytesRead, u32 entryKey, u8* dstBuf, u32 size) {
    u8* entry = callPtr(0x03096278u, stream, entryKey);
    const u32 pos = readU32(entry + 0x0cu);
    const u32 len = readU32(entry + 0x08u);
    if (len < size + pos) {
        size = len - pos;
    }
    callVoid(kCafeOsBlockMoveAddr, dstBuf, guestPtr(readU32(entry + 0x00u) + pos), size, 0u);
    writeU32(entry + 0x0cu, readU32(entry + 0x0cu) + size);
    if (outBytesRead != nullptr) {
        writeU32(outBytesRead, size);
    }
    return 1u;
}

void pushTrackedListNode_030a9a48(u8* listMgr, u8* node) {
    callVoid(0x030bb668u, guestPtr(0x10549740u));
    u8* lock = nullptr;
    if ((readU16(listMgr + 0x90u) & 1u) != 0u) {
        lock = listMgr + 0x54u;
        callVoid(0x030bb668u, lock);
    }
    callVoid(0x0308e7e8u, listMgr + 0x28u, node + readS32(listMgr + 0x34u));
    writeS32(listMgr + 0x30u, readS32(listMgr + 0x30u) + 1);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    callVoid(0x030bb69cu, guestPtr(0x10549740u));
}

s32 calcCalendarDayOfWeek_030cb1b4(const u8* yearPtr, const u8* monthPtr, const u8* dayPtr) {
    s32 year = readS32(yearPtr);
    s32 month = readS32(monthPtr);
    const s32 day = readS32(dayPtr);
    if (month < 3) {
        month += 12;
        year = static_cast<s32>(static_cast<u32>(year) - 1u);
    }
    const s32 leap4 = year / 4;
    const s32 leap100 = year / 100;
    const s32 leap400 = year / 400;
    const s32 monthTerm = static_cast<s32>(static_cast<u32>(month) * 26u + 16u) / 10;
    const s32 sum = static_cast<s32>(static_cast<u32>(year) + static_cast<u32>(leap4) -
                                     static_cast<u32>(leap100) + static_cast<u32>(leap400) +
                                     static_cast<u32>(monthTerm) + static_cast<u32>(day));
    return sum % 7;
}

void destroyLayoutResUnit_030f2e34(u8* unit, u32 flags) {
    if (unit != nullptr) {
        writeGuestU32(0x1046ca60u, 0u);
        callVoid(0x0420cd64u, unit + 0x2aaf0u, 0x80u, 0x40u, 0x030ff394u, 0u, 0u);
        callVoid(0x0420cd64u, unit + 0x2aa68u, 4u, 0x20u, 0x030ff3a8u, 0u, 0u);
        if ((flags & 1u) != 0u) {
            callVoid(0x0308e6d0u, unit);
        }
    }
}

void completeTimerPhase_02b06150(u8* timer) {
    const s32 ticks = callS32(0x02b0611cu, timer);
    const f32 secs = static_cast<f32>(static_cast<f64>(ticks));
    writeU16(timer + 0x00u, static_cast<u16>(readU16(timer + 0x00u) | 0x800u));
    writeF32(timer + 0x18u, secs);
    const s32 nextState = callS32(0x02b060e8u, timer);
    if (nextState > 0) {
        botw::GuestLocal<std::array<u8, 20>> msgBuf;
        u8* msg = msgBuf.ptr()->data();
        writeU32(msg + 0x00u, 0x0bu);
        writeS32(msg + 0x04u, nextState);
        writeU32(msg + 0x08u, 0u);
        writeU32(msg + 0x0cu, 0u);
        writeU32(msg + 0x10u, 0xffffffffu);
        callVoid(0x02af8df4u, timer, msg);
    }
}

bool testChannelFlag_02b1ceec(u8* self, u32 ch) {
    u8* lock = self + 0x24u;
    callVoid(0x030bb668u, lock);
    if (ch < 5u) {
        const u32 mask = readU32(self + 0x9cu);
        callVoid(0x030bb69cu, lock);
        return (mask & (1u << ch)) != 0u;
    }
    callVoid(0x030bb69cu, lock);
    return false;
}

void renderActorDebugMarker_02b3e61c(u8* self, u8* drawer) {
    const u32 valA = readGuestU32(0x101ade10u);
    const u32 valB = readGuestU32(0x101adea4u);
    writeU32(self + 0xdcu, valA);
    writeU32(self + 0xe0u, valB);
    writeU32(self + 0xd8u, valA);
    if (readU32(self + 0x18u) != 0u) {
        callVoid(0x02b3e5ecu, self, drawer);
    }
    if (readU8(self + 0x09u) != 0u) {
        callVoid(0x02b3e604u, self, drawer);
    }
    const u32 obj = readU32(self + 0x00u);
    callVoid(0x02b749d8u, drawer, obj);
    callVoid(0x02b74a50u, drawer, obj);
}

u8* initDebugShapeObj_02b46f74(u8* obj) {
    if (obj != nullptr || (obj = callPtr(0x0308e578u, 0x178u), obj != nullptr)) {
        callVoid(0x02b4c380u, obj);
        const u32 zeroVal = readGuestU32(0x101ae890u);
        const u32 vecX = readGuestU32(0x10549dd0u);
        const u32 vecY = readGuestU32(0x10549dd4u);
        const u32 vecZ = readGuestU32(0x10549dd8u);
        writeU32(obj + 0x150u, 0x101ae8d4u);
        writeU32(obj + 0x154u, zeroVal);
        writeU32(obj + 0x158u, zeroVal);
        writeU32(obj + 0x15cu, vecX);
        writeU32(obj + 0x160u, vecY);
        writeU32(obj + 0x164u, vecZ);
        writeU32(obj + 0x168u, vecX);
        writeU32(obj + 0x16cu, vecY);
        writeU32(obj + 0x174u, zeroVal);
        writeU32(obj + 0x170u, vecZ);
    }
    return obj;
}

void copySubTransform_02c0e5d8(const u8* src) {
    const u64 ret = callU64(0x02c0e5b0u, src);
    const u32 ok = static_cast<u32>(ret >> 32);
    u8* dst = guestPtr(static_cast<u32>(ret & 0xFFFFFFFFu));
    if (ok != 0u) {
        for (u32 i = 0u; i < 14u; ++i) {
            writeU32(dst + i * 4u, readU32(src + i * 4u));
        }
    }
}

u8* allocUiNodeObj_02c3ffb4(u8* owner) {
    u8* heap = readPtr(owner + 0x1f4u);
    if (heap == nullptr) {
        return nullptr;
    }
    u8* node = callPtr(0x0308e5a0u, 0x28u, heap, 4u);
    if (node == nullptr) {
        return nullptr;
    }
    callVoid(0x02c4f964u, node);
    writeU32(node + 0x04u, 0x101c3d7cu);
    callVoid(0x02c578ccu, node + 0x08u);
    writeU32(node + 0x1cu, 0x101c38f8u);
    writeU32(node + 0x24u, 0x101c3918u);
    writeU8(node + 0x20u, 0u);
    return node;
}

u8* dispatchNodeBuild_02c4f4e8(u8* desc) {
    callVoid(0x02c4f200u, desc + 0x0cu);
    botw::GuestLocal<std::array<u8, 44>> stackBuf;
    u8* b = stackBuf.ptr()->data();
    writeU8(b + 0x00u, 0u);
    writeU8(b + 0x01u, 0u);
    writeU8(b + 0x02u, 0u);
    writeU32(b + 0x04u, readU32(desc + 0x00u));
    writeU32(b + 0x08u, 0u);
    writeU32(b + 0x0cu, readU32(desc + 0x08u));
    writeU32(b + 0x10u, 0u);
    writeU32(b + 0x14u, 0u);
    writeU32(b + 0x18u, 0u);
    writeU32(b + 0x1cu, 0x10263a00u);
    writeU32(b + 0x20u, kSafeStringVtblAddr);
    writeU32(b + 0x24u, 0x101c5fc4u);
    u8* target = readPtr(desc + 0x04u);
    callVoid(0x037d8690u, target, b);
    callVoid(0x02c4f010u, b + 0x28u);
    return target;
}

void syncScreenFocusFlags_02c571f8() {
    u8* info = callPtr(0x03191b70u, readGuestPtr(0x1046cf88u));
    callVoid(0x0318ff5cu, info);
    u32 active = 1u;
    if (readU8(readGuestPtr(0x1046419cu) + 0x10u) == 0u &&
        readU8(readGuestPtr(0x104640c0u) + 0x6e5u) == 0u) {
        active = 0u;
    }
    const u32 argA = callU32(0x02c2d9ecu);
    const u32 argB = callU32(0x02c2d9f8u);
    callVoid(0x03418330u, info + 0x34u, active, info, argA, argB);
}

void destroyUiCameraCtrl_02d46e84(u8* ctrl, u32 flags) {
    if (ctrl != nullptr) {
        writeU32(ctrl + 0x1cu, 0x101e4788u);
        callVoid(0x02d46e44u, ctrl);
        callVoid(0x039883bcu, ctrl + 0x1c8u, 2u);
        callVoid(0x039883bcu, ctrl + 0x174u, 2u);
        callVoid(0x0378da14u, ctrl + 0x158u);
        callVoid(0x0378da14u, ctrl + 0x14cu);
        callVoid(0x02afb26cu, ctrl, 0u);
        if ((flags & 1u) != 0u) {
            callVoid(0x0308e6d0u, ctrl);
        }
    }
}

u32 queryHeapCapacityOrDefault_02d6b8f4() {
    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    u8* handle = handleBuf.ptr()->data();
    writeU8(handle + 0x00u, 0u);
    writeU32(handle + 0x04u, 0u);
    writeU8(handle + 0x08u, 0u);
    callVoid(0x03172cc0u, readGuestPtr(0x1046ce48u), handle);
    if (callS32(0x030e46b0u, handle) == 0) {
        const u32 cap = callU32(0x03172d3cu, readGuestPtr(0x1046ce48u));
        callVoid(0x031f9d70u, handle, 2u);
        return cap;
    }
    callVoid(0x031f9d70u, handle, 2u);
    return 0x1800000u;
}

void registerUiInputSetA_02e38204(u8* target) {
    constexpr std::array<u32, 6> kInputIds = {8u, 9u, 2u, 0xcu, 0u, 6u};
    botw::GuestLocal<std::array<botw::be<u32>, 6>> idBuf;
    for (u32 i = 0u; i < kInputIds.size(); ++i) {
        (*idBuf.ptr())[i] = kInputIds[i];
        callVoid(0x034c9b4cu, target, &(*idBuf.ptr())[i]);
    }
}

void loadUiDataArchive_02e38d60(u8* self) {
    botw::GuestLocal<std::array<u8, 96>> stackBuf;
    u8* base = stackBuf.ptr()->data();
    u8* subKey = base + 0x00u;
    u8* rootKey = base + 0x08u;
    u8* archiveObj = base + 0x10u;
    callVoid(0x037e5bfcu, archiveObj);
    writeGuestSafeString(subKey, 0x10213fe8u);
    callVoid(0x030b0cb8u, archiveObj + 0x08u, subKey);
    writeU8(archiveObj + 0x16u, 1u);
    writeU8(archiveObj + 0x19u, 0u);
    writeGuestSafeString(rootKey, 0x10213fccu);
    callVoid(0x037e63a4u, self + 0x4a8u, rootKey, archiveObj, 0u);
    callVoid(0x037e5be8u, archiveObj, 0u);
}

void bindUiActionHandlers_02e56eb0(u8* self, u32 argA, u32 argB, u8* targetObj) {
    botw::GuestLocal<std::array<u8, 32>> dlgBuf;
    u8* dlgA = dlgBuf.ptr()->data() + 0x00u;
    u8* dlgB = dlgBuf.ptr()->data() + 0x10u;
    writeU32(dlgA + 0x00u, 0x10216228u);
    writePtr(dlgA + 0x04u, targetObj);
    writeU32(dlgA + 0x08u, 0x0000ffffu);
    writeU32(dlgA + 0x0cu, 0x02e563e0u);
    writeU32(dlgB + 0x00u, 0x10216240u);
    writePtr(dlgB + 0x04u, targetObj);
    writeU32(dlgB + 0x08u, 0x0000ffffu);
    writeU32(dlgB + 0x0cu, 0x02e563e4u);
    callVoid(0x02e56ac8u, self, argA, argB, dlgA, dlgB);
}

void registerUiInputSetB_02e5f2b8(u8* target) {
    botw::GuestLocal<std::array<botw::be<u32>, 6>> idBuf;
    (*idBuf.ptr())[0] = 3u;
    callVoid(0x034c9d94u, target, &(*idBuf.ptr())[0]);
    constexpr std::array<u32, 5> kInputIds = {8u, 9u, 0xau, 2u, 6u};
    for (u32 i = 0u; i < kInputIds.size(); ++i) {
        (*idBuf.ptr())[i + 1u] = kInputIds[i];
        callVoid(0x034c9b4cu, target, &(*idBuf.ptr())[i + 1u]);
    }
}

u32 loadResourceEntry_02ebc224(u8* mgr, u8* key, u32 val_2, u32 val_3) {
    u8* lock = mgr + 0x10u;
    callVoid(0x030bb668u, lock);
    if (callS32(0x02ebbb5cu, mgr, mgr + 0x4cu, key, val_2, val_3) == 0) {
        callVoid(0x030bb69cu, lock);
        return 0u;
    }
    callVoid(0x02eb3764u, mgr, mgr + 0x4cu);
    callVoid(0x030bb69cu, lock);
    return 1u;
}

void queryAdjacentTabWrap_02fedcd0(u8* page, u8* outPrevAtEdge, u8* outNextAtEdge) {
    const s32 cur = callS32(0x02fedc88u, page);
    const s32 sel = readS32(page + 0x1b74u);
    if (sel == -1) {
        writeU8(outPrevAtEdge, static_cast<u8>(callU32(0x02fedca4u, page, cur - 1) & 0xffu));
        writeU8(outNextAtEdge, static_cast<u8>(callU32(0x02fedca4u, page, cur + 1) & 0xffu));
        return;
    }
    const s32 prev = callS32(0x03061154u, cur - 1);
    writeU8(outPrevAtEdge, (sel == prev) ? 1u : 0u);
    const s32 next = callS32(0x03061154u, cur + 1);
    writeU8(outNextAtEdge, (readS32(page + 0x1b74u) == next) ? 1u : 0u);
}

void startMovieFadeOut_0304e898(u8* player) {
    updateMovieFadeCommon(player, 0x105481c0u, 0xfdffffffu, 0x4000000u, 0xfbffffffu, 0x8000000u);
}

void startMovieFadeIn_03050b0c(u8* player) {
    updateMovieFadeCommon(player, 0x105481d8u, 0xefffffffu, 0x20000000u, 0xdfffffffu, 0x40000000u);
}

void eraseTrackedListNode_030a980c(u8* listMgr, u8* node) {
    callVoid(0x030bb668u, guestPtr(0x10549740u));
    u8* lock = nullptr;
    if ((readU16(listMgr + 0x90u) & 1u) != 0u) {
        lock = listMgr + 0x54u;
        callVoid(0x030bb668u, lock);
    }
    callVoid(0x0308e808u, node + readS32(listMgr + 0x34u));
    writeS32(listMgr + 0x30u, readS32(listMgr + 0x30u) - 1);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    callVoid(0x030bb69cu, guestPtr(0x10549740u));
}

u8* createDelegateNode_030b9254(u8* node, u32 argA, u32 argB, u32 argC) {
    if (node != nullptr || (node = callPtr(0x0308e578u, 0x20u), node != nullptr)) {
        callVoid(0x030b932cu, node);
        writeU32(node + 0x0cu, 0x1027a908u);
        callVoid(0x030b8f84u, node + 0x10u, argA, argB);
        writePtr(node + 0x04u, node + 0x10u);
        callVoid(0x030b938cu, node, argC);
    }
    return node;
}

BOTW_EXPORT(0x02ea58a8, &uking::ui::initUiResourceSubSystems_02ea58a8);
BOTW_EXPORT(0x02ebc2c0, &uking::ui::dispatchArchiveBatch_02ebc2c0);
BOTW_EXPORT(0x02f0f8e4, &uking::ui::updateCraftIngredientSlot_02f0f8e4);
BOTW_EXPORT(0x02f73670, &uking::ui::formatAndBindLocalizedText_02f73670);
BOTW_EXPORT(0x03002810, &uking::ui::updateUiSubScreenState_03002810);
BOTW_EXPORT(0x03050d94, &uking::ui::resetScreenSubState_03050d94);
BOTW_EXPORT(0x0306d198, &uking::ui::applyPouchSlotAction_0306d198);
BOTW_EXPORT(0x030c86bc, &uking::ui::lookupDagNodeEntry_030c86bc);
BOTW_EXPORT(0x02b31cd4, &uking::ui::initAudioStreamState_02b31cd4);
BOTW_EXPORT(0x02d447f4, &uking::ui::checkActorSubMode_02d447f4);
BOTW_EXPORT(0x02d857cc, &uking::ui::checkPlayerWallTrace_02d857cc);
BOTW_EXPORT(0x02f1d69c, &uking::ui::bindPaneEntryIcon_02f1d69c);
BOTW_EXPORT(0x030a0b80, &uking::ui::initResourceEntry_030a0b80);
BOTW_EXPORT(0x02d9035c, &uking::ui::computeActorStaminaCost_02d9035c);
BOTW_EXPORT(0x02dac4bc, &uking::ui::dispatchActorSoundEvent_02dac4bc);
BOTW_EXPORT(0x02e46394, &uking::ui::runAsyncTaskB_02e46394);
BOTW_EXPORT(0x03055864, &uking::ui::clearMovieRenderState_03055864);
BOTW_EXPORT(0x030b1cd4, &uking::ui::formatToWriter_030b1cd4);
BOTW_EXPORT(0x02b66bac, &uking::ui::addDebugLineSegment_02b66bac);
BOTW_EXPORT(0x02de35dc, &uking::ui::updateBitFlagEntry_02de35dc);
BOTW_EXPORT(0x02e45f58, &uking::ui::runAsyncTaskA_02e45f58);
BOTW_EXPORT(0x02e4929c, &uking::ui::runAsyncTaskC_02e4929c);
BOTW_EXPORT(0x02f82668, &uking::ui::selectTabOption_02f82668);
BOTW_EXPORT(0x0309637c, &uking::ui::readArchiveStream_0309637c);
BOTW_EXPORT(0x030a9a48, &uking::ui::pushTrackedListNode_030a9a48);
BOTW_EXPORT(0x030cb1b4, &uking::ui::calcCalendarDayOfWeek_030cb1b4);
BOTW_EXPORT(0x030f2e34, &uking::ui::destroyLayoutResUnit_030f2e34);
BOTW_EXPORT(0x02b06150, &uking::ui::completeTimerPhase_02b06150);
BOTW_EXPORT(0x02b1ceec, &uking::ui::testChannelFlag_02b1ceec);
BOTW_EXPORT(0x02b3e61c, &uking::ui::renderActorDebugMarker_02b3e61c);
BOTW_EXPORT(0x02b46f74, &uking::ui::initDebugShapeObj_02b46f74);
BOTW_EXPORT(0x02c0e5d8, &uking::ui::copySubTransform_02c0e5d8);
BOTW_EXPORT(0x02c3ffb4, &uking::ui::allocUiNodeObj_02c3ffb4);
BOTW_EXPORT(0x02c4f4e8, &uking::ui::dispatchNodeBuild_02c4f4e8);
BOTW_EXPORT(0x02c571f8, &uking::ui::syncScreenFocusFlags_02c571f8);
BOTW_EXPORT(0x02d46e84, &uking::ui::destroyUiCameraCtrl_02d46e84);
BOTW_EXPORT(0x02d6b8f4, &uking::ui::queryHeapCapacityOrDefault_02d6b8f4);
BOTW_EXPORT(0x02e38204, &uking::ui::registerUiInputSetA_02e38204);
BOTW_EXPORT(0x02e38d60, &uking::ui::loadUiDataArchive_02e38d60);
BOTW_EXPORT(0x02e56eb0, &uking::ui::bindUiActionHandlers_02e56eb0);
BOTW_EXPORT(0x02e5f2b8, &uking::ui::registerUiInputSetB_02e5f2b8);
BOTW_EXPORT(0x02ebc224, &uking::ui::loadResourceEntry_02ebc224);
BOTW_EXPORT(0x02fedcd0, &uking::ui::queryAdjacentTabWrap_02fedcd0);
BOTW_EXPORT(0x0304e898, &uking::ui::startMovieFadeOut_0304e898);
BOTW_EXPORT(0x03050b0c, &uking::ui::startMovieFadeIn_03050b0c);
BOTW_EXPORT(0x030a980c, &uking::ui::eraseTrackedListNode_030a980c);
BOTW_EXPORT(0x030b9254, &uking::ui::createDelegateNode_030b9254);

} // namespace uking::ui
