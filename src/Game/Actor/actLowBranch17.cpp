#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtable = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
[[maybe_unused]] constexpr u32 kEmptyStringAddr = 0x10263a00u;
[[maybe_unused]] constexpr u32 kZeroVec3Addr = 0x10549dd0u;
[[maybe_unused]] constexpr u32 kIdentityMtx34Addr = 0x10549864u;
[[maybe_unused]] constexpr u32 kIdentityMtx34BaseAddr = 0x10549860u;
[[maybe_unused]] constexpr u32 kOsBlockMoveAddr = 0x04004fd0u;
[[maybe_unused]] constexpr u32 kOsGetCoreIdAddr = 0x04005070u;

struct RttiEntry {
    u32 guardAddr;
    u32 slotAddr;
    u32 vtblAddr;
};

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

[[maybe_unused]] inline s16 readS16(const u8* ptr) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(ptr));
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const botw::gptr<u8>*>(ptr));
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

[[maybe_unused]] inline void writeS16(u8* ptr, s16 val) {
    *reinterpret_cast<botw::be<s16>*>(ptr) = val;
}

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) {
    *reinterpret_cast<botw::be<f32>*>(ptr) = val;
}

[[maybe_unused]] inline void writePtr(u8* ptr, u8* val) {
    *reinterpret_cast<botw::gptr<u8>*>(ptr) = val;
}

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
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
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

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<botw::be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
#endif
}

[[maybe_unused]] inline u32 toGuestAddr(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return ptr != nullptr ? 1u : 0u;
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

template <typename... Args> [[maybe_unused]] inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> [[maybe_unused]] inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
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

[[maybe_unused]] inline const u8* getRttiSlot(const RttiEntry& entry) {
#if BOTW_GUEST_LAYOUT
    if (readGuestU32(entry.guardAddr) == 0u) {
        writeGuestU32(entry.guardAddr, 1u);
        writeGuestU32(entry.slotAddr, entry.vtblAddr);
    }
    return guestPtr(entry.slotAddr);
#else
    (void)entry;
    static const u8 nativeSlot = 0u;
    return &nativeSlot;
#endif
}

[[maybe_unused]] inline bool checkVptrRtti(u8* obj, u32 vptrOff, const RttiEntry& rtti) {
    const u8* rttiSlot = getRttiSlot(rtti);
    return obj != nullptr && callU32(readU32(readPtr(obj + vptrOff) + 0x0cu), obj, rttiSlot) != 0u;
}

[[maybe_unused]] inline bool checkActorRtti(u8* actor, const RttiEntry& rtti) {
    return checkVptrRtti(actor, 0xe8u, rtti);
}

[[maybe_unused]] inline u8* castActorRtti(u8* actor, const RttiEntry& rtti) {
    return checkActorRtti(actor, rtti) ? actor : nullptr;
}

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr + 0x00u, cstrAddr);
    writeU32(ptr + 0x04u, kSafeStringVtable);
}

[[maybe_unused]] inline void initActorBaseLink(u8* linkBuf) {
    writeU8(linkBuf + 0x00u, 0u);
    writeU32(linkBuf + 0x04u, 0u);
    writeU8(linkBuf + 0x08u, 0u);
}

[[maybe_unused]] inline u32 resolveActorBaseLink(u8* linkBuf, const u8* handleSlot,
                                                 const RttiEntry& rtti, bool* hadLock = nullptr) {
    if (readS32(handleSlot + 0x04u) == -1) {
        callVoid(0x031f9dc0u, linkBuf, 0u);
        if (hadLock != nullptr) {
            *hadLock = false;
        }
        return 0u;
    }
    const u32 mgrId = readU32(handleSlot + 0x00u);
    u8* const lock = callPtr(0x0378d87cu, mgrId);
    u8* actor =
        callPtr(0x0378d8dcu, mgrId, readU32(handleSlot + 0x04u), readU8(handleSlot + 0x08u));
    u32 ok = 0u;
    if (actor != nullptr) {
        if (!checkActorRtti(actor, rtti)) {
            actor = nullptr;
        }
        ok = callU32(0x031f9dc0u, linkBuf, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    if (hadLock != nullptr) {
        *hadLock = (lock != nullptr);
    }
    return ok;
}

[[maybe_unused]] inline f32 ppcS32BiasToF32(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | (rawVal ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
}

[[maybe_unused]] inline u32 mulhwu(u32 a, u32 b) {
    return static_cast<u32>((static_cast<u64>(a) * static_cast<u64>(b)) >> 32u);
}

[[maybe_unused]] inline u32 randRangeU32(u32 lo, u32 hi) {
    const u32 r = callU32(0x030c499cu, readGuestU32(0x1046c948u));
    return mulhwu(r, hi - lo) + lo;
}

[[maybe_unused]] inline s32 safeStringLen(const u8* str, u8 emptyChar) {
    s32 len = 0;
    while (str[len] != emptyChar) {
        ++len;
        if (len > 0x80000) {
            return 0;
        }
    }
    return len;
}

[[maybe_unused]] inline void copySafeStringToBuffered(u8* dstBuffered, u8* srcSafeString) {
    u8* const dstTop = readPtr(dstBuffered + 0x00u);
    callVoid(readU32(readPtr(srcSafeString + 0x04u) + 0x1cu), srcSafeString);
    u8* const srcTop = readPtr(srcSafeString + 0x00u);
    if (dstTop != srcTop) {
        callVoid(readU32(readPtr(srcSafeString + 0x04u) + 0x1cu), srcSafeString);
        const u8 emptyChar = readGuestU8(kEmptyStringAddr);
        const u8* const str = readPtr(srcSafeString + 0x00u);
        s32 len = safeStringLen(str, emptyChar);
        const s32 cap = readS32(dstBuffered + 0x08u);
        if (cap <= len) {
            len = cap - 1;
        }
        callVoid(kOsBlockMoveAddr, dstTop, srcTop, static_cast<u32>(len), 0u);
        writeU8(dstTop + len, emptyChar);
    }
}

[[maybe_unused]] inline u32 getCoreSlotIndex() {
    const u32 coreId = callU32(kOsGetCoreIdAddr);
    return readGuestU32(0x1054aba0u + coreId * 4u);
}

[[maybe_unused]] inline f32 getCoreDeltaTime(u32 mgrOffset) {
    u8* const timeMgr = readGuestPtr(0x1047c258u);
    const u32 slotIdx = getCoreSlotIndex();
    const u32 slotOff = (slotIdx < 3u) ? (mgrOffset + slotIdx * 4u) : mgrOffset;
    return readF32(readPtr(timeMgr + slotOff));
}

} // namespace

namespace uking {

void initStaticActorData_02376cdc() {
    const u32 valDbc = readGuestU32(0x10092dbcu);
    const u32 valDc0 = readGuestU32(0x10092dc0u);
    const u32 valDc4 = readGuestU32(0x10092dc4u);
    const u32 valDc8 = readGuestU32(0x10092dc8u);
    const u32 valDcc = readGuestU32(0x10092dccu);

    writeGuestU32(0x104bcb08u, valDbc);
    writeGuestU32(0x104bcaccu, valDcc);
    writeGuestU8(0x104bcae4u, 0u);
    writeGuestU32(0x104bcac8u, valDc8);
    writeGuestU32(0x104bcad0u, 0x008004efu);
    writeGuestU32(0x104bcb0cu, valDbc);
    writeGuestU32(0x104bcb10u, valDbc);
    writeGuestU32(0x104bcb14u, valDc0);
    writeGuestU32(0x104bcb28u, valDc4);
    writeGuestU8(0x104bcae5u, 0xfeu);
    writeGuestU32(0x104bcb2cu, valDc4);
    writeGuestU32(0x104bcb34u, valDc0);
    writeGuestU32(0x104bcb30u, valDc4);
    writeGuestU32(0x104bcb7cu, valDbc);
    writeGuestU32(0x104bcb44u, valDc4);
    writeGuestU32(0x104bcb64u, valDc4);
    writeGuestU32(0x104bcb78u, valDc0);
    writeGuestU32(0x104bcb18u, valDbc);
    writeGuestU32(0x104bcb20u, valDbc);
    writeGuestU32(0x104bcb54u, valDc0);
    writeGuestU32(0x104bcac4u, 0u);
    writeGuestU32(0x104bcba8u, valDbc);
    writeGuestU32(0x104bcb8cu, valDc0);
    writeGuestU32(0x104bcbacu, valDbc);
    writeGuestU32(0x104bcbb0u, valDc0);
    writeGuestU32(0x104bcbb4u, valDc0);
    writeGuestU32(0x104bcb58u, valDc0);
    writeGuestU32(0x104bcb5cu, valDc0);
    writeGuestU32(0x104bcb60u, valDc0);
    writeGuestU32(0x104bcb80u, valDbc);
    writeGuestU32(0x104bcb84u, valDc4);
    writeGuestU32(0x104bcb50u, valDc0);
    writeGuestU32(0x104bcb40u, valDc4);
    writeGuestU32(0x104bcb3cu, valDc4);
    writeGuestU32(0x104bcb98u, valDbc);
    writeGuestU32(0x104bcb1cu, valDbc);
    writeGuestU32(0x104bcb48u, valDc0);
    writeGuestU32(0x104bcb4cu, valDc0);
    writeGuestU32(0x104bcb74u, valDc0);
    writeGuestU32(0x104bcb68u, valDc0);
    writeGuestU32(0x104bcb70u, valDbc);
    writeGuestU32(0x104bcb6cu, valDbc);
    writeGuestU32(0x104bcb38u, valDc4);
    writeGuestU32(0x104bcb9cu, valDc0);
    writeGuestU32(0x104bcba0u, valDbc);
    writeGuestU32(0x104bcb24u, valDc4);
    writeGuestU32(0x104bcb90u, valDbc);
    writeGuestU32(0x104bcb94u, valDc0);
    writeGuestU32(0x104bcbb8u, valDbc);
    writeGuestU32(0x104bcb88u, valDbc);
    writeGuestU32(0x104bcc14u, valDc0);
    writeGuestU32(0x104bcbc8u, valDc0);
    writeGuestU32(0x104bcbbcu, valDbc);
    writeGuestU32(0x104bcbc0u, valDc0);
    writeGuestU32(0x104bcbd4u, valDc0);
    writeGuestU32(0x104bcbccu, valDc0);
    writeGuestU32(0x104bcc20u, valDc0);
    writeGuestU32(0x104bcbf4u, valDc0);
    writeGuestU32(0x104bcba4u, valDc4);
    writeGuestU32(0x104bcbc4u, valDc4);
    writeGuestU32(0x104bcbe4u, valDc4);
    writeGuestU32(0x104bcc04u, valDc4);
    writeGuestU32(0x104bcc28u, valDbc);
    writeGuestU32(0x104bcc2cu, valDbc);
    writeGuestU32(0x104bcc30u, valDbc);
    writeGuestU32(0x104bcbf8u, valDc0);
    writeGuestU32(0x104bcae0u, 0u);
    writeGuestU32(0x104bcbd8u, valDc0);
    writeGuestU32(0x104bcbe0u, valDbc);
    writeGuestU32(0x104bcbecu, valDbc);
    writeGuestU32(0x104bcbf0u, valDc0);
    writeGuestU32(0x104bcbe8u, valDc0);
    writeGuestU32(0x104bcc38u, valDcc);
    writeGuestU32(0x104bcbd0u, valDbc);
    writeGuestU32(0x104bcc10u, valDc0);
    writeGuestU32(0x104bcc0cu, valDc0);
    writeGuestU32(0x104bcc08u, valDbc);
    writeGuestU32(0x104bcc3cu, valDcc);
    writeGuestU32(0x104bcbfcu, valDbc);
    writeGuestU32(0x104bcc1cu, valDc0);
    writeGuestU32(0x104bcc18u, valDbc);
    writeGuestU32(0x104bcad4u, 0u);
    writeGuestU32(0x104bcc40u, valDcc);
    writeGuestU32(0x104bcc00u, valDc0);
    writeGuestU32(0x104bcac0u, kSafeStringVtable);
    writeGuestU32(0x104bcc34u, valDbc);
    writeGuestU32(0x104bcbdcu, valDc0);
    writeGuestU32(0x104bcadcu, 0u);
    writeGuestU32(0x104bcabcu, 0x10092ddcu);
    writeGuestU32(0x104bcc24u, valDc4);
    writeGuestU32(0x104bcad8u, 0u);
    writeGuestU32(0x104bcaecu, kSafeStringVtable);
    writeGuestU32(0x104bcae8u, 0x10092dd0u);
    writeGuestU32(0x104bcaf4u, kSafeStringVtable);
    writeGuestU32(0x104bcaf0u, 0x10092dd3u);
    writeGuestU32(0x104bcafcu, kSafeStringVtable);
    writeGuestU32(0x104bcaf8u, 0x10092dd6u);
    writeGuestU32(0x104bcb04u, kSafeStringVtable);
    writeGuestU32(0x104bcb00u, 0x10092dd9u);

    callVoid(0x0420ce6cu, guestPtr(0x10463108u));

    botw::GuestLocal<std::array<u8, 8>> srcStr;
    writeSafeString(srcStr.ptr()->data(), 0x10092dfcu);

    u8* const dstStr = guestPtr(0x104bcc44u);
    writeU32(dstStr + 0x00u, 0x104bcc50u);
    writeU32(dstStr + 0x04u, kBufferedSafeStringVtable);
    writeU32(dstStr + 0x08u, 0x40u);
    callVoid(0x030b0fbcu, dstStr);
    writeU32(dstStr + 0x04u, 0x10092be8u);
    copySafeStringToBuffered(dstStr, srcStr.ptr()->data());
    writeU32(dstStr + 0x04u, 0x10092c18u);

    callVoid(0x0420ce6cu, guestPtr(0x10463114u));
}

u32 spawnFourSubActors_02037998(u8* actor) {
    static constexpr RttiEntry kActorRtti{0x10486b3cu, 0x10486b40u, 0x10007244u};

    s32 state = static_cast<s32>(callU32(0x02019f90u, actor));
    const u8 emptyChar = readGuestU8(kEmptyStringAddr);
    if (state == 1) {
        s32 idx = 0;
        s32 remaining = 4;
        do {
            botw::GuestLocal<std::array<u8, 44>> keyBuf;
            u8* const keyStr = keyBuf.ptr()->data();
            writePtr(keyStr + 0x00u, keyStr + 0x0cu);
            writeU32(keyStr + 0x04u, kBufferedSafeStringVtable);
            writeU32(keyStr + 0x08u, 0x20u);
            callVoid(0x030b0fbcu, keyStr);
            writeU8(readPtr(keyStr + 0x00u), emptyChar);
            writeU32(keyStr + 0x04u, 0x10007154u);
            callVoid(0x030b0e10u, keyStr, guestPtr(0x100072c0u), idx + 1);

            botw::GuestLocal<std::array<u8, 44>> nameBuf;
            u8* const nameStr = nameBuf.ptr()->data();
            writePtr(nameStr + 0x00u, nameStr + 0x0cu);
            writeU32(nameStr + 0x04u, kBufferedSafeStringVtable);
            writeU32(nameStr + 0x08u, 0x20u);
            callVoid(0x030b0fbcu, nameStr);
            writeU8(readPtr(nameStr + 0x00u), emptyChar);
            writeU32(nameStr + 0x04u, 0x10007154u);
            callVoid(0x0315b818u, readPtr(actor + 0x390u), nameStr, keyStr);

            botw::GuestLocal<std::array<u8, 8>> spawnNameBuf;
            u8* const spawnName = spawnNameBuf.ptr()->data();
            writePtr(spawnName + 0x00u, readPtr(nameStr + 0x00u));
            writeU32(spawnName + 0x04u, kSafeStringVtable);
            if (*readPtr(nameStr + 0x00u) == emptyChar) {
                u8* const fallback = callPtr(0x02b65e40u, actor, idx);
                callVoid(0x030b0cb8u, spawnName, fallback);
            }

            if (*readPtr(spawnName + 0x00u) != emptyChar && callU32(0x0294ba8cu) == 0u) {
                botw::GuestLocal<std::array<u8, 224>> createParamBuf;
                u8* const paramBase = createParamBuf.ptr()->data();
                writeU32(paramBase + 0x00u, 0u);
                writeU32(paramBase + 0xc8u, 0x100071c4u);
                callVoid(0x031f9818u, paramBase + 0x04u);

                botw::GuestLocal<std::array<u8, 12>> rotVec;
                callVoid(0x020227f0u, rotVec.ptr()->data(), actor + 0x1f8u);

                botw::GuestLocal<std::array<u8, 12>> posVec;
                writeU32(posVec.ptr()->data() + 0x00u, readU32(actor + 0x204u));
                writeU32(posVec.ptr()->data() + 0x04u, readU32(actor + 0x214u));
                writeU32(posVec.ptr()->data() + 0x08u, readU32(actor + 0x224u));

                botw::GuestLocal<std::array<u8, 8>> posKey;
                writeSafeString(posKey.ptr()->data(), 0x100072b8u);
                callVoid(0x031f9870u, paramBase + 0x04u, posVec.ptr()->data(), posKey.ptr()->data(),
                         0x0cu, 4u);

                botw::GuestLocal<std::array<u8, 8>> rotKey;
                writeSafeString(rotKey.ptr()->data(), 0x100072bbu);
                callVoid(0x031f9870u, paramBase + 0x04u, rotVec.ptr()->data(), rotKey.ptr()->data(),
                         0x0cu, 4u);

                botw::GuestLocal<std::array<u8, 4>> flagVal;
                writeU8(flagVal.ptr()->data(), 1u);
                botw::GuestLocal<std::array<u8, 8>> flagKey;
                writeSafeString(flagKey.ptr()->data(), 0x100072b4u);
                callVoid(0x031f9870u, paramBase + 0x04u, flagVal.ptr()->data(),
                         flagKey.ptr()->data(), 1u, 3u);

                callVoid(readU32(readPtr(spawnName + 0x04u) + 0x1cu), spawnName);
                u8* const actorMgr = readGuestPtr(0x1047c2b8u);
                u8* const argPtr = readPtr(readGuestPtr(0x10463f6cu) + 0x10u);
                u8* const spawned = callPtr(0x037b5cb8u, actorMgr, readPtr(spawnName + 0x00u),
                                            argPtr, paramBase, 1u, 0u);
                const u8* rttiSlot = getRttiSlot(kActorRtti);
                if (spawned == nullptr) {
                    return 2u;
                }
                const u32 rttiOk =
                    callU32(readU32(readPtr(spawned + 0xe8u) + 0x0cu), spawned, rttiSlot);
                if (rttiOk == 0u || callU32(0x02037034u, actor + 0xe8cu, idx, spawned) == 0u) {
                    callVoid(0x0378a374u, spawned, 0u);
                    return 2u;
                }
            }
            --remaining;
            ++idx;
        } while (remaining != 0);
        state = 1;
    }
    return static_cast<u32>(state);
}

void selectRandomLinkedSlotAndSend_025acf00(u8* self) {
    static constexpr RttiEntry kSlotContainerRtti{0x10488178u, 0x1048817cu, 0x100eaf94u};

    auto finishWithMessage = [&](u8* selfPtr) {
        botw::GuestLocal<std::array<u8, 1704>> msgBuf;
        u8* const buf = msgBuf.ptr()->data();
        callVoid(0x0420cbd8u, buf + 0x08u, 0x20u, 0x34u, 0x025ad6d4u);
        writeU32(buf + 0x688u, 0u);
        writeSafeString(buf + 0x00u, 0x100eafa4u);
        callVoid(0x030ec8d0u, buf + 0x08u, selfPtr + 0x28u, buf + 0x00u, 0xffffffffu);
        callVoid(0x037b8284u, selfPtr, guestPtr(0x100eafb0u), buf + 0x08u);
        callVoid(0x0420cd64u, buf + 0x08u, 0x20u, 0x34u, 0x025ad770u, 0u, 0u);
    };

    u8* const holderPtr = readPtr(self + 0x24u);
    if (holderPtr != nullptr) {
        u8* const container = readPtr(holderPtr);
        if (checkVptrRtti(container, 0x00u, kSlotContainerRtti)) {
            if (readU32(holderPtr) == 0xfffffffcu) {
                callVoid(0x0378da14u, self + 0x28u);
                callVoid(0x030ea2e0u, self);
                finishWithMessage(self);
                return;
            }
            u32 candidateCount = 0u;
            u8* selectedSlot = callPtr(0x037b4dd0u);
            for (u8* slot = container + 0x24u; slot != container + 0x224u; slot += 0x10u) {
                if (callU32(0x0378db34u, slot) != 0u &&
                    callU32(0x0378daccu, slot, self + 0x28u) == 0u) {
                    const u32 r = callU32(0x030c499cu, readGuestU32(0x1046c948u));
                    if (mulhwu(r, candidateCount) == 0u) {
                        selectedSlot = slot;
                    }
                    ++candidateCount;
                }
            }
            callVoid(0x0378dc60u, self + 0x28u, selectedSlot);
            finishWithMessage(self);
            return;
        }
    }

    callVoid(0x0378da14u, self + 0x28u);
    callVoid(0x030ea2e0u, self);
    finishWithMessage(self);
}

void updateLinkedTargetNotice_02947f80(u8* self) {
    static constexpr RttiEntry kEnemyRtti{0x104867bcu, 0x104867b8u, 0x1016cb18u};
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1016cac8u};

    botw::GuestLocal<std::array<u8, 1704>> msgStorage;
    u8* const msgPack = msgStorage.ptr()->data() + 0x14u;
    u8* const posVec = msgStorage.ptr()->data() + 0x08u;
    u8* const keyStr = msgStorage.ptr()->data() + 0x00u;

    callVoid(0x0420cbd8u, msgPack, 0x20u, 0x34u, 0x0294a438u);
    writeU32(msgPack + 0x680u, 0u);

    u8* enemy = castActorRtti(readPtr(self + 0x00u), kEnemyRtti);
    auto clearSlotByIdx = [&](u8* enemyActor) {
        const u32 slotIdx = readU32(readPtr(self + 0x40u));
        u32 slot = readU32(enemyActor + 0x83cu);
        if (slotIdx < readU32(enemyActor + 0x838u)) {
            slot += slotIdx * 0x0cu;
        }
        callVoid(0x0378da14u, slot);
        const u32 shift = slotIdx & 0x3fu;
        const u8 mask = shift < 32u ? static_cast<u8>(1u << shift) : static_cast<u8>(0u);
        writeU8(enemyActor + 0xa08u, static_cast<u8>(readU8(enemyActor + 0xa08u) & ~mask));
    };

    if (enemy != nullptr) {
        if (callU32(0x02018b70u, enemy, readU32(readPtr(self + 0x40u))) != 0u) {
            callVoid(0x0294c25cu, msgPack, guestPtr(0x1016cb6cu));
            u8* const emptyLink = callPtr(0x02b62ba8u);
            callVoid(0x0378dc60u, self + 0x8cu, emptyLink);
            clearSlotByIdx(enemy);
            callVoid(0x037b8284u, self, guestPtr(0x1016cb64u), msgPack);
            callVoid(0x0420cd64u, msgPack, 0x20u, 0x34u, 0x0294a4d4u, 0u, 0u);
            return;
        }
    }

    if (callU32(0x0378da88u, self + 0x74u) != 0u) {
        u8* const target =
            castActorRtti(callPtr(0x0378de50u, self + 0x74u, 0u, 0u), kActorBaseRtti);
        writeU32(posVec + 0x00u, readU32(target + 0x204u));
        writeU32(posVec + 0x04u, readU32(target + 0x214u));
        writeU32(posVec + 0x08u, readU32(target + 0x224u));
        writeSafeString(keyStr, 0x1016cb6cu);
        callVoid(0x030ec7dcu, msgPack, posVec, keyStr, 0xffffffffu);
        callVoid(0x0378dc60u, self + 0x8cu, self + 0x74u);
    } else {
        callVoid(0x0294c25cu, msgPack, guestPtr(0x1016cb6cu));
        u8* const emptyLink = callPtr(0x02b62ba8u);
        callVoid(0x0378dc60u, self + 0x8cu, emptyLink);
    }

    if (enemy != nullptr) {
        clearSlotByIdx(enemy);
    }

    callVoid(0x037b8284u, self, guestPtr(0x1016cb64u), msgPack);
    callVoid(0x0420cd64u, msgPack, 0x20u, 0x34u, 0x0294a4d4u, 0u, 0u);
}

void forkSwapPartsItemFromDropTableEnter_02223f08(u8* self) {
    static constexpr RttiEntry kEnemyRtti{0x104867bcu, 0x104867b8u, 0x1005a5bcu};

    callVoid(0x0221d9f4u, self);

    u8* const enemy = castActorRtti(readPtr(self + 0x00u), kEnemyRtti);
    u8* const actorMgr = readGuestPtr(0x1047c2b8u);
    const u8 emptyChar = readGuestU8(kEmptyStringAddr);

    if (enemy != nullptr) {
        u8* const actor = readPtr(self + 0x00u);
        u8* const dropTable = readPtr(readPtr(actor + 0x39cu) + 0xacu);
        if (dropTable != nullptr && actorMgr != nullptr) {
            botw::GuestLocal<std::array<u8, 8>> keyStrA;
            botw::GuestLocal<std::array<u8, 8>> keyStrB;
            botw::GuestLocal<std::array<u8, 4>> dropTypeVal;
            botw::GuestLocal<std::array<u8, 12>> posVec;
            botw::GuestLocal<std::array<u8, 76>> itemNameBuf;
            botw::GuestLocal<std::array<u8, 212>> paramPackBuf;

            writeU32(posVec.ptr()->data() + 0x00u, readU32(actor + 0x204u));
            writeU32(posVec.ptr()->data() + 0x04u, readU32(actor + 0x214u));
            writeU32(posVec.ptr()->data() + 0x08u, readU32(actor + 0x224u));

            u32 idx = 0u;
            u32 byteOff = 0u;
            s32 remaining = 5;
            do {
                if (*readPtr(self + byteOff + 0x18u) != emptyChar) {
                    u8* const itemNamePtr =
                        callPtr(0x031271f0u, enemy + 0xbf0u, self + byteOff + 0x18u);
                    const s32 itemIdx =
                        static_cast<s32>(callU32(0x02b79fd4u, readPtr(self + 0x00u), itemNamePtr));
                    if (itemIdx >= 0) {
                        u8* const str = itemNameBuf.ptr()->data();
                        writePtr(str + 0x00u, str + 0x0cu);
                        writeU32(str + 0x04u, kBufferedSafeStringVtable);
                        writeU32(str + 0x08u, 0x40u);
                        callVoid(0x030b0fbcu, str);
                        writeU8(readPtr(str + 0x00u), emptyChar);
                        writeU32(str + 0x04u, 0x1005a534u);
                        u8* const dropRow = callPtr(0x035e71d8u, dropTable, itemIdx);
                        callVoid(0x033a0380u, str, dropRow, posVec.ptr()->data());

                        u8* const pack = paramPackBuf.ptr()->data();
                        writeU32(pack + 0x00u, 0u);
                        writeU32(pack + 0xc8u, 0x1005a58cu);
                        callVoid(0x031f9818u, pack + 0x04u);

                        writeSafeString(keyStrA.ptr()->data(), 0x1005a5ccu);
                        callVoid(0x031f9870u, pack + 0x04u, posVec.ptr()->data(),
                                 keyStrA.ptr()->data(), 0x0cu, 4u);

                        writeU32(dropTypeVal.ptr()->data(), 0xffffffffu);
                        writeSafeString(keyStrB.ptr()->data(), 0x1005a5d0u);
                        callVoid(0x031f9870u, pack + 0x04u, dropTypeVal.ptr()->data(),
                                 keyStrB.ptr()->data(), 4u, 0u);

                        callVoid(readU32(readPtr(str + 0x04u) + 0x1cu), str);
                        u8* handleSlot = self + 0x40u;
                        if (idx < 5u) {
                            handleSlot += byteOff;
                        }
                        u8* const argPtr = readPtr(readGuestPtr(0x10463f6cu) + 0x10u);
                        callVoid(0x037b5e8cu, actorMgr, readPtr(str + 0x00u), argPtr, handleSlot,
                                 pack, 0u, 1u);
                    }
                }
                --remaining;
                ++idx;
                byteOff += 8u;
            } while (remaining != 0);
            return;
        }
    }
    callVoid(0x030ea2e0u, self);
}

s32 calcPlayerDistanceBand_02a05770(const u8* handleSlot) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x101868d0u};

    const u8* const playerPos = callPtr(0x02b62a40u);
    const f32 px = readF32(playerPos + 0x00u);
    const f32 py = readF32(playerPos + 0x04u);
    const f32 pz = readF32(playerPos + 0x08u);

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    initActorBaseLink(linkBuf.ptr()->data());
    resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot, kActorBaseRtti);

    const u8* const mtx = callPtr(0x030e3a9cu, linkBuf.ptr()->data());
    const f32 ax = readF32(mtx + 0x0cu);
    const f32 ay = readF32(mtx + 0x1cu);
    const f32 az = readF32(mtx + 0x2cu);

    const f32 dx = ax - px;
    const f32 dz = az - pz;
    const f32 distSq = std::fma(dx, dx, dz * dz);
    f32 invDist = readGuestF32(0x10186904u);
    if (invDist < distSq) {
        const f64 est = 1.0 / std::sqrt(static_cast<f64>(distSq));
        const f32 three = readGuestF32(0x1018690cu);
        const f32 half = readGuestF32(0x10186908u);
        invDist =
            -std::fma(static_cast<f32>(est * est), distSq, -three) * static_cast<f32>(est * half);
    }
    const f32 dist = invDist * distSq;
    const f32 dy = std::fabs(ay - py);
    const u8 useAdjusted = readGuestU8(0x10463660u);

    s32 band = 0;
    s32 remaining = 3;
    while (true) {
        f32 maxDist = readGuestF32(0x101868e0u + static_cast<u32>(band) * 4u);
        if (useAdjusted != 0u) {
            u32 raw = static_cast<u32>(static_cast<s32>(maxDist));
            if (band == 1) {
                raw += 0x0fu;
            }
            maxDist = ppcS32BiasToF32(raw, 0x10186910u);
        }
        const f32 maxDy = readGuestF32(0x101868ecu + static_cast<u32>(band) * 4u);
        if (dist < maxDist && dy < maxDy) {
            break;
        }
        --remaining;
        ++band;
        if (remaining == 0) {
            callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
            return -1;
        }
    }
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return band;
}

u32 checkLinkedTargetMountOrHeight_0298d6ac(u8* self) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10174f98u};

    const u8* const handleSlot = callPtr(0x0294e3b8u, readPtr(self + 0x00u));
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    initActorBaseLink(linkBuf.ptr()->data());

    if (handleSlot != nullptr) {
        if (readS32(handleSlot + 0x04u) == -1) {
            callVoid(0x031f9dc0u, linkBuf.ptr()->data(), 0u);
            callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
            return 0u;
        }
        const u32 ok = resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot, kActorBaseRtti);
        if (ok != 0u && callU32(0x030e0790u, linkBuf.ptr()->data(), 0x2bc52291u) == 0u) {
            if (callU32(0x02af740cu, linkBuf.ptr()->data()) != 0u) {
                callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
                return 1u;
            }
            if (callU32(0x030e0790u, linkBuf.ptr()->data(), 0xd3231bedu) == 0u) {
                if (callU32(0x030e0790u, linkBuf.ptr()->data(), 0xff2ecb67u) == 0u) {
                    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
                    return 1u;
                }
            } else {
                const u8* const mtx = callPtr(0x030e3a9cu, linkBuf.ptr()->data());
                botw::GuestLocal<std::array<u8, 12>> posVec;
                writeU32(posVec.ptr()->data() + 0x00u, readU32(mtx + 0x0cu));
                writeU32(posVec.ptr()->data() + 0x04u, readU32(mtx + 0x1cu));
                writeU32(posVec.ptr()->data() + 0x08u, readU32(mtx + 0x2cu));

                const u8* const aabb = callPtr(0x030e1f70u, linkBuf.ptr()->data());
                const u8* const sub78 = readPtr(readPtr(readPtr(self + 0x00u) + 0x39cu) + 0x78u);
                u8* ptrEntry = readPtr(sub78 + 0x244u);
                if (readU32(sub78 + 0x240u) > 0x49u) {
                    ptrEntry += 0x49u * 4u;
                }
                const f32 height =
                    std::fma(readF32(aabb + 0x10u) - readF32(aabb + 0x04u),
                             readGuestF32(0x10175040u), readF32(readPtr(ptrEntry) + 0x10cu));
                if (callU32(0x02b83204u, height, posVec.ptr()->data()) != 0u) {
                    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
                    return 1u;
                }
            }
        }
    }
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return 0u;
}

void sendActorStatusMessage_02830a00(u8* self) {
    botw::GuestLocal<std::array<u8, 160>> msgStorage;
    u8* const handleBuf = msgStorage.ptr()->data() + 0x00u;
    u8* const msgBuf = msgStorage.ptr()->data() + 0x0cu;

    const u32 valA = readU32(readPtr(self + 0x24u));
    const u32 valB = readU32(readPtr(self + 0x20u));
    const u32 defaultF = readGuestU32(0x10140d24u);
    writeU32(msgBuf + 0x00u, defaultF);
    writeU32(msgBuf + 0x04u, defaultF);
    writeU32(msgBuf + 0x08u, defaultF);
    writeU32(msgBuf + 0x0cu, 0u);
    writeU32(msgBuf + 0x10u, 0u);

    u8* const nameStr = msgBuf + 0x14u;
    writePtr(nameStr + 0x00u, nameStr + 0x0cu);
    writeU32(nameStr + 0x04u, kBufferedSafeStringVtable);
    writeU32(nameStr + 0x08u, 0x40u);
    callVoid(0x030b0fbcu, nameStr);
    writeU8(readPtr(nameStr + 0x00u), readGuestU8(kEmptyStringAddr));
    writeU32(nameStr + 0x04u, 0x10140c34u);

    writeU32(msgBuf + 0x60u, 0xffffffffu);
    writeU32(msgBuf + 0x64u, kEmptyStringAddr);
    writeU32(msgBuf + 0x68u, kSafeStringVtable);
    writeU8(msgBuf + 0x6cu, 0u);
    writeU8(msgBuf + 0x6du, 0u);

    u8* const actor = readPtr(self + 0x00u);
    copySafeStringToBuffered(nameStr, actor + 0x04u);

    writeU32(msgBuf + 0x60u, readU32(actor + 0x50u));
    writeU32(msgBuf + 0x0cu, valB);
    writeU32(msgBuf + 0x10u, valA);
    callVoid(0x030b0cb8u, msgBuf + 0x64u, self + 0x58u);

    u8* const dbgFlag = readGuestPtr(0x1046ce34u);
    if (dbgFlag == nullptr || (readU32(dbgFlag + 0x18u) & 1u) == 0u ||
        (readU32(dbgFlag + 0x14u) & 0x20u) == 0u) {
        writeU8(msgBuf + 0x6du, 0u);
        writeU8(msgBuf + 0x6cu, 0u);
        callVoid(0x03073aa8u, msgBuf);
        return;
    }

    callVoid(0x0378dca0u, handleBuf);
    if (callU32(0x02830840u, self, handleBuf) == 0u) {
        writeU8(msgBuf + 0x6du, 0u);
    } else {
        callVoid(0x0283087cu, self, msgBuf, handleBuf);
    }
    callVoid(0x0378da14u, handleBuf);
    writeU8(msgBuf + 0x6cu, 0u);
    callVoid(0x03073aa8u, msgBuf);
}

void siteBossShootArrowRootEnter_028c8c30(u8* self) {
    static constexpr RttiEntry kPlayerRtti{0x10487aa4u, 0x10487aa0u, 0x10158480u};
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10158440u};

    if (readS32(self + 0x98u) == 0) {
        callVoid(0x028c7d44u, self, 1u);
        writeU32(self + 0x98u, readU32(readPtr(self + 0x28u)));
    } else {
        callVoid(0x028c7d44u, self, 0u);
        writeS32(self + 0x98u, readS32(self + 0x98u) - 1);
    }
    writeU8(self + 0x9cu, 0u);
    writeU8(self + 0x9du, 0u);

    u8* const player = castActorRtti(readPtr(self + 0x00u), kPlayerRtti);
    if (player != nullptr) {
        writeU32(player + 0xed8u, 0u);
        u8* const slotList = player + 0xf04u;
        if (slotList != nullptr) {
            for (u32 idx = 0u; idx < 0x18u; ++idx) {
                u8* const handleSlot = callPtr(0x02a205e0u, slotList, idx);
                if (callU32(0x0378db34u, handleSlot) != 0u) {
                    botw::GuestLocal<std::array<u8, 12>> linkBuf;
                    initActorBaseLink(linkBuf.ptr()->data());
                    resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot, kActorBaseRtti);
                    callVoid(0x030e0bd0u, linkBuf.ptr()->data(), 0u);
                    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
                }
            }
        }
    }

    const u32 val490 = readGuestU32(0x10158490u);
    const u32 val5c8 = readGuestU32(0x101585c8u);
    writeU32(self + 0x90u, val490);
    writeU32(self + 0x94u, val5c8);
    writeU32(self + 0x8cu, val490);
}

void updateFourBitLampEffects_02010820(u8* actor) {
    if (readS32(actor + 0x16dcu) != 3) {
        return;
    }

    botw::GuestLocal<std::array<u8, 8>> keyStr;
    u32 activeCount = 0u;
    u32 flags = readU32(actor + 0x1804u);
    for (u32 idx = 0u; idx < 4u; ++idx) {
        const u32 mask = 0x10u << (idx & 0x3fu);
        writeSafeString(keyStr.ptr()->data(), 0x100032f0u);
        callVoid(0x0200c13cu, actor, (flags & mask) != 0u ? 1u : 0u, keyStr.ptr()->data(), idx);
        flags = readU32(actor + 0x1804u);
        if ((flags & mask) != 0u) {
            ++activeCount;
        }
    }

    auto setLamp = [&](u32 enable, u32 strAddr) {
        writeSafeString(keyStr.ptr()->data(), strAddr);
        callVoid(0x0200c13cu, actor, enable, keyStr.ptr()->data(), 0xffffffffu);
    };

    if (activeCount != 0u) {
        setLamp(0u, 0x100032fcu);
    }
    if (activeCount != 1u) {
        setLamp(0u, 0x10003314u);
    }
    if (activeCount != 2u) {
        setLamp(0u, 0x10003324u);
    }
    if (activeCount != 3u) {
        setLamp(0u, 0x10003334u);
    }
    if (activeCount != 4u) {
        setLamp(0u, 0x10003344u);
    }

    if (activeCount == 1u) {
        setLamp(1u, 0x10003314u);
    } else if (activeCount == 2u) {
        setLamp(1u, 0x10003324u);
    } else if (activeCount == 3u) {
        setLamp(1u, 0x10003334u);
    } else if (activeCount == 4u) {
        setLamp(1u, 0x10003344u);
    }

    callVoid(0x0200fdd8u, actor);
}

bool checkLinkedActorWithinRange_020e1808(u8* self) {
    static constexpr RttiEntry kActorLinkHolderRtti{0x104864c8u, 0x104864ccu, 0x1001c944u};
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1001c914u};

    u8* const owner = castActorRtti(readPtr(self + 0x00u), kActorLinkHolderRtti);
    if (owner == nullptr || callU32(0x0378da88u, owner + 0x7d8u) == 0u ||
        callU32(0x03396390u, owner + 0x7d8u) == 0u) {
        return false;
    }

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    initActorBaseLink(linkBuf.ptr()->data());
    resolveActorBaseLink(linkBuf.ptr()->data(), owner + 0x7d8u, kActorBaseRtti);
    if (callU32(0x030e63ccu, linkBuf.ptr()->data()) == 0u) {
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return false;
    }

    const u8* const vec = callPtr(0x030e4334u, linkBuf.ptr()->data());
    botw::GuestLocal<std::array<u8, 12>> vecCopy;
    writeU32(vecCopy.ptr()->data() + 0x00u, readU32(vec + 0x00u));
    writeU32(vecCopy.ptr()->data() + 0x04u, readU32(vec + 0x04u));
    writeU32(vecCopy.ptr()->data() + 0x08u, readU32(vec + 0x08u));
    const f32 len = callF32(0x03c6fcf0u, vecCopy.ptr()->data());
    const f32 minLen = readGuestF32(0x1001c998u);
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return minLen <= len;
}

void spawnNamedPointActor_02407f44(u8* self, u8* eventInfo) {
    u8* const pointMtx = readPtr(eventInfo + 0x08u);
    botw::GuestLocal<std::array<u8, 12>> posVec;
    writeU32(posVec.ptr()->data() + 0x00u, readU32(pointMtx + 0x0cu));
    writeF32(posVec.ptr()->data() + 0x04u, readF32(pointMtx + 0x1cu));
    writeU32(posVec.ptr()->data() + 0x08u, readU32(pointMtx + 0x2cu));

    botw::GuestLocal<std::array<u8, 4>> groundHeight;
    if (callU32(0x02b636b4u, groundHeight.ptr()->data(), posVec.ptr()->data()) == 2u) {
        const f32 minY = readF32(groundHeight.ptr()->data()) + readGuestF32(0x100abb14u);
        if (readF32(posVec.ptr()->data() + 0x04u) - minY < 0.0f) {
            writeF32(posVec.ptr()->data() + 0x04u, minY);
        }
    }

    botw::GuestLocal<std::array<u8, 12>> rotVec;
    callVoid(0x020227f0u, rotVec.ptr()->data(), readPtr(eventInfo + 0x08u));

    botw::GuestLocal<std::array<u8, 212>> paramPackBuf;
    u8* const pack = paramPackBuf.ptr()->data();
    writeU32(pack + 0x00u, 0u);
    writeU32(pack + 0xc8u, 0x100abab0u);
    callVoid(0x031f9818u, pack + 0x04u);

    botw::GuestLocal<std::array<u8, 8>> keyStr;
    writeSafeString(keyStr.ptr()->data(), 0x100abb20u);
    callVoid(0x031f9870u, pack + 0x04u, posVec.ptr()->data(), keyStr.ptr()->data(), 0x0cu, 4u);

    writeSafeString(keyStr.ptr()->data(), 0x100abb23u);
    callVoid(0x031f9870u, pack + 0x04u, rotVec.ptr()->data(), keyStr.ptr()->data(), 0x0cu, 4u);

    botw::GuestLocal<std::array<u8, 4>> modeVal;
    writeU32(modeVal.ptr()->data(), 10u);
    writeSafeString(keyStr.ptr()->data(), 0x100abb26u);
    callVoid(0x031f9870u, pack + 0x04u, modeVal.ptr()->data(), keyStr.ptr()->data(), 4u, 0u);

    botw::GuestLocal<std::array<u8, 8>> eventKeyStr;
    writeSafeString(eventKeyStr.ptr()->data(), 0x100abb2cu);
    callVoid(0x037b53f4u, pack, readPtr(eventInfo + 0x0cu), eventKeyStr.ptr()->data());

    writeSafeString(keyStr.ptr()->data(), 0x100abb44u);
    botw::GuestLocal<std::array<u8, 8>> actorNameStr;
    writeSafeString(actorNameStr.ptr()->data(), 0x100abb18u);
    callVoid(readGuestU32(kSafeStringVtable + 0x1cu), actorNameStr.ptr()->data());
    u8* const nameTop = readPtr(actorNameStr.ptr()->data() + 0x00u);
    callVoid(readU32(readPtr(actorNameStr.ptr()->data() + 0x04u) + 0x1cu),
             actorNameStr.ptr()->data());
    const s32 nameLen =
        safeStringLen(readPtr(actorNameStr.ptr()->data() + 0x00u), readGuestU8(kEmptyStringAddr));
    callVoid(0x031f9870u, pack + 0x04u, nameTop, keyStr.ptr()->data(),
             static_cast<u32>(nameLen + 1), 5u);

    callVoid(0x02b60d20u, readPtr(self + 0x00u), 0u, pack);
}

void sendLinkedActorMessages_022dab3c(u8* self) {
    static constexpr RttiEntry kEnemyRtti{0x104867bcu, 0x104867b8u, 0x10078088u};
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10078058u};

    callVoid(0x02c1a5fcu, readPtr(self + 0x00u));
    u8* const enemy = castActorRtti(readPtr(self + 0x00u), kEnemyRtti);
    if (enemy == nullptr) {
        return;
    }

    u8* const listHead = enemy + 0xbf0u;
    for (u8* node = readPtr(enemy + 0xbf4u); node != listHead; node = readPtr(node + 0x04u)) {
        u8* const item = readPtr(node + 0x08u);
        u8* const handleSlot = item + 0x10u;
        if (callU32(0x0378da88u, handleSlot) != 0u) {
            botw::GuestLocal<std::array<u8, 12>> linkBuf;
            initActorBaseLink(linkBuf.ptr()->data());
            resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot, kActorBaseRtti);
            if (callU32(0x030e0facu, linkBuf.ptr()->data()) != 0u) {
                botw::GuestLocal<std::array<u8, 4>> msgVal;
                writeU32(msgVal.ptr()->data(), 0x0800002fu);
                u8* const targetA = callPtr(0x030e0414u, linkBuf.ptr()->data());
                callVoid(0x03799f3cu, readPtr(self + 0x00u), targetA, msgVal.ptr()->data(), 0u, 1u);
                writeU32(msgVal.ptr()->data(), 0x03000018u);
                u8* const targetB = callPtr(0x030e0414u, linkBuf.ptr()->data());
                callVoid(0x03799f3cu, readPtr(self + 0x00u), targetB, msgVal.ptr()->data(), 0u, 1u);
            }
            callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        }
    }
}

u32 checkAllIndexedLinksAlive19_02241ac0(u8* self) {
    static constexpr RttiEntry kEnemyRtti{0x104867bcu, 0x104867b8u, 0x1005fa44u};
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1005f9f4u};

    u8* const enemy = castActorRtti(readPtr(self + 0x00u), kEnemyRtti);
    if (enemy != nullptr) {
        botw::GuestLocal<std::array<u8, 76>> keyBuf;
        botw::GuestLocal<std::array<u8, 12>> linkBuf;
        for (s32 idx = 0; idx < 19; ++idx) {
            callVoid(0x02242708u, keyBuf.ptr()->data(), guestPtr(0x1005fb98u), idx);
            u8* const foundSlot = callPtr(0x031271f0u, enemy + 0xbf0u, keyBuf.ptr()->data());
            if (callU32(0x0378da88u, foundSlot) != 0u) {
                initActorBaseLink(linkBuf.ptr()->data());
                u8* const handleSlot = callPtr(0x031271f0u, enemy + 0xbf0u, keyBuf.ptr()->data());
                resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot, kActorBaseRtti);
                const u32 ok = callU32(0x030e0facu, linkBuf.ptr()->data());
                if (ok != 0u && callU32(0x030e742cu, linkBuf.ptr()->data()) == 0u) {
                    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
                    return 0u;
                }
                callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
            }
        }
    }
    return 1u;
}

u32 checkAllIndexedLinksAlive16_022ce994(u8* self) {
    static constexpr RttiEntry kEnemyRtti{0x104867bcu, 0x104867b8u, 0x10077124u};
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100770e4u};

    u8* const enemy = castActorRtti(readPtr(self + 0x00u), kEnemyRtti);
    if (enemy != nullptr) {
        botw::GuestLocal<std::array<u8, 76>> keyBuf;
        botw::GuestLocal<std::array<u8, 12>> linkBuf;
        for (s32 idx = 0; idx < 16; ++idx) {
            callVoid(0x022cf8e8u, keyBuf.ptr()->data(), guestPtr(0x10077188u), idx);
            u8* const foundSlot = callPtr(0x031271f0u, enemy + 0xbf0u, keyBuf.ptr()->data());
            if (callU32(0x0378da88u, foundSlot) != 0u) {
                initActorBaseLink(linkBuf.ptr()->data());
                u8* const handleSlot = callPtr(0x031271f0u, enemy + 0xbf0u, keyBuf.ptr()->data());
                resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot, kActorBaseRtti);
                const u32 ok = callU32(0x030e0facu, linkBuf.ptr()->data());
                if (ok != 0u && callU32(0x030e742cu, linkBuf.ptr()->data()) == 0u) {
                    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
                    return 0u;
                }
                callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
            }
        }
    }
    return 1u;
}

u32 checkAnyIndexedLinkReady_0263cad4(u8* self) {
    static constexpr RttiEntry kEnemyRtti{0x104867bcu, 0x104867b8u, 0x100fd79cu};
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100fd76cu};

    u8* const enemy = castActorRtti(readPtr(self + 0x00u), kEnemyRtti);
    if (enemy != nullptr) {
        const s32 maxCount = readS32(readPtr(self + 0x20u)) + 1;
        botw::GuestLocal<std::array<u8, 76>> keyBuf;
        botw::GuestLocal<std::array<u8, 12>> linkBuf;
        for (s32 idx = 0; idx < maxCount; ++idx) {
            callVoid(0x0263d79cu, keyBuf.ptr()->data(), guestPtr(0x100fd8ecu), idx);
            u8* const foundSlot = callPtr(0x031271f0u, enemy + 0xbf0u, keyBuf.ptr()->data());
            if (callU32(0x0378da88u, foundSlot) != 0u) {
                initActorBaseLink(linkBuf.ptr()->data());
                u8* const handleSlot = callPtr(0x031271f0u, enemy + 0xbf0u, keyBuf.ptr()->data());
                resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot, kActorBaseRtti);
                if (callU32(0x030e742cu, linkBuf.ptr()->data()) != 0u) {
                    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
                    return 1u;
                }
                callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
            }
        }
    }
    return 0u;
}

u32 checkAnyIndexedLinkReadyAlt_028ddf94(u8* self) {
    static constexpr RttiEntry kEnemyRtti{0x104867bcu, 0x104867b8u, 0x1015a5c0u};
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1015a590u};

    u8* const enemy = castActorRtti(readPtr(self + 0x00u), kEnemyRtti);
    const s32 maxCount = readS32(readPtr(self + 0x38u)) + 1;
    botw::GuestLocal<std::array<u8, 76>> keyBuf;
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    for (s32 idx = 0; idx < maxCount; ++idx) {
        callVoid(0x028e06dcu, keyBuf.ptr()->data(), guestPtr(0x1015a738u), idx);
        u8* const foundSlot = callPtr(0x031271f0u, enemy + 0xbf0u, keyBuf.ptr()->data());
        if (callU32(0x0378da88u, foundSlot) != 0u) {
            initActorBaseLink(linkBuf.ptr()->data());
            u8* const handleSlot = callPtr(0x031271f0u, enemy + 0xbf0u, keyBuf.ptr()->data());
            resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot, kActorBaseRtti);
            if (callU32(0x030e742cu, linkBuf.ptr()->data()) != 0u) {
                callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
                return 1u;
            }
            callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        }
    }
    return 0u;
}

u32 checkThreeNamedLinksValid_0273cb48(u8* self) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x101215c0u};

    if (callU32(0x0273ca68u, self) == 0u) {
        return 0u;
    }
    u8* const actor = readPtr(self + 0x00u);
    u8* const linkMap = callPtr(readU32(readPtr(actor + 0xe8u) + 0x32cu), actor);
    if (linkMap == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    initActorBaseLink(linkBuf.ptr()->data());
    for (u32 idx = 0u; idx < 3u; ++idx) {
        u8* const keyPtr = self + 0x54u + idx * 8u;
        u8* const handleSlot = callPtr(0x031271f0u, linkMap, keyPtr);
        if (readS32(handleSlot + 0x04u) == -1) {
            callVoid(0x031f9dc0u, linkBuf.ptr()->data(), 0u);
        } else {
            const u32 ok = resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot, kActorBaseRtti);
            if (ok != 0u && callU32(0x030e0f04u, linkBuf.ptr()->data()) == 0u) {
                callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
                return 0u;
            }
        }
    }
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return 1u;
}

void deleteOnLinkedSlotMissing_02874d98(u8* self) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1014b164u};

    u8* const actor = readPtr(self + 0x00u);
    u8* const stateObj = callPtr(readU32(readPtr(actor + 0xe8u) + 0x43cu), actor);
    if (stateObj != nullptr) {
        writeU32(stateObj + 0x04u, 1u);
    }
    callVoid(0x03796ed8u, readPtr(self + 0x00u));

    u8* const handleSlot = callPtr(0x02874cd4u, self);
    if (callU32(0x0378da88u, handleSlot) == 0u) {
        callVoid(0x0378a374u, readPtr(self + 0x00u), 0u);
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    initActorBaseLink(linkBuf.ptr()->data());
    resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot, kActorBaseRtti);
    if (callU32(0x030e1054u, linkBuf.ptr()->data()) == 0u) {
        callVoid(0x0378a24cu, readPtr(self + 0x00u), 0u);
    } else {
        callVoid(0x0378a374u, readPtr(self + 0x00u), 0u);
    }
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

u32 findFirstEquippedSlotWithState4_02951000(u8* actor) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1016d4b4u};

    u8* const slotTable = callPtr(readU32(readPtr(actor + 0xe8u) + 0x314u), actor);
    if (slotTable == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    for (u32 idx = 0u; idx < 6u; ++idx) {
        initActorBaseLink(linkBuf.ptr()->data());
        u8* const targetSlot = (idx < 6u) ? (slotTable + idx * 0x10u) : slotTable;
        u32 state = 0u;
        if (callU32(0x0378da88u, targetSlot) != 0u) {
            const u32 ok = resolveActorBaseLink(linkBuf.ptr()->data(), targetSlot, kActorBaseRtti);
            if (ok != 0u) {
                state = callU32(0x024b3850u, linkBuf.ptr()->data());
                callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
            } else {
                state = callU32(0x024b3850u, linkBuf.ptr()->data());
                callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
            }
        } else {
            state = callU32(0x024b3850u, linkBuf.ptr()->data());
            callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        }
        if (state == 4u) {
            return idx;
        }
    }
    return 0xffffffffu;
}

f32 calcMergedLinkScore_02a337dc(u8* self) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x101885a0u};

    u8* const globalMgr = readGuestPtr(0x104636b0u);
    if (globalMgr == nullptr) {
        return readGuestF32(0x10188464u);
    }

    botw::GuestLocal<std::array<u8, 28>> hashArray;
    callVoid(0x02a30448u, hashArray.ptr()->data());

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    for (u32 idx = 0u; idx < 5u; ++idx) {
        u8* const handleSlot = callPtr(0x02a0f604u, globalMgr, idx);
        if (handleSlot != nullptr) {
            initActorBaseLink(linkBuf.ptr()->data());
            if (readS32(handleSlot + 0x04u) == -1) {
                callVoid(0x031f9dc0u, linkBuf.ptr()->data(), 0u);
                callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
            } else {
                const u32 ok =
                    resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot, kActorBaseRtti);
                if (ok != 0u) {
                    u8* const safeStr = callPtr(0x030e0578u, linkBuf.ptr()->data());
                    callVoid(readU32(readPtr(safeStr + 0x04u) + 0x1cu), safeStr);
                    const u32 hash = callU32(0x030c5d30u, readPtr(safeStr + 0x00u));
                    u8* dstSlot = hashArray.ptr()->data();
                    if (idx < 5u) {
                        dstSlot += idx * 4u;
                    }
                    writeU32(dstSlot, hash);
                }
                callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
            }
        }
    }
    return callF32(0x02a33648u, self, hashArray.ptr()->data());
}

u32 checkEquipSlotCondition5_0202b264(u8* actor, u32 slotIndex) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1000537cu};

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    initActorBaseLink(linkBuf.ptr()->data());
    u8* const slotTable = callPtr(readU32(readPtr(actor + 0xe8u) + 0x314u), actor);
    u8* const targetSlot = (slotIndex < 6u) ? (slotTable + slotIndex * 0x10u) : slotTable;

    if (callU32(0x0378da88u, targetSlot) == 0u) {
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        return 0u;
    }

    resolveActorBaseLink(linkBuf.ptr()->data(), targetSlot, kActorBaseRtti);
    const u32 result = callU32(0x030e44e4u, linkBuf.ptr()->data(), 5u);
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    return result;
}

u32 checkAllEquipSlotsReady_02027fd0(u8* actor) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1000537cu};

    u32 anyPresent = 0u;
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    for (u32 idx = 0u; idx < 6u; ++idx) {
        initActorBaseLink(linkBuf.ptr()->data());
        u8* const slotTable = callPtr(readU32(readPtr(actor + 0xe8u) + 0x314u), actor);
        u8* const targetSlot = (idx < 6u) ? (slotTable + idx * 0x10u) : slotTable;
        if (callU32(0x0378da88u, targetSlot) != 0u) {
            resolveActorBaseLink(linkBuf.ptr()->data(), targetSlot, kActorBaseRtti);
            if (callU32(0x033bc344u, linkBuf.ptr()->data()) == 0u) {
                callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
                return 0u;
            }
            anyPresent = 1u;
        }
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    }
    return anyPresent;
}

u32 hasAnyReadyEquipSlot_0202be94(u8* actor) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1000537cu};

    u8* const slotTable = actor + 0x930u;
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    for (u32 idx = 0u; idx < 6u; ++idx) {
        initActorBaseLink(linkBuf.ptr()->data());
        u8* const targetSlot = (idx < 6u) ? (slotTable + idx * 0x10u) : slotTable;
        u32 ready = 0u;
        if (callU32(0x0378da88u, targetSlot) != 0u) {
            const u32 ok = resolveActorBaseLink(linkBuf.ptr()->data(), targetSlot, kActorBaseRtti);
            if (ok != 0u) {
                ready = callU32(0x024b336cu, linkBuf.ptr()->data());
            } else {
                ready = callU32(0x024b336cu, linkBuf.ptr()->data());
            }
        } else {
            ready = callU32(0x024b336cu, linkBuf.ptr()->data());
        }
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        if (ready != 0u) {
            return 1u;
        }
    }
    return 0u;
}

void dragonFixPlacementEnter_02169258(u8* self) {
    static constexpr RttiEntry kDragonRtti{0x104867c4u, 0x104867c0u, 0x10033e58u};

    callVoid(0x0233c840u, self);
    u8* const dragon = castActorRtti(readPtr(self + 0x00u), kDragonRtti);
    if (dragon == nullptr) {
        return;
    }

    const f32 defaultVal = readGuestF32(0x10033e68u);
    writeU8(self + 0x58u, 0u);
    writeF32(self + 0x54u, defaultVal);
    writeU8(self + 0x59u, 0u);
    writeF32(self + 0x50u, defaultVal);
    writeF32(dragon + 0x1654u, defaultVal);

    if (((readU32(dragon + 0x1804u) >> 28u) & 1u) == 1u) {
        writeU16(dragon + 0x16ccu, static_cast<u16>(readU16(dragon + 0x16ccu) & 0xffbfu));
    } else {
        writeU16(dragon + 0x16ccu, static_cast<u16>(readU16(dragon + 0x16ccu) | 0x0040u));
    }

    botw::GuestLocal<std::array<u8, 48>> mtxBuf;
    u8* const mtx = mtxBuf.ptr()->data();
    for (u32 i = 0u; i < 12u; ++i) {
        writeU32(mtx + i * 4u, readGuestU32(kIdentityMtx34Addr + i * 4u));
    }

    callVoid(0x037cfed8u, mtx, readPtr(self + 0x48u));
    u8* const posPtr = readPtr(self + 0x4cu);
    writeU32(mtx + 0x0cu, readU32(posPtr + 0x00u));
    writeU32(mtx + 0x1cu, readU32(posPtr + 0x04u));
    writeU32(mtx + 0x2cu, readU32(posPtr + 0x08u));
    callVoid(0x0200fc80u, dragon, mtx);

    u8* const finalPosPtr = readPtr(self + 0x4cu);
    writeU32(dragon + 0x204u, readU32(finalPosPtr + 0x00u));
    writeU32(dragon + 0x214u, readU32(finalPosPtr + 0x04u));
    writeU32(dragon + 0x224u, readU32(finalPosPtr + 0x08u));
    callVoid(readU32(readPtr(dragon + 0xe8u) + 0x2acu), dragon, dragon + 0x1f8u, 1u, 1u);
    callVoid(0x037b4ddcu, dragon);
}

u8* constructEnemyDerivedActor_0248bc80(u8* obj, u8* param) {
    if (obj == nullptr) {
        obj = callPtr(0x0308e578u, 0xf9cu);
        if (obj == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x02017870u, obj, param);
    writeU32(obj + 0x0e8u, 0x100c2ca4u);
    writeU32(obj + 0x000u, 0x100c2c64u);
    writeU32(obj + 0x0f0u, 0x100c2c74u);
    writeU32(obj + 0x0ecu, 0x100c2c8cu);

    u8* pairA = obj + 0xe8cu;
    if (pairA == nullptr) {
        pairA = callPtr(0x0308e578u, 8u);
    }
    if (pairA != nullptr) {
        writeU32(pairA + 0x04u, 0u);
        writeU32(pairA + 0x00u, 0u);
    }

    callVoid(0x0420cbd8u, obj + 0xea4u, 4u, 0x24u, 0x02490c40u);
    if (toGuestAddr(obj) + 0xf34u == 0u) {
        callVoid(0x0308e578u, 0x30u);
    }

    u8* pairB = obj + 0xf64u;
    if (pairB == nullptr) {
        pairB = callPtr(0x0308e578u, 8u);
    }
    if (pairB != nullptr) {
        writeU32(pairB + 0x04u, 0u);
        writeU32(pairB + 0x00u, 0u);
    }

    u8* pairC = obj + 0xf6cu;
    if (pairC == nullptr) {
        pairC = callPtr(0x0308e578u, 8u);
    }
    if (pairC != nullptr) {
        writeU32(pairC + 0x04u, 0u);
        writeU32(pairC + 0x00u, 0u);
    }

    writeU32(obj + 0xf78u, 0u);
    writeU8(obj + 0xf7cu, 0u);
    writeU32(obj + 0xf74u, 0u);

    u8* sub20 = obj + 0xf80u;
    if (sub20 == nullptr) {
        sub20 = callPtr(0x0308e578u, 0x14u);
    }
    if (sub20 != nullptr) {
        writeU32(sub20 + 0x0cu, 0u);
        writePtr(sub20 + 0x00u, obj);
        const u32 val = readGuestU32(0x100c2ba0u);
        writeU32(sub20 + 0x10u, 0u);
        writeU32(sub20 + 0x08u, val);
        writeU32(sub20 + 0x04u, val);
    }

    u8* pairD = obj + 0xf94u;
    if (pairD == nullptr) {
        pairD = callPtr(0x0308e578u, 8u);
    }
    if (pairD != nullptr) {
        writeU32(pairD + 0x04u, 0u);
        writeU32(pairD + 0x00u, 0u);
    }

    for (u32 idx = 0u; idx < 4u; ++idx) {
        writeU32(obj + 0xe94u + idx * 4u, 0u);
    }
    return obj;
}

u32 checkAnyActorLinkAliveA_02764400(u8* self) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10127ab8u};

    u8* const actor = readPtr(self + 0x00u);
    if (actor == nullptr || callU32(0x02c1b38cu, actor, 0u) == 0u) {
        return 0u;
    }

    const s32 count = static_cast<s32>(callU32(0x02c1b418u, actor));
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    for (s32 idx = 0; idx < count; ++idx) {
        u8* const entry = callPtr(0x02c1b350u, actor, idx);
        if (entry != nullptr) {
            initActorBaseLink(linkBuf.ptr()->data());
            resolveActorBaseLink(linkBuf.ptr()->data(), entry + 0x34u, kActorBaseRtti);
            if (readPtr(linkBuf.ptr()->data() + 0x04u) != nullptr &&
                callU32(0x030e742cu, linkBuf.ptr()->data()) != 0u) {
                callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
                return 1u;
            }
            callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        }
    }
    return 0u;
}

u32 checkAnyActorLinkAliveB_02766630(u8* self) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10127f54u};

    u8* const actor = readPtr(self + 0x00u);
    if (actor == nullptr || callU32(0x02c1b38cu, actor, 0u) == 0u) {
        return 0u;
    }

    const s32 count = static_cast<s32>(callU32(0x02c1b418u, actor));
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    for (s32 idx = 0; idx < count; ++idx) {
        u8* const entry = callPtr(0x02c1b350u, actor, idx);
        if (entry != nullptr) {
            initActorBaseLink(linkBuf.ptr()->data());
            resolveActorBaseLink(linkBuf.ptr()->data(), entry + 0x34u, kActorBaseRtti);
            if (readPtr(linkBuf.ptr()->data() + 0x04u) != nullptr &&
                callU32(0x030e742cu, linkBuf.ptr()->data()) != 0u) {
                callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
                return 1u;
            }
            callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        }
    }
    return 0u;
}

void clearHorseMountCarryFlag_0238cc60(u8* self) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10096440u};

    u8* const actor = readPtr(self + 0x00u);
    u8* const mountState = callPtr(readU32(readPtr(actor + 0xe8u) + 0x414u), actor);
    if ((readU16(mountState + 0x18u) & 1u) != 0u) {
        callVoid(0x0330556cu, mountState);
    }
    if (readU8(self + 0x11cu) == 0u) {
        return;
    }

    u8* const handleSlot = readPtr(self + 0x30u);
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    initActorBaseLink(linkBuf.ptr()->data());
    resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot, kActorBaseRtti);
    if (callU32(0x032eee7cu, linkBuf.ptr()->data()) != 0u) {
        u8* const rider = callPtr(0x030e13c4u, linkBuf.ptr()->data());
        if (rider != nullptr) {
            writeU32(rider + 0x100u, readU32(rider + 0x100u) & 0xfffffeffu);
        }
    }
    writeU8(self + 0x11cu, 0u);
    callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
}

u32 areaBottomTagInit_020ddafc(u8* self, u8* heap) {
    if (heap == nullptr) {
        heap = callPtr(0x030aa1acu, readGuestU32(0x1046c8b0u));
    }
    u8* const arrayBuf = callPtr(readU32(readPtr(heap + 0x0cu) + 0x34u), heap, 0x38u, 4u);
    if (arrayBuf != nullptr) {
        for (u32 idx = 0u; idx < 7u; ++idx) {
            u8* const elem = arrayBuf + idx * 8u;
            writeU8(elem + 0x04u, 0u);
            writeU32(elem + 0x00u, 0x38u);
        }
        writePtr(self + 0x20u, arrayBuf);
        writeU32(self + 0x1cu, 7u);
    }

    u8* const slots = readPtr(self + 0x20u);
    if (slots == nullptr) {
        return 0u;
    }

    auto setSlot = [&](u32 idx, u32 val) {
        u8* dst = readPtr(self + 0x20u);
        if (idx < readU32(self + 0x1cu)) {
            dst += idx * 8u;
        }
        writeU32(dst, val);
    };

    writeU32(slots, 0x20u);
    setSlot(1u, 0x21u);
    setSlot(2u, 0x22u);
    setSlot(3u, 0x23u);
    setSlot(5u, 0x25u);
    setSlot(4u, 0x24u);
    setSlot(6u, 0x31u);
    return 1u;
}

u32 updateActorHoldWaitState_02a3e7a4(u8* self) {
    u8* const holder = readPtr(self + 0x00u);
    u8* const handleObj = readPtr(holder + 0x08u);
    if (handleObj != nullptr) {
        u8* const refCountPtr = holder + 0x20u;
        if (readU8(self + 0x04u) != 0u) {
            const s32 prevCount = readS32(refCountPtr);
            writeS32(refCountPtr, prevCount - 1);
            if (prevCount == 1) {
                callVoid(0x038156b0u, handleObj);
            }
            writeU8(self + 0x04u, 0u);
            return 0u;
        }
        if (readS32(refCountPtr) == 0 && callU32(0x038156d4u, handleObj) != 0u) {
            return 0u;
        }
    }

    const u8 timer = readU8(self + 0x05u);
    if (timer != 0u) {
        if (timer == 1u) {
            return 1u;
        }
        writeU8(self + 0x05u, static_cast<u8>(timer - 1u));
        return 0u;
    }

    u8* const target = readPtr(readPtr(self + 0x00u));
    const u32 flags = readU32(target + 0x1c4u);
    if (((flags >> 1u) & 1u) == 0u || ((flags >> 2u) & 1u) == 0u) {
        const u8 waitCount = readU8(self + 0x06u);
        const u8 nextWait = static_cast<u8>(waitCount + 1u);
        writeU8(self + 0x06u, nextWait);
        if (nextWait < 0x97u) {
            return 0u;
        }
    }

    u8* const curHolder = readPtr(self + 0x00u);
    writeU8(self + 0x05u, 4u);
    callVoid(0x030bb668u, curHolder + 0x24u);
    const s32 nextRef = readS32(curHolder + 0x04u) - 1;
    writeS32(curHolder + 0x04u, nextRef);
    if (nextRef == 0) {
        u8* const curTarget = readPtr(curHolder);
        writeU32(curTarget + 0x1c4u, readU32(curTarget + 0x1c4u) & ~2u);
    }
    callVoid(0x030bb69cu, curHolder + 0x24u);
    return 0u;
}

void clearActorLinkedSlots_0201e668(u8* actor) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10003eb4u};

    const s32 count = readS32(actor + 0x838u);
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    for (s32 idx = 0; idx < count; ++idx) {
        u8* const base = readPtr(actor + 0x83cu);
        u8* const checkSlot = (static_cast<u32>(idx) < readU32(actor + 0x838u))
                                  ? (base + static_cast<u32>(idx) * 0x0cu)
                                  : base;
        if (callU32(0x0378da88u, checkSlot) != 0u) {
            u8* const readSlot = (static_cast<u32>(idx) < readU32(actor + 0x838u))
                                     ? (readPtr(actor + 0x83cu) + static_cast<u32>(idx) * 0x0cu)
                                     : readPtr(actor + 0x83cu);
            initActorBaseLink(linkBuf.ptr()->data());
            if (readS32(readSlot + 0x04u) == -1) {
                callVoid(0x031f9dc0u, linkBuf.ptr()->data(), 0u);
                callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
            } else {
                const u32 ok =
                    resolveActorBaseLink(linkBuf.ptr()->data(), readSlot, kActorBaseRtti);
                if (ok != 0u) {
                    callVoid(0x030e0984u, linkBuf.ptr()->data(), 0u);
                }
                callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
            }
        }
    }
}

void clearNonSpecialEnemyLinks_02487a64(u8* actor) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c1d4cu};

    u8* const listHead = actor + 0xbf0u;
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    for (u8* node = readPtr(actor + 0xbf4u); node != listHead; node = readPtr(node + 0x04u)) {
        u8* const handleSlot = readPtr(node + 0x08u) + 0x10u;
        if (callU32(0x0378db34u, handleSlot) != 0u) {
            initActorBaseLink(linkBuf.ptr()->data());
            resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot, kActorBaseRtti);
            if (callU32(0x030e0790u, linkBuf.ptr()->data(), 0xb0c0f649u) == 0u &&
                callU32(0x030e0facu, linkBuf.ptr()->data()) != 0u) {
                callVoid(0x030e0bd0u, linkBuf.ptr()->data(), 0u);
            }
            callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        }
    }
    if (toGuestAddr(actor) + 0xf04u != 0u) {
        callVoid(0x02a1f638u, actor + 0xf04u);
    }
}

void resetSpecialEnemyLinks_02488c68(u8* actor) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x100c1d4cu};

    u8* const listHead = actor + 0xbf0u;
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    for (u8* node = readPtr(actor + 0xbf4u); node != listHead; node = readPtr(node + 0x04u)) {
        u8* const handleSlot = readPtr(node + 0x08u) + 0x10u;
        if (callU32(0x0378db34u, handleSlot) != 0u) {
            initActorBaseLink(linkBuf.ptr()->data());
            resolveActorBaseLink(linkBuf.ptr()->data(), handleSlot, kActorBaseRtti);
            if (callU32(0x030e0790u, linkBuf.ptr()->data(), 0xb0c0f649u) != 0u &&
                callU32(0x030e0facu, linkBuf.ptr()->data()) != 0u) {
                callVoid(0x030e0984u, linkBuf.ptr()->data(), 0u);
            }
            callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
        }
    }
    if (toGuestAddr(actor) + 0xf04u != 0u) {
        callVoid(0x02a1d1b8u, actor + 0xf04u);
    }
}

void resetAllEquipSlots_0202ac64(u8* actor) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x1000537cu};

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    for (u32 idx = 0u; idx < 6u; ++idx) {
        initActorBaseLink(linkBuf.ptr()->data());
        u8* const slotTable = callPtr(readU32(readPtr(actor + 0xe8u) + 0x314u), actor);
        u8* const targetSlot = (idx < 6u) ? (slotTable + idx * 0x10u) : slotTable;
        if (callU32(0x0378da88u, targetSlot) != 0u) {
            resolveActorBaseLink(linkBuf.ptr()->data(), targetSlot, kActorBaseRtti);
            callVoid(0x033bc1f0u, linkBuf.ptr()->data(), actor, 1u);
        }
        callVoid(0x031f9d70u, linkBuf.ptr()->data(), 2u);
    }
}

void golemRootEnter_02661140(u8* self, u8* param) {
    static constexpr RttiEntry kEnemyRtti{0x104867bcu, 0x104867b8u, 0x10103368u};

    u8* const enemy = castActorRtti(readPtr(self + 0x00u), kEnemyRtti);
    if (enemy != nullptr) {
        writeU32(enemy + 0xa18u, 4u);
    }

    callVoid(0x0294f720u, readPtr(self + 0x00u), 0u, self + 0x220u);
    callVoid(0x02663550u, self, param);
    callVoid(0x02661104u, self);
    callVoid(0x02b55dd8u, readGuestF32(0x101033d0u), self + 0x218u, readPtr(self + 0x00u));

    if (readU8(readPtr(self + 0x1d4u)) != 0u) {
        u8* const actor = readPtr(self + 0x00u);
        u8* const nameStr = callPtr(0x033a4318u);
        callVoid(readU32(readPtr(nameStr + 0x04u) + 0x1cu), nameStr);
        u8* const group = callPtr(0x037a7ef0u, actor, readPtr(nameStr + 0x00u));
        if (group != nullptr) {
            s32 count = readS32(group + 0x0cu);
            for (s32 idx = 0; idx < count; ++idx) {
                u8* target = nullptr;
                if (static_cast<u32>(idx) < static_cast<u32>(count)) {
                    target = readPtr(readPtr(group + 0x14u) + static_cast<u32>(idx) * 4u);
                }
                if (target != nullptr) {
                    callVoid(0x0295157cu, target, 0u, 0u, 0u, 0u, 0u, 1u);
                    count = readS32(group + 0x0cu);
                }
            }
        }
    }
}

void registerActorSlotTargets_0202f03c(u8* actor, s32 slotIdx) {
    static constexpr RttiEntry kActorBaseRtti{0x10485cd8u, 0x10485cdcu, 0x10005d90u};

    if (slotIdx >= 0) {
        if (slotIdx < 2) {
            u8* const slot = actor + 0x57cu + (slotIdx != 0 ? 0x0cu : 0u);
            if (callU32(0x0378da88u, slot) != 0u) {
                u8* const target =
                    castActorRtti(callPtr(0x0378de50u, slot, 0u, 0u), kActorBaseRtti);
                callVoid(0x02b38984u, actor + 0x878u, readU32(target + 0x3d8u), 1u);
            }
        }
        return;
    }

    for (u32 idx = 0u; idx < 2u; ++idx) {
        u8* const slot = actor + 0x57cu + idx * 0x0cu;
        if (callU32(0x0378da88u, slot) != 0u) {
            u8* const target = castActorRtti(callPtr(0x0378de50u, slot, 0u, 0u), kActorBaseRtti);
            callVoid(0x02b38984u, actor + 0x878u, readU32(target + 0x3d8u), 1u);
        }
    }
}

void resetThreeSoundHandlePairs_0269a000(u8* self) {
    u8* const basePtr = self + 0x21cu;
    for (u32 idx = 0u; idx < 3u; ++idx) {
        u8* const firstPtr = basePtr + idx * 0x10u;
        u8* const firstObj = readPtr(firstPtr);
        if (firstObj != nullptr && readU32(firstObj + 0x0cu) == readU32(firstPtr + 0x04u)) {
            u8* const mgr = readPtr(firstObj + 0x10u);
            callVoid(0x03b9f470u, mgr, guestPtr(0x1010bd30u), readU32(readPtr(firstObj + 0x14u)));
            callVoid(0x03ba12a8u, mgr, readPtr(firstPtr), guestPtr(0x1010bd30u),
                     readU32(readPtr(readPtr(firstPtr) + 0x14u)));
            callVoid(0x03b95524u, readPtr(firstPtr));
        }

        u8* const secondPtr = (idx < 3u) ? (basePtr + idx * 0x10u + 8u) : (self + 0x224u);
        u8* const secondObj = readPtr(secondPtr);
        if (secondObj != nullptr && readU32(secondObj + 0x0cu) == readU32(secondPtr + 0x04u)) {
            u8* const mgr = readPtr(secondObj + 0x10u);
            callVoid(0x03b9f470u, mgr, guestPtr(0x1010bd48u), readU32(readPtr(secondObj + 0x14u)));
            callVoid(0x03ba12a8u, mgr, readPtr(secondPtr), guestPtr(0x1010bd48u),
                     readU32(readPtr(readPtr(secondPtr) + 0x14u)));
            callVoid(0x03b95ad8u, readPtr(secondPtr), 0xffffffffu);
        }

        if (idx < 3u) {
            writeU8(self + 0x24fu + idx, 0u);
        } else {
            writeU8(self + 0x24fu, 0u);
        }
    }
}

} // namespace uking

BOTW_EXPORT(0x02376cdc, &uking::initStaticActorData_02376cdc);
BOTW_EXPORT(0x02037998, &uking::spawnFourSubActors_02037998);
BOTW_EXPORT(0x025acf00, &uking::selectRandomLinkedSlotAndSend_025acf00);
BOTW_EXPORT(0x02947f80, &uking::updateLinkedTargetNotice_02947f80);
BOTW_EXPORT(0x02223f08, &uking::forkSwapPartsItemFromDropTableEnter_02223f08);
BOTW_EXPORT(0x02a05770, &uking::calcPlayerDistanceBand_02a05770);
BOTW_EXPORT(0x0298d6ac, &uking::checkLinkedTargetMountOrHeight_0298d6ac);
BOTW_EXPORT(0x02830a00, &uking::sendActorStatusMessage_02830a00);
BOTW_EXPORT(0x028c8c30, &uking::siteBossShootArrowRootEnter_028c8c30);
BOTW_EXPORT(0x02010820, &uking::updateFourBitLampEffects_02010820);
BOTW_EXPORT(0x020e1808, &uking::checkLinkedActorWithinRange_020e1808);
BOTW_EXPORT(0x02407f44, &uking::spawnNamedPointActor_02407f44);
BOTW_EXPORT(0x022dab3c, &uking::sendLinkedActorMessages_022dab3c);
BOTW_EXPORT(0x02241ac0, &uking::checkAllIndexedLinksAlive19_02241ac0);
BOTW_EXPORT(0x022ce994, &uking::checkAllIndexedLinksAlive16_022ce994);
BOTW_EXPORT(0x0263cad4, &uking::checkAnyIndexedLinkReady_0263cad4);
BOTW_EXPORT(0x028ddf94, &uking::checkAnyIndexedLinkReadyAlt_028ddf94);
BOTW_EXPORT(0x0273cb48, &uking::checkThreeNamedLinksValid_0273cb48);
BOTW_EXPORT(0x02874d98, &uking::deleteOnLinkedSlotMissing_02874d98);
BOTW_EXPORT(0x02951000, &uking::findFirstEquippedSlotWithState4_02951000);
BOTW_EXPORT(0x02a337dc, &uking::calcMergedLinkScore_02a337dc);
BOTW_EXPORT(0x0202b264, &uking::checkEquipSlotCondition5_0202b264);
BOTW_EXPORT(0x02027fd0, &uking::checkAllEquipSlotsReady_02027fd0);
BOTW_EXPORT(0x0202be94, &uking::hasAnyReadyEquipSlot_0202be94);
BOTW_EXPORT(0x02169258, &uking::dragonFixPlacementEnter_02169258);
BOTW_EXPORT(0x0248bc80, &uking::constructEnemyDerivedActor_0248bc80);
BOTW_EXPORT(0x02764400, &uking::checkAnyActorLinkAliveA_02764400);
BOTW_EXPORT(0x02766630, &uking::checkAnyActorLinkAliveB_02766630);
BOTW_EXPORT(0x0238cc60, &uking::clearHorseMountCarryFlag_0238cc60);
BOTW_EXPORT(0x020ddafc, &uking::areaBottomTagInit_020ddafc);
BOTW_EXPORT(0x02a3e7a4, &uking::updateActorHoldWaitState_02a3e7a4);
BOTW_EXPORT(0x0201e668, &uking::clearActorLinkedSlots_0201e668);
BOTW_EXPORT(0x02487a64, &uking::clearNonSpecialEnemyLinks_02487a64);
BOTW_EXPORT(0x02488c68, &uking::resetSpecialEnemyLinks_02488c68);
BOTW_EXPORT(0x0202ac64, &uking::resetAllEquipSlots_0202ac64);
BOTW_EXPORT(0x02661140, &uking::golemRootEnter_02661140);
BOTW_EXPORT(0x0202f03c, &uking::registerActorSlotTargets_0202f03c);
BOTW_EXPORT(0x0269a000, &uking::resetThreeSoundHandlePairs_0269a000);
