#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/types.h"

#include <array>
#include <cstdint>
#include <cstring>
#include <utility>

namespace ksys {

namespace detail_033199cc {

#if BOTW_GUEST_LAYOUT
constexpr u32 kFnLockMutex = 0x030bb668u;
constexpr u32 kFnUnlockMutex = 0x030bb69cu;
constexpr u32 kFnReadActorVec4 = 0x030e0414u;
constexpr u32 kFnDispatchActorParam = 0x030e0984u;
constexpr u32 kFnRequestActorAction = 0x030e0a38u;
constexpr u32 kFnLookupCategory = 0x0310de2cu;
constexpr u32 kFnQueryMetric = 0x03143a18u;
constexpr u32 kFnInitParamPack = 0x031f9818u;
constexpr u32 kFnSetParamPackEntry = 0x031f9870u;
constexpr u32 kFnDestroyHandle = 0x031f9d70u;
constexpr u32 kFnBindActorHandle = 0x031f9dc0u;
constexpr u32 kFnReadGdtBoolById = 0x0320f994u;
constexpr u32 kFnReadGdtBoolByName = 0x0320fa14u;
constexpr u32 kFnWriteGdtS32ById = 0x03210a70u;
constexpr u32 kFnReadActorMetric = 0x032e429cu;
constexpr u32 kFnOnActorStringChanged = 0x032e42e8u;
constexpr u32 kFnReadSlotEntryA = 0x0330dcf0u;
constexpr u32 kFnWriteSlotEntry = 0x0330e0c0u;
constexpr u32 kFnReadGroupAEntry = 0x0330e498u;
constexpr u32 kFnWriteGdtDebugParams = 0x0330e7c4u;
constexpr u32 kFnCountGroupAEntries = 0x0330e9c0u;
constexpr u32 kFnRemoveGroupAEntry = 0x0330ec38u;
constexpr u32 kFnReadSlotEntryB = 0x0330eda0u;
constexpr u32 kFnReadGroupBEntry = 0x0330f160u;
constexpr u32 kFnPrepareSlotSync = 0x03312354u;
constexpr u32 kFnFinishSlotSync = 0x0331280cu;
constexpr u32 kFnApplySlotFallback = 0x03312e1cu;
constexpr u32 kFnApplyActorRecord = 0x03313df8u;
constexpr u32 kFnReleaseActor = 0x0378a24cu;
constexpr u32 kFnDetachActor = 0x0378a374u;
constexpr u32 kFnClearActorLink = 0x0378c734u;
constexpr u32 kFnIsActorLinkReady = 0x0378c788u;
constexpr u32 kFnIsActorLinkEmpty = 0x0378c7b0u;
constexpr u32 kFnGetLinkedActor = 0x0378c980u;
constexpr u32 kFnLockActorRef = 0x0378d87cu;
constexpr u32 kFnResolveActorRef = 0x0378d8dcu;
constexpr u32 kFnResetActorRef = 0x0378da14u;
constexpr u32 kFnIsActorRefEmpty = 0x0378da88u;
constexpr u32 kFnSetActorRef = 0x0378dce8u;
constexpr u32 kFnSwapActorRef = 0x0378de50u;
constexpr u32 kFnSpawnActor = 0x037b5e8cu;
constexpr u32 kFnOsBlockMove = 0x04004fd0u;

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kRttiNameAAddr = 0x102ae000u;
constexpr u32 kRttiNameBAddr = 0x102ae010u;
constexpr u32 kSpawnPackTagAddr = 0x102ae020u;
constexpr u32 kDefaultMetricAddr = 0x102ae4f4u;
constexpr u32 kMinMetricAddr = 0x102ae4f8u;
constexpr u32 kMaxMetricAddr = 0x102ae4fcu;
constexpr u32 kGdtCheckKeyAddr = 0x102ae734u;
constexpr u32 kPackPosKeyAddr = 0x102ae7acu;
constexpr u32 kPackStr3KeyAddr = 0x102ae7b0u;
constexpr u32 kPackStr4KeyAddr = 0x102ae7c0u;
constexpr u32 kPackStr2KeyAddr = 0x102ae7d0u;
constexpr u32 kPackFlagKeyAddr = 0x102ae7e0u;

constexpr u32 kCategoryTablePtrAddr = 0x1046ca84u;
constexpr u32 kGdtMgrPtrAddr = 0x1046d5b0u;
constexpr u32 kActorMgrPtrAddr = 0x1047c2b8u;
constexpr u32 kMetricMgrPtrAddr = 0x1047c318u;
constexpr u32 kRttiGuardAAddr = 0x10485cd8u;
constexpr u32 kRttiValueAAddr = 0x10485cdcu;
constexpr u32 kRttiGuardBAddr = 0x1048688cu;
constexpr u32 kRttiValueBAddr = 0x104868f0u;
constexpr u32 kDefaultSafeStringAddr = 0x10549fecu;

constexpr u32 kSlotCount = 5u;
constexpr u32 kMaxStringScanLen = 0x80000u;
constexpr u32 kFlagBitActive = 0x0001u;
constexpr u32 kFlagBitPendingBind = 0x0002u;
constexpr u32 kFlagBitCategory6 = 0x0020u;
constexpr u32 kFlagBitCategory3 = 0x0040u;
constexpr u32 kFlagBitSpawnMode = 0x0100u;

struct GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};
BOTW_CHECK_SIZE(GuestSafeString, 0x08);
BOTW_CHECK_OFFSET(GuestSafeString, cstr, 0x00);
BOTW_CHECK_OFFSET(GuestSafeString, vtbl, 0x04);

struct EntryRecord {
    std::array<botw::be<u32>, 6> strings;
    botw::be<f32> metric;
    botw::be<s32> valueA;
    botw::be<s32> valueB;
    botw::be<u32> flags;
    botw::be<u32> extraId;
    u8 state;
    BOTW_PAD(0x2d, 3);
};
BOTW_CHECK_SIZE(EntryRecord, 0x30);
BOTW_CHECK_OFFSET(EntryRecord, strings, 0x00);
BOTW_CHECK_OFFSET(EntryRecord, metric, 0x18);
BOTW_CHECK_OFFSET(EntryRecord, valueA, 0x1c);
BOTW_CHECK_OFFSET(EntryRecord, valueB, 0x20);
BOTW_CHECK_OFFSET(EntryRecord, flags, 0x24);
BOTW_CHECK_OFFSET(EntryRecord, extraId, 0x28);
BOTW_CHECK_OFFSET(EntryRecord, state, 0x2c);

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* addOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* addOffset(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8* addSignedOffset(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u16 readU16(const u8* ptr) {
    botw::be<u16> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u16>(val);
}

inline u32 readU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline u8* readPtr(const u8* ptr) {
    botw::gptr<u8> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u8*>(val);
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU16(u8* ptr, u16 val) {
    const botw::be<u16> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeU32(u8* ptr, u32 val) {
    const botw::be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeS32(u8* ptr, s32 val) { writeU32(ptr, static_cast<u32>(val)); }

inline void writeF32(u8* ptr, f32 val) {
    const botw::be<f32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline void writeGuestU32(u32 addr, u32 val) { *botw::guest_to_host<botw::be<u32>>(addr) = val; }

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 target, Args&&... args) {
    return static_cast<s32>(callU32(target, std::forward<Args>(args)...));
}

template <typename... Args> inline f32 callF32(u32 target, Args&&... args) {
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
}

template <typename Ret, typename... Args>
inline Ret vcallAt(u8* obj, u32 vtblOff, u32 slotOff, Args&&... args) {
    u8* const vtbl = readPtr(addOffset(obj, vtblOff));
    const u32 fnAddr = readU32(addOffset(vtbl, slotOff));
    return botw::abi::call<Ret>(fnAddr, obj, std::forward<Args>(args)...);
}

inline void assureTerminated(u8* strObj) { vcallAt<void>(strObj, 0x04u, 0x1cu); }

inline void ensureRttiA() {
    if (readGuestU32(kRttiGuardAAddr) == 0u) {
        writeGuestU32(kRttiGuardAAddr, 1u);
        writeGuestU32(kRttiValueAAddr, kRttiNameAAddr);
    }
}

inline void ensureRttiB() {
    if (readGuestU32(kRttiGuardBAddr) == 0u) {
        writeGuestU32(kRttiGuardBAddr, 1u);
        writeGuestU32(kRttiValueBAddr, kRttiNameBAddr);
    }
}

inline void initEntryRecord(EntryRecord* rec) {
    u8* const emptyStr = guestPtr(kDefaultSafeStringAddr);
    u8* const vtbl = readPtr(addOffset(emptyStr, 0x04u));
    const u32 fnAddr = readU32(addOffset(vtbl, 0x1cu));
    for (u32 i = 0u; i < rec->strings.size(); ++i) {
        callVoid(fnAddr, emptyStr);
        rec->strings[i] = readU32(emptyStr);
    }
    rec->metric = readGuestF32(kDefaultMetricAddr);
    rec->valueA = -1;
    rec->valueB = -1;
    rec->flags = 0u;
    rec->extraId = 0xffffffffu;
    rec->state = 0u;
}

inline bool isEntryRecordValid(const EntryRecord& rec) {
    const u8 nul = readGuestU8(kNullCharAddr);
    for (u32 i = 0u; i < 5u; ++i) {
        const u8* const ch = guestPtr(static_cast<u32>(rec.strings[i]));
        if (*ch == nul) {
            return false;
        }
    }
    const f32 metric = static_cast<f32>(rec.metric);
    const f32 minMetric = readGuestF32(kMinMetricAddr);
    const f32 maxMetric = readGuestF32(kMaxMetricAddr);
    if (minMetric > metric || metric > maxMetric) {
        return false;
    }
    return static_cast<s32>(rec.valueA) >= 0 && static_cast<s32>(rec.valueB) >= 0;
}

inline s32 boundedStrLen(const u8* str, u8 nul) {
    s32 len = 0;
    const u8* cursor = str;
    while (*cursor != nul) {
        ++len;
        cursor = addOffset(cursor, 1u);
        if (len > static_cast<s32>(kMaxStringScanLen)) {
            return 0;
        }
    }
    return len;
}

inline void writeGdtS32ByHandle(u32 slotIdx, u32 flagId) {
    u8* const gdt = readGuestPtr(kGdtMgrPtrAddr);
    const u32 flags = readU32(addOffset(gdt, 0x730u));
    if (((flags >> 18u) & 1u) != 0u) {
        return;
    }
    u32 resolvedId = flagId;
    if (((flags >> 15u) & 1u) == 1u || flagId == 0xffffffffu) {
        if ((flagId >> 24u) != readU32(addOffset(gdt, 0x740u))) {
            return;
        }
        resolvedId = flagId & 0x00ffffffu;
    }
    if (readU8(addOffset(gdt, 0x716u)) != 0u) {
        return;
    }
    u8* const storeA = readPtr(readPtr(addOffset(gdt, 0x70cu)));
    const u8 flagArgA = readU8(addOffset(gdt, 0x714u));
    if (callU32(kFnWriteGdtS32ById, storeA, slotIdx, resolvedId, flagArgA, 0u) != 0u &&
        readU8(addOffset(gdt, 0x715u)) != 0u) {
        u8* const storeB = readPtr(readPtr(addOffset(gdt, 0x710u)));
        const u8 flagArgB = readU8(addOffset(gdt, 0x714u));
        callVoid(kFnWriteGdtS32ById, storeB, slotIdx, resolvedId, flagArgB, 0u);
    }
}

inline void readGdtBoolByHandle(u32 flagId, u8* outBool) {
    u8* const gdt = readGuestPtr(kGdtMgrPtrAddr);
    const u32 flags = readU32(addOffset(gdt, 0x730u));
    u32 resolvedId = flagId;
    if (((flags >> 15u) & 1u) == 1u || flagId == 0xffffffffu) {
        if ((flagId >> 24u) != readU32(addOffset(gdt, 0x740u))) {
            return;
        }
        resolvedId = flagId & 0x00ffffffu;
    }
    u8* const store = readPtr(readPtr(addOffset(gdt, 0x710u)));
    const u8 flagArg = readU8(addOffset(gdt, 0x714u));
    callVoid(kFnReadGdtBoolById, store, outBool, resolvedId, flagArg);
}

inline bool hasCategoryMatch(u8* self, u32 primaryGetterAddr, bool useGroupA, u32 targetCategory) {
    botw::GuestLocal<EntryRecord> recBuf{};
    EntryRecord* const rec = recBuf.ptr();
    for (u32 i = 0u; i < kSlotCount; ++i) {
        initEntryRecord(rec);
        if (callU32(primaryGetterAddr, self, rec, i) != 0u && isEntryRecordValid(*rec)) {
            u8* const categoryTable = readGuestPtr(kCategoryTablePtrAddr);
            u8* const keyPtr = guestPtr(static_cast<u32>(rec->strings[0]));
            if (callU32(kFnLookupCategory, categoryTable, keyPtr) == targetCategory) {
                return true;
            }
        }
    }

    const u32 secondaryGetterAddr = useGroupA ? kFnReadGroupAEntry : kFnReadGroupBEntry;
    for (u32 i = 0u; i < kSlotCount; ++i) {
        initEntryRecord(rec);
        if (callU32(secondaryGetterAddr, rec, i) != 0u && isEntryRecordValid(*rec)) {
            u8* const categoryTable = readGuestPtr(kCategoryTablePtrAddr);
            u8* const keyPtr = guestPtr(static_cast<u32>(rec->strings[0]));
            if (callU32(kFnLookupCategory, categoryTable, keyPtr) == targetCategory) {
                return true;
            }
        }
    }
    return false;
}

inline void updateFlagBit(u8* self, u16 mask, bool enabled) {
    const u16 flags = readU16(addOffset(self, 0x180u));
    const u16 updated = enabled ? static_cast<u16>(flags | mask)
                                : static_cast<u16>(flags & static_cast<u16>(~mask));
    writeU16(addOffset(self, 0x180u), updated);
}

inline void updateMetricSq(u8* self, u32 fieldOff, u32 nameAddr) {
    botw::GuestLocal<GuestSafeString> nameStr{};
    nameStr->cstr = nameAddr;
    nameStr->vtbl = kSafeStringVtblAddr;
    u8* const metricMgr = readGuestPtr(kMetricMgrPtrAddr);
    if (metricMgr != nullptr && readPtr(addOffset(metricMgr, 0x11cu)) != nullptr) {
        const f32 val = callF32(kFnQueryMetric, nameStr.ptr(), readGuestF32(kMaxMetricAddr));
        writeF32(addOffset(self, fieldOff), val * val);
    }
}

inline void syncActorString(u8* actor, u8* actorLock, u32 dstOff, u32 callbackOff, u32 srcAddr,
                            u32 nameArg) {
    const u8 nul = readGuestU8(kNullCharAddr);
    botw::GuestLocal<GuestSafeString> srcStr{};
    srcStr->cstr = srcAddr;
    srcStr->vtbl = kSafeStringVtblAddr;
    u8* const srcBytes = botw::guest_to_host<u8>(botw::host_to_guest(srcStr.ptr()));

    callVoid(kFnLockMutex, actorLock);
    u8* const dstStr = addOffset(actor, dstOff);
    assureTerminated(dstStr);
    assureTerminated(dstStr);
    u8* const dstCmpStart = readPtr(dstStr);
    assureTerminated(srcBytes);
    u8* const srcCmpStart = readPtr(srcBytes);

    if (dstCmpStart != srcCmpStart) {
        const u8* const cmpDst = readPtr(dstStr);
        const u8* const cmpSrc = readPtr(srcBytes);
        bool equal = false;
        for (u32 i = 0u; i < kMaxStringScanLen + 1u; ++i) {
            const u8 chDst = *addOffset(cmpDst, i);
            const u8 chSrc = *addOffset(cmpSrc, i);
            if (chDst != chSrc) {
                break;
            }
            if (chDst == nul) {
                equal = true;
                break;
            }
        }
        if (!equal) {
            u8* const copyDst = readPtr(dstStr);
            assureTerminated(srcBytes);
            u8* const copySrc = readPtr(srcBytes);
            if (copyDst != copySrc) {
                assureTerminated(srcBytes);
                s32 copyLen = boundedStrLen(readPtr(srcBytes), nul);
                const s32 capacity = readS32(addOffset(dstStr, 0x08u));
                if (copyLen >= capacity) {
                    copyLen = capacity - 1;
                }
                callVoid(kFnOsBlockMove, copyDst, copySrc, static_cast<u32>(copyLen), 0u);
                writeU8(addSignedOffset(copyDst, copyLen), nul);
            }
            callVoid(kFnOnActorStringChanged, actor, srcStr.ptr(), nameArg,
                     addOffset(actor, callbackOff));
        }
    }
    callVoid(kFnUnlockMutex, actorLock);
}

inline void appendPackString(u8* pack, u32 keyAddr, u32 strAddr, u8 nul) {
    botw::GuestLocal<GuestSafeString> keyStr{};
    botw::GuestLocal<GuestSafeString> valStr{};
    keyStr->cstr = keyAddr;
    keyStr->vtbl = kSafeStringVtblAddr;
    valStr->cstr = strAddr;
    valStr->vtbl = kSafeStringVtblAddr;

    u8* const valBytes = botw::guest_to_host<u8>(botw::host_to_guest(valStr.ptr()));
    assureTerminated(valBytes);
    u8* const valuePtr = readPtr(valBytes);
    assureTerminated(valBytes);
    const s32 len = boundedStrLen(readPtr(valBytes), nul);
    callVoid(kFnSetParamPackEntry, pack, valuePtr, keyStr.ptr(), static_cast<u32>(len + 1), 5u);
}

inline u8* acquireActorFromRef(u8* refObj, u8* outHandle, u32* outBound) {
    u8* const lockObj = callPtr(kFnLockActorRef, readPtr(refObj));
    u8* actor = callPtr(kFnResolveActorRef, readPtr(refObj), readU32(addOffset(refObj, 0x04u)),
                        readU8(addOffset(refObj, 0x08u)));
    if (actor != nullptr) {
        ensureRttiA();
        if (vcallAt<u32>(actor, 0xe8u, 0x0cu, guestPtr(kRttiValueAAddr)) == 0u) {
            actor = nullptr;
        }
        *outBound = callU32(kFnBindActorHandle, outHandle, actor);
    }
    if (lockObj != nullptr) {
        callVoid(kFnUnlockMutex, lockObj);
    }
    return actor;
}
#endif

} // namespace detail_033199cc

void removeSlotEntry_0330f48c(u8* self, u32 slotIdx, u32 notifyAction, u32 archiveEntry,
                              u32 extraId) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033199cc;
    if ((readU16(addOffset(self, 0x180u)) & kFlagBitActive) == 0u || slotIdx >= kSlotCount) {
        return;
    }

    u8* const lockObj = addOffset(self, 0x184u);
    callVoid(kFnLockMutex, lockObj);

    bool overflow = false;
    botw::GuestLocal<EntryRecord> recBuf{};
    EntryRecord* const rec = recBuf.ptr();

    if (archiveEntry != 0u) {
        s32 dstIdx = callS32(kFnCountGroupAEntries, self);
        if (dstIdx >= static_cast<s32>(kSlotCount)) {
            callVoid(kFnRemoveGroupAEntry, self, 0u);
            overflow = true;
            dstIdx = static_cast<s32>(kSlotCount - 1u);
        }
        initEntryRecord(rec);
        callVoid(kFnReadSlotEntryB, self, rec, slotIdx);
        rec->extraId = extraId;
        callVoid(kFnWriteGdtDebugParams, self, rec, static_cast<u32>(dstIdx));
    }

    for (u32 i = slotIdx; i < kSlotCount; ++i) {
        initEntryRecord(rec);
        if (i + 1u < kSlotCount) {
            callVoid(kFnReadSlotEntryA, self, rec, i + 1u);
        }
        callVoid(kFnWriteSlotEntry, self, rec, i);
    }

    s32 activeSlot = readS32(addOffset(self, 0x88u));
    if (activeSlot > static_cast<s32>(slotIdx)) {
        activeSlot -= 1;
        writeS32(addOffset(self, 0x88u), activeSlot);
    } else if (activeSlot == static_cast<s32>(slotIdx)) {
        writeS32(addOffset(self, 0x88u), -1);
        callVoid(kFnClearActorLink, addOffset(self, 0x58u));

        botw::GuestLocal<std::array<u8, 12>> handleBuf{};
        u8* const handle = handleBuf.ptr()->data();
        writeU8(addOffset(handle, 0x08u), 0u);
        writeU32(addOffset(handle, 0x04u), 0u);
        writeU8(handle, 0u);

        u32 bound = 0u;
        u8* const refObj = addOffset(self, 0x10u);
        if (readS32(addOffset(self, 0x14u)) == -1) {
            callVoid(kFnBindActorHandle, handle, nullptr);
        } else {
            acquireActorFromRef(refObj, handle, &bound);
            if (bound != 0u) {
                if (archiveEntry != 0u) {
                    u8* const vec = callPtr(kFnReadActorVec4, handle);
                    for (u32 i = 0u; i < 4u; ++i) {
                        writeU32(addOffset(self, 0x74u + i * 4u), readU32(addOffset(vec, i * 4u)));
                    }
                } else if (notifyAction != 0u) {
                    callVoid(kFnRequestActorAction, handle, 0u);
                }
            }
        }
        callVoid(kFnResetActorRef, refObj);
        callVoid(kFnDestroyHandle, handle, 2u);
        activeSlot = readS32(addOffset(self, 0x88u));
    }

    writeGdtS32ByHandle(static_cast<u32>(activeSlot), readU32(addOffset(self, 0x130u)));

    const bool useGroupA = (archiveEntry != 0u) || overflow;
    const bool hasCat6 = hasCategoryMatch(self, kFnReadSlotEntryA, useGroupA, 6u);
    updateFlagBit(self, kFlagBitCategory6, hasCat6);

    const bool hasCat3 = hasCategoryMatch(self, kFnReadSlotEntryA, useGroupA, 3u);
    updateFlagBit(self, kFlagBitCategory3, hasCat3);

    callVoid(kFnUnlockMutex, lockObj);
#else
    (void)self;
    (void)slotIdx;
    (void)notifyAction;
    (void)archiveEntry;
    (void)extraId;
#endif
}

void syncSlotEntry_033133f4(u8* self, u32 syncParam, u32 fallbackParam) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033199cc;
    if (callU32(kFnIsActorRefEmpty, addOffset(self, 0x10u)) != 0u) {
        return;
    }

    callVoid(kFnPrepareSlotSync, self);

    const bool hasCat6 = hasCategoryMatch(self, kFnReadSlotEntryB, false, 6u);
    updateFlagBit(self, kFlagBitCategory6, hasCat6);

    const bool hasCat3 = hasCategoryMatch(self, kFnReadSlotEntryB, false, 3u);
    updateFlagBit(self, kFlagBitCategory3, hasCat3);

    callVoid(kFnFinishSlotSync, self, syncParam);

    botw::GuestLocal<u8> flagBuf{};
    *flagBuf.ptr() = 0u;
    readGdtBoolByHandle(readU32(addOffset(self, 0x138u)), flagBuf.ptr());
    if (*flagBuf.ptr() == 0u) {
        callVoid(kFnApplySlotFallback, self, syncParam, fallbackParam);
    }
#else
    (void)self;
    (void)syncParam;
    (void)fallbackParam;
#endif
}

u32 processPendingSlots_03314430(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033199cc;
    botw::GuestLocal<EntryRecord> recBuf{};
    EntryRecord* const rec = recBuf.ptr();

    u8* const primaryLink = addOffset(self, 0x58u);
    if ((readU32(primaryLink) != 0u || readU8(addOffset(self, 0x5cu)) != 0u) &&
        callU32(kFnIsActorLinkEmpty, primaryLink) == 0u) {
        if (callU32(kFnIsActorLinkReady, primaryLink) == 0u) {
            return 1u;
        }

        initEntryRecord(rec);
        const u32 activeSlot = readU32(addOffset(self, 0x88u));
        if (callU32(kFnReadSlotEntryB, self, rec, activeSlot) == 0u || !isEntryRecordValid(*rec)) {
            u8* const lockObj = addOffset(self, 0x184u);
            callVoid(kFnLockMutex, lockObj);
            writeS32(addOffset(self, 0x88u), -1);
            callVoid(kFnClearActorLink, primaryLink);
            callVoid(kFnUnlockMutex, lockObj);
        } else {
            u8* const actor = callPtr(kFnGetLinkedActor, primaryLink);
            ensureRttiB();
            u8* matched = nullptr;
            if (actor != nullptr &&
                vcallAt<u32>(actor, 0xe8u, 0x0cu, guestPtr(kRttiValueBAddr)) != 0u) {
                matched = actor;
            }

            if (matched == nullptr) {
                u8* const lockObj = addOffset(self, 0x184u);
                callVoid(kFnLockMutex, lockObj);
                writeS32(addOffset(self, 0x88u), -1);
                callVoid(kFnDetachActor, actor, 0u);
                callVoid(kFnUnlockMutex, lockObj);
            } else {
                callVoid(kFnSetActorRef, addOffset(self, 0x10u), matched, 0u);
                u8* const actorData = vcallAt<u8*>(matched, 0xe8u, 0x41cu);
                callVoid(kFnApplyActorRecord, self, matched, actorData, rec, 1u);

                botw::GuestLocal<u8> flagKey{};
                botw::GuestLocal<u8> flagHandle{};
                botw::GuestLocal<GuestSafeString> keyStr{};
                *flagKey.ptr() = 0u;
                *flagHandle.ptr() = 0u;
                keyStr->cstr = kGdtCheckKeyAddr;
                keyStr->vtbl = kSafeStringVtblAddr;

                u8* const gdt = readGuestPtr(kGdtMgrPtrAddr);
                u8* const store = readPtr(readPtr(addOffset(gdt, 0x710u)));
                const u8 flagArg = readU8(addOffset(gdt, 0x714u));
                callVoid(kFnReadGdtBoolByName, store, flagKey.ptr(), keyStr.ptr(), flagArg, 1u);
                readGdtBoolByHandle(readU32(addOffset(self, 0x138u)), flagHandle.ptr());

                if (*flagKey.ptr() == 0u || *flagHandle.ptr() == 0u) {
                    callVoid(kFnReleaseActor, matched, 0u);
                }

                updateMetricSq(self, 0x90u, static_cast<u32>(rec->strings[0]));
                if (*flagHandle.ptr() != 0u) {
                    callVoid(kFnSetActorRef, addOffset(self, 0x1cu), matched, 0u);
                }
            }
        }
    }

    u8* const secondaryLink = addOffset(self, 0x60u);
    if ((readU32(secondaryLink) == 0u && readU8(addOffset(self, 0x64u)) == 0u) ||
        callU32(kFnIsActorLinkEmpty, secondaryLink) != 0u) {
        return 0u;
    }

    if (callU32(kFnIsActorLinkReady, secondaryLink) == 0u) {
        return 1u;
    }

    initEntryRecord(rec);
    if (callU32(kFnReadSlotEntryB, self, rec, kSlotCount) == 0u ||
        *guestPtr(static_cast<u32>(rec->strings[0])) == readGuestU8(kNullCharAddr)) {
        callVoid(kFnClearActorLink, secondaryLink);
        return 0u;
    }

    u8* const actor = callPtr(kFnGetLinkedActor, secondaryLink);
    ensureRttiA();
    u8* matchedA = nullptr;
    if (actor != nullptr && vcallAt<u32>(actor, 0xe8u, 0x0cu, guestPtr(kRttiValueAAddr)) != 0u) {
        matchedA = actor;
    }
    if (matchedA == nullptr) {
        callVoid(kFnDetachActor, actor, 0u);
        return 0u;
    }

    callVoid(kFnSetActorRef, addOffset(self, 0x1cu), matchedA, 0u);
    ensureRttiB();
    u8* const matchedB = (vcallAt<u32>(matchedA, 0xe8u, 0x0cu, guestPtr(kRttiValueBAddr)) != 0u)
                             ? matchedA
                             : nullptr;
    u8* const actorData = vcallAt<u8*>(matchedA, 0xe8u, 0x41cu);
    callVoid(kFnApplyActorRecord, self, matchedB, actorData, rec, 0u);

    botw::GuestLocal<u8> flagKey{};
    botw::GuestLocal<GuestSafeString> keyStr{};
    *flagKey.ptr() = 0u;
    keyStr->cstr = kGdtCheckKeyAddr;
    keyStr->vtbl = kSafeStringVtblAddr;

    u8* const gdt = readGuestPtr(kGdtMgrPtrAddr);
    u8* const store = readPtr(readPtr(addOffset(gdt, 0x710u)));
    const u8 flagArg = readU8(addOffset(gdt, 0x714u));
    callVoid(kFnReadGdtBoolByName, store, flagKey.ptr(), keyStr.ptr(), flagArg, 1u);
    if (*flagKey.ptr() == 0u) {
        callVoid(kFnReleaseActor, matchedA, 0u);
    }

    updateMetricSq(self, 0x94u, static_cast<u32>(rec->strings[0]));
    return 0u;
#else
    (void)self;
    return 0u;
#endif
}

void bindSlotActor_033101f8(u8* self, u8* actor) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033199cc;
    if (actor == nullptr) {
        removeSlotEntry_0330f48c(self, readU32(addOffset(self, 0x8cu)), 1u, 0u, 0xffffffffu);
        updateFlagBit(self, kFlagBitPendingBind, false);
        return;
    }

    botw::GuestLocal<EntryRecord> recBuf{};
    EntryRecord* const rec = recBuf.ptr();
    initEntryRecord(rec);

    if (callU32(kFnReadSlotEntryA, self, rec, readU32(addOffset(self, 0x8cu))) == 0u ||
        !isEntryRecordValid(*rec)) {
        updateFlagBit(self, kFlagBitPendingBind, false);
        return;
    }

    u8* const actorLock = addOffset(actor, 0x578u);
    callVoid(kFnLockMutex, actorLock);
    callVoid(kFnUnlockMutex, actorLock);

    u8* const actorNameStr = addOffset(actor, 0x5d4u);
    assureTerminated(actorNameStr);
    rec->strings[4] = readU32(actorNameStr);
    rec->metric = callF32(kFnReadActorMetric, actor);
    rec->valueA = readS32(addOffset(actor, 0x7b8u));
    rec->valueB = readS32(addOffset(actor, 0x7bcu));
    callVoid(kFnWriteSlotEntry, self, rec, readU32(addOffset(self, 0x8cu)));

    if ((readU16(addOffset(self, 0x180u)) & kFlagBitPendingBind) == 0u) {
        callVoid(kFnDetachActor, actor, 0u);
        updateFlagBit(self, kFlagBitPendingBind, false);
        return;
    }

    u8* const refObj = addOffset(self, 0x10u);
    u8* prevActor = callPtr(kFnSwapActorRef, refObj, 0u, 0u);
    ensureRttiB();
    if (prevActor != nullptr &&
        vcallAt<u32>(prevActor, 0xe8u, 0x0cu, guestPtr(kRttiValueBAddr)) != 0u) {
        callVoid(kFnDetachActor, prevActor, 0u);
    }

    callVoid(kFnSetActorRef, refObj, actor, 0u);
    updateMetricSq(self, 0x90u, static_cast<u32>(rec->strings[0]));

    const u32 slotIdx = readU32(addOffset(self, 0x8cu));
    writeU32(addOffset(self, 0x88u), slotIdx);
    if ((readU16(addOffset(self, 0x180u)) & kFlagBitActive) != 0u) {
        writeGdtS32ByHandle(slotIdx, readU32(addOffset(self, 0x130u)));
    }

    syncActorString(actor, actorLock, 0x66cu, 0x5c4u, static_cast<u32>(rec->strings[2]),
                    readU32(addOffset(self, 0x84u)));
    syncActorString(actor, actorLock, 0x6b8u, 0x5ccu, static_cast<u32>(rec->strings[3]),
                    readU32(addOffset(self, 0x84u)));
    updateFlagBit(self, kFlagBitPendingBind, false);
#else
    (void)self;
    (void)actor;
#endif
}

void spawnSlotActor_03315a40(u8* self, u8* spawnDesc, u32 slotIdx, u8* spawnPos, u8* refActor,
                             u32 enableModeFlag) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_033199cc;
    u8* const lockObj = addOffset(self, 0x184u);
    callVoid(kFnLockMutex, lockObj);

    botw::GuestLocal<std::array<u8, 12>> handleBuf{};
    u8* const handle = handleBuf.ptr()->data();
    writeU8(addOffset(handle, 0x08u), 0u);
    writeU32(addOffset(handle, 0x04u), 0u);
    writeU8(handle, 0u);

    u32 bound = 0u;
    u8* const refObj = addOffset(self, 0x10u);
    if (readS32(addOffset(self, 0x14u)) == -1) {
        callVoid(kFnBindActorHandle, handle, nullptr);
    } else {
        acquireActorFromRef(refObj, handle, &bound);
        if (bound != 0u) {
            callVoid(kFnDispatchActorParam, handle, 0u);
            callVoid(kFnResetActorRef, refObj);
        }
    }

    botw::GuestLocal<EntryRecord> recBuf{};
    EntryRecord* const rec = recBuf.ptr();
    initEntryRecord(rec);

    if (callU32(kFnReadSlotEntryB, self, rec, slotIdx) != 0u && isEntryRecordValid(*rec)) {
        const u8 nul = readGuestU8(kNullCharAddr);
        botw::GuestLocal<std::array<u8, 0xcc>> packBuf{};
        u8* const packOuter = packBuf.ptr()->data();
        u8* const pack = addOffset(packOuter, 0x04u);
        writeU32(packOuter, 0u);
        writeU32(addOffset(packOuter, 0xc8u), kSpawnPackTagAddr);
        callVoid(kFnInitParamPack, pack);

        botw::GuestLocal<GuestSafeString> keyStr{};
        keyStr->cstr = kPackPosKeyAddr;
        keyStr->vtbl = kSafeStringVtblAddr;
        callVoid(kFnSetParamPackEntry, pack, spawnPos, keyStr.ptr(), 12u, 4u);

        appendPackString(pack, kPackStr4KeyAddr, static_cast<u32>(rec->strings[4]), nul);
        appendPackString(pack, kPackStr2KeyAddr, static_cast<u32>(rec->strings[2]), nul);
        appendPackString(pack, kPackStr3KeyAddr, static_cast<u32>(rec->strings[3]), nul);

        botw::GuestLocal<u8> flagByte{};
        *flagByte.ptr() = 1u;
        keyStr->cstr = kPackFlagKeyAddr;
        keyStr->vtbl = kSafeStringVtblAddr;
        callVoid(kFnSetParamPackEntry, pack, flagByte.ptr(), keyStr.ptr(), 1u, 3u);

        callVoid(kFnSpawnActor, readGuestPtr(kActorMgrPtrAddr),
                 guestPtr(static_cast<u32>(rec->strings[0])), spawnDesc, addOffset(self, 0x58u),
                 packOuter, 0u, 1u);

        updateFlagBit(self, kFlagBitSpawnMode, enableModeFlag != 0u);
        if (refActor != nullptr) {
            callVoid(kFnSetActorRef, addOffset(self, 0x68u), refActor, 0u);
        } else {
            callVoid(kFnResetActorRef, addOffset(self, 0x68u));
        }

        writeU32(addOffset(self, 0x88u), slotIdx);
        if ((readU16(addOffset(self, 0x180u)) & kFlagBitActive) != 0u) {
            writeGdtS32ByHandle(slotIdx, readU32(addOffset(self, 0x130u)));
        }
    }

    callVoid(kFnDestroyHandle, handle, 2u);
    callVoid(kFnUnlockMutex, lockObj);
#else
    (void)self;
    (void)spawnDesc;
    (void)slotIdx;
    (void)spawnPos;
    (void)refActor;
    (void)enableModeFlag;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x0330f48c, &ksys::removeSlotEntry_0330f48c);
BOTW_EXPORT(0x033133f4, &ksys::syncSlotEntry_033133f4);
BOTW_EXPORT(0x03314430, &ksys::processPendingSlots_03314430);
BOTW_EXPORT(0x033101f8, &ksys::bindSlotActor_033101f8);
BOTW_EXPORT(0x03315a40, &ksys::spawnSlotActor_03315a40);
