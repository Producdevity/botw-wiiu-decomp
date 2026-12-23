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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writePtr(u8* dst, const u8* val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(dst) = botw::host_to_guest(val);
#else
    *reinterpret_cast<const u8**>(dst) = val;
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

[[maybe_unused]] inline void writeU32(u8* p, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(p) = val;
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

[[maybe_unused]] inline bool hasGuestAddr(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(p) != 0u;
#else
    return p != nullptr;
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

[[maybe_unused]] inline void copyVec3Words(u8* dst, const u8* src, u32 off0, u32 off1, u32 off2) {
    writeU32(dst + 0x00u, readU32(src + off0));
    writeU32(dst + 0x04u, readU32(src + off1));
    writeU32(dst + 0x08u, readU32(src + off2));
}

[[maybe_unused]] inline void registerUiSlotCommon(u8* owner, u8* slotObj, u8* layout, u32 tag,
                                                  u32 slotType, u32 key1Addr, u32 key2Addr,
                                                  u32 arrOff) {
    if (slotObj != nullptr && layout != nullptr) {
        writeU32(slotObj + 0x10u, slotType);
        vcallAt<void>(slotObj, 0x18u, 0x34u, layout);
        writeU32(slotObj + 0x04u, tag);
        writeU32(slotObj + 0x08u, 0u);
        const u32 val1 = callU32(0x03a2f710u, layout, guestPtr(key1Addr), 1u);
        writeU32(slotObj + 0x1cu, val1);
        const u32 val2 = callU32(0x03a2f710u, layout, guestPtr(key2Addr), 1u);
        callVoid(0x02ed708cu, slotObj, val2);
        writeU32(slotObj + 0x24u, 0u);
        callVoid(0x0308ec60u, owner + arrOff, 0u, slotObj);
    }
}

[[maybe_unused]] inline u8* resolveVerifiedActor(const u8* actorRef) {
    u8* actor = readPtr(actorRef + 0x04u);
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, 0x1027d3b0u);
        }
        if (vcallAt<u32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0u && actor != nullptr) {
            return actor;
        }
    }
    return nullptr;
}

[[maybe_unused]] inline void notifyActorTag(const u8* actorRef, u32 flag, u32 tagStrAddr) {
    botw::GuestLocal<std::array<u8, 8>> tagSafe;
    u8* tagPtr = tagSafe.ptr()->data();
    writeU32(tagPtr + 0x00u, tagStrAddr);
    writeU32(tagPtr + 0x04u, 0x10263910u);
    callVoid(0x030e3a98u, actorRef, flag, tagPtr);
}

[[maybe_unused]] inline u8* getActorSubPtrCommon(const u8* actorRef, u32 flag, u32 tagStrAddr,
                                                 u32 memberOff, u32 fallbackAddr) {
    u8* actor = resolveVerifiedActor(actorRef);
    if (actor != nullptr) {
        notifyActorTag(actorRef, flag, tagStrAddr);
        return actor + memberOff;
    }
    return guestPtr(fallbackAddr);
}

[[maybe_unused]] inline u32 getActorVec3Common(u8* actorSlot, u8* outVec, u32 baseOff) {
    u8* actor = callPtr(0x0378de50u, actorSlot, 0u, 0u);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, 0x102161d8u);
    }
    if (actor == nullptr || vcallAt<u32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0u ||
        actor == nullptr) {
        return 0u;
    }
    copyVec3Words(outVec, actor, baseOff, baseOff + 4u, baseOff + 8u);
    return 1u;
}

} // namespace

namespace uking::ui {

void registerUiSlot0_02edb960(u8* owner, u8* slotObj, u8* layout, u32 tag) {
    registerUiSlotCommon(owner, slotObj, layout, tag, 0u, 0x1021f608u, 0x1021f600u, 0x0a4u);
}

void registerUiSlot14_02edc584(u8* owner, u8* slotObj, u8* layout, u32 tag) {
    registerUiSlotCommon(owner, slotObj, layout, tag, 14u, 0x1021f774u, 0x1021f76cu, 0x158u);
}

void registerUiSlot15_02edc63c(u8* owner, u8* slotObj, u8* layout, u32 tag) {
    registerUiSlotCommon(owner, slotObj, layout, tag, 15u, 0x1021f788u, 0x1021f780u, 0x164u);
}

void registerUiSlot31_02edcb70(u8* owner, u8* slotObj, u8* layout, u32 tag) {
    registerUiSlotCommon(owner, slotObj, layout, tag, 31u, 0x1021f80cu, 0x1021f804u, 0x1b8u);
}

void registerUiSlot22_02edcc28(u8* owner, u8* slotObj, u8* layout, u32 tag) {
    registerUiSlotCommon(owner, slotObj, layout, tag, 22u, 0x1021f820u, 0x1021f818u, 0x1c4u);
}

void registerUiSlot23_02edcce0(u8* owner, u8* slotObj, u8* layout, u32 tag) {
    registerUiSlotCommon(owner, slotObj, layout, tag, 23u, 0x1021f834u, 0x1021f82cu, 0x1d0u);
}

void registerUiSlot25_02edce44(u8* owner, u8* slotObj, u8* layout, u32 tag) {
    registerUiSlotCommon(owner, slotObj, layout, tag, 25u, 0x1021f850u, 0x1021f848u, 0x1e8u);
}

void resetPanePreview_02ffaa34(u8* paneCtrl) {
    u8* holder = readPtr(paneCtrl + 0x6cu);
    if (holder != nullptr) {
        u8* inner = readPtr(holder + 0x0cu);
        const u32 target = readU32(inner + 0x0cu);
        callVoid(0x03c49ea8u, target, inner);
        callVoid(0x03c49e20u, target, inner);
        writeU8(readPtr(readPtr(paneCtrl + 0x6cu) + 0x0cu) + 0x45u, 0xffu);
        callVoid(0x03a31898u, readPtr(paneCtrl + 0x6cu), 0u, 0u, 1u);
        u8* animPane = readPtr(paneCtrl + 0x7cu);
        if (animPane != nullptr) {
            vcallAt<void>(animPane, 0x14u, 0xacu, readGuestF32(0x1024c1ccu));
        }
        writeU8(paneCtrl + 0x149u, 0u);
        writeU8(paneCtrl + 0x14au, 0u);
    }
}

void applyScaledModelEffect_02c57294(const u8* posVec, const u8* rotDegVec) {
    u8* target = callPtr(0x02d497c4u, readGuestU32(0x10463f38u));
    if (target != nullptr) {
        botw::GuestLocal<std::array<u8, 60>> buf;
        u8* base = buf.ptr()->data();
        u8* scaledRot = base + 0x00u;
        u8* mtx = base + 0x0cu;
        const f32 degToRad = readGuestF32(0x101c6ce8u);
        writeF32(scaledRot + 0x00u, readF32(rotDegVec + 0x00u) * degToRad);
        writeF32(scaledRot + 0x04u, readF32(rotDegVec + 0x04u) * degToRad);
        writeF32(scaledRot + 0x08u, readF32(rotDegVec + 0x08u) * degToRad);
        callVoid(0x02000afcu, mtx, scaledRot, posVec);
        vcallAt<void>(target, 0xe8u, 0x2acu, mtx, 1u, 1u);
        callVoid(0x037b4ddcu, target);
    }
}

void bindLayoutGroups_02f3e848(u8* ctrl, u8* argObj) {
    u8* layout = readPtr(ctrl + 0x00u);
    if (layout != nullptr) {
        u8* subPane = readPtr(layout + 0x3cu);
        if (subPane != nullptr) {
            vcallAt<void>(subPane, 0x14u, 0xd4u);
            layout = readPtr(ctrl + 0x00u);
        }
        writePtr(ctrl + 0x2f8u, callPtr(0x03a2f710u, layout, guestPtr(0x1022bfd0u), 0u));
        writePtr(ctrl + 0x2fcu,
                 callPtr(0x03a2f710u, readPtr(ctrl + 0x00u), guestPtr(0x1022bfd8u), 0u));
        const u32 group = callU32(0x03a307b8u, readPtr(ctrl + 0x00u), guestPtr(0x1022bfe0u));
        callVoid(0x02f3d1c8u, ctrl + 0x30u, argObj, group, 0u);
    }
}

u32 lookupSaveFlag_030881b4(u8* nameSafeStr, s32 mode) {
    u8* mgr = readGuestPtr(0x1046ca84u);
    if (mgr == nullptr) {
        return 0u;
    }
    vcallAt<void>(nameSafeStr, 0x04u, 0x1cu);
    if (mode == 0) {
        return callU32(0x0310d4f0u, mgr, readPtr(nameSafeStr + 0x00u));
    }
    return callU32(0x0310d504u, mgr, readPtr(nameSafeStr + 0x00u));
}

u8* openSaveDirectory_03095b68(u8* mgr, u32 dirArg, u8* dirSafeStr) {
    botw::GuestLocal<std::array<u8, 2688>> cmdBlock;
    callVoid(0x04004ed8u, cmdBlock.ptr()->data());
    const u32 client = callU32(0x0309519cu, mgr);
    const u32 dirHandle = callU32(0x03095b48u, mgr, dirArg);
    vcallAt<void>(dirSafeStr, 0x04u, 0x1cu);
    const u32 err = callU32(0x04004c70u, client, cmdBlock.ptr()->data(), readU8(mgr + 0x6cu),
                            readPtr(dirSafeStr + 0x00u), dirHandle, 0xeau);
    writeU32(mgr + 0x54u, err);
    return (err == 0u) ? mgr : nullptr;
}

void copyRenderBufferToScan_030a45ec(u8* ctx, u32 unusedArg, u8* target) {
    (void)unusedArg;
    if (readGuestU32(0x10485d84u) == 0u) {
        writeGuestU32(0x10485d84u, 1u);
        writeGuestU32(0x1049237cu, 0x10260aa8u);
    }
    if (target != nullptr && vcallAt<u32>(target, 0x08u, 0x0cu, guestPtr(0x1049237cu)) == 0u) {
        target = nullptr;
    }
    const f64 bias = readGuestF64(0x10260ac0u);
    const u8* buf = readPtr(ctx + 0x1cu);
    const f32 origin = readGuestF32(0x10260ab8u);
    const f32 width = static_cast<f32>(packedUintToDouble(readU32(buf + 0x04u)) - bias);
    const f32 height = static_cast<f32>(packedUintToDouble(readU32(buf + 0x08u)) - bias);
    const f32 maxDepth = readGuestF32(0x10260ac8u);
    callVoid(0x04004928u, origin, origin, width, height, origin, maxDepth);
    const u8* scissorBuf = readPtr(ctx + 0x1cu);
    callVoid(0x04004888u, 0u, 0u, readU32(scissorBuf + 0x04u), readU32(scissorBuf + 0x08u));
    const u32 scanTarget = (readU32(target + 0x0cu) == 0u) ? 1u : 4u;
    callVoid(0x040045b8u, readPtr(ctx + 0x1cu), scanTarget);
}

u32 getActorForwardDir_030e5570(const u8* actorRef, u8* outVec) {
    u8* actor = resolveVerifiedActor(actorRef);
    if (actor != nullptr) {
        notifyActorTag(actorRef, 1u, 0x1027d5e8u);
        callVoid(0x0311e774u, outVec, actor);
        return 1u;
    }
    const u8* fallback = callPtr(0x030e3a9cu, actorRef);
    copyVec3Words(outVec, fallback, 0x0cu, 0x1cu, 0x2cu);
    return 0u;
}

u32 getActorAimPos_030e84bc(const u8* actorRef, u8* outVec) {
    u8* actor = resolveVerifiedActor(actorRef);
    if (actor != nullptr) {
        notifyActorTag(actorRef, 0u, 0x1027d6f0u);
        callVoid(0x0339e38cu, outVec, actor);
        return 1u;
    }
    const u8* globalAim = readGuestPtr(0x1047c3d8u);
    copyVec3Words(outVec, globalAim, 0x28u, 0x2cu, 0x30u);
    return 0u;
}

void updateUiStateTransition_02b4412c(u8* ctrl) {
    botw::GuestLocal<std::array<u8, 12>> stateBuf;
    u8* base = stateBuf.ptr()->data();
    const u32 curState = callU32(0x02b43b14u);
    if (readU32(ctrl + 0x2cu) == curState) {
        callVoid(0x02b43f28u, ctrl);
    }
    const u32 nextState = callU32(0x02b43c7cu, ctrl);
    writeU32(base + 0x00u, nextState);
    writeU32(base + 0x04u, callU32(0x02b43f0cu, ctrl, base + 0x00u, 0u));
    callVoid(0x02b43fe8u, ctrl, base + 0x04u);
    callVoid(0x02b44050u, ctrl);
    if (nextState - 2u < 3u) {
        u8* target = readPtr(ctrl + 0x30u);
        u8* nameSafe = callPtr(0x02c19614u);
        vcallAt<void>(nameSafe, 0x04u, 0x1cu);
        if (callS32(0x037a7ef0u, target, readPtr(nameSafe + 0x00u)) != 0) {
            callVoid(0x034a9ae0u);
        }
    }
    writeU32(base + 0x08u, nextState);
    callVoid(0x02b440dcu, ctrl, base + 0x08u);
}

void updateCounterPane_0301d3cc(u8* ctrl, u32 mode, u8* textSafeStr) {
    u8* animPane = readPtr(ctrl + 0x1b70u);
    if (animPane != nullptr) {
        const f32 frame =
            static_cast<f32>(packedUintToDouble(mode ^ 0x80000000u) - readGuestF64(0x10252ed0u));
        vcallAt<void>(animPane, 0x14u, 0xbcu, frame);
        if (mode == 0u) {
            u8* textPane = readPtr(ctrl + 0x1b88u);
            if (textPane != nullptr) {
                botw::GuestLocal<std::array<u8, 8>> copySafe;
                callVoid(0x03a38bf4u, copySafe.ptr()->data());
                callVoid(0x03083708u, textSafeStr, copySafe.ptr()->data());
                callVoid(0x03a2b1e0u, readPtr(ctrl + 0x1b88u), copySafe.ptr()->data(), 0u);
                callVoid(0x03a2b0d4u, readPtr(ctrl + 0x1b88u));
            }
        } else if (mode == 1u) {
            callVoid(0x0301d024u, ctrl, textSafeStr, 0u, 0xffffffffu);
        }
    }
}

u32 formatScaledCount_03082744(u8* obj, u8* dst, u32 val_2, u32 count) {
    if (obj == nullptr || dst == nullptr) {
        return 0u;
    }
    const f32 scale = vcallAt<f32>(obj, 0x0cu, 0x104u);
    const f32 val = static_cast<f32>(packedUintToDouble(count) - readGuestF64(0x1025dd10u)) * scale;
    const f32 thresh = readGuestF32(0x1025dd48u);
    u32 scaledCount = 0u;
    if (val < thresh) {
        scaledCount = static_cast<u32>(ppcFctiwz(static_cast<f64>(val)));
    } else {
        scaledCount = static_cast<u32>(ppcFctiwz(static_cast<f64>(val - thresh))) + 0x80000000u;
    }
    return callU32(0x037cd6b4u, dst, val_2, scaledCount);
}

bool checkActorFlagBit_030e44e4(const u8* actorRef, u32 bitIdx) {
    u8* actor = resolveVerifiedActor(actorRef);
    if (actor != nullptr) {
        notifyActorTag(actorRef, 1u, 0x1027d4e0u);
        const u32 shift = bitIdx & 0x3fu;
        const u32 mask = (shift < 32u) ? (1u << shift) : 0u;
        return (readU32(actor + 0x368u) & mask) != 0u;
    }
    return false;
}

void startGaugeAnimA_02fb89b4(u8* ctrl) {
    u8* gauge = readPtr(ctrl + 0x1b6cu);
    if (gauge != nullptr) {
        u8* mgr = readGuestPtr(0x1046989cu);
        callVoid(0x02e89974u, readPtr(mgr + 0x18u));
        callVoid(0x02e6faacu, gauge);
        u8* gauge2 = readPtr(ctrl + 0x1b6cu);
        callVoid(0x02e6faecu, gauge2, readF32(gauge2 + 0x5a0u));
        u8* mgr2 = readGuestPtr(0x1046989cu);
        s32 frames = callS32(0x02e898f0u, readS32(mgr2 + 0x1cu) - readS32(mgr2 + 0x20u));
        if (frames > 30) {
            frames = 30;
        }
        callVoid(0x02e6faf4u, readPtr(ctrl + 0x1b6cu), static_cast<u32>(frames), 0u);
        u8* pane = readPtr(ctrl + 0x1b68u);
        if (pane != nullptr && readU32(ctrl + 0x1b70u) != 0u) {
            const f32 animVal =
                static_cast<f32>(packedUintToDouble(static_cast<u32>(frames) ^ 0x80000000u) -
                                 readGuestF64(0x10241c08u));
            vcallAt<void>(pane, 0x14u, 0xbcu, animVal);
            writeU8(ctrl + 0x1b74u, 1u);
        }
    }
}

void resetTextAndEnableHomeMenu_02f4790c(u8* ctrl) {
    u8* textPane = readPtr(ctrl + 0x1b88u);
    if (textPane != nullptr && readU32(textPane + 0x0cu) == readU32(ctrl + 0x1b8cu) &&
        readU32(textPane + 0x0cu) == readU32(ctrl + 0x1b8cu)) {
        u8* sub = readPtr(textPane + 0x10u);
        callVoid(0x03b9f470u, sub, guestPtr(0x1022cef0u), readU32(readPtr(textPane + 0x14u)));
        u8* textPane2 = readPtr(ctrl + 0x1b88u);
        callVoid(0x03ba12a8u, sub, textPane2, guestPtr(0x1022cef0u),
                 readU32(readPtr(textPane2 + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(ctrl + 0x1b88u), 0xffffffffu);
    }
    vcallAt<void>(readPtr(ctrl + 0x1b6cu), 0x14u, 0xacu, readGuestF32(0x1022d0a0u));
    callVoid(0x03059338u, readGuestPtr(0x1046bdd8u));
    writeU8(ctrl + 0x2375u, static_cast<u8>(callU32(0x02e25ab0u, readGuestPtr(0x10467bccu), 0u)));
    writeU8(ctrl + 0x2374u, 1u);
}

bool matchOwnerId_02b8c1c4(const u8* owner, const u8* candidate) {
    if (readGuestU32(0x104865b4u) == 0u) {
        writeGuestU32(0x104865b4u, 1u);
        writeGuestU32(0x10486c48u, 0x101b18c4u);
    }
    if (candidate == nullptr ||
        vcallAt<u32>(candidate, 0x00u, 0x0cu, guestPtr(0x10486c48u)) == 0u ||
        candidate == nullptr) {
        return false;
    }
    botw::GuestLocal<std::array<u8, 12>> tempStr;
    u8* base = tempStr.ptr()->data();
    writeU8(base + 0x08u, 0u);
    writeU32(base + 0x04u, 0u);
    writeU8(base + 0x00u, 0u);
    const bool match = (readU32(candidate + 0x08u) == readU32(owner + 0x14u));
    callVoid(0x031f9d70u, base, 2u);
    return match;
}

void startGaugeAnimB_02fb9d4c(u8* ctrl) {
    u8* gauge = readPtr(ctrl + 0x1b70u);
    if (gauge != nullptr) {
        u8* mgr = readGuestPtr(0x1046989cu);
        callVoid(0x02e89974u, readPtr(mgr + 0x18u));
        callVoid(0x02e6faacu, gauge);
        u8* gauge2 = readPtr(ctrl + 0x1b70u);
        callVoid(0x02e6faecu, gauge2, readF32(gauge2 + 0x5a0u));
        u8* mgr2 = readGuestPtr(0x1046989cu);
        s32 frames = callS32(0x02e898f0u, readU32(mgr2 + 0x1cu));
        if (frames > 30) {
            frames = 30;
        }
        callVoid(0x02e6faf4u, readPtr(ctrl + 0x1b70u), static_cast<u32>(frames), 0u);
        u8* pane = readPtr(ctrl + 0x1b6cu);
        if (pane != nullptr && readU32(ctrl + 0x1b74u) != 0u) {
            const f32 animVal =
                static_cast<f32>(packedUintToDouble(static_cast<u32>(frames) ^ 0x80000000u) -
                                 readGuestF64(0x10242300u));
            vcallAt<void>(pane, 0x14u, 0xbcu, animVal);
            writeU8(ctrl + 0x1b78u, 1u);
        }
    }
}

u32 querySaveFlagState_03087670(u8* nameSafeStr) {
    u8* mgr = readGuestPtr(0x1046ca84u);
    botw::GuestLocal<std::array<u8, 8>> info;
    u8* infoPtr = info.ptr()->data();
    callVoid(0x0396bd98u, infoPtr);
    if (mgr != nullptr) {
        vcallAt<void>(nameSafeStr, 0x04u, 0x1cu);
        if (callU32(0x0310e564u, mgr, infoPtr, readPtr(nameSafeStr + 0x00u), 1u) != 0u) {
            if (callU32(0x0310d6e8u, infoPtr) != 0u) {
                return callU32(0x0310d6fcu, infoPtr);
            }
            u32 state = 1u;
            if (callU32(0x0310d710u, infoPtr) != 0u) {
                state = callU32(0x0310d724u, infoPtr);
            }
            return state;
        }
    }
    return 0u;
}

void updateCtrlMessageState_02f46434(u8* ctrl) {
    botw::GuestLocal<std::array<u8, 160>> buf;
    u8* base = buf.ptr()->data();
    u8* keySafe = base + 0x00u;
    u8* valSafe = base + 0x08u;
    u8* fmtSafe = base + 0x10u;

    callVoid(0x03a38bf4u, valSafe);
    callVoid(0x030833c0u, ctrl + 0x23c8u, valSafe);
    writeU32(keySafe + 0x00u, 0x1022d0a4u);
    writeU32(keySafe + 0x04u, 0x10263910u);
    callVoid(0x03082d88u, readPtr(ctrl + 0x1bb0u), keySafe, valSafe);

    if (readU8(ctrl + 0x23aeu) == 0u) {
        if (readU8(ctrl + 0x23acu) != 0u) {
            vcallAt<void>(ctrl + 0x23c8u, 0x04u, 0x1cu);
            callVoid(0x02f4b434u, fmtSafe, guestPtr(0x1022d0b0u), readPtr(ctrl + 0x23c8u));
            const u32 result = (callU32(0x02e1cc84u, fmtSafe, 0u) == 0u)
                                   ? readGuestU32(0x1022d070u)
                                   : readGuestU32(0x1022d0a0u);
            writeU32(ctrl + 0x25d0u, result);
        }
    } else {
        writeU32(ctrl + 0x25d0u, readGuestU32(0x1022d09cu));
    }
}

void destroyLayoutCtrl_02fc7814(u8* ctrl, u32 flags) {
    if (ctrl != nullptr) {
        writeU32(ctrl + 0x0a8u, 0x1024446cu);
        writeU32(ctrl + 0x0a4u, 0x10244484u);
        writeU32(ctrl + 0x010u, 0x1024445cu);
        writeU32(ctrl + 0x00cu, 0x10243f0cu);
        if (readU32(ctrl + 0x1cccu) != 0u) {
            (void)readU32(ctrl + 0x1cc8u);
            u8* mgr = callPtr(0x030a9eb8u, readGuestU32(0x1046c8b0u));
            vcallAt<void>(mgr, 0x0cu, 0x3cu, readPtr(ctrl + 0x1cccu));
            writeU32(ctrl + 0x1cc8u, 0u);
            writeU32(ctrl + 0x1cccu, 0u);
        }
        callVoid(0x0308ead0u, ctrl + 0x1bd8u);
        callVoid(0x0305d994u, ctrl + 0x1d3cu, 2u);
        callVoid(0x02f277e4u, ctrl + 0x1b7cu, 2u);
        callVoid(0x03008534u, ctrl, 0u);
        if ((flags & 1u) != 0u) {
            callVoid(0x0308e6d0u, ctrl);
        }
    }
}

u32 forwardActorActionA_030e0d40(const u8* actorRef, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f,
                                 u32 g, u32 h) {
    u8* actor = resolveVerifiedActor(actorRef);
    if (actor != nullptr) {
        callVoid(0x03798c20u, actor, a, b, c, d, e, f, g, h);
        return 1u;
    }
    return 0u;
}

u32 queryActorVec_030e5374(const u8* actorRef, u8* outVec) {
    u8* actor = resolveVerifiedActor(actorRef);
    if (actor != nullptr) {
        return callU32(0x037988c4u, actor, outVec);
    }
    const u8* fallback = callPtr(0x030e3a9cu, actorRef);
    copyVec3Words(outVec, fallback, 0x0cu, 0x1cu, 0x2cu);
    return 0u;
}

u32 checkActorTagInGroup_030ee08c(const u8* actorPtrSlot) {
    const u8* target = readPtr(actorPtrSlot + 0x00u);
    u8* mgr = readPtr(readGuestPtr(0x1046cd00u) + 0x90u);
    if (target != nullptr && mgr != nullptr) {
        botw::GuestLocal<std::array<u8, 24>> buf;
        u8* base = buf.ptr()->data();
        u8* strA = base + 0x00u;
        u8* strB = base + 0x0cu;
        writeU8(strA + 0x00u, 0u);
        writeU32(strA + 0x04u, 0u);
        callVoid(0x031f9dc0u, strA);
        writeU8(strA + 0x08u, 0u);
        writeU8(strB + 0x00u, 0u);
        writeU8(strB + 0x08u, 0u);
        writeU32(strB + 0x04u, 0u);
        vcallAt<void>(mgr, 0x00u, 0x0cu, strB);
        const u32 res = callU32(0x0339c0e0u, strA, strB, 1u, readGuestF32(0x1027d948u));
        callVoid(0x031f9d70u, strB, 2u);
        callVoid(0x031f9d70u, strA, 2u);
        if (res != 0u) {
            return 1u;
        }
    }
    return 0u;
}

u32 resolveCtrlEntry_02f2531c(u8* ctrl, u8* nameSafeStr) {
    callVoid(0x02f24d98u, ctrl, 0u);
    u8* mgr = readGuestPtr(0x1046ca84u);
    if (mgr != nullptr) {
        vcallAt<void>(nameSafeStr, 0x04u, 0x1cu);
        if (callU32(0x0310e844u, mgr, readPtr(nameSafeStr + 0x00u), 0x14185415u) != 0u) {
            u8* resolved = callPtr(0x03085a40u, nameSafeStr);
            if (resolved != nullptr) {
                callVoid(0x02f24e6cu, ctrl, 3u);
                callVoid(0x02f25290u, ctrl, resolved);
                callVoid(0x02f0aa44u, ctrl + 0xe4u);
                return 1u;
            }
        }
    }
    callVoid(0x02f24e6cu, ctrl, 0u);
    callVoid(0x02f0aa44u, ctrl + 0xe4u);
    return 0u;
}

u32 forwardActorActionB_030e0e24(const u8* actorRef, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f,
                                 u32 g) {
    u8* actor = resolveVerifiedActor(actorRef);
    if (actor != nullptr) {
        callVoid(0x03798c20u, actor, 0u, a, b, c, d, e, f, g);
        return 1u;
    }
    return 0u;
}

u8* getActorSubPtrB_030e3b74(const u8* actorRef) {
    u8* actor = resolveVerifiedActor(actorRef);
    if (actor != nullptr) {
        notifyActorTag(actorRef, 1u, 0x1027d428u);
        return callPtr(0x037988bcu, actor);
    }
    return guestPtr(0x10549dd0u);
}

void dispatchUiItemText_02ed7414(const u8* item) {
    u8* target = readPtr(item + 0x08u);
    if (readGuestU32(0x104865ecu) == 0u) {
        writeGuestU32(0x104865ecu, 1u);
        writeGuestU32(0x10491820u, 0x1021e60cu);
    }
    if (target != nullptr && vcallAt<u32>(target, 0x3cu, 0x0cu, guestPtr(0x10491820u)) != 0u &&
        target != nullptr) {
        botw::GuestLocal<std::array<u8, 16>> buf;
        u8* base = buf.ptr()->data();
        u8* keySafe = base + 0x00u;
        u8* outSafe = base + 0x08u;
        callVoid(0x03a38bf4u, outSafe);
        writeU32(keySafe + 0x00u, readU32(readPtr(target + 0x44u) + 0x04u));
        writeU32(keySafe + 0x04u, 0x10263910u);
        callVoid(0x03083a6cu, keySafe, outSafe);
        writeU32(keySafe + 0x00u, 0x1021f538u);
        writeU32(keySafe + 0x04u, 0x10263910u);
        callVoid(0x03082d88u, readPtr(item + 0x00u), keySafe, outSafe);
    }
}

u32 checkSaveFlagMatch_0306e60c(u8* nameSafeStr, s32 threshold, u32 expected) {
    u8* mgr = readGuestPtr(0x1046ca84u);
    if (mgr == nullptr) {
        return 0xffffffffu;
    }
    vcallAt<void>(nameSafeStr, 0x04u, 0x1cu);
    const u32 val = callU32(0x0310d9c0u, mgr, readPtr(nameSafeStr + 0x00u));
    if (val == expected) {
        return (threshold > 0) ? 0u : 11u;
    }
    return 10u;
}

u8* getActorSubPtrA_030e3a9c(const u8* actorRef) {
    return getActorSubPtrCommon(actorRef, 1u, 0x1027d420u, 0x1f8u, 0x10549864u);
}

u8* getActorSubPtrC_030e3c50(const u8* actorRef) {
    return getActorSubPtrCommon(actorRef, 1u, 0x1027d438u, 0x298u, 0x10549dd0u);
}

u8* getActorSubPtrD_030e3d28(const u8* actorRef) {
    return getActorSubPtrCommon(actorRef, 1u, 0x1027d448u, 0x2a4u, 0x10549dd0u);
}

u8* getActorSubPtrE_030e3e00(const u8* actorRef) {
    return getActorSubPtrCommon(actorRef, 1u, 0x1027d45cu, 0x2e0u, 0x10549dd0u);
}

f32 getActorFloatParam_030e3ed8(const u8* actorRef) {
    u8* actor = resolveVerifiedActor(actorRef);
    if (actor != nullptr) {
        notifyActorTag(actorRef, 1u, 0x1027d470u);
        return readF32(actor + 0x2ecu);
    }
    return readGuestF32(0x1027d3d0u);
}

u8* getActorSubPtrF_030e3fb0(const u8* actorRef) {
    return getActorSubPtrCommon(actorRef, 1u, 0x1027d484u, 0x2b0u, 0x10549dd0u);
}

u8* getActorSubPtrG_030e4088(const u8* actorRef) {
    return getActorSubPtrCommon(actorRef, 1u, 0x1027d494u, 0x2bcu, 0x10549dd0u);
}

u8* getActorSubPtrH_030e425c(const u8* actorRef) {
    return getActorSubPtrCommon(actorRef, 1u, 0x1027d4b8u, 0x2d4u, 0x10549dd0u);
}

u8* getActorSubPtrI_030e4334(const u8* actorRef) {
    return getActorSubPtrCommon(actorRef, 1u, 0x1027d4ccu, 0x25cu, 0x10549dd0u);
}

u8* getActorSubPtrJ_030e440c(const u8* actorRef) {
    return getActorSubPtrCommon(actorRef, 1u, 0x1027d4d4u, 0x268u, 0x10549dd0u);
}

u8* getActorSubPtrK_030e85cc(const u8* actorRef) {
    return getActorSubPtrCommon(actorRef, 0u, 0x1027d704u, 0x274u, 0x10549e00u);
}

void updateActorWeaponLink_02c0a438(u8* actor) {
    const u32 h0 = callU32(0x02c05948u, actor + 0x101du, 4u);
    const u32 h1 = callU32(0x02c07c60u, actor + 0x101du, 8u, h0);
    callVoid(0x02c0401cu, h1, 4u);

    botw::GuestLocal<std::array<u8, 8>> argBuf;
    writeU32(argBuf.ptr()->data(), 1u);
    u8* target = callPtr(0x02de207cu, argBuf.ptr()->data());
    if (target != nullptr) {
        if (readGuestU32(0x10486450u) == 0u) {
            writeGuestU32(0x10486450u, 1u);
            writeGuestU32(0x1048b630u, 0x101bf690u);
        }
        if (vcallAt<u32>(target, 0x130u, 0x0cu, guestPtr(0x1048b630u)) != 0u &&
            hasGuestAddr(target - 4)) {
            const u32 val = callU32(0x02de4280u, target - 4, 0xdu);
            callVoid(0x02c07c60u, actor + 0x101du, 4u, val);
        }
    }
}

u32 getActorVec3A_02e5a188(u8* actorSlot, u8* outVec) {
    return getActorVec3Common(actorSlot, outVec, 0x298u);
}

u32 getActorVec3B_02e5a494(u8* actorSlot, u8* outVec) {
    return getActorVec3Common(actorSlot, outVec, 0x2bcu);
}

} // namespace uking::ui

BOTW_EXPORT(0x02edb960, &uking::ui::registerUiSlot0_02edb960);
BOTW_EXPORT(0x02edc584, &uking::ui::registerUiSlot14_02edc584);
BOTW_EXPORT(0x02edc63c, &uking::ui::registerUiSlot15_02edc63c);
BOTW_EXPORT(0x02edcb70, &uking::ui::registerUiSlot31_02edcb70);
BOTW_EXPORT(0x02edcc28, &uking::ui::registerUiSlot22_02edcc28);
BOTW_EXPORT(0x02edcce0, &uking::ui::registerUiSlot23_02edcce0);
BOTW_EXPORT(0x02edce44, &uking::ui::registerUiSlot25_02edce44);
BOTW_EXPORT(0x02ffaa34, &uking::ui::resetPanePreview_02ffaa34);
BOTW_EXPORT(0x02c57294, &uking::ui::applyScaledModelEffect_02c57294);
BOTW_EXPORT(0x02f3e848, &uking::ui::bindLayoutGroups_02f3e848);
BOTW_EXPORT(0x030881b4, &uking::ui::lookupSaveFlag_030881b4);
BOTW_EXPORT(0x03095b68, &uking::ui::openSaveDirectory_03095b68);
BOTW_EXPORT(0x030a45ec, &uking::ui::copyRenderBufferToScan_030a45ec);
BOTW_EXPORT(0x030e5570, &uking::ui::getActorForwardDir_030e5570);
BOTW_EXPORT(0x030e84bc, &uking::ui::getActorAimPos_030e84bc);
BOTW_EXPORT(0x02b4412c, &uking::ui::updateUiStateTransition_02b4412c);
BOTW_EXPORT(0x0301d3cc, &uking::ui::updateCounterPane_0301d3cc);
BOTW_EXPORT(0x03082744, &uking::ui::formatScaledCount_03082744);
BOTW_EXPORT(0x030e44e4, &uking::ui::checkActorFlagBit_030e44e4);
BOTW_EXPORT(0x02fb89b4, &uking::ui::startGaugeAnimA_02fb89b4);
BOTW_EXPORT(0x02f4790c, &uking::ui::resetTextAndEnableHomeMenu_02f4790c);
BOTW_EXPORT(0x02b8c1c4, &uking::ui::matchOwnerId_02b8c1c4);
BOTW_EXPORT(0x02fb9d4c, &uking::ui::startGaugeAnimB_02fb9d4c);
BOTW_EXPORT(0x03087670, &uking::ui::querySaveFlagState_03087670);
BOTW_EXPORT(0x02f46434, &uking::ui::updateCtrlMessageState_02f46434);
BOTW_EXPORT(0x02fc7814, &uking::ui::destroyLayoutCtrl_02fc7814);
BOTW_EXPORT(0x030e0d40, &uking::ui::forwardActorActionA_030e0d40);
BOTW_EXPORT(0x030e5374, &uking::ui::queryActorVec_030e5374);
BOTW_EXPORT(0x030ee08c, &uking::ui::checkActorTagInGroup_030ee08c);
BOTW_EXPORT(0x02f2531c, &uking::ui::resolveCtrlEntry_02f2531c);
BOTW_EXPORT(0x030e0e24, &uking::ui::forwardActorActionB_030e0e24);
BOTW_EXPORT(0x030e3b74, &uking::ui::getActorSubPtrB_030e3b74);
BOTW_EXPORT(0x02ed7414, &uking::ui::dispatchUiItemText_02ed7414);
BOTW_EXPORT(0x0306e60c, &uking::ui::checkSaveFlagMatch_0306e60c);
BOTW_EXPORT(0x030e3a9c, &uking::ui::getActorSubPtrA_030e3a9c);
BOTW_EXPORT(0x030e3c50, &uking::ui::getActorSubPtrC_030e3c50);
BOTW_EXPORT(0x030e3d28, &uking::ui::getActorSubPtrD_030e3d28);
BOTW_EXPORT(0x030e3e00, &uking::ui::getActorSubPtrE_030e3e00);
BOTW_EXPORT(0x030e3ed8, &uking::ui::getActorFloatParam_030e3ed8);
BOTW_EXPORT(0x030e3fb0, &uking::ui::getActorSubPtrF_030e3fb0);
BOTW_EXPORT(0x030e4088, &uking::ui::getActorSubPtrG_030e4088);
BOTW_EXPORT(0x030e425c, &uking::ui::getActorSubPtrH_030e425c);
BOTW_EXPORT(0x030e4334, &uking::ui::getActorSubPtrI_030e4334);
BOTW_EXPORT(0x030e440c, &uking::ui::getActorSubPtrJ_030e440c);
BOTW_EXPORT(0x030e85cc, &uking::ui::getActorSubPtrK_030e85cc);
BOTW_EXPORT(0x02c0a438, &uking::ui::updateActorWeaponLink_02c0a438);
BOTW_EXPORT(0x02e5a188, &uking::ui::getActorVec3A_02e5a188);
BOTW_EXPORT(0x02e5a494, &uking::ui::getActorVec3B_02e5a494);
