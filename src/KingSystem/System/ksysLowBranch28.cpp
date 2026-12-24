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
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;

[[maybe_unused]] constexpr u32 kOperatorDeleteAddr = 0x0308e6d0u;
[[maybe_unused]] constexpr u32 kOperatorDeleteArrayAddr = 0x0308e6d4u;
[[maybe_unused]] constexpr u32 kCalcStringHashAddr = 0x030c5d30u;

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
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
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

[[maybe_unused]] inline u32 toGuestAddr(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline bool memberNonNull(const u8* base, u32 off) {
    return (toGuestAddr(base) + off) != 0u;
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

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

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

[[maybe_unused]] inline void initSafeString(u8* buf, u32 cstrAddr) {
    writeU32(buf + 0x00u, cstrAddr);
    writeU32(buf + 0x04u, kSafeStringVtblAddr);
}

[[maybe_unused]] inline u32 readActorParamByteOrFallback(u8* self, u32 fallbackAddr, u32 tableIdx,
                                                         u32 fieldOff) {
    u8* actor = readPtr(self + 0x04u);
    if (actor == nullptr) {
        return 0u;
    }
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, 0x102a1808u);
    }
    if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0 || actor == nullptr) {
        return 0u;
    }

    u8* info = readPtr(actor + 0x39cu);
    if (readU8(readPtr(info + 0x08u)) == readGuestU8(kNullCharAddr)) {
        botw::GuestLocal<std::array<u8, 8>> nameStr{};
        initSafeString(nameStr.ptr()->data(), readU32(actor + 0x04u));
        vcallAt<void>(nameStr.ptr()->data(), 0x04u, 0x1cu);
        return callU32(fallbackAddr, readGuestPtr(0x1046ca84u), readPtr(nameStr.ptr()->data()));
    }

    u8* sub = readPtr(info + 0x78u);
    u8* arr = readPtr(sub + 0x244u);
    if (tableIdx < readU32(sub + 0x240u)) {
        arr += tableIdx * 4u;
    }
    return static_cast<u32>(readU8(readPtr(arr) + fieldOff));
}

[[maybe_unused]] inline void dispatchTwoSubComponents(u8* self, u32 rttiAddr) {
    botw::GuestLocal<std::array<u8, 8>> keyBuf{};
    writeU32(keyBuf.ptr()->data() + 0x00u, 0x13u);
    u8* firstObj = callPtr(0x035123f0u, self + 0x04u, keyBuf.ptr()->data() + 0x00u);
    if (readGuestU32(0x10494184u) == 0u) {
        writeGuestU32(0x104941f8u, rttiAddr);
        writeGuestU32(0x10494184u, 1u);
    }
    if (firstObj != nullptr && vcallAt<s32>(firstObj, 0x00u, 0x14u, guestPtr(0x104941f8u)) != 0 &&
        firstObj != nullptr) {
        callVoid(0x03520580u, firstObj);
    }

    writeU32(keyBuf.ptr()->data() + 0x04u, 0x14u);
    u8* secondObj = callPtr(0x035123f0u, self + 0x04u, keyBuf.ptr()->data() + 0x04u);
    if (readGuestU32(0x10494198u) == 0u) {
        writeGuestU32(0x104941ecu, rttiAddr);
        writeGuestU32(0x10494198u, 1u);
    }
    if (secondObj != nullptr && vcallAt<s32>(secondObj, 0x00u, 0x14u, guestPtr(0x104941ecu)) != 0 &&
        secondObj != nullptr) {
        callVoid(0x035213ccu, secondObj);
    }
}

[[maybe_unused]] inline void applyJointParticleEffect(u8* self, u8* mgr, u8* entry, u8* actor,
                                                      bool withThirdFloat) {
    if (readS16(self + 0x0cu) == -1 || readS16(self + 0x0eu) == -1) {
        return;
    }
    if (withThirdFloat) {
        callVoid(0x038641f8u, self, mgr, entry, actor);
        callVoid(0x03864528u, self, mgr, entry, actor);
    }
    const u32 guardAddr = withThirdFloat ? 0x10489e8cu : 0x10489e88u;
    const u32 rttiSlotAddr = withThirdFloat ? 0x10496664u : 0x10496660u;
    const u32 rttiValueAddr = withThirdFloat ? 0x10328798u : 0x10328568u;
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(guardAddr, 1u);
        writeGuestU32(rttiSlotAddr, rttiValueAddr);
    }
    if (actor != nullptr && vcallAt<s32>(actor, 0x54u, 0x0cu, guestPtr(rttiSlotAddr)) != 0 &&
        actor != nullptr && readU8(entry + 0x30u) != 0u) {
        const u32 key = callU32(0x03718e6cu, self, actor);
        const u32 idx = callU32(0x0385de60u, mgr, key);
        u8* const param = callPtr(0x0385f664u, mgr, idx, 0u);
        const f32 scale = vcallAt<f32>(self, 0x00u, 0x24u);
        const f32 baseVal = readF32(param + 0x04u);
        if (withThirdFloat) {
            callVoid(0x0385d580u, baseVal, scale, readF32(entry + 0x04u), mgr, actor + 0x80u);
        } else {
            callVoid(0x0385d5d0u, baseVal, scale, mgr, actor + 0x80u,
                     static_cast<u32>(readU16(actor + 0x00u)));
        }
    }
}

} // namespace

namespace ksys {

void forwardActorSlotsAndMsg_0338b48c(u8* self, u8* msg) {
    botw::GuestLocal<std::array<u8, 8>> tagStr{};
    initSafeString(tagStr.ptr()->data(), 0x102b7900u);
    callVoid(0x030e3a98u, self, 1u, tagStr.ptr()->data());
    initSafeString(tagStr.ptr()->data(), 0x102b7900u);
    callVoid(0x030e3a98u, self, 2u, tagStr.ptr()->data());

    u8* actor = readPtr(self + 0x04u);
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, 0x102b7190u);
        }
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0 || actor == nullptr) {
            actor = nullptr;
        }
    }
    if (readGuestU32(0x10486b10u) == 0u) {
        writeGuestU32(0x10486b10u, 1u);
        writeGuestU32(0x10486b0cu, 0x102b71a0u);
    }
    if (actor != nullptr && vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10486b0cu)) != 0 &&
        actor != nullptr) {
        callVoid(0x0337db3cu, actor, msg);
    }
}

void syncSoundSlotState_03571ae8(u8* entry) {
    u8* const soundMgr = readPtr(readGuestPtr(0x1047c390u) + 0x24u);
    bool active = true;
    if (callS32(0x03ba9c30u, soundMgr + 0x0cu) == 0 &&
        callS32(0x03ba9c30u, soundMgr + 0x14u) == 0) {
        active = false;
    }

    u8* const subMgr = callPtr(0x03571ad8u);
    const u32 slotIdx = readU32(entry);
    u8* slotObj = readPtr(subMgr + 0x08u);
    if (slotIdx < readU32(subMgr + 0x04u)) {
        slotObj += slotIdx * 0xa0u;
    }

    if (active) {
        if (vcallAt<s32>(slotObj, 0x00u, 0x14u) == 0) {
            botw::GuestLocal<std::array<u8, 4>> slotBuf{};
            writeU32(slotBuf.ptr()->data(), readU32(entry));
            u8* const targetMgr = callPtr(0x03571ad8u);
            callVoid(0x03579e04u, targetMgr, slotBuf.ptr()->data());
        }
    } else {
        if (vcallAt<s32>(slotObj, 0x00u, 0x14u) != 0) {
            botw::GuestLocal<std::array<u8, 4>> slotBuf{};
            writeU32(slotBuf.ptr()->data(), readU32(entry));
            u8* const targetMgr = callPtr(0x03571ad8u);
            callVoid(0x0357a9ccu, targetMgr, slotBuf.ptr()->data(), 0u);
        }
    }
}

void updateParticleEffectScaled_03864e8c(u8* self, u8* mgr, u8* entry, u32 unusedParam, u8* actor) {
    (void)unusedParam;
    applyJointParticleEffect(self, mgr, entry, actor, true);
}

void dispatchActorChildMessages_033b9638(u8* self, u8* msg) {
    u8* primary = callPtr(0x0378de50u, self + 0x628u, 0u, 0u);
    if (readGuestU32(0x1048823cu) == 0u) {
        writeGuestU32(0x1048823cu, 1u);
        writeGuestU32(0x10488240u, 0x102ba8e8u);
    }
    if (primary == nullptr || vcallAt<s32>(primary, 0xe8u, 0x0cu, guestPtr(0x10488240u)) == 0) {
        primary = nullptr;
    }
    if (primary != nullptr) {
        callVoid(0x03797200u, primary, msg);
    }

    if (callPtr(0x0378af4cu, self) != nullptr) {
        u8* const secondary = callPtr(0x0378af4cu, self);
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, 0x102ba8c8u);
        }
        if (secondary != nullptr &&
            vcallAt<s32>(secondary, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0 &&
            secondary != nullptr) {
            callVoid(0x03797200u, secondary, msg);
        }
    }
}

void updateDualBoneMatrices_03186c08(u8* self, u8* val_1, u8* val_2, u32 idx) {
    botw::GuestLocal<std::array<u8, 0x30>> mtxBuf{};

    u8* entryA = readPtr(self + 0x2cu);
    if (idx < readU32(self + 0x28u)) {
        entryA += idx * 0x130u;
    }
    u8* const tableA = readPtr(readPtr(self + 0x00u) + 0x330u);
    const s32 modelIdxA = static_cast<s32>(readS16(entryA + 0x98u));
    u8* holderA = nullptr;
    if (static_cast<u32>(modelIdxA) < readU32(tableA + 0x1cu)) {
        holderA = readPtr(readPtr(tableA + 0x24u) + modelIdxA * 4);
    }
    vcallAt<void>(readPtr(holderA), 0x74u, 0x74u, mtxBuf.ptr()->data(),
                  static_cast<s32>(readS16(entryA + 0x9au)));
    callVoid(0x031869c4u, self, val_1, idx, mtxBuf.ptr()->data());

    u8* entryB = readPtr(self + 0x2cu);
    if (idx < readU32(self + 0x28u)) {
        entryB += idx * 0x130u;
    }
    u8* const tableB = readPtr(readPtr(self + 0x00u) + 0x330u);
    const s32 modelIdxB = static_cast<s32>(readS16(entryB + 0xb8u));
    u8* holderB = nullptr;
    if (static_cast<u32>(modelIdxB) < readU32(tableB + 0x1cu)) {
        holderB = readPtr(readPtr(tableB + 0x24u) + modelIdxB * 4);
    }
    vcallAt<void>(readPtr(holderB), 0x74u, 0x74u, mtxBuf.ptr()->data(),
                  static_cast<s32>(readS16(entryB + 0xbau)));
    callVoid(0x03186a50u, self, val_2, mtxBuf.ptr()->data(), idx);
}

u32 prepareAndRunActorTask_0314b888(u8* self, u8* param) {
    if (readS32(self + 0x08u) == -1) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x10f8>> frame{};
    u8* const base = frame.ptr()->data();
    writeU32(base + 0x54cu, 0u);
    writeU32(base + 0xde4u, 0u);

    u8* const mgr = readGuestPtr(0x1047c2ccu);
    const u32 nameAddr = callU32(0x0314b7b0u, self);
    initSafeString(base + 0x000u, nameAddr);
    callVoid(0x037bb544u, mgr, base + 0x000u, base + 0x008u, 3u);

    if (callS32(0x0315b35cu, readPtr(readPtr(self + 0x00u) + 0x390u), base + 0x858u, param) == 0) {
        return 0u;
    }
    if (callS32(0x0315b378u, readPtr(readPtr(self + 0x00u) + 0x390u), base + 0xca4u, param) == 0) {
        return 0u;
    }
    if (readS32(base + 0x54cu) >= 1 &&
        callS32(0x030eb974u, self + 0x04u, readPtr(self + 0x00u), base + 0x40cu, param, 1u) == 0) {
        return 0u;
    }

    vcallAt<void>(self, 0x0cu, 0x44u);
    return vcallAt<u32>(self, 0x0cu, 0x3cu, param);
}

void releaseAudioContextResources_0356573c(u8* self) {
    if (readPtr(self + 0x430u) != nullptr) {
        callVoid(0x03bd7124u, readPtr(self + 0x430u));
        u8* const heap = callPtr(0x03bb1550u);
        callVoid(0x03bda984u, heap, readPtr(self + 0x430u));
        writePtr(self + 0x430u, nullptr);
    }
    if (readPtr(self + 0x45cu) != nullptr) {
        vcallAt<void>(readPtr(self + 0x45cu), 0x00u, 0x1cu, 3u);
        writePtr(self + 0x45cu, nullptr);
    }
    if (readPtr(self + 0xa8cu) != nullptr) {
        callVoid(0x03bd7124u, readPtr(self + 0xa8cu));
        u8* const heap = callPtr(0x03bb1550u);
        callVoid(0x03bda984u, heap, readPtr(self + 0xa8cu));
        writePtr(self + 0xa8cu, nullptr);
    }
    if (readPtr(self + 0xb94u) != nullptr) {
        callVoid(0x03bd7124u, readPtr(self + 0xb94u));
        u8* const heap = callPtr(0x03bb1550u);
        callVoid(0x03bda984u, heap, readPtr(self + 0xb94u));
        writePtr(self + 0xb94u, nullptr);
    }
    if (readPtr(self + 0xa90u) != nullptr) {
        callVoid(kOperatorDeleteAddr, readPtr(self + 0xa90u));
        writePtr(self + 0xa90u, nullptr);
    }
    if (readPtr(self + 0x434u) != nullptr) {
        callVoid(kOperatorDeleteAddr, readPtr(self + 0x434u));
        writePtr(self + 0x434u, nullptr);
    }
    if (readPtr(self + 0xfb8u) != nullptr) {
        callVoid(kOperatorDeleteAddr, readPtr(self + 0xfb8u));
        writePtr(self + 0xfb8u, nullptr);
    }
    if (readPtr(self + 0x438u) != nullptr) {
        callVoid(kOperatorDeleteAddr, readPtr(self + 0x438u));
        writePtr(self + 0x438u, nullptr);
    }
    if (readPtr(self + 0xb90u) != nullptr) {
        vcallAt<void>(readPtr(self + 0xb90u), 0x00u, 0x0cu, 3u);
        writePtr(self + 0xb90u, nullptr);
    }
}

void readActorTargetPosition_0328c354(u8* self, u8* outVec) {
    u8* actor = readPtr(self + 0x04u);
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, 0x102a1808u);
        }
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0 || actor == nullptr) {
            actor = nullptr;
        }
    }
    if (readGuestU32(0x10486328u) == 0u) {
        writeGuestU32(0x10486328u, 1u);
        writeGuestU32(0x1048632cu, 0x102a1818u);
    }
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x1048632cu)) == 0 ||
        actor == nullptr) {
        writeF32(outVec + 0x00u, readGuestF32(0x10549dd0u));
        writeF32(outVec + 0x04u, readGuestF32(0x10549dd4u));
        writeF32(outVec + 0x08u, readGuestF32(0x10549dd8u));
        return;
    }
    callVoid(0x0328aa58u, actor, outVec);
}

u32 updateCachedBoundsIfChanged_03231fbc(u8* self, u8* outRect) {
    botw::GuestLocal<std::array<u8, 0x20>> rects{};
    u8* const rectBuf = rects.ptr()->data();

    u8* const firstInfo = vcallAt<u8*>(self, 0x00u, 0x7cu);
    writeF32(rectBuf + 0x00u, readF32(firstInfo + 0x10u));
    writeF32(rectBuf + 0x04u, readF32(firstInfo + 0x14u));
    writeF32(rectBuf + 0x08u, readF32(firstInfo + 0x18u));
    writeF32(rectBuf + 0x0cu, readF32(firstInfo + 0x1cu));

    u8* const secondInfo = vcallAt<u8*>(self, 0x00u, 0x7cu);
    writeF32(rectBuf + 0x10u, readF32(secondInfo + 0x20u));
    writeF32(rectBuf + 0x14u, readF32(secondInfo + 0x24u));
    writeF32(rectBuf + 0x18u, readF32(secondInfo + 0x28u));
    writeF32(rectBuf + 0x1cu, readF32(secondInfo + 0x2cu));

    callVoid(0x0324d4a4u, self, rectBuf, outRect, rectBuf + 0x10u);

    const f32 x0 = readF32(outRect + 0x00u);
    const f32 x1 = readF32(outRect + 0x04u);
    const f32 x2 = readF32(outRect + 0x08u);
    const f32 x3 = readF32(outRect + 0x0cu);
    if (readF32(self + 0x08u) == x0 && readF32(self + 0x0cu) == x1 && readF32(self + 0x10u) == x2 &&
        readF32(self + 0x14u) == x3) {
        return 0u;
    }

    writeF32(self + 0x08u, x0);
    writeF32(self + 0x10u, x2);
    writeF32(self + 0x14u, x3);
    writeF32(self + 0x0cu, x1);
    return 1u;
}

void transitionWorldState_034ede7c(u8* self, const u8* statePtr) {
    const u32 nextState = readU32(statePtr);
    const u32 curState = readU32(self + 0x14u);
    if (curState == 0u) {
        if (nextState == 1u) {
            callVoid(0x037fbff0u);
            callVoid(0x034ed980u, self);
            if (readPtr(self + 0x54u) != nullptr) {
                callVoid(0x037fbff0u);
                vcallAt<void>(readPtr(self + 0x54u), 0x00u, 0x5cu);
                callVoid(0x037fbff0u);
            }
            callVoid(0x037fbff0u);
            callVoid(0x038e9318u, self + 0x58u);
            callVoid(0x037fbff0u);
            callVoid(0x037fbff0u);
            callVoid(0x037fbff0u);
        }
    } else if (curState == 1u) {
        if (nextState == 0u) {
            callVoid(0x037fbff0u);
            callVoid(0x037fbff0u);
            callVoid(0x038e95d4u, self + 0x58u);
            callVoid(0x037fbff0u);
            if (readPtr(self + 0x54u) != nullptr) {
                callVoid(0x037fbff0u);
                vcallAt<void>(readPtr(self + 0x54u), 0x00u, 0x64u);
                callVoid(0x037fbff0u);
            }
            callVoid(0x037fbff0u);
            botw::GuestLocal<std::array<u8, 4>> flagBuf{};
            writeU32(flagBuf.ptr()->data(), 1u);
            callVoid(0x038e873cu, self + 0x78u, flagBuf.ptr()->data());
            writeU8(self + 0x10u, static_cast<u8>(readU8(self + 0x10u) | 1u));
            callVoid(0x037fbff0u);
            callVoid(0x037fbff0u);
        }
    } else {
        writeU32(self + 0x14u, nextState);
        return;
    }
    writeU32(self + 0x14u, nextState);
}

void releaseSoundSlotRef_03571e28(u8* entry) {
    if (readU8(entry + 0x08u) == 0u) {
        const s32 count = readS32(entry + 0x04u);
        if (count < 1) {
            return;
        }
        const s32 nextCount = count - 1;
        writeS32(entry + 0x04u, nextCount);
        if (nextCount != 0) {
            return;
        }
        botw::GuestLocal<std::array<u8, 4>> slotBuf{};
        writeU32(slotBuf.ptr()->data(), readU32(entry));
        u8* const targetMgr = callPtr(0x03571ad8u);
        callVoid(0x0357a9ccu, targetMgr, slotBuf.ptr()->data(), 0u);
        return;
    }

    const s32 isReady = callS32(0x031ca674u, readGuestPtr(0x1046d3acu));
    u8* const subMgr = callPtr(0x03571ad8u);
    const u32 slotIdx = readU32(entry);
    u8* slotObj = readPtr(subMgr + 0x08u);
    if (slotIdx < readU32(subMgr + 0x04u)) {
        slotObj += slotIdx * 0xa0u;
    }

    if (isReady == 0) {
        if (vcallAt<s32>(slotObj, 0x00u, 0x14u) == 0) {
            botw::GuestLocal<std::array<u8, 4>> slotBuf{};
            writeU32(slotBuf.ptr()->data(), readU32(entry));
            u8* const targetMgr = callPtr(0x03571ad8u);
            callVoid(0x03579e04u, targetMgr, slotBuf.ptr()->data());
        }
        return;
    }

    if (vcallAt<s32>(slotObj, 0x00u, 0x14u) != 0) {
        botw::GuestLocal<std::array<u8, 4>> slotBuf{};
        writeU32(slotBuf.ptr()->data(), readU32(entry));
        u8* const targetMgr = callPtr(0x03571ad8u);
        callVoid(0x0357a9ccu, targetMgr, slotBuf.ptr()->data(), 0u);
    }
}

u32 getActorWeaponParamA_0328baa4(u8* self) {
    return readActorParamByteOrFallback(self, 0x0310d970u, 0x1du, 0x40u);
}

u32 getActorWeaponParamB_0328bd08(u8* self) {
    return readActorParamByteOrFallback(self, 0x0310d930u, 0x1bu, 0x6cu);
}

u32 getActorArmorParamA_0328bf40(u8* self) {
    return readActorParamByteOrFallback(self, 0x0310d8ccu, 0x19u, 0x50u);
}

u32 getActorArmorParamB_0328c178(u8* self) {
    return readActorParamByteOrFallback(self, 0x0310d908u, 0x19u, 0x70u);
}

u8 checkActorVisibilityBlocked_032a5cb8(u8* self, u8* actor) {
    if (actor == nullptr) {
        return 0u;
    }

    u8* const link = readPtr(actor + 0x10u);
    u8* tagParam = nullptr;
    if (link != nullptr) {
        if (readGuestU32(0x10486578u) == 0u) {
            writeGuestU32(0x10486578u, 1u);
            writeGuestU32(0x104927e0u, 0x102a3514u);
        }
        if (vcallAt<s32>(link, 0x00u, 0x0cu, guestPtr(0x104927e0u)) != 0 && link != nullptr &&
            readPtr(link + 0x04u) != nullptr) {
            tagParam = readPtr(readPtr(readPtr(link + 0x04u) + 0x3a0u) + 0xd8u);
        }
    }

    botw::GuestLocal<std::array<u8, 0x10>> posBuf{};
    callVoid(0x03196594u, posBuf.ptr()->data(), actor);
    u8* const startPos = vcallAt<u8*>(self, 0x00u, 0x2cu);
    const u32 los = callU32(0x032ae1f8u, startPos, actor, posBuf.ptr()->data(), tagParam, 0u);
    return static_cast<u8>((los ^ 1u) & 0xffu);
}

void dispatchSceneSubComponentsA_03515340(u8* self) { dispatchTwoSubComponents(self, 0x102d4cd8u); }

void dispatchSceneSubComponentsB_03515b00(u8* self) { dispatchTwoSubComponents(self, 0x102d4e34u); }

u32 checkEquippedSlotMode_031a9164() {
    if (callS32(0x031a98ecu, readGuestPtr(0x1046d2dcu)) < 0) {
        return 0u;
    }
    u8* const mgr = callPtr(0x02dac250u, readGuestPtr(0x1046c928u));
    if (mgr == nullptr) {
        return 0u;
    }

    const u32 slot = readU32(mgr + 0x15cu);
    u8* const module = callPtr(0x030bdec8u, readGuestPtr(0x1046c928u), 7u);
    if (readGuestU32(0x10486414u) == 0u) {
        writeGuestU32(0x10486414u, 1u);
        writeGuestU32(0x10491960u, 0x1028d5e8u);
    }
    if (module != nullptr && vcallAt<s32>(module, 0x10u, 0x0cu, guestPtr(0x10491960u)) != 0 &&
        module != nullptr) {
        u8* entry = module + 0x1118u;
        if (slot < 4u) {
            entry += slot * 0xf08u;
        }
        if ((readS32(entry + 0xf00u) > 0 || readS32(entry + 0xf04u) == -1) &&
            readU8(entry + 0x5cu) == 0x1fu) {
            return 1u;
        }
    }
    return 0u;
}

void updateEnvBgmState_03557dbc(u8* self, const u8* statePtr) {
    const u32 state = readU32(statePtr);
    if (state != 0u) {
        writeU32(self + 0x138u, 2u);
        writeF32(self + 0x13cu, readGuestF32(0x102e1b64u));
        writeU32(self + 0x140u, state);
        return;
    }

    if (readPtr(self + 0x144u) != nullptr &&
        callS32(0x03510f04u, readPtr(self + 0x144u), self + 0x0cu) != 0) {
        callVoid(0x03510d6cu, readPtr(self + 0x144u), readGuestF32(0x102e195cu));
    }

    botw::GuestLocal<std::array<u8, 8>> nameStr{};
    initSafeString(nameStr.ptr()->data(), readGuestU32(0x10470204u + readU32(statePtr) * 4u));
    u8* const nextObj = callPtr(0x0354ed84u, self + 0x0cu, nameStr.ptr()->data());
    writePtr(self + 0x144u, nextObj);
    if (nextObj != nullptr && callS32(0x03510f04u, nextObj, self + 0x0cu) != 0) {
        callVoid(0x03548814u, self + 0x0cu);
    }

    writeU32(self + 0x138u, 1u);
    writeU32(self + 0x140u, readU32(statePtr));
    vcallAt<void>(self, 0x00u, 0x44u);
}

u32 checkActorProximityTrigger_03377a10(u8* self, u8* entry) {
    if (readU8(self + 0xb4u) != 0u) {
        return 0u;
    }

    vcallAt<void>(entry, 0x04u, 0x1cu);
    if (callS32(0x0310e844u, readGuestPtr(0x1046ca84u), readPtr(entry + 0x00u), 0xe91ea5f6u) != 0) {
        const f32 dist = callF32(0x03c6fd44u, entry + 0x10u, self + 0xa4u);
        if (readU8(entry + 0x6cu) != 0u && dist < readGuestF32(0x102b69f8u) &&
            callS32(0x03374cb4u, self, readU32(entry + 0x68u), self + 0xa4u,
                    readF32(self + 0xb0u)) != 0) {
            writeU8(self + 0xb4u, 1u);
            return 0u;
        }
    }
    return 1u;
}

void bindAndStartActorBehavior_0329e0c4(u8* self, u8* owner, u32 activate) {
    if ((readU16(self + 0x0cu) & 1u) != 0u) {
        return;
    }

    writePtr(self + 0x10u, owner);
    botw::GuestLocal<std::array<u8, 4>> paramBuf{};
    writeU32(paramBuf.ptr()->data(), 0x2fu);
    callVoid(0x03487360u, owner, paramBuf.ptr()->data());
    writePtr(readPtr(self + 0x10u) + 0x60u, self + 0x14u);
    callVoid(0x0329e030u, owner, readU32(readPtr(self + 0x04u) + 0x6cu));
    callVoid(0x032aba78u, readPtr(self + 0x10u), readPtr(self + 0x04u));

    if (activate != 0u && callS32(0x03485c18u, readPtr(self + 0x10u)) == 0 &&
        callS32(0x03486c10u, readPtr(self + 0x10u)) == 0) {
        callVoid(0x03485e4cu, readPtr(self + 0x10u));
        u8* const globalState = readGuestPtr(0x1046d224u);
        if ((readU8(globalState + 0x64u) & 1u) != 0u) {
            callVoid(0x0434c488u, readPtr(readGuestPtr(0x1046c920u) + 0x60u));
            if (self != globalState) {
                writeU8(globalState + 0x65u, 100u);
            }
        }
    }

    vcallAt<void>(self, 0x08u, 0x4cu);
    callVoid(0x0329de74u, self);
}

u32 checkActorSpecMatchesType_03393700(u8* unusedSelf, u8* spec) {
    (void)unusedSelf;
    if (readGuestU32(0x104865b4u) == 0u) {
        writeGuestU32(0x104865b4u, 1u);
        writeGuestU32(0x10486c48u, 0x102b90acu);
    }
    if (spec == nullptr || vcallAt<s32>(spec, 0x00u, 0x0cu, guestPtr(0x10486c48u)) == 0 ||
        spec == nullptr) {
        return 0u;
    }
    if (readS32(spec + 0x08u) == -1) {
        return 0u;
    }

    u8* const actor =
        callPtr(0x0378d8dcu, readPtr(spec + 0x04u), readU32(spec + 0x08u), readU8(spec + 0x0cu));
    if (readGuestU32(0x10486a90u) == 0u) {
        writeGuestU32(0x10486a90u, 1u);
        writeGuestU32(0x10486a94u, 0x102b90bcu);
    }
    if (actor != nullptr && vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10486a94u)) != 0) {
        return 1u;
    }
    return 0u;
}

void updateParticleEffectIndexed_03862f60(u8* self, u8* mgr, u8* entry, u32 unusedParam,
                                          u8* actor) {
    (void)unusedParam;
    applyJointParticleEffect(self, mgr, entry, actor, false);
}

void queryAndSubmitBoneWorldMatrix_03718858(u8* self, u8* bonePair, u8* val_2, u32 altMode) {
    if (readPtr(self + 0x20u) == nullptr) {
        return;
    }

    u8* const owner = readPtr(self + 0x00u);
    botw::GuestLocal<std::array<u8, 8>> outBuf{};
    const s32 modelIdx = static_cast<s32>(readS16(bonePair + 0x00u));
    u8* holder = nullptr;
    if (static_cast<u32>(modelIdx) < readU32(owner + 0x1cu)) {
        holder = readPtr(readPtr(owner + 0x24u) + modelIdx * 4);
    }
    vcallAt<void>(readPtr(holder), 0x74u, 0x44u, outBuf.ptr()->data(),
                  static_cast<s32>(readS16(bonePair + 0x02u)));

    if (altMode != 0u) {
        callVoid(0x0398ee54u, readPtr(self + 0x20u), readPtr(self + 0x00u), outBuf.ptr()->data(),
                 val_2);
        return;
    }
    callVoid(0x0398ede4u, readPtr(self + 0x20u), readPtr(self + 0x00u), outBuf.ptr()->data(),
             val_2);
}

u32 teardownPhysicsRigidBody_031d4ecc(u8* self) {
    if (callS32(0x031b0d18u, readPtr(self + 0xe8u)) == 0 ||
        callS32(0x031ea22cu, readPtr(self + 0xe4u)) == 0) {
        return 0u;
    }

    u8* const primaryBody = readPtr(self + 0xe8u);
    if (primaryBody != nullptr) {
        vcallAt<void>(primaryBody, 0x38u, 0x0cu, 3u);
    }
    u8* const secondaryBody = readPtr(self + 0xe4u);
    writePtr(self + 0xe8u, nullptr);

    if (((readU32(secondaryBody + 0x10cu) >> 0x0bu) & 1u) == 0u) {
        if (secondaryBody != nullptr) {
            vcallAt<void>(secondaryBody, 0x120u, 0x0cu, 3u);
        }
    } else {
        if (readPtr(secondaryBody + 0xf8u) != nullptr) {
            callVoid(0x031f86a8u, readPtr(secondaryBody + 0xf8u));
        }
        callVoid(0x031e4460u, readPtr(self + 0x194u));
        writePtr(self + 0x194u, nullptr);
    }

    writePtr(self + 0xe4u, nullptr);
    return 1u;
}

void destroyAudioPairContainer_035c3450(u8* self, u32 deleteFlags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x18u, 0x102ea9dcu);
    u8* const first = self + 0x1cu;
    if (vcallAt<s32>(first, 0x08u, 0x8cu) != 0) {
        callVoid(kOperatorDeleteArrayAddr, readPtr(self + 0x28u));
        writeU8(self + 0x30u, 0u);
    }
    u8* const second = self + 0x34u;
    if (vcallAt<s32>(second, 0x08u, 0x8cu) != 0) {
        callVoid(kOperatorDeleteArrayAddr, readPtr(self + 0x40u));
        writeU8(self + 0x48u, 0u);
    }

    if (memberNonNull(self, 0x34u)) {
        writeU32(self + 0x3cu, 0x102ea094u);
        if (callS32(0x035c7bacu, second) != 0) {
            callVoid(kOperatorDeleteArrayAddr, readPtr(self + 0x40u));
            writeU8(self + 0x48u, 0u);
        }
    }
    if (memberNonNull(self, 0x1cu)) {
        writeU32(self + 0x24u, 0x102e9f74u);
        if (callS32(0x035c7a64u, first) != 0) {
            callVoid(kOperatorDeleteArrayAddr, readPtr(self + 0x28u));
            writeU8(self + 0x30u, 0u);
        }
    }

    if ((deleteFlags & 1u) != 0u) {
        callVoid(kOperatorDeleteAddr, self);
    }
}

f32 getActorHeightParam_032efda8(u8* self) {
    u8* actor = readPtr(self + 0x04u);
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, 0x102ab6b0u);
        }
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0 || actor == nullptr) {
            actor = nullptr;
        }
    }
    if (readGuestU32(0x1048688cu) == 0u) {
        writeGuestU32(0x1048688cu, 1u);
        writeGuestU32(0x104868f0u, 0x102ab6c0u);
    }
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x104868f0u)) == 0) {
        actor = nullptr;
    }
    if (actor == nullptr) {
        return readGuestF32(0x102abaa4u);
    }
    return callF32(0x032e429cu, actor);
}

u32 dispatchActorSubAction_031b1068(u8* self) {
    u8* const spec = readPtr(self + 0x04u);
    u8* const actor = callPtr(0x0378df20u, readPtr(spec + 0x00u), 0u);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, 0x1028e7a4u);
    }
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0 ||
        actor == nullptr) {
        return 0u;
    }
    if (readU8(spec + 0x08u) != 0u) {
        return callU32(0x032bd728u, self);
    }
    return callU32(0x031c6dc0u, spec, self);
}

} // namespace ksys

BOTW_EXPORT(0x0338b48c, &ksys::forwardActorSlotsAndMsg_0338b48c);
BOTW_EXPORT(0x03571ae8, &ksys::syncSoundSlotState_03571ae8);
BOTW_EXPORT(0x03864e8c, &ksys::updateParticleEffectScaled_03864e8c);
BOTW_EXPORT(0x033b9638, &ksys::dispatchActorChildMessages_033b9638);
BOTW_EXPORT(0x03186c08, &ksys::updateDualBoneMatrices_03186c08);
BOTW_EXPORT(0x0314b888, &ksys::prepareAndRunActorTask_0314b888);
BOTW_EXPORT(0x0356573c, &ksys::releaseAudioContextResources_0356573c);
BOTW_EXPORT(0x0328c354, &ksys::readActorTargetPosition_0328c354);
BOTW_EXPORT(0x03231fbc, &ksys::updateCachedBoundsIfChanged_03231fbc);
BOTW_EXPORT(0x034ede7c, &ksys::transitionWorldState_034ede7c);
BOTW_EXPORT(0x03571e28, &ksys::releaseSoundSlotRef_03571e28);
BOTW_EXPORT(0x0328baa4, &ksys::getActorWeaponParamA_0328baa4);
BOTW_EXPORT(0x0328bd08, &ksys::getActorWeaponParamB_0328bd08);
BOTW_EXPORT(0x0328bf40, &ksys::getActorArmorParamA_0328bf40);
BOTW_EXPORT(0x0328c178, &ksys::getActorArmorParamB_0328c178);
BOTW_EXPORT(0x032a5cb8, &ksys::checkActorVisibilityBlocked_032a5cb8);
BOTW_EXPORT(0x03515340, &ksys::dispatchSceneSubComponentsA_03515340);
BOTW_EXPORT(0x03515b00, &ksys::dispatchSceneSubComponentsB_03515b00);
BOTW_EXPORT(0x031a9164, &ksys::checkEquippedSlotMode_031a9164);
BOTW_EXPORT(0x03557dbc, &ksys::updateEnvBgmState_03557dbc);
BOTW_EXPORT(0x03377a10, &ksys::checkActorProximityTrigger_03377a10);
BOTW_EXPORT(0x0329e0c4, &ksys::bindAndStartActorBehavior_0329e0c4);
BOTW_EXPORT(0x03393700, &ksys::checkActorSpecMatchesType_03393700);
BOTW_EXPORT(0x03862f60, &ksys::updateParticleEffectIndexed_03862f60);
BOTW_EXPORT(0x03718858, &ksys::queryAndSubmitBoneWorldMatrix_03718858);
BOTW_EXPORT(0x031d4ecc, &ksys::teardownPhysicsRigidBody_031d4ecc);
BOTW_EXPORT(0x035c3450, &ksys::destroyAudioPairContainer_035c3450);
BOTW_EXPORT(0x032efda8, &ksys::getActorHeightParam_032efda8);
BOTW_EXPORT(0x031b1068, &ksys::dispatchActorSubAction_031b1068);
