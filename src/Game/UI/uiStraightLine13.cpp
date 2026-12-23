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

[[maybe_unused]] inline u16 readU16(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*reinterpret_cast<const be<u16>*>(p));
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

[[maybe_unused]] inline void copyWords(u8* dst, const u8* src, u32 count) {
    for (u32 i = 0; i < count; ++i) {
        writeU32(dst + i * 4u, readU32(src + i * 4u));
    }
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

[[maybe_unused]] inline u32 submitSimpleActorDialogReq(u8* targetPtr) {
    botw::GuestLocal<std::array<u8, 48>> buf;
    u8* base = buf.ptr()->data();

    writeU8(base + 0x00u, 0u);
    writeU32(base + 0x04u, 1u);
    writeU32(base + 0x08u, 6u);
    writePtr(base + 0x0cu, targetPtr);
    writeU32(base + 0x10u, 0u);
    writeU32(base + 0x14u, 0u);
    writeU32(base + 0x18u, 0u);
    writeU32(base + 0x1cu, 0u);
    writeU32(base + 0x20u, 0u);
    writeU32(base + 0x24u, 0u);
    writeU32(base + 0x28u, 0x10263a00u);
    writeU32(base + 0x2cu, 0x10263910u);
    return callU32(0x031fb278u, base);
}

[[maybe_unused]] inline u32 checkCurrentEquipmentGroupHash(u32 hash) {
    botw::GuestLocal<std::array<u8, 24>> buf;
    u8* base = buf.ptr()->data();
    u8* strA = base + 0x00u;
    u8* strB = base + 0x0cu;

    writeU8(strA + 0x00u, 0u);
    writeU32(strA + 0x04u, 0u);
    writeU8(strA + 0x08u, 0u);
    callVoid(0x02e5b5a8u, strA);

    writeU8(strB + 0x00u, 0u);
    writeU32(strB + 0x04u, 0u);
    writeU8(strB + 0x08u, 0u);
    if (callS32(0x02d3b6bcu, strA, strB) == 0) {
        callVoid(0x031f9d70u, strB, 2u);
        callVoid(0x031f9d70u, strA, 2u);
        return 0u;
    }

    const u32 matched = callU32(0x030e0790u, strB, hash);
    callVoid(0x031f9d70u, strB, 2u);
    callVoid(0x031f9d70u, strA, 2u);
    return matched;
}

[[maybe_unused]] inline void formatAndSetUiPaneNumber(u8* self, u32 fmtAddr, u32 safeAddr,
                                                      u32 val) {
    botw::GuestLocal<std::array<u8, 148>> buf;
    u8* base = buf.ptr()->data();
    u8* safe = base + 0x00u;
    u8* strBuf = base + 0x08u;
    u8* charBuf = base + 0x14u;

    initBufferedSafeString(strBuf, charBuf, 0x80u);
    writeU32(strBuf + 0x04u, 0x10227598u);
    callVoid(0x030b0e10u, strBuf, guestPtr(fmtAddr), val);
    writeGuestSafeString(safe, safeAddr);
    callVoid(0x03082e18u, readPtr(self + 0x0cu), safe, strBuf);
}

[[maybe_unused]] inline u32 readCafeOrSaveFile(u8* self, u8* outBytesRead, u8* handleArg,
                                               u8* dstBuf, u32 size, u32 getClientFn,
                                               u32 getHandleFn, u32 errOff, u32 maxTransfer) {
    botw::GuestLocal<std::array<u8, 2688>> cmdBlock;
    callVoid(0x04004ed8u, cmdBlock.ptr()->data());
    u8* fsClient = callPtr(getClientFn, self);
    u8* handleSlot = callPtr(getHandleFn, self, handleArg);

    const s32 status = callS32(0x04004f00u, fsClient, cmdBlock.ptr()->data(), dstBuf, 1u, size,
                               readU32(handleSlot + 0x00u), 0u, maxTransfer);
    if (status < 0) {
        writeS32(self + errOff, status);
        return 0u;
    }

    writeS32(self + errOff, 0);
    writeS32(handleSlot + 0x04u, readS32(handleSlot + 0x04u) + status);
    if (outBytesRead != nullptr) {
        writeS32(outBytesRead, status);
    }
    return 1u;
}

[[maybe_unused]] inline u32 writeCafeOrSaveFile(u8* self, u8* outBytesWritten, u8* handleArg,
                                                u8* srcBuf, u32 size, u32 getClientFn,
                                                u32 getHandleFn, u32 errOff, u32 flags) {
    botw::GuestLocal<std::array<u8, 2688>> cmdBlock;
    callVoid(0x04004ed8u, cmdBlock.ptr()->data());
    u8* fsClient = callPtr(getClientFn, self);
    u8* handleSlot = callPtr(getHandleFn, self, handleArg);

    const s32 status = callS32(0x04004f30u, fsClient, cmdBlock.ptr()->data(), srcBuf, 1u, size,
                               readU32(handleSlot + 0x00u), 0u, flags);
    if (status < 0) {
        writeS32(self + errOff, status);
        return 0u;
    }

    writeS32(self + errOff, 0);
    writeS32(handleSlot + 0x04u, readS32(handleSlot + 0x04u) + status);
    if (outBytesWritten != nullptr) {
        writeS32(outBytesWritten, status);
    }
    return 1u;
}

[[maybe_unused]] inline u32 statCafeOrSaveFile(u8* self, u8* outSize, u8* handleArg,
                                               u32 getClientFn, u32 getHandleFn, u32 errOff) {
    botw::GuestLocal<std::array<u8, 2792>> buf;
    u8* base = buf.ptr()->data();
    u8* statBuf = base + 0x00u;
    u8* cmdBlock = base + 0x64u;

    callVoid(0x04004ed8u, cmdBlock);
    u8* fsClient = callPtr(getClientFn, self);
    u8* handleSlot = callPtr(getHandleFn, self, handleArg);

    const s32 status =
        callS32(0x04004ec0u, fsClient, cmdBlock, readU32(handleSlot + 0x00u), statBuf, 0u);
    writeS32(self + errOff, status);
    if (status == 0) {
        writeU32(outSize, readU32(statBuf + 0x10u));
        return 1u;
    }
    return 0u;
}

[[maybe_unused]] inline void setupActorCollisionBinding(u8* self, s32 boneIdx, u8* posA, u8* posB,
                                                        u8* shapeArg, u8* flagArg, u32 mask,
                                                        u32 cbA, u32 cbB) {
    botw::GuestLocal<std::array<u8, 32>> buf;
    u8* base = buf.ptr()->data();
    u8* argA = base + 0x00u;
    u8* argB = base + 0x10u;

    writeU32(argA + 0x00u, 0x101b6dd0u);
    writePtr(argA + 0x04u, self);
    writeU16(argA + 0x08u, 0u);
    writeU16(argA + 0x0au, 0xffffu);
    writeU32(argA + 0x0cu, cbA);

    writeU32(argB + 0x00u, 0x101b6de8u);
    writePtr(argB + 0x04u, self);
    writeU16(argB + 0x08u, 0u);
    writeU16(argB + 0x0au, 0xffffu);
    writeU32(argB + 0x0cu, cbB);

    callVoid(0x02bb6754u, self, static_cast<u32>(boneIdx), posA, posB, shapeArg, flagArg, mask,
             argA, argB);
}

} // namespace

namespace uking::ui {

void updateRandomPhaseStep_02b3cca0(u8* self, u32 a1, u32 a2) {
    writeU32(self + 0x0cu, a1);
    writeU32(self + 0x10u, a2);
    callVoid(0x02b3cc08u, self);

    const f32 rangeF = static_cast<f32>(packedUintToDouble(readU32(self + 0x0cu) ^ 0x80000000u) -
                                        readGuestF64(0x101addd8u));
    const s32 maxStep = ppcFctiwz(static_cast<f64>(rangeF * readGuestF32(0x101adde4u)));
    const u32 rnd = callU32(0x030c499cu, readGuestU32(0x1046c948u));
    const u32 hi = static_cast<u32>(
        (static_cast<u64>(rnd) * static_cast<u64>(static_cast<u32>(maxStep))) >> 32);
    const u32 negHi = static_cast<u32>(-static_cast<s32>(hi));
    const f32 delta =
        static_cast<f32>(packedUintToDouble(negHi ^ 0x80000000u) - readGuestF64(0x101addd8u));
    writeF32(self + 0x00u, readF32(self + 0x00u) + delta);
}

void drawDebugRibbonSegment_02b836cc(f32 widthA, f32 widthB, u8* ctxA, u8* ctxB,
                                     const u8* colorVec) {
    if (readGuestU32(0x10485d38u) == 0u) {
        writeGuestU32(0x10485d38u, 1u);
        writeGuestU32(0x10486b1cu, 0x7fc00000u);
    }

    botw::GuestLocal<std::array<u8, 52>> buf;
    u8* base = buf.ptr()->data();
    const u32 nanBits = readGuestU32(0x10486b1cu);

    writeU32(base + 0x00u, nanBits);
    writeU32(base + 0x04u, nanBits);
    writeU32(base + 0x08u, nanBits);
    writeU32(base + 0x0cu, readGuestU32(0x101b0c10u));
    copyWords(base + 0x10u, guestPtr(0x10549dd0u), 3u);
    copyWords(base + 0x1cu, colorVec, 3u);
    writeF32(base + 0x28u, widthA);
    writeF32(base + 0x2cu, widthB);
    writeU8(base + 0x30u, 0xffu);

    callVoid(0x02b8352cu, ctxA, ctxB, base);
}

void updateCoreSwayPhase_02befd94(u8* self) {
    u8* mgr = readGuestPtr(0x1047c258u);
    const u32 coreId = callU32(0x04005070u);
    const u32 slotIdx = readGuestU32(0x1054aba0u + coreId * 4u);
    u8* slotPtr = mgr + 0xc0u;
    if (slotIdx < 3u) {
        slotPtr += slotIdx * 4u;
    }

    const f32 targetVal = readGuestF32(0x101bc460u) * readF32(readPtr(slotPtr));
    if (callS32(0x02034490u, self + 0xa4u, readGuestF32(0x101bc464u), targetVal) != 0) {
        callVoid(0x02b8fde0u, self);
    }

    const f32 s = callF32(0x04210514u, readF32(self + 0xa4u) * readGuestF32(0x101bc468u));
    writeF32(self + 0xa0u, (s + readGuestF32(0x101bc44cu)) * readGuestF32(0x101bc454u));
}

u32 requestDialogTypeA_02e460ac(u8* self, u32 a1, u32 a2) {
    if (readU32(self + 0x14u) == 0u) {
        writeU32(self + 0x00u, a1);
        writeU32(self + 0x04u, a2);
        if (submitSimpleActorDialogReq(self + 0x1cu) != 0u) {
            writeU32(self + 0x14u, 1u);
            return 1u;
        }
        writeU32(self + 0x18u, 5000u);
    }
    return 0u;
}

u32 requestDialogTypeB_02e46488(u8* self, u32 a1, u32 a2) {
    if (readU32(self + 0x0cu) == 0u) {
        writeU32(self + 0x00u, a1);
        writeU32(self + 0x04u, a2);
        if (submitSimpleActorDialogReq(self + 0x18u) != 0u) {
            writeU32(self + 0x0cu, 1u);
            return 1u;
        }
        writeU32(self + 0x14u, 5000u);
    }
    return 0u;
}

void updateQuestBannerTitle_02f1deb0(u8* self, u32 skipFlag) {
    if (skipFlag != 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 96>> buf;
    u8* base = buf.ptr()->data();
    u8* safe = base + 0x00u;
    u8* strObj = base + 0x08u;
    u8* strBuf = base + 0x10u;
    u8* charBuf = base + 0x1cu;

    callVoid(0x03a38bf4u, strObj);
    initBufferedSafeString(strBuf, charBuf, 0x40u);
    writeU32(strBuf + 0x04u, 0x10225e94u);
    callVoid(0x02ea38e4u, readGuestPtr(0x104698f8u), strBuf);
    callVoid(0x030833c0u, strBuf, strObj);

    u8* targetPane = callPtr(0x02ece5b4u, self + 0xc4u);
    writeGuestSafeString(safe, 0x1022615cu);
    callVoid(0x03082d88u, targetPane, safe, strObj);
}

void updateTimeIndicatorState_02f28a68(u8* self) {
    writeU32(self + 0xbcu, readU32(self + 0xa8u));
    writeU32(self + 0xc0u, readU32(self + 0xacu));
    writeU32(self + 0xc4u, readU32(self + 0xb0u));
    writeU32(self + 0xc8u, readU32(self + 0xb4u));
    writeU32(self + 0xccu, readU32(self + 0xb8u));

    writeU8(self + 0xa8u, static_cast<u8>(callU32(0x02f285acu, self)));
    writeU8(self + 0xa9u, static_cast<u8>(callU32(0x02f28680u, self)));
    writeU32(self + 0xacu, callU32(0x02f2882cu, self));
    writeF32(self + 0xb0u, callF32(0x02f28754u, self));
    writeF32(self + 0xb4u, callF32(0x02f28940u, self));

    const u32 rawRate = callU32(0x03089f98u);
    const f32 rateF = static_cast<f32>(packedUintToDouble(rawRate) - readGuestF64(0x10228288u));
    const s32 ticks = ppcFctiwz(static_cast<f64>(readF32(self + 0xb0u) / rateF));
    writeS32(self + 0xb8u, ticks);
}

void setShopEntryPromptLabel_02f3eb74(const u8* self, u32 idx) {
    if (readGuestU32(0x1053177cu) == 0u) {
        writeGuestU32(0x1053177cu, 1u);
        writeGuestU32(0x105315e8u, 0x1022bff0u);
        writeGuestU32(0x105315ecu, 0x10263910u);
        callVoid(0x0420ce6cu, guestPtr(0x10469d20u));
    }

    botw::GuestLocal<std::array<u8, 12>> strObj;
    callVoid(0x03a38bf4u, strObj.ptr()->data());

    const u32 count = readGuestU32(0x10531620u);
    u8* entry = readGuestPtr(0x10531624u);
    if (idx < count) {
        entry += idx * 0x18u;
    }

    callVoid(0x03082c70u, guestPtr(0x105315e8u), entry + 0x10u, strObj.ptr()->data());
    callVoid(0x03082d88u, readPtr(self + 0x00u), guestPtr(0x10531610u), strObj.ptr()->data());
}

void setFormattedUiMessage_02fd9ea8(u32 unused0, u8* pane, u8* labelSafeStr, u32 arg) {
    (void)unused0;
    if (pane == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 280>> buf;
    u8* base = buf.ptr()->data();
    u8* strObj = base + 0x00u;
    u8* strBuf = base + 0x08u;
    u8* charBuf = base + 0x14u;

    initBufferedSafeString(strBuf, charBuf, 0x100u);
    writeU32(strBuf + 0x04u, 0x1024799cu);
    callVoid(0x030b0e10u, strBuf, guestPtr(0x10247b64u), arg);
    callVoid(0x03a38bf4u, strObj);
    callVoid(0x03082c70u, guestPtr(0x105433f8u), strBuf, strObj);
    callVoid(0x03082d88u, pane, labelSafeStr, strObj);
}

void applyShopCategoryIcon_0301c5e4(u8* self, u8* itemData, u32 val_2) {
    if (itemData == nullptr) {
        callVoid(0x0305d818u, self + 0x1bb0u, 0u);
        callVoid(0x0301c444u, self, val_2);
        return;
    }

    botw::GuestLocal<std::array<u8, 140>> buf;
    u8* base = buf.ptr()->data();
    u8* strBuf = base + 0x00u;
    u8* charBuf = base + 0x0cu;

    initBufferedSafeString(strBuf, charBuf, 0x80u);
    writeU32(strBuf + 0x04u, 0x10252d3cu);
    callVoid(0x03084b64u, itemData, strBuf);
    callVoid(0x0305e58cu, self + 0x1bb0u, strBuf, 0u);
    callVoid(0x0301c444u, self, val_2);
}

u32 readCafeSaveFile_03093090(u8* self, u8* outBytesRead, u8* handleArg, u8* dstBuf, u32 size) {
    return readCafeOrSaveFile(self, outBytesRead, handleArg, dstBuf, size, 0x03092d38u, 0x03092d54u,
                              0x58u, readU32(self + 0x64u));
}

u32 writeCafeSaveFile_03093158(u8* self, u8* outBytesWritten, u8* handleArg, u8* srcBuf, u32 size) {
    return writeCafeOrSaveFile(self, outBytesWritten, handleArg, srcBuf, size, 0x03092d38u,
                               0x03092d54u, 0x58u, 0x300u);
}

u32 readSaveDataFile_030954d4(u8* self, u8* outBytesRead, u8* handleArg, u8* dstBuf, u32 size) {
    return readCafeOrSaveFile(self, outBytesRead, handleArg, dstBuf, size, 0x0309519cu, 0x03095294u,
                              0x54u, readU32(self + 0x60u));
}

u32 writeSaveDataFile_0309559c(u8* self, u8* outBytesWritten, u8* handleArg, u8* srcBuf, u32 size) {
    return writeCafeOrSaveFile(self, outBytesWritten, handleArg, srcBuf, size, 0x0309519cu,
                               0x03095294u, 0x54u, 0u);
}

void initCollisionMaskSetA_02c1b8dc(u8* filter) {
    botw::GuestLocal<std::array<be<u32>, 8>> layers;
    be<u32>* arr = layers.ptr()->data();
    constexpr std::array<u32, 8> kLayers = {8u, 10u, 2u, 0u, 1u, 12u, 7u, 8u};
    for (u32 i = 0; i < 7u; ++i) {
        arr[i] = kLayers[i];
        callVoid(0x034c9b4cu, filter, &arr[i]);
    }
    arr[7] = kLayers[7];
    callVoid(0x034c9d94u, filter, &arr[7]);
}

void initCollisionMaskSetB_02c1c428(u8* filter) {
    botw::GuestLocal<std::array<be<u32>, 8>> layers;
    be<u32>* arr = layers.ptr()->data();
    constexpr std::array<u32, 8> kLayers = {8u, 10u, 2u, 12u, 0u, 3u, 4u, 5u};
    for (u32 i = 0; i < 8u; ++i) {
        arr[i] = kLayers[i];
        callVoid(0x034c9b4cu, filter, &arr[i]);
    }
}

void notifyActorStateExit_02dd1890(const u8* self) {
    callVoid(0x031d20b4u, readPtr(self + 0x00u));
    if (readS32(readPtr(self + 0x00u) + 0x18cu) != 3) {
        botw::GuestLocal<std::array<u8, 12>> str;
        u8* strPtr = str.ptr()->data();
        writeU8(strPtr + 0x08u, 0u);
        writeU32(strPtr + 0x04u, 0u);
        writeU8(strPtr + 0x00u, 0u);
        callVoid(0x02d41c94u, strPtr);

        const u32 msgId = callU32(0x030e0414u, strPtr);
        callVoid(0x031ca12cu, readGuestPtr(0x1046d3acu), msgId, 0x080000b2u, 0u);

        u8* mgr = readGuestPtr(0x1047b054u);
        if (mgr != nullptr) {
            callVoid(0x035fede0u, mgr, 0u);
        }

        u8* flagObj = readGuestPtr(0x1046407cu);
        writeU16(flagObj + 0xe8u, static_cast<u16>(readU16(flagObj + 0xe8u) & 0xfffeu));
        callVoid(0x031f9d70u, strPtr, 2u);
    }
}

void initCollisionMaskSetC_02e38044(u8* filter) {
    botw::GuestLocal<std::array<be<u32>, 8>> layers;
    be<u32>* arr = layers.ptr()->data();
    constexpr std::array<u32, 8> kLayers = {4u, 0u, 1u, 11u, 8u, 10u, 2u, 12u};
    for (u32 i = 0; i < 8u; ++i) {
        arr[i] = kLayers[i];
        callVoid(0x034c9b4cu, filter, &arr[i]);
    }
}

u8* constructActorLightParam_02e53680(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x38u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    copyWords(self + 0x00u, guestPtr(0x10549dd0u), 3u);
    copyWords(self + 0x0cu, guestPtr(0x10549df4u), 3u);
    copyWords(self + 0x18u, guestPtr(0x10549de8u), 3u);

    writeF32(self + 0x24u, readGuestF32(0x10215eacu));
    writeF32(self + 0x28u, readGuestF32(0x10215eb0u));
    writeF32(self + 0x2cu, readGuestF32(0x10215eb4u));
    writeF32(self + 0x30u, readGuestF32(0x10215eb8u));
    writeF32(self + 0x34u, readGuestF32(0x10215ebcu));
    return self;
}

void resetDialogSlotState_02e75818(u8* self) {
    const u8 nul = readGuestU8(0x10263a00u);
    writeU8(readPtr(self + 0x000u), nul);
    writeU8(readPtr(self + 0x04cu), nul);
    writeU8(readPtr(self + 0x098u), nul);
    writeU8(readPtr(self + 0x0e4u), nul);
    writeU8(readPtr(self + 0x130u), nul);
    writeU8(readPtr(self + 0x17cu), nul);
    writeU32(self + 0x1c8u, 0u);
    writeU8(readPtr(self + 0x1ccu), nul);

    writeU32(self + 0x218u, 0u);
    writeU32(self + 0x21cu, 0xffffffffu);
    writeU32(self + 0x220u, 0xffffffffu);
    writeU32(self + 0x224u, 0xffffffffu);

    writeU32(self + 0x228u, readGuestU32(0x1052b028u));
    writeU32(self + 0x22cu, readGuestU32(0x1052b02cu));
    copyWords(self + 0x230u, guestPtr(0x10549db0u), 2u);
    copyWords(self + 0x238u, guestPtr(0x10549db0u), 2u);
    copyWords(self + 0x240u, guestPtr(0x10549db0u), 2u);

    writeU8(self + 0x248u, 0u);
    writeU8(self + 0x249u, 0u);
    writeU8(self + 0x24au, 0u);
    writeU8(self + 0x24bu, 0u);
    writeU8(self + 0x24cu, 0u);
    writeU8(self + 0x24du, 0u);
    writeU32(self + 0x250u, 0u);
}

void setShopTwoPaneLabels_030014f4(const u8* self, u8* labelA, u8* labelB) {
    botw::GuestLocal<std::array<u8, 24>> buf;
    u8* base = buf.ptr()->data();
    u8* safe = base + 0x00u;
    u8* strA = base + 0x08u;
    u8* strB = base + 0x10u;

    callVoid(0x03a38bf4u, strA);
    callVoid(0x03a38bf4u, strB);
    callVoid(0x03082c70u, guestPtr(0x1054496cu), labelA, strA);
    callVoid(0x03082c70u, guestPtr(0x1054496cu), labelB, strB);

    writeGuestSafeString(safe, 0x1024ddecu);
    callVoid(0x03082d88u, readPtr(self + 0x1b84u), safe, strA);

    writeGuestSafeString(safe, 0x1024ddf8u);
    callVoid(0x03082d88u, readPtr(self + 0x1b88u), safe, strB);
}

u32 resolveControllerSlot_03064148(u8* mgr, u8* outPort, u8* outType, u8* outSubIdx) {
    const u32 dev = callU32(0x02e1a7e0u, 0u);
    const s32 port = callS32(0x030640c8u, mgr, dev);
    writeS32(outPort, port);
    if (port < 32) {
        writeU32(outType, callU32(0x02e1a800u, 0u));
        writeS32(outSubIdx, callS32(0x02e1a7f0u, 0u) - 1);
        callVoid(0x03063918u, mgr, outPort, outType, outSubIdx);
        return 1u;
    }
    return 0u;
}

void syncFadeOverlayColor_02c5d210() {
    if (readU32(readGuestPtr(0x1047be88u) + 0x530u) != 5u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 24>> colorBuf;
    u8* base = colorBuf.ptr()->data();
    const f32 c38 = readGuestF32(0x1027b338u);
    const f32 c34 = readGuestF32(0x1027b334u);
    writeF32(base + 0x00u, c38);
    writeF32(base + 0x04u, c38);
    writeF32(base + 0x08u, c38);
    writeF32(base + 0x0cu, c34);

    u8* uiMgr = readGuestPtr(0x1046f428u);
    u8* sub = readPtr(uiMgr + 0xa4u);
    callVoid(0x033f7b6cu, readPtr(uiMgr + 0x854u), base);

    if (sub != nullptr) {
        copyWords(base + 0x00u, sub + 0xe8u, 4u);
        writeF32(base + 0x10u, readF32(sub + 0xb8u));
        writeF32(base + 0x14u, readF32(sub + 0xc8u));
    }

    callVoid(0x033f7bd8u, readPtr(readGuestPtr(0x1046f428u) + 0x854u), base);
}

void initMapLocationHud_02d7559c(u8* self) {
    callVoid(0x02d72bc8u, self);
    callVoid(0x0328dcf8u, self + 0x1d94u, self, readPtr(readGuestPtr(0x10463f6cu) + 0x14u));

    botw::GuestLocal<std::array<u8, 8>> safe;
    writeGuestSafeString(safe.ptr()->data(), 0x101e5be8u);
    const u32 enableFlag = (callU32(0x02e1cc84u, safe.ptr()->data(), 0u) ^ 1u) & 0xffu;

    callVoid(0x02d74054u, self, 3u, guestPtr(0x101e5bfcu), enableFlag);
    callVoid(0x02d74054u, self, 4u, guestPtr(0x101e5c14u), enableFlag);
    callVoid(0x02d74054u, self, 5u, guestPtr(0x101e5c2cu), enableFlag);
}

u32 requestDialogTypeC_02e44c8c(u8* self) {
    if (readU32(self + 0x0cu) == 0u) {
        if (submitSimpleActorDialogReq(self + 0x18u) != 0u) {
            writeU32(self + 0x0cu, 1u);
            return 1u;
        }
        writeU32(self + 0x14u, 1000u);
    }
    return 0u;
}

void dispatchNamedDialogEvent_02e8bfa0(u8* self) {
    botw::GuestLocal<std::array<u8, 56>> buf;
    u8* base = buf.ptr()->data();
    u8* safeDst = base + 0x28u;
    u8* safeSrc = base + 0x30u;

    writeU8(base + 0x00u, 0u);
    writeU32(base + 0x04u, 1u);
    writeU32(base + 0x08u, 0u);
    writePtr(base + 0x0cu, self + 0xb8u);
    for (u32 off = 0x10u; off <= 0x24u; off += 4u) {
        writeU32(base + off, 0u);
    }
    writeGuestSafeString(safeDst, 0x10263a00u);
    writeGuestSafeString(safeSrc, 0x10218a8cu);
    callVoid(0x030b0cb8u, safeDst, safeSrc);

    writePtr(base + 0x1cu, self + 0xc8u);
    writeU32(base + 0x08u, 4u);
    writeU32(base + 0x04u, 2u);
    callVoid(0x031fb278u, base);
}

void updateQuestCategoryLabel_02f22cfc(const u8* self, u32 skipFlag) {
    if (skipFlag != 0u) {
        return;
    }
    if (callS32(0x02eaa2a4u, readGuestPtr(0x104698f8u)) != 1) {
        return;
    }

    botw::GuestLocal<std::array<u8, 88>> buf;
    u8* base = buf.ptr()->data();
    u8* strObj = base + 0x00u;
    u8* strBuf = base + 0x08u;
    u8* charBuf = base + 0x14u;

    initBufferedSafeString(strBuf, charBuf, 0x40u);
    writeU32(strBuf + 0x04u, 0x10226b38u);
    callVoid(0x02ea38e4u, readGuestPtr(0x104698f8u), strBuf);
    callVoid(0x03a38bf4u, strObj);
    callVoid(0x030833c0u, strBuf, strObj);
    callVoid(0x03082d88u, readPtr(self + 0x0cu), guestPtr(0x1052fd38u), strObj);
}

f32 fastLog2Approx_030ab8e0(f32 x) {
    const u32 bits = std::bit_cast<u32>(x);
    const f32 mant = std::bit_cast<f32>((bits & 0x7fffffu) | 0x3f800000u);
    const f32 scaled = (mant - readGuestF32(0x10261358u)) * readGuestF32(0x1026135cu);
    const s32 idxFull = ppcFctiwz(static_cast<f64>(scaled));
    const u32 idx = static_cast<u32>(idxFull) & 0xffffu;

    const u32 expSigned = static_cast<u32>(static_cast<s32>((bits >> 23) & 0xffu) - 127);
    const f32 idxF = static_cast<f32>(packedUintToDouble(idx) - readGuestF64(0x10261350u));
    const f32 expF =
        static_cast<f32>(packedUintToDouble(expSigned ^ 0x80000000u) - readGuestF64(0x10261340u));

    const u32 entryAddr = 0x10262888u + idx * 8u;
    const f32 a = readGuestF32(entryAddr);
    const f32 b = readGuestF32(entryAddr + 4u);
    const f32 interp = std::fmaf(scaled - idxF, b, a);
    return std::fmaf(expF, readGuestF32(0x10261348u), interp);
}

u32 loadActorResModel_02b8588c(u8* self, u32 unused1, u8* resName) {
    (void)unused1;
    botw::GuestLocal<std::array<u8, 204>> buf;
    u8* base = buf.ptr()->data();

    writeU32(base + 0x00u, 0u);
    writeU32(base + 0xc8u, 0x101b0df8u);
    callVoid(0x031f9818u, base + 0x04u);

    u8* model = callPtr(0x037b5cb8u, readGuestPtr(0x1047c2b8u), resName,
                        readPtr(readGuestPtr(0x10463f6cu) + 0x10u), base + 0x00u, 1u, 0u);
    if (model == nullptr) {
        return 0u;
    }

    callVoid(0x0378dce8u, self, model, 0u);
    writeU32(self + 0x40u, 0u);
    return 1u;
}

void validateSaveBannerText_02e66a0c(u8* self) {
    const u32 mgr = callU32(0x03062b8cu);
    callVoid(0x030628dcu, self + 0x94u, mgr);
    callVoid(0x03062964u, self + 0x94u, 1u);

    botw::GuestLocal<std::array<u8, 24>> buf;
    u8* base = buf.ptr()->data();
    u8* safeA = base + 0x00u;
    u8* safeB = base + 0x08u;
    u8* safeC = base + 0x10u;

    writeGuestSafeString(safeA, 0x102169f0u);
    writeGuestSafeString(safeB, 0x102169f8u);
    writeGuestSafeString(safeC, 0x10216a00u);
    callVoid(0x03062974u, self + 0x94u, safeA, safeB, safeC);
    callVoid(0x0306296cu, self + 0x94u, 1u);

    if (callS32(0x030625d8u, self + 0x94u) == 0) {
        callVoid(0x03625e5cu, self + 0x18u, guestPtr(0x1052a4a0u));
    }
}

void setUiPaneFormattedValueA_02f26098(u8* self, u32 val) {
    formatAndSetUiPaneNumber(self, 0x1022767cu, 0x10227680u, val);
}

void setUiPaneFormattedValueB_02f26154(u8* self, u32 val) {
    formatAndSetUiPaneNumber(self, 0x1022768cu, 0x10227690u, val);
}

u32 statCafeSaveFile_03093498(u8* self, u8* outSize, u8* handleArg) {
    return statCafeOrSaveFile(self, outSize, handleArg, 0x03092d38u, 0x03092d54u, 0x58u);
}

u32 statSaveDataFile_03095884(u8* self, u8* outSize, u8* handleArg) {
    return statCafeOrSaveFile(self, outSize, handleArg, 0x0309519cu, 0x03095294u, 0x54u);
}

u8* openFileViaDeviceMgr_03098d64(u8* mgr, u8* handleArg, u8* pathArg, u8* a3, u8* a4) {
    botw::GuestLocal<std::array<u8, 268>> buf;
    u8* base = buf.ptr()->data();
    u8* strBuf = base + 0x00u;
    u8* charBuf = base + 0x0cu;

    initBufferedSafeString(strBuf, charBuf, 0x100u);
    writeU32(strBuf + 0x04u, 0x1025fa60u);

    u8* device = callPtr(0x03098c74u, mgr, pathArg, strBuf);
    if (device == nullptr) {
        return nullptr;
    }
    return callPtr(0x03096cc0u, device, handleArg, strBuf, a3, a4);
}

void setupPrimaryCollisionBinding_02bb6a44(u8* self) {
    setupActorCollisionBinding(self, static_cast<s32>(readS16(self + 0x140u)), self + 0x254u,
                               self + 0x264u, self + 0x144u, self + 0x293u, 1u, 0x02bba48cu,
                               0x02bba590u);
}

void setupSecondaryCollisionBinding_02bb6afc(u8* self) {
    setupActorCollisionBinding(self, static_cast<s32>(readS16(self + 0x142u)), self + 0x25cu,
                               self + 0x26cu, self + 0x150u, self + 0x294u, 4u, 0x02bba49cu,
                               0x02bba5a4u);
}

void destroyActorCollisionHandleSet_02d49678(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    callVoid(0x0378da14u, self + 0x40u);
    callVoid(0x0378da14u, self + 0x34u);
    callVoid(0x02d46c64u, self + 0x2cu, 2u);
    callVoid(0x02d46bbcu, self + 0x28u, 2u);
    callVoid(0x02d468f8u, self + 0x24u, 2u);
    callVoid(0x02d46604u, self + 0x20u, 2u);
    callVoid(0x02d4655cu, self + 0x1cu, 2u);
    callVoid(0x02d46234u, self + 0x18u, 2u);
    callVoid(0x02d46138u, self + 0x14u, 2u);
    callVoid(0x02d461ccu, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void triggerHudGaugeFallbackAnim_02d4bc60(const u8* self) {
    botw::GuestLocal<std::array<u8, 16>> buf;
    u8* base = buf.ptr()->data();
    u8* safeA = base + 0x00u;
    u8* safeB = base + 0x08u;

    copyWords(safeA, guestPtr(0x101e48acu), 2u);
    u8* lyt = readPtr(self + 0x394u);
    if (callS32(0x03712d8cu, lyt, 3u, 0u, safeA) == 0) {
        return;
    }

    callVoid(0x0370d910u, readPtr(self + 0x394u), 3u, 0u, 1u);
    copyWords(safeB, guestPtr(0x101e48acu), 2u);
    if (callS32(0x03712d8cu, readPtr(self + 0x394u), 3u, 2u, safeB) == 0) {
        callVoid(0x0370e78cu, readPtr(self + 0x394u), 3u, 0u, readGuestF32(0x101e4b5cu));
    }
}

u32 requestDialogTypeD_02e49384(u8* self) {
    if (readU32(self + 0x00u) == 0u) {
        if (submitSimpleActorDialogReq(self + 0x04u) != 0u) {
            writeU32(self + 0x00u, 1u);
            return 1u;
        }
    }
    return 0u;
}

BOTW_EXPORT(0x02b3cca0, &uking::ui::updateRandomPhaseStep_02b3cca0);
BOTW_EXPORT(0x02b836cc, &uking::ui::drawDebugRibbonSegment_02b836cc);
BOTW_EXPORT(0x02befd94, &uking::ui::updateCoreSwayPhase_02befd94);
BOTW_EXPORT(0x02e460ac, &uking::ui::requestDialogTypeA_02e460ac);
BOTW_EXPORT(0x02e46488, &uking::ui::requestDialogTypeB_02e46488);
BOTW_EXPORT(0x02f1deb0, &uking::ui::updateQuestBannerTitle_02f1deb0);
BOTW_EXPORT(0x02f28a68, &uking::ui::updateTimeIndicatorState_02f28a68);
BOTW_EXPORT(0x02f3eb74, &uking::ui::setShopEntryPromptLabel_02f3eb74);
BOTW_EXPORT(0x02fd9ea8, &uking::ui::setFormattedUiMessage_02fd9ea8);
BOTW_EXPORT(0x0301c5e4, &uking::ui::applyShopCategoryIcon_0301c5e4);
BOTW_EXPORT(0x03093090, &uking::ui::readCafeSaveFile_03093090);
BOTW_EXPORT(0x03093158, &uking::ui::writeCafeSaveFile_03093158);
BOTW_EXPORT(0x030954d4, &uking::ui::readSaveDataFile_030954d4);
BOTW_EXPORT(0x0309559c, &uking::ui::writeSaveDataFile_0309559c);
BOTW_EXPORT(0x02c1b8dc, &uking::ui::initCollisionMaskSetA_02c1b8dc);
BOTW_EXPORT(0x02c1c428, &uking::ui::initCollisionMaskSetB_02c1c428);
BOTW_EXPORT(0x02dd1890, &uking::ui::notifyActorStateExit_02dd1890);
BOTW_EXPORT(0x02e38044, &uking::ui::initCollisionMaskSetC_02e38044);
BOTW_EXPORT(0x02e53680, &uking::ui::constructActorLightParam_02e53680);
BOTW_EXPORT(0x02e75818, &uking::ui::resetDialogSlotState_02e75818);
BOTW_EXPORT(0x030014f4, &uking::ui::setShopTwoPaneLabels_030014f4);
BOTW_EXPORT(0x03064148, &uking::ui::resolveControllerSlot_03064148);
BOTW_EXPORT(0x02c5d210, &uking::ui::syncFadeOverlayColor_02c5d210);
BOTW_EXPORT(0x02d7559c, &uking::ui::initMapLocationHud_02d7559c);
BOTW_EXPORT(0x02e44c8c, &uking::ui::requestDialogTypeC_02e44c8c);
BOTW_EXPORT(0x02e8bfa0, &uking::ui::dispatchNamedDialogEvent_02e8bfa0);
BOTW_EXPORT(0x02f22cfc, &uking::ui::updateQuestCategoryLabel_02f22cfc);
BOTW_EXPORT(0x030ab8e0, &uking::ui::fastLog2Approx_030ab8e0);
BOTW_EXPORT(0x02b8588c, &uking::ui::loadActorResModel_02b8588c);
BOTW_EXPORT(0x02e66a0c, &uking::ui::validateSaveBannerText_02e66a0c);
BOTW_EXPORT(0x02f26098, &uking::ui::setUiPaneFormattedValueA_02f26098);
BOTW_EXPORT(0x02f26154, &uking::ui::setUiPaneFormattedValueB_02f26154);
BOTW_EXPORT(0x03093498, &uking::ui::statCafeSaveFile_03093498);
BOTW_EXPORT(0x03095884, &uking::ui::statSaveDataFile_03095884);
BOTW_EXPORT(0x03098d64, &uking::ui::openFileViaDeviceMgr_03098d64);
BOTW_EXPORT(0x02bb6a44, &uking::ui::setupPrimaryCollisionBinding_02bb6a44);
BOTW_EXPORT(0x02bb6afc, &uking::ui::setupSecondaryCollisionBinding_02bb6afc);
BOTW_EXPORT(0x02d49678, &uking::ui::destroyActorCollisionHandleSet_02d49678);
BOTW_EXPORT(0x02d4bc60, &uking::ui::triggerHudGaugeFallbackAnim_02d4bc60);
BOTW_EXPORT(0x02e49384, &uking::ui::requestDialogTypeD_02e49384);

} // namespace uking::ui
