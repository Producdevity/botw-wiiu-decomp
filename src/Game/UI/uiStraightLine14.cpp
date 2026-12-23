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

[[maybe_unused]] inline void writeGuestU64(u32 addr, u64 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u64>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestPtr(u32 addr, const u8* val) {
#if BOTW_GUEST_LAYOUT
    writeGuestU32(addr, botw::host_to_guest(val));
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
    return static_cast<s16>(*reinterpret_cast<const be<s16>*>(p));
#else
    (void)p;
    return 0;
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

[[maybe_unused]] inline void writeGuestSafeString(u8* dst, u32 cstrAddr) {
    writeU32(dst + 0x00u, cstrAddr);
    writeU32(dst + 0x04u, 0x10263910u);
}

[[maybe_unused]] inline void initBufferedSafeString(u8* dst, u8* charBuf, u32 capacity) {
    writePtr(dst + 0x00u, charBuf);
    writeU32(dst + 0x04u, 0x10263950u);
    writeU32(dst + 0x08u, capacity);
    callVoid(0x030b0fbcu, dst);
    writeU8(readPtr(dst + 0x00u), readGuestU8(0x10263a00u));
}

[[maybe_unused]] inline f32 invSqrtNormLenSq(f32 lenSq, f32 threshold, f32 halfConst,
                                             f32 threeConst) {
    if (threshold < lenSq) {
        const f64 est = 1.0 / std::sqrt(static_cast<f64>(lenSq));
        const f32 estSq = static_cast<f32>(est * est);
        const f32 halfEst = static_cast<f32>(est * static_cast<f64>(halfConst));
        const f32 corr = static_cast<f32>(-std::fma(
            static_cast<f64>(estSq), static_cast<f64>(lenSq), -static_cast<f64>(threeConst)));
        return corr * halfEst;
    }
    return threshold;
}

[[maybe_unused]] inline void bindMapCursorPaneCommon(u8* cursor, u8* pane, u32 xAddr, u32 yAddr,
                                                     u32 keyAAddr, u32 keyBAddr, u32 fnA, u32 fnB) {
    writePtr(cursor + 0x00u, pane);
    if (pane != nullptr) {
        writeU8(pane + 0x44u, static_cast<u8>(readU8(pane + 0x44u) & 0xfeu));
    }
    u8* curPane = readPtr(cursor + 0x00u);
    const f32 valX = readGuestF32(xAddr);
    const f32 valY = readGuestF32(yAddr);
    if (curPane != nullptr) {
        writeF32(curPane + 0x1cu, valX);
        writeF32(curPane + 0x20u, valY);
        writeU8(curPane + 0x44u, static_cast<u8>(readU8(curPane + 0x44u) | 0x10u));
        writeF32(curPane + 0x24u, valX);
        if (readU32(cursor + 0x00u) != 0u) {
            botw::GuestLocal<std::array<u8, 16>> buf;
            u8* base = buf.ptr()->data();
            u8* safeA = base + 0x00u;
            u8* safeB = base + 0x08u;

            writeGuestSafeString(safeA, keyAAddr);
            writePtr(cursor + 0x0cu, callPtr(fnA, cursor, safeA));
            writeGuestSafeString(safeB, keyBAddr);
            writePtr(cursor + 0x04u, callPtr(fnB, cursor, safeB));
        }
    }
}

[[maybe_unused]] inline void updateCraftRowCommon(u8* row, s32 idx, u32 resetFn, u32 setTextFn,
                                                  u32 finishFn) {
    if (idx > 0x16 || callS32(0x02f0d8f4u, row, idx) == 0) {
        callVoid(resetFn, row, 0u);
        return;
    }

    botw::GuestLocal<std::array<u8, 8>> infoBuf;
    u8* info = infoBuf.ptr()->data();
    callVoid(0x03a38bf4u, info);
    if (callS32(0x02f0d700u) == 0) {
        const s32 id = static_cast<s32>(
            readS16(guestPtr(static_cast<u32>(static_cast<s32>(0x102239b6u) + idx * 0x46))));
        callVoid(setTextFn, row, id, info);
        callVoid(finishFn, row, 0u, info);
        return;
    }
    const s32 id = static_cast<s32>(
        readS16(guestPtr(static_cast<u32>(static_cast<s32>(0x10223858u) + idx * 0x46))));
    callVoid(setTextFn, row, id, info);
    callVoid(finishFn, row, 0u, info);
}

[[maybe_unused]] inline u32 parseInt32Common(u8* outVal, u8* str, s32 base, u32 decFn) {
    botw::GuestLocal<std::array<u8, 24>> buf;
    u8* work = buf.ptr()->data();
    u8* basePtr = work + 0x00u;
    u8* signPtr = work + 0x04u;
    u8* cursor = work + 0x08u;
    u8* parsedVal = work + 0x10u;

    writeS32(basePtr, base);
    writePtr(cursor + 0x00u, str);
    writeU32(cursor + 0x04u, 0u);
    callVoid(0x030b3b68u, signPtr, cursor);

    if (readS32(basePtr) > 0 || callS32(0x030b3c54u, basePtr, cursor, str) != 0) {
        if (readS32(basePtr) == 10) {
            return callU32(decFn, outVal, cursor, readS32(signPtr));
        }
        if (callS32(0x030b5950u, parsedVal, cursor) != 0) {
            writeS32(outVal, readS32(parsedVal) * readS32(signPtr));
            return 1u;
        }
    }
    return 0u;
}

} // namespace

namespace uking::ui {

u32 checkNpcShopFlagSet_02ddf5f0() {
    u8* gdtMgr = readGuestPtr(0x1046d3acu);
    if (gdtMgr == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 48>> buf;
    u8* base = buf.ptr()->data();

    writeGuestSafeString(base + 0x00u, 0x101ededcu);
    writeGuestSafeString(base + 0x08u, 0x101eded8u);
    if (callS32(0x031cb6fcu, gdtMgr, base + 0x00u, base + 0x08u) != 0) {
        return 1u;
    }

    writeGuestSafeString(base + 0x10u, 0x101edee8u);
    writeGuestSafeString(base + 0x18u, 0x101eded8u);
    if (callS32(0x031cb6fcu, gdtMgr, base + 0x10u, base + 0x18u) != 0) {
        return 1u;
    }

    writeGuestSafeString(base + 0x20u, 0x101edef4u);
    writeGuestSafeString(base + 0x28u, 0x101eded8u);
    if (callS32(0x031cb6fcu, gdtMgr, base + 0x20u, base + 0x28u) != 0) {
        return 1u;
    }
    return 0u;
}

u32 tryApplyBonusSkill_02b485e4(u8* mgr, s32 slot, u32 value) {
    if (static_cast<u32>(slot - 2) > 8u || slot == 2) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12>> strBuf;
    u8* str = strBuf.ptr()->data();
    writeU8(str + 0x00u, 0u);
    writeU32(str + 0x04u, 0u);
    writeU8(str + 0x08u, 0u);

    if (callS32(0x02b481a0u, mgr, slot, str) == 0 || callS32(0x030e0f04u, str) == 0) {
        callVoid(0x031f9d70u, str, 2u);
        return 0u;
    }

    callVoid(0x030e0e24u, str, value, guestPtr(0x10549dd0u), guestPtr(0x10549dd0u), 0u, 0u, 0u,
             0xffffffffu);
    callVoid(0x02b4841cu, mgr, slot);
    callVoid(0x031f9d70u, str, 2u);
    return 1u;
}

u32 isWithinTargetRange_02b3307c(u8* ctx) {
    if (readS32(ctx + 0x00u) != 2) {
        u8* actor = readPtr(ctx + 0x04u);
        u8* info = readPtr(actor + 0x3b0u);
        if (info != nullptr) {
            if (readS32(info + 0x1cu) > 1) {
                return 0u;
            }
            const f32 range = readF32(ctx + 0x0cu);
            if (range < readGuestF32(0x101ace14u)) {
                return ((readU32(info + 0x0cu) & 0x800u) == 0u) ? 1u : 0u;
            }

            botw::GuestLocal<std::array<u8, 24>> buf;
            u8* base = buf.ptr()->data();
            u8* targetPos = base + 0x00u;
            u8* refPos = base + 0x0cu;

            callVoid(0x03191eb0u, refPos);
            u8* owner = readPtr(ctx + 0x04u);
            writeF32(targetPos + 0x00u, readF32(owner + 0x204u));
            writeF32(targetPos + 0x04u, readF32(owner + 0x214u));
            writeF32(targetPos + 0x08u, readF32(owner + 0x224u));
            const f64 dist = callF64(0x03c6fd44u, refPos, targetPos);
            return (dist < static_cast<f64>(readF32(ctx + 0x0cu))) ? 1u : 0u;
        }
    }
    return 1u;
}

void setupQuestStepDisplay_02f24ec8(u8* self, u8* questArg) {
    callVoid(0x02f24d98u, self, 0u);
    callVoid(0x02f0bb48u, self + 0xc8u);
    callVoid(0x02f24e6cu, self, 1u);

    u8* questMgr = readGuestPtr(0x10469978u);
    const s32 state = callS32(0x02eae914u, questArg, 0u);
    u8* entry = callPtr(0x02ebb38cu, questMgr, state);

    u32 extra = 0u;
    u32 stepMode = 0u;
    const u32 flag = callU32(0x030881b4u, questArg, (state == 3) ? 1u : 0u);
    if (state == 1) {
        extra = callU32(0x03087670u, questArg);
        stepMode = 1u;
    } else if (state == 3) {
        stepMode = 2u;
    }

    u32 valA = 0u;
    u32 valB = 0u;
    if (entry != nullptr) {
        botw::GuestLocal<std::array<u8, 20>> tmpBuf;
        u8* tmp = tmpBuf.ptr()->data();
        writeU32(tmp + 0x00u, 0u);
        writeU32(tmp + 0x04u, 0u);
        writeU32(tmp + 0x08u, 0u);
        writeU32(tmp + 0x0cu, 0u);
        writeU32(tmp + 0x10u, 0u);
        callVoid(0x03087758u, entry, tmp);
        valB = readU32(tmp + 0x04u);
        valA = readU32(tmp + 0x10u);
    }

    callVoid(0x02f0b558u, self + 0xacu, stepMode, valB, flag, valA, extra);
}

u8* constructWeaponSubObj_02b52ac8(u8* self, u32 param) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x50u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x0312a644u, self, param);
    writeU32(self + 0x00u, 0x101af264u);

    u8* sub = self + 0x10u;
    const u32 z0 = readGuestU32(0x10549dd0u);
    const u32 z1 = readGuestU32(0x10549dd4u);
    const u32 z2 = readGuestU32(0x10549dd8u);
    writeU32(sub + 0x00u, z0);
    writeU32(sub + 0x04u, z1);
    writeU32(sub + 0x08u, z2);
    writeU8(sub + 0x0cu, 0u);
    writeU8(sub + 0x0du, 0u);
    writeU8(sub + 0x0eu, 0u);
    writeU8(sub + 0x0fu, 1u);

    writeU32(sub + 0x10u, z0);
    writeU32(sub + 0x14u, z1);
    writeU32(sub + 0x18u, z2);
    writeU32(sub + 0x1cu, 0u);

    writeU32(sub + 0x20u, readGuestU32(0x10549de8u));
    writeU32(sub + 0x24u, readGuestU32(0x10549decu));
    const u32 scale = readGuestU32(0x101af260u);
    const u32 v2 = readGuestU32(0x10549df0u);
    writeU32(sub + 0x28u, v2);
    writeU32(sub + 0x2cu, scale);

    writeU32(sub + 0x30u, z0);
    writeU32(sub + 0x34u, z1);
    writeU32(sub + 0x38u, z2);
    writeU32(sub + 0x3cu, scale);

    return self;
}

u32 closeShopScreen_02c29164(u8* screen, u8* arg) {
    botw::GuestLocal<std::array<u8, 8>> safeBuf;
    u8* safe = safeBuf.ptr()->data();

    writeGuestSafeString(safe, 0x101c2404u);
    callVoid(0x03622b7cu, screen + 0x360u, safe);
    writeU8(screen + 0x6f0u, 0u);
    writeU8(screen + 0x1edu, static_cast<u8>(readU8(screen + 0x1edu) & 0xfeu));
    callVoid(0x02c28b10u, arg);

    if (readU32(screen + 0x204u) != 0u) {
        callVoid(0x02c29090u, screen);
    }

    if (readU8(screen + 0x555u) != 0u) {
        u8* mgr = readGuestPtr(0x10467c80u);
        if (mgr != nullptr) {
            callVoid(0x02e3c99cu, mgr, 1u);
            u8* overlay = readGuestPtr(0x1046ff38u);
            if (overlay != nullptr) {
                writeU8(overlay + 0x45u, 1u);
            }
        }
    }

    callVoid(0x02e520d0u, readGuestPtr(0x10467cacu));
    writeU8(readGuestPtr(0x1047c2b8u) + 0x2cu, 0u);
    writeGuestSafeString(safe, 0x101c2400u);
    writeU8(screen + 0x111u, 0u);
    callVoid(0x03622b7cu, screen + 0x360u, safe);
    return 1u;
}

u8* constructDemoCameraCtrl_02dacf14(u8* self, u32 param) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x90u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0x101e9968u);
    writeU8(self + 0x08u, 0u);
    writeU32(self + 0x04u, 0x101e9978u);
    writeU32(self + 0x0cu, param);
    writeU32(self + 0x10u, 0x20000u);

    callVoid(0x02db043cu, self + 0x14u);
    callVoid(0x02db06f4u, self + 0x18u);
    callVoid(0x02db08ecu, self + 0x1cu);
    callVoid(0x037d6948u, self + 0x20u, self + 0x04u);

    writeU32(self + 0x54u, 0u);
    writeU32(self + 0x84u, 0u);
    writeU32(self + 0x68u, 0u);
    writeU32(self + 0x10u, readU32(self + 0x10u) | 2u);
    writeU32(self + 0x58u, 0u);
    writeU32(self + 0x5cu, 0u);
    writeU32(self + 0x60u, 0u);
    writeU32(self + 0x64u, 0u);
    writeU32(self + 0x6cu, 0u);
    writeU32(self + 0x70u, 0u);
    writeU32(self + 0x74u, 0u);
    writeU32(self + 0x78u, 0u);
    writeU32(self + 0x7cu, 0u);
    writeU32(self + 0x80u, 0u);
    writeU32(self + 0x4cu, 0u);
    writeU32(self + 0x88u, 0u);
    writeU32(self + 0x50u, 1u);
    writeU32(self + 0x8cu, 0u);
    return self;
}

void flushGpuRingWait_0309c8dc(u8* ctx) {
    callVoid(0x04004e60u, readPtr(ctx + 0x378u), 0x20u);

    const s32 mode = readS32(ctx + 0xc8u);
    const u32 idx0 = (mode != 0) ? 2u : 0u;
    const u32 idx1 = (mode == 0) ? 1u : 3u;
    const u32 idx2 = (mode == 0) ? 2u : 0u;
    const u32 idx3 = (mode == 0) ? 3u : 1u;

    const u32 order[7] = {idx0, idx1, idx0, idx2, idx0, idx3, idx0};
    for (u32 slot : order) {
        u8* ring = readPtr(ctx + 0x378u);
        callVoid(0x04004618u, readU32(ring + slot * 8u), readU32(ring + slot * 8u + 4u));
    }
}

u32 matchRecipeCategoryName_02f0dea4(u8* self, u8* recipeArg, u32 idx, u8* targetStr) {
    u8* list = callPtr(0x02f0dd58u, self, recipeArg);
    if (list != nullptr && static_cast<s32>(idx) < readS32(list + 0x00u)) {
        u8* entry = nullptr;
        if (idx < readU32(list + 0x00u)) {
            entry = readPtr(readPtr(list + 0x08u) + idx * 4u);
        }
        if (entry != nullptr) {
            botw::GuestLocal<std::array<u8, 276>> buf;
            u8* base = buf.ptr()->data();
            u8* safe = base + 0x00u;
            u8* fixedStr = base + 0x08u;
            u8* charBuf = base + 0x14u;

            writeGuestSafeString(safe, 0x10223fc4u);
            initBufferedSafeString(fixedStr, charBuf, 0x100u);
            writeU32(fixedStr + 0x04u, 0x1022332cu);
            callVoid(0x02f0ccd4u, entry, fixedStr);
            return (callS32(0x03082c70u, safe, fixedStr, targetStr) == 0) ? 1u : 0u;
        }
    }
    return 0u;
}

void resetMapScreenState_03027070(u8* screen) {
    callVoid(0x03024d64u, screen + 0x1c48u);
    callVoid(0x03026e68u, screen + 0x1c48u);
    callVoid(0x03a31b10u, readPtr(screen + 0x1c08u), 0u, 0u);
    callVoid(0x03a31b10u, readPtr(screen + 0x1c0cu), 0u, 0u);
    callVoid(0x03a31b10u, readPtr(screen + 0x1c10u), 0u, 0u);

    u8* mgr = callPtr(0x035194bcu);
    if (mgr != nullptr) {
        u8* sub = readPtr(mgr + 0x48u);
        if (sub != nullptr) {
            botw::GuestLocal<std::array<u8, 8>> safeBuf;
            u8* safe = safeBuf.ptr()->data();

            writeGuestSafeString(safe, 0x10254a20u);
            callVoid(0x035276bcu, sub, safe, static_cast<f64>(readGuestF32(0x102548ecu)));
            writeGuestSafeString(safe, 0x10254a20u);
            callVoid(0x03527610u, sub, safe);
        }

        if (readU8(screen + 0x1e85u) != 0u) {
            botw::GuestLocal<std::array<u8, 4>> flagBuf;
            writeU32(flagBuf.ptr()->data(), 1u);
            callVoid(0x03513210u, mgr, flagBuf.ptr()->data());
        }
        if (readU8(screen + 0x1e86u) != 0u) {
            botw::GuestLocal<std::array<u8, 4>> flagBuf;
            writeU32(flagBuf.ptr()->data(), 1u);
            callVoid(0x035132ccu, mgr, flagBuf.ptr()->data());
        }
    }
}

u32 submitSoundEvent_03088aac(u8* desc, u32 param) {
    u8* mgr = readGuestPtr(0x10463708u);
    if (desc != nullptr && mgr != nullptr) {
        const u32 type = callU32(0x03088a48u, readU32(desc + 0x08u));
        if (type < 3u) {
            botw::GuestLocal<std::array<u8, 8>> vecBuf;
            callVoid(0x0249c730u, vecBuf.ptr()->data(), desc);
            callVoid(0x02a15998u, mgr, type, desc + 0x18u, readU32(desc + 0x10u),
                     vecBuf.ptr()->data(), param);
            return 1u;
        }
        if (type < 6u) {
            callVoid(0x02a15e44u, mgr, type, desc + 0x18u, readU32(desc + 0x10u), param);
            return 1u;
        }
    }
    return 0u;
}

u32 readCameraVectorTriple_02e5754c(u8* dst, u8* src) {
    if (readU32(src + 0x04u) != 0u) {
        u8* mtx = callPtr(0x030e3a9cu, src);
        if (callS32(0x037d1664u, mtx) == 0) {
            u8* vecA = callPtr(0x030e3c50u, src);
            if (callS32(0x037d1604u, vecA) == 0) {
                u8* vecB = callPtr(0x030e4088u, src);
                if (callS32(0x037d1604u, vecB) == 0) {
                    callVoid(0x03c6fe5cu, mtx, dst + 0x14u);
                    writeF32(dst + 0x44u, readF32(vecA + 0x00u));
                    writeF32(dst + 0x48u, readF32(vecA + 0x04u));
                    writeF32(dst + 0x4cu, readF32(vecA + 0x08u));
                    writeF32(dst + 0x50u, readF32(vecB + 0x00u));
                    writeF32(dst + 0x54u, readF32(vecB + 0x04u));
                    writeF32(dst + 0x58u, readF32(vecB + 0x08u));
                    return 1u;
                }
            }
        }
    }
    return 0u;
}

void initCaptureTexturePane_02f2e2ac(u8* unused, u8* holder, u8* dstTex, u8* texInfo) {
    (void)unused;
    if (dstTex != nullptr && holder != nullptr) {
        callVoid(0x04004fd0u, dstTex + 0x0cu, texInfo + 0x18u, 0x74u, 0u);
        writeU32(dstTex + 0x80u, 0u);
        writeU32(dstTex + 0x90u, 0x00010203u);
        writeU32(dstTex + 0x88u, 0u);
        writeU32(dstTex + 0x84u, readU32(dstTex + 0x1cu));
        writeU32(dstTex + 0x8cu, readU32(dstTex + 0x18u));
        writeU32(dstTex + 0x20u, 0x41au);
        callVoid(0x040046c8u, dstTex + 0x0cu);

        botw::GuestLocal<std::array<u8, 4>> flagBuf;
        u8* flags = flagBuf.ptr()->data();
        callVoid(0x03c53d80u, flags, 0x41au, 1u);

        s32 width = readS32(texInfo + 0x1cu);
        if (width < 1) {
            width = 1;
        }
        const s32 minHeight = static_cast<s32>(callU32(0x03a7e470u, texInfo));
        s32 height = readS32(texInfo + 0x20u);
        if (height < minHeight) {
            height = minHeight;
        }

        writeU32(dstTex + 0x00u, 1u);
        writeU8(dstTex + 0x08u, readU8(flags + 0x03u));
        writeU16(dstTex + 0x04u, static_cast<u16>(width));
        writeU16(dstTex + 0x06u, static_cast<u16>(height));
        callVoid(0x03c49050u, readPtr(holder + 0x0cu), dstTex);
    }
}

u32 resolvePouchTabLabel_02f8ef78(u8* screen) {
    const u32 tab = readU32(screen + 0x1bbcu);
    u32 strAddr = 0u;
    if (tab == 0u) {
        strAddr = 0x10237630u;
    } else if (tab == 1u) {
        strAddr = 0x10237600u;
    } else if (tab < 3u) {
        strAddr = 0x10237618u;
    } else if (tab == 3u) {
        strAddr = 0x102375e8u;
    } else {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 8>> safeBuf;
    u8* safe = safeBuf.ptr()->data();
    writeGuestSafeString(safe, strAddr);
    return callU32(0x02eaf158u, readGuestPtr(0x10469978u), safe, 1u);
}

void configureScanBuffers_030a4a70(u8* cfg, u8* buf) {
    botw::GuestLocal<std::array<u8, 12>> outBuf;
    u8* outSize = outBuf.ptr()->data() + 0x00u;
    u8* outUnk = outBuf.ptr()->data() + 0x04u;

    const u32 mode = readU32(cfg + 0x0cu);
    if (mode == 0u) {
        const u32 tvMode = (readS32(cfg + 0x10u) == 0) ? 3u : 5u;
        callVoid(0x04004588u, tvMode, 0x1au, 2u, outSize, outUnk);
        callVoid(0x040048d0u, readPtr(cfg + 0x14u), readU32(outSize), tvMode, buf, 2u);
        return;
    }
    if (mode == 1u) {
        callVoid(0x04004558u, 1u, 0x1au, 2u, outSize, outUnk);
        callVoid(0x04004790u, readPtr(cfg + 0x14u), readU32(outSize), 1u, buf, 2u);
    }
}

void updateTrackNode_02b19258(u8* node) {
    u8* track = callPtr(0x037966a8u, readU32(node + 0x00u));
    if (track != nullptr) {
        if (callS32(0x0344a50cu, track) != 0) {
            const u32 valA = callU32(0x0344a524u, track);
            const u32 valB = callU32(0x0344a518u, track);
            if (readU8(node + 0xa0u) == 0u) {
                callVoid(0x02b182f8u, node, valB);
                callVoid(0x02b18120u, node, node + 0x04u);
                writeU8(node + 0xa0u, 1u);
            }
            callVoid(0x02b18368u, node, valB, valA, static_cast<f64>(readF32(node + 0xa4u)));
            return;
        }
        if (readU8(node + 0xa0u) != 0u) {
            callVoid(0x02b18140u, node, node + 0x04u);
            writeU8(node + 0xa0u, 0u);
        }
    }
}

void updateCraftRowA_02f0dc68(u8* row, s32 idx) {
    updateCraftRowCommon(row, idx, 0x02f0dbc8u, 0x02f0dc14u, 0x02f0dbacu);
}

void updateCraftRowB_02f0f43c(u8* row, s32 idx) {
    updateCraftRowCommon(row, idx, 0x02f0ed40u, 0x02f0f334u, 0x02f0f388u);
}

void setFormattedPaneCount_0301d63c(u8* screen, u32 count) {
    u8* widget = readPtr(screen + 0x1bacu);
    if (widget != nullptr) {
        if (readU8(widget + 0x55u) != 2u || readU8(widget + 0x55u) == 1u) {
            callVoid(0x03a31898u, widget, 0u, 0u, 1u);
        }

        botw::GuestLocal<std::array<u8, 32>> buf;
        u8* base = buf.ptr()->data();
        u8* strBuf = base + 0x00u;
        u8* charBuf = base + 0x0cu;
        u8* safe = base + 0x14u;

        initBufferedSafeString(strBuf, charBuf, 8u);
        writeU32(strBuf + 0x04u, 0x10252c04u);
        callVoid(0x030b0e10u, strBuf, guestPtr(0x10252f34u), count);
        writeGuestSafeString(safe, 0x10252f38u);
        callVoid(0x03082e18u, readPtr(screen + 0x1bacu), safe, strBuf);
    }
}

u8* resolveFileDevice_03098c74(u8* mgr, u8* pathArg, u8* outPath) {
    botw::GuestLocal<std::array<u8, 44>> buf;
    u8* base = buf.ptr()->data();
    u8* strBuf = base + 0x00u;
    u8* charBuf = base + 0x0cu;

    initBufferedSafeString(strBuf, charBuf, 0x20u);
    writeU32(strBuf + 0x04u, 0x1025fac8u);

    u8* device = nullptr;
    if (callS32(0x03099a68u, strBuf, pathArg) == 0) {
        device = readPtr(mgr + 0x1cu);
    } else {
        device = callPtr(0x03098b7cu, mgr, strBuf);
    }

    if (device == nullptr) {
        return nullptr;
    }
    if (outPath != nullptr) {
        callVoid(0x0309a1c0u, outPath, pathArg);
    }
    return device;
}

void uploadRenderTargetColor_030a4f34(u8* target, u8* surface, u32 slice, u8* heap) {
    const u32 count = callU32(0x03c6f6a8u, surface);
    if (slice < count) {
        callVoid(0x03c6f6b4u, slice, surface);
        u8* ptrA = callPtr(0x03c6f6c4u, slice, surface);
        u8* ptrB = callPtr(0x03c6f6d4u, slice, surface);
        const u32 size = callU32(0x03c6f6e4u, slice, surface);

        u8* allocB = nullptr;
        if (ptrB != nullptr) {
            allocB = callPtr(0x0308e5b4u, ptrB, heap, size);
        }
        u8* allocA = callPtr(0x0308e5b4u, ptrA, heap, size);
        callVoid(0x03c6f7c8u, target, allocA, allocB, slice, surface);
        callVoid(0x040046d0u, 0x42u, readPtr(target + 0x24u), readU32(target + 0x20u));
        if (ptrB != nullptr) {
            callVoid(0x040046d0u, 0x42u, readPtr(target + 0x2cu), readU32(target + 0x28u));
        }
    }
}

u32 registerNavPoint_02b66f68(u8* nav, u8* pos, u8* mtx) {
    if (nav == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 36>> buf;
    u8* base = buf.ptr()->data();
    u8* vecA = base + 0x00u;
    u8* vecB = base + 0x18u;

    const f32 m03 = readF32(mtx + 0x0cu);
    const f32 m13 = readF32(mtx + 0x1cu);
    const f32 m23 = readF32(mtx + 0x2cu);
    const f32 m02 = readF32(mtx + 0x08u);
    const f32 m12 = readF32(mtx + 0x18u);
    const f32 m22 = readF32(mtx + 0x28u);

    writeF32(vecA + 0x00u, m03);
    writeF32(vecA + 0x04u, m13);
    writeF32(vecA + 0x08u, m23);
    writeF32(vecA + 0x0cu, m02);
    writeF32(vecA + 0x10u, m12);
    writeF32(vecA + 0x14u, m22);

    writeF32(vecB + 0x00u, m02);
    writeF32(vecB + 0x04u, m12);
    writeF32(vecB + 0x08u, m22);

    if (callS32(0x02b66938u, pos, vecA, vecB) != 0 &&
        callS32(0x02b66eecu, nav, pos, 0u, 0xffffffffu) != 0) {
        return 1u;
    }
    return 0u;
}

void allocateSaveWorkBuffer_02de445c(u8* mgr) {
    if (readU32(mgr + 0x254u) == 0u) {
        botw::GuestLocal<std::array<u8, 40>> buf;
        u8* base = buf.ptr()->data();
        u8* safe = base + 0x00u;
        u8* stream = base + 0x08u;

        writeGuestSafeString(safe, readGuestU32(0x10464184u));
        if (callS32(0x03098d64u, readGuestPtr(0x1046c86cu), mgr + 0x254u, safe, 1u, 0u) != 0) {
            u8* workBuf = callPtr(0x0308e5b4u, 0x200000u, readU32(mgr + 0x250u), 0x40u);
            callVoid(0x030b9120u, stream, workBuf, 0x200000u, 1u);
            callVoid(0x030d1fd8u, readU32(mgr + 0x284u), stream, readU32(mgr + 0x250u), 0u,
                     readU32(mgr + 0x288u));
            callVoid(0x0309817cu, mgr + 0x254u, workBuf, readU32(stream + 0x1cu));
            if (readU32(mgr + 0x254u) != 0u) {
                callVoid(0x030980b4u, mgr + 0x254u);
            }
            callVoid(0x030b91c8u, stream, 2u);
        }
    }
}

void initShopSubPaneA_02fb9ec0(u8* screen, u8* heap) {
    writePtr(screen + 0x1b68u,
             callPtr(0x03a2fe80u, readPtr(screen + 0x18u), guestPtr(0x10242314u), 1u));
    writePtr(screen + 0x1b6cu,
             callPtr(0x03a2fe80u, readPtr(screen + 0x18u), guestPtr(0x1024231cu), 1u));

    u8* pane = callPtr(0x03a3fd94u, screen, guestPtr(0x10242328u));
    if (pane != nullptr) {
        u8* mem = callPtr(0x0308e5a0u, 0x5c4u, heap, 4u);
        u8* sub = nullptr;
        if (mem != nullptr) {
            sub = callPtr(0x02e6e0e8u, mem);
        }
        writePtr(screen + 0x1b70u, sub);
        if (sub != nullptr) {
            callVoid(0x02e6e1d0u, sub, pane, 1u);
            u8* installed = readPtr(screen + 0x1b70u);
            writeU8(installed + 0x5b4u, 1u);
            callVoid(0x02e6fad4u, installed, static_cast<f64>(readGuestF32(0x10242310u)));
        }
        writePtr(screen + 0x1b74u, callPtr(0x03a3fd78u, screen, guestPtr(0x10242328u)));
    }
}

u32 parseSignedInt32_030b5be0(u8* outVal, u8* str, s32 base) {
    return parseInt32Common(outVal, str, base, 0x030b5a90u);
}

u32 parseUnsignedInt32_030b5e38(u8* outVal, u8* str, s32 base) {
    return parseInt32Common(outVal, str, base, 0x030b5cccu);
}

void updateGaugeSweep_02b4684c(u8* gauge) {
    callVoid(0x02b4cda0u, gauge);
    if ((readU32(gauge + 0x148u) & 1u) != 0u &&
        callS32(0x02d497c4u, readGuestPtr(0x10463f38u)) != 0) {
        const f32 curAngle = readF32(gauge + 0x158u);
        const f32 step = readGuestF32(0x101ae7bcu);
        if (callS32(0x02b4639cu, gauge, 1u, static_cast<f64>(curAngle), static_cast<f64>(step)) >
            1) {
            const f32 period = readGuestF32(0x101ae7b8u);
            botw::GuestLocal<std::array<u8, 8>> rangeBuf;
            u8* minPtr = rangeBuf.ptr()->data() + 0x00u;
            u8* curPtr = rangeBuf.ptr()->data() + 0x04u;

            writeF32(minPtr, readGuestF32(0x101ae7a0u));
            writeF32(curPtr, period);
            callVoid(0x02b46734u, gauge, minPtr, curPtr);

            f32 nextVal = readF32(curPtr);
            const f32 minVal = readF32(minPtr);
            if (nextVal < minVal) {
                nextVal = nextVal + period;
                writeF32(curPtr, nextVal);
            }
            const f32 span = period - (nextVal - minVal);
            const f32 ratio = span * readGuestF32(0x101ae7c0u);
            callVoid(0x02b4639cu, gauge, 0u, static_cast<f64>(nextVal), static_cast<f64>(ratio));
            writeF32(gauge + 0x158u, readF32(curPtr));
        }
    }
}

f64 computeNormalizedDistRatio_02b7e83c(u8* unused, const u8* posA, const u8* posB) {
    (void)unused;
    botw::GuestLocal<std::array<u8, 12>> vecBuf;
    u8* vec = vecBuf.ptr()->data();
    callVoid(0x02b65a94u, vec);

    const f32 dz = readF32(posB + 0x08u) - readF32(posA + 0x08u);
    const f32 dx = readF32(posB + 0x00u) - readF32(posA + 0x00u);
    const f32 distSq = static_cast<f32>(
        std::fma(static_cast<f64>(dx), static_cast<f64>(dx), static_cast<f64>(dz * dz)));

    const f32 threshold = readGuestF32(0x101b0ab4u);
    const f32 halfConst = readGuestF32(0x101b0ab8u);
    const f32 threeConst = readGuestF32(0x101b0abcu);

    const f32 invDist = invSqrtNormLenSq(distSq, threshold, halfConst, threeConst);

    const f32 vx = readF32(vec + 0x00u);
    const f32 vz = readF32(vec + 0x08u);
    const f32 refSq = static_cast<f32>(
        std::fma(static_cast<f64>(vx), static_cast<f64>(vx), static_cast<f64>(vz * vz)));
    const f32 invRef = invSqrtNormLenSq(refSq, threshold, halfConst, threeConst);

    return static_cast<f64>((invDist * distSq) / (invRef * refSq));
}

void initMainMenuScene_02edf810(u8* scene, u32 arg) {
    writeU32(scene + 0x2b0u, readGuestU32(0x104698f8u));
    writeGuestPtr(0x10469b24u, scene);
    callVoid(0x02edd2acu, scene, arg);

    botw::GuestLocal<std::array<u8, 64>> buf;
    u8* base = buf.ptr()->data();
    u8* safeOut = base + 0x00u;
    u8* safeKey = base + 0x0cu;
    u8* strArr = base + 0x14u;

    writeGuestSafeString(safeKey, 0x1021fc04u);
    writePtr(scene + 0x250u, callPtr(0x03009e0cu, readPtr(scene + 0xa0u), safeKey));

    writeGuestSafeString(safeOut, 0x10263a00u);
    writeU32(safeOut + 0x08u, 0u);
    callVoid(0x02ee7110u, strArr, guestPtr(0x1021fc14u));

    u8* table = readGuestPtr(0x1047e650u);
    u8* slotPtr = readPtr(table + 0x18u);
    if (readU32(table + 0x14u) > 0x2au) {
        slotPtr += 0x2au * 4u;
    }
    u8* entry = readPtr(slotPtr);
    if (entry != nullptr) {
        entry += 0x10u;
    }
    writePtr(safeOut + 0x08u, entry);
    callVoid(0x030b0cb8u, safeOut, strArr);
}

u32 queryPauseMenuMode_02f1d8dc() {
    const s32 mode = callS32(0x02eaa29cu, readGuestPtr(0x104698f8u));
    if (mode == 0) {
        return 1u;
    }
    if (mode == 1) {
        botw::GuestLocal<std::array<u8, 80>> buf;
        u8* base = buf.ptr()->data();
        u8* strBuf = base + 0x00u;
        u8* charBuf = base + 0x0cu;

        initBufferedSafeString(strBuf, charBuf, 0x40u);
        const u8 emptyChar = readGuestU8(0x10263a00u);
        writeU8(readPtr(strBuf + 0x00u), emptyChar);
        writeU32(strBuf + 0x04u, 0x10225e94u);
        callVoid(0x02ea38e4u, readGuestPtr(0x104698f8u), strBuf);
        if (readU8(readPtr(strBuf + 0x00u)) == emptyChar) {
            return 2u;
        }
        return 3u;
    }
    return 0u;
}

void copyIdentityMatrices_030ddcb8(u8* dstMat44, u8* dstVec4) {
    if (readGuestU32(0x1054ae44u) == 0u) {
        const u32 f1 = readGuestU32(0x1027d074u);
        const u32 f0 = readGuestU32(0x1027d070u);
        const u32 fNeg = readGuestU32(0x1027d06cu);
        const u32 fHalf = readGuestU32(0x1027d068u);

        writeGuestU32(0x1054adfcu, f0);
        writeGuestU32(0x1054ae04u, fNeg);
        writeGuestU32(0x1054ae18u, fNeg);
        writeGuestU32(0x1054ae28u, fNeg);
        writeGuestU32(0x1054ae1cu, f0);
        writeGuestU32(0x1054ae00u, f0);
        writeGuestU32(0x1054adf8u, f0);
        writeGuestU32(0x1054ae10u, f0);
        writeGuestU32(0x1054ae44u, 1u);
        writeGuestU32(0x1054ae08u, f0);
        writeGuestU32(0x1054ae24u, f1);
        writeGuestU32(0x1054ae34u, f0);
        writeGuestU32(0x1054ae30u, f0);
        writeGuestU32(0x1054ae0cu, f0);
        writeGuestU32(0x1054ae38u, f0);
        writeGuestU32(0x1054adf4u, fHalf);
        writeGuestU32(0x1054ae20u, f0);
        writeGuestU32(0x1054ae14u, f0);
        writeGuestU32(0x1054ae2cu, f1);
    }

    if (dstMat44 != nullptr) {
        callVoid(0x04004fd0u, dstMat44, guestPtr(0x1054adf4u), 0x48u, 0u);
    }
    if (dstVec4 != nullptr) {
        callVoid(0x04004fd0u, dstVec4, guestPtr(0x1027d010u), 4u, 0u);
    }
}

void activateMarkerVisual_02b2fb04(u8* obj, u32 idx) {
    if (callS32(0x02b2e698u, obj, idx) != 0) {
        botw::GuestLocal<std::array<u8, 12>> vecBuf;
        u8* vec = vecBuf.ptr()->data();
        const u32 c0 = readGuestU32(0x101ac9d8u);
        const u32 c1 = readGuestU32(0x101acb4cu);
        writeU32(vec + 0x00u, c0);
        writeU32(vec + 0x04u, c1);
        writeU32(vec + 0x08u, c0);

        u8* slot = obj + 0x0cu;
        if (idx < 3u) {
            slot += idx * 0x18u;
        }
        callVoid(0x0294d96cu, readPtr(obj + 0x04u), vec, readU32(readPtr(slot + 0x08u)), 1u, 0u, 0u,
                 0u);
        return;
    }

    u8* visual = callPtr(0x02b2f48cu, obj, idx);
    if (visual != nullptr) {
        u8* slot = obj + 0x74u;
        if (idx < 3u) {
            slot += idx * 4u;
        }
        callVoid(0x02b38a18u, readPtr(slot), visual, 1u);
    }
}

u32 isItemCraftAvailable_02c0029c(u8* ctx) {
    botw::GuestLocal<std::array<u8, 12>> strBuf;
    u8* str = strBuf.ptr()->data();
    writeU8(str + 0x00u, 0u);
    writeU32(str + 0x04u, 0u);
    writeU8(str + 0x08u, 0u);

    u8* mgr = readGuestPtr(0x1046ce48u);
    if (mgr != nullptr && callS32(0x03172584u, mgr, str) != 0) {
        const u32 flag = callU32(0x0339713cu, str) & 0xffu;
        callVoid(0x031f9d70u, str, 2u);
        return flag ^ 1u;
    }

    u8* item = callPtr(0x02c036e4u, ctx + 0x20u);
    if (item == nullptr) {
        callVoid(0x031f9d70u, str, 2u);
        return 0u;
    }

    const u32 flag = callU32(0x02c0f15cu, item + 0xcb8u, 2u) & 0xffu;
    callVoid(0x031f9d70u, str, 2u);
    return flag ^ 1u;
}

u8* constructUiListCtrl_02e91174(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x40u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x3cu, 0x10219f58u);
    writeU32(self + 0x08u, readGuestU32(0x10219540u));
    writeU32(self + 0x10u, 0x19u);
    writeU32(self + 0x14u, 0x21u);
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x0cu, 0x2du);
    writeU32(self + 0x18u, readGuestU32(0x1052bef0u));
    writeU32(self + 0x1cu, readGuestU32(0x1052bef4u));
    writeU32(self + 0x20u, readGuestU32(0x1052bef8u));
    writeU32(self + 0x24u, readGuestU32(0x1052bcdcu));
    writeU32(self + 0x28u, readGuestU32(0x1052bce0u));
    writeU32(self + 0x2cu, 0u);
    writeU32(self + 0x38u, 0u);
    writeU32(self + 0x34u, 0xffffffffu);
    writeU32(self + 0x30u, 0xffffffffu);
    return self;
}

void updatePauseItemTimer_02f7131c(u8* slot) {
    u8* mgr = callPtr(0x02f70498u);
    if (mgr != nullptr) {
        const u32 group = callU32(0x02e73e44u, slot);
        u32 baseAddr = 0x10535dd0u;
        if (group < 5u) {
            baseAddr += group * 4u;
        }
        const s32 itemIdx = callS32(0x02e73e54u, slot);
        u8* timerObj = readPtr(slot + 0x2ecu);
        const u32 totalIdx = readU32(guestPtr(baseAddr)) + static_cast<u32>(itemIdx);
        u32 entryAddr = 0x10535de4u;
        if (totalIdx < 500u) {
            entryAddr += totalIdx * 0x4cu;
        }

        const u32 rawCount = callU32(0x03c457dcu, timerObj);
        const f32 elapsed =
            static_cast<f32>(packedUintToDouble(rawCount) - readGuestF64(0x102315c8u));
        const u32 matched = (readF32(timerObj + 0x0cu) == elapsed) ? 1u : 0u;
        callVoid(0x02f711d0u, mgr, readU32(slot + 0x00u), guestPtr(entryAddr), matched);
    }
}

void bindMapCursorPaneA_03023990(u8* cursor, u8* pane) {
    bindMapCursorPaneCommon(cursor, pane, 0x10254860u, 0x10254864u, 0x10254868u, 0x10254878u,
                            0x030236c4u, 0x03023840u);
}

void bindMapCursorPaneB_0302a340(u8* cursor, u8* pane) {
    bindMapCursorPaneCommon(cursor, pane, 0x102556d0u, 0x102556d4u, 0x102556d8u, 0x102556e8u,
                            0x0302a074u, 0x0302a1f0u);
}

void updateAppMenuHighlight_02c13130(u8* ctrl) {
    u8* screen = readPtr(ctrl + 0x00u);
    u8* lyt = readPtr(screen + 0x394u);
    if (lyt != nullptr) {
        botw::GuestLocal<std::array<u8, 16>> buf;
        u8* base = buf.ptr()->data();
        u8* safeA = base + 0x00u;
        u8* safeB = base + 0x08u;

        writeU32(safeA + 0x00u, readGuestU32(0x101c0298u));
        writeU32(safeA + 0x04u, readGuestU32(0x101c029cu));
        if (callS32(0x0370f4fcu, lyt, 0x20u, 0u, safeA, 1u) != 0) {
            callVoid(0x02c1a924u, screen);
        }

        writeU32(safeB + 0x00u, readGuestU32(0x101c02a0u));
        writeU32(safeB + 0x04u, readGuestU32(0x101c02a4u));
        if (callS32(0x0370f4fcu, lyt, 0x20u, 0u, safeB, 1u) != 0) {
            callVoid(0x02c1a75cu, screen);
        }
    }

    u8* state = readPtr(ctrl + 0x20u);
    if (state != nullptr) {
        const u8 val = readU8(state + 0x41u);
        writeU8(state + 0x41u, 0u);
        writeU8(state + 0x42u, val);
    }
}

u32 triggerActorDialogIfReady_02d528c8(u8* actor, u8* arg) {
    if (arg != nullptr) {
        if (readU8(actor + 0x2408u) != 0u) {
            return 1u;
        }
        if (callS32(0x0378da88u, readGuestPtr(0x1046407cu) + 0x74u) != 0) {
            return callU32(0x02d52714u, actor, arg, 4u, guestPtr(0x10549dd0u), 0u,
                           guestPtr(0x10549dd0u));
        }
    }
    return callU32(0x02d52714u, actor, arg, 0u, guestPtr(0x10549dd0u), 0u, guestPtr(0x10549dd0u));
}

void updateSensorTargetHandle_02d64810(u8* sensor) {
    const s32 mode = readS32(sensor + 0x16fcu);
    if (mode == 1) {
        writeU64(sensor + 0x1d74u, callU64(0x0359baa8u, sensor, guestPtr(0x101e575cu), 0u));
        return;
    }
    if (mode == 2) {
        writeU64(sensor + 0x1d74u, callU64(0x0359baa8u, sensor, guestPtr(0x101e5770u), 0u));
        return;
    }
    if (mode == 3) {
        writeU64(sensor + 0x1d74u, callU64(0x0359baa8u, sensor, guestPtr(0x101e5784u), 0u));
    }
}

u32 hasChangedQuestCount_02d6da7c() {
    u8* mgr = readGuestPtr(0x1046ce48u);
    botw::GuestLocal<std::array<u8, 12>> strBuf;
    u8* str = strBuf.ptr()->data();
    writeU8(str + 0x00u, 0u);
    writeU32(str + 0x04u, 0u);
    writeU8(str + 0x08u, 0u);

    if (callS32(0x031726fcu, mgr, 1u) == 0 && callS32(0x031727e4u, mgr, 1u, 0u, str) != 0) {
        const u32 val = callU32(0x030e1c50u, str);
        const f32 count =
            static_cast<f32>(packedUintToDouble(val ^ 0x80000000u) - readGuestF64(0x101e53c8u));
        if (count != readGuestF32(0x101e5360u)) {
            callVoid(0x031f9d70u, str, 2u);
            return 1u;
        }
    }
    callVoid(0x031f9d70u, str, 2u);
    return 0u;
}

void dispatchDialogOption_02e565d4(u8* opt, u8* ctx) {
    const u32 kind = readU32(opt + 0x10u);
    if (kind == 1u) {
        callVoid(0x02e562bcu, ctx, opt);
        return;
    }
    if (kind != 2u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 24>> buf;
    u8* base = buf.ptr()->data();
    u8* valPtr = base + 0x00u;
    u8* safeA = base + 0x04u;
    u8* safeB = base + 0x0cu;

    writeU32(valPtr, readU32(opt + 0x0cu));
    writeGuestSafeString(safeA, 0x10216480u);
    writeGuestSafeString(safeB, 0x10216480u);

    const u32 res = callU32(0x0339a6f8u, opt, safeA, safeB, valPtr);
    if (readU32(valPtr) == readU32(opt + 0x0cu)) {
        callVoid(0x02e563e4u, ctx, res);
    }
}

void initShopSubPaneB_02fb8af8(u8* screen, u8* heap) {
    writePtr(screen + 0x1b68u,
             callPtr(0x03a2fe80u, readPtr(screen + 0x18u), guestPtr(0x10241c14u), 1u));

    u8* pane = callPtr(0x03a3fd94u, screen, guestPtr(0x10241c20u));
    if (pane != nullptr) {
        u8* mem = callPtr(0x0308e5a0u, 0x5c4u, heap, 4u);
        u8* sub = nullptr;
        if (mem != nullptr) {
            sub = callPtr(0x02e6e0e8u, mem);
        }
        writePtr(screen + 0x1b6cu, sub);
        if (sub != nullptr) {
            callVoid(0x02e6e1d0u, sub, pane, 0u);
            u8* installed = readPtr(screen + 0x1b6cu);
            writeU8(installed + 0x5b4u, 1u);
            callVoid(0x02e6fad4u, installed, static_cast<f64>(readGuestF32(0x10241c10u)));
        }
        writePtr(screen + 0x1b70u, callPtr(0x03a3fd78u, screen, guestPtr(0x10241c20u)));
        callVoid(0x02fb89b4u, screen);
    }
}

BOTW_EXPORT(0x02ddf5f0, &uking::ui::checkNpcShopFlagSet_02ddf5f0);
BOTW_EXPORT(0x02b485e4, &uking::ui::tryApplyBonusSkill_02b485e4);
BOTW_EXPORT(0x02b3307c, &uking::ui::isWithinTargetRange_02b3307c);
BOTW_EXPORT(0x02f24ec8, &uking::ui::setupQuestStepDisplay_02f24ec8);
BOTW_EXPORT(0x02b52ac8, &uking::ui::constructWeaponSubObj_02b52ac8);
BOTW_EXPORT(0x02c29164, &uking::ui::closeShopScreen_02c29164);
BOTW_EXPORT(0x02dacf14, &uking::ui::constructDemoCameraCtrl_02dacf14);
BOTW_EXPORT(0x0309c8dc, &uking::ui::flushGpuRingWait_0309c8dc);
BOTW_EXPORT(0x02f0dea4, &uking::ui::matchRecipeCategoryName_02f0dea4);
BOTW_EXPORT(0x03027070, &uking::ui::resetMapScreenState_03027070);
BOTW_EXPORT(0x03088aac, &uking::ui::submitSoundEvent_03088aac);
BOTW_EXPORT(0x02e5754c, &uking::ui::readCameraVectorTriple_02e5754c);
BOTW_EXPORT(0x02f2e2ac, &uking::ui::initCaptureTexturePane_02f2e2ac);
BOTW_EXPORT(0x02f8ef78, &uking::ui::resolvePouchTabLabel_02f8ef78);
BOTW_EXPORT(0x030a4a70, &uking::ui::configureScanBuffers_030a4a70);
BOTW_EXPORT(0x02b19258, &uking::ui::updateTrackNode_02b19258);
BOTW_EXPORT(0x02f0dc68, &uking::ui::updateCraftRowA_02f0dc68);
BOTW_EXPORT(0x02f0f43c, &uking::ui::updateCraftRowB_02f0f43c);
BOTW_EXPORT(0x0301d63c, &uking::ui::setFormattedPaneCount_0301d63c);
BOTW_EXPORT(0x03098c74, &uking::ui::resolveFileDevice_03098c74);
BOTW_EXPORT(0x030a4f34, &uking::ui::uploadRenderTargetColor_030a4f34);
BOTW_EXPORT(0x02b66f68, &uking::ui::registerNavPoint_02b66f68);
BOTW_EXPORT(0x02de445c, &uking::ui::allocateSaveWorkBuffer_02de445c);
BOTW_EXPORT(0x02fb9ec0, &uking::ui::initShopSubPaneA_02fb9ec0);
BOTW_EXPORT(0x030b5be0, &uking::ui::parseSignedInt32_030b5be0);
BOTW_EXPORT(0x030b5e38, &uking::ui::parseUnsignedInt32_030b5e38);
BOTW_EXPORT(0x02b4684c, &uking::ui::updateGaugeSweep_02b4684c);
BOTW_EXPORT(0x02b7e83c, &uking::ui::computeNormalizedDistRatio_02b7e83c);
BOTW_EXPORT(0x02edf810, &uking::ui::initMainMenuScene_02edf810);
BOTW_EXPORT(0x02f1d8dc, &uking::ui::queryPauseMenuMode_02f1d8dc);
BOTW_EXPORT(0x030ddcb8, &uking::ui::copyIdentityMatrices_030ddcb8);
BOTW_EXPORT(0x02b2fb04, &uking::ui::activateMarkerVisual_02b2fb04);
BOTW_EXPORT(0x02c0029c, &uking::ui::isItemCraftAvailable_02c0029c);
BOTW_EXPORT(0x02e91174, &uking::ui::constructUiListCtrl_02e91174);
BOTW_EXPORT(0x02f7131c, &uking::ui::updatePauseItemTimer_02f7131c);
BOTW_EXPORT(0x03023990, &uking::ui::bindMapCursorPaneA_03023990);
BOTW_EXPORT(0x0302a340, &uking::ui::bindMapCursorPaneB_0302a340);
BOTW_EXPORT(0x02c13130, &uking::ui::updateAppMenuHighlight_02c13130);
BOTW_EXPORT(0x02d528c8, &uking::ui::triggerActorDialogIfReady_02d528c8);
BOTW_EXPORT(0x02d64810, &uking::ui::updateSensorTargetHandle_02d64810);
BOTW_EXPORT(0x02d6da7c, &uking::ui::hasChangedQuestCount_02d6da7c);
BOTW_EXPORT(0x02e565d4, &uking::ui::dispatchDialogOption_02e565d4);
BOTW_EXPORT(0x02fb8af8, &uking::ui::initShopSubPaneB_02fb8af8);

} // namespace uking::ui
