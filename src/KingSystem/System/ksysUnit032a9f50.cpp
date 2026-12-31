#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cstdint>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace detail_032a9f50 {

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kEmptyCStrAddr = 0x10263a00u;

constexpr u32 kRttiPhysUserTagNameAddr = 0x102a3524u;
constexpr u32 kBodyInitVal0Addr = 0x102a35f8u;
constexpr u32 kBodyInitVal1Addr = 0x102a35fcu;
constexpr u32 kStrAltGroupAddr = 0x102a3614u;
constexpr u32 kStrEmptyGroupAddr = 0x102a3618u;
constexpr u32 kStrMainGroupAddr = 0x102a3620u;
constexpr u32 kConstAlignScaleAddr = 0x102a3680u;

constexpr u32 kGlobalHeapMgrAddr = 0x1046c8b0u;
constexpr u32 kGlobalSysMgrAddr = 0x1046c920u;
constexpr u32 kGlobalTrackedBodyAddr = 0x1046d224u;
constexpr u32 kGlobalChmMgrAddr = 0x1047be88u;
constexpr u32 kRttiGuardAddr = 0x10485e9cu;
constexpr u32 kRttiTypeInfoAddr = 0x10486518u;

constexpr u32 kFnPtrArraySetBuffer = 0x0308ea24u;
constexpr u32 kFnGetCurrentHeap = 0x030aa1acu;
constexpr u32 kFnPhysicsUserTagGetActor = 0x0312aa50u;
constexpr u32 kFnNotifyChmObjUpdated = 0x03199684u;
constexpr u32 kFnCheckTrackedChmObj = 0x031a3fbcu;
constexpr u32 kFnInitChemicalBase = 0x032a3240u;
constexpr u32 kFnAddChemicalBodyEntry = 0x032a364cu;
constexpr u32 kFnRefreshChemicalTransform = 0x032a3b04u;
constexpr u32 kFnInitChemicalModelAndAnim = 0x032a4790u;
constexpr u32 kFnReadHolderBody = 0x0344c5c4u;
constexpr u32 kFnIsBodyInWorld = 0x03485c18u;
constexpr u32 kFnAddBodyToWorld = 0x03485e4cu;
constexpr u32 kFnRemoveBodyFromWorld = 0x03485f68u;
constexpr u32 kFnTestBodyPendingFlag = 0x03486c10u;
constexpr u32 kFnSetBodyTransform = 0x03486cd4u;
constexpr u32 kFnSetBodyScaleRatio = 0x03486f4cu;
constexpr u32 kFnGetBodyTransform = 0x03488a84u;
constexpr u32 kFnAlignBodyToTransform = 0x03489a80u;
constexpr u32 kFnAttachLinkedBody = 0x0348d500u;
constexpr u32 kFnDetachLinkedBody = 0x0348d58cu;
constexpr u32 kFnGetLinkedBody = 0x0348d658u;
constexpr u32 kFnClearBodyMotionFlag = 0x0348ec20u;
constexpr u32 kFnFindBodyInGroup = 0x034a9a10u;
constexpr u32 kFnFindBodyGroupIdx = 0x034bca80u;
constexpr u32 kFnFindBodyGroupByName = 0x034bcbbcu;
constexpr u32 kFnGetActorBodyHolder = 0x037966a8u;
constexpr u32 kFnNotifySystemMgr = 0x0434c488u;

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* addGuestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline void writeGuestU32(u32 addr, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(addr) = value;
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline void writePtr(u8* ptr, const u8* value) { writeU32(ptr, botw::host_to_guest(value)); }

template <typename... Args> inline void callVoid(u32 addr, Args&&... args) {
    botw::abi::call<void>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 addr, Args&&... args) {
    return botw::abi::call<s32>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 addr, Args&&... args) {
    return botw::abi::call<u8*>(addr, std::forward<Args>(args)...);
}

inline void callSafeStrAssureTerm(u8* safeStr) {
    const u32 vtbl = readU32(addGuestOffset(safeStr, 4u));
    callVoid(readGuestU32(vtbl + 0x1cu), safeStr);
}

inline bool compareGroupNameLiteral(u8* resChemical, s32 entryIdx, u32 litAddr) {
    botw::GuestLocal<std::array<u8, 8>> tmpStr;
    u8* const tmp = tmpStr.ptr()->data();
    writeU32(tmp, litAddr);
    writeU32(addGuestOffset(tmp, 4u), kSafeStringVtblAddr);

    const u32 vtbl = readU32(resChemical);
    u8* const lhsStr = callPtr(readGuestU32(vtbl + 0x2cu), resChemical, entryIdx);
    callSafeStrAssureTerm(lhsStr);
    callSafeStrAssureTerm(lhsStr);
    const u32 ptrA = readU32(lhsStr);
    callSafeStrAssureTerm(tmp);
    const u32 ptrB = readU32(tmp);
    if (ptrA == ptrB) {
        return true;
    }

    const u8 term = readGuestU8(kEmptyCStrAddr);
    u8* const curA = readPtr(lhsStr);
    u8* const curB = readPtr(tmp);
    for (u32 i = 0u; i < 0x80001u; ++i) {
        const u8 a = readU8(addGuestOffset(curA, i));
        const u8 b = readU8(addGuestOffset(curB, i));
        if (a != b) {
            return false;
        }
        if (a == term) {
            return true;
        }
    }
    return false;
}

inline void notifyTrackedBody(u8* self) {
    u8* const tracker = readPtr(addGuestOffset(self, 0x74u));
    if (tracker != nullptr &&
        callS32(kFnCheckTrackedChmObj, tracker, addGuestOffset(self, 0x28u)) != 0) {
        u8* const tracked = readGuestPtr(kGlobalTrackedBodyAddr);
        if ((readU8(addGuestOffset(tracked, 0x64u)) & 1u) != 0u) {
            u8* const sysMgr = readGuestPtr(kGlobalSysMgrAddr);
            callVoid(kFnNotifySystemMgr, readPtr(addGuestOffset(sysMgr, 0x60u)));
            u8* const trackedAfter = readGuestPtr(kGlobalTrackedBodyAddr);
            if (self != trackedAfter) {
                writeU8(addGuestOffset(trackedAfter, 0x65u), 100u);
            }
        }
    }
}

} // namespace detail_032a9f50
#endif

namespace ksys {

void initChemicalRigidBodies_032a49ec(u8* self, s32 entryIdx, u8* resChemical, u8* physics,
                                      u8* actor, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_032a9f50;

    u8* const chmMgr = readGuestPtr(kGlobalChmMgrAddr);
    u32 mgrEntry = 0u;
    if (readU32(addGuestOffset(chmMgr, 0x45cu)) > 8u) {
        u8* const arr = readPtr(addGuestOffset(chmMgr, 0x464u));
        mgrEntry = readU32(addGuestOffset(arr, 0x20u));
    }
    writeU32(addGuestOffset(self, 0x14u), mgrEntry);
    callVoid(kFnInitChemicalBase, self, entryIdx, resChemical, actor, heap);

    // Local FixedObjArray<BodyEntry, 255>: 0x14 header + 255*0x30 storage + 255*4 ptr buffer.
    botw::GuestLocal<std::array<u8, 0x33e0>> objArrayBuf;
    u8* const objArray = objArrayBuf.ptr()->data();
    u8* const poolBase = addGuestOffset(objArray, 0x14u);
    u8* const ptrBuf = addGuestOffset(poolBase, 0x2fd0u);
    const u32 poolBaseAddr = botw::host_to_guest(poolBase);

    writeU32(objArray, 0u);
    writeU32(addGuestOffset(objArray, 0x04u), 0u);
    writeU32(addGuestOffset(objArray, 0x08u), 0u);
    writeU32(addGuestOffset(objArray, 0x0cu), poolBaseAddr);
    for (u32 i = 0u; i < 254u; ++i) {
        writeU32(addGuestOffset(poolBase, i * 0x30u), poolBaseAddr + (i + 1u) * 0x30u);
    }
    writeU32(addGuestOffset(poolBase, 254u * 0x30u), 0u);
    writeU32(addGuestOffset(objArray, 0x10u), poolBaseAddr);
    callVoid(kFnPtrArraySetBuffer, objArray, 255, ptrBuf);

    s32 endIdx = readS32(addGuestOffset(physics, 0x24u)) - 1;
    const s32 useBodyName =
        callS32(readGuestU32(readU32(resChemical) + 0x34u), resChemical, entryIdx);
    const s32 useGroupName =
        callS32(readGuestU32(readU32(resChemical) + 0x24u), resChemical, entryIdx);
    const s32 isSingleTarget =
        callS32(readGuestU32(readU32(resChemical) + 0x1cu), resChemical, entryIdx);

    if (isSingleTarget != 0) {
        botw::GuestLocal<std::array<u8, 8>> keyStrBuf;
        u8* const keyStr = keyStrBuf.ptr()->data();
        writeU32(keyStr, kStrMainGroupAddr);
        writeU32(addGuestOffset(keyStr, 4u), kSafeStringVtblAddr);

        u8* group = callPtr(kFnFindBodyGroupByName, physics, keyStr);
        if (group != nullptr) {
            u32 curCount = readU32(addGuestOffset(group, 0x0cu));
            s32 rem = static_cast<s32>(curCount);
            if (rem > 0) {
                u32 idx = 0u;
                while (true) {
                    u8* body = nullptr;
                    if (idx < curCount) {
                        u8* const bodyPtrs = readPtr(addGuestOffset(group, 0x14u));
                        body = readPtr(addGuestOffset(bodyPtrs, idx * 4u));
                    }
                    callVoid(kFnAddChemicalBodyEntry, objArray, body, group, physics, actor, heap,
                             0u);
                    --rem;
                    ++idx;
                    if (rem == 0) {
                        break;
                    }
                    curCount = readU32(addGuestOffset(group, 0x0cu));
                }
            }
        } else {
            writeU32(keyStr, kStrAltGroupAddr);
            writeU32(addGuestOffset(keyStr, 4u), kSafeStringVtblAddr);
            u8* const altGroup = callPtr(kFnFindBodyGroupByName, physics, keyStr);
            if (altGroup != nullptr) {
                u32 curCount = readU32(addGuestOffset(altGroup, 0x0cu));
                s32 rem = static_cast<s32>(curCount);
                if (rem > 0) {
                    u32 idx = 0u;
                    while (true) {
                        u8* body = nullptr;
                        if (idx < curCount) {
                            u8* const bodyPtrs = readPtr(addGuestOffset(altGroup, 0x14u));
                            body = readPtr(addGuestOffset(bodyPtrs, idx * 4u));
                        }
                        callVoid(kFnAddChemicalBodyEntry, objArray, body, altGroup, physics, actor,
                                 heap, 1u);
                        --rem;
                        ++idx;
                        if (rem == 0) {
                            break;
                        }
                        curCount = readU32(addGuestOffset(altGroup, 0x0cu));
                    }
                }
            }
        }
    } else {
        s32 addedCount = 0;
        s32 startIdx = 0;
        bool runGroupLoop = true;
        if (useGroupName != 0) {
            u8* const groupNameStr =
                callPtr(readGuestU32(readU32(resChemical) + 0x2cu), resChemical, entryIdx);
            const s32 foundIdx = callS32(kFnFindBodyGroupIdx, physics, groupNameStr);
            startIdx = foundIdx;
            endIdx = foundIdx;
            runGroupLoop = foundIdx >= 0;
        }

        if (runGroupLoop) {
            if (useBodyName != 0) {
                for (s32 gi = startIdx; gi <= endIdx; ++gi) {
                    u8* group = nullptr;
                    if (static_cast<u32>(gi) < readU32(addGuestOffset(physics, 0x24u))) {
                        u8* const groupPtrs = readPtr(addGuestOffset(physics, 0x2cu));
                        group = readPtr(addGuestOffset(groupPtrs, static_cast<u32>(gi) * 4u));
                    }
                    u8* const bodyNameStr =
                        callPtr(readGuestU32(readU32(resChemical) + 0x3cu), resChemical, entryIdx);
                    u8* const body = callPtr(kFnFindBodyInGroup, group, bodyNameStr);
                    if (body != nullptr) {
                        callVoid(kFnAddChemicalBodyEntry, objArray, body, group, physics, actor,
                                 heap, 0u);
                        ++addedCount;
                    }
                }
            } else {
                for (s32 gi = startIdx; gi <= endIdx; ++gi) {
                    u8* group = nullptr;
                    if (static_cast<u32>(gi) < readU32(addGuestOffset(physics, 0x24u))) {
                        u8* const groupPtrs = readPtr(addGuestOffset(physics, 0x2cu));
                        group = readPtr(addGuestOffset(groupPtrs, static_cast<u32>(gi) * 4u));
                    }
                    s32 numBodies = readS32(addGuestOffset(group, 0x0cu));
                    for (s32 bi = 0; bi < numBodies; ++bi) {
                        u8* body = nullptr;
                        if (static_cast<u32>(bi) < static_cast<u32>(numBodies)) {
                            u8* const bodyPtrs = readPtr(addGuestOffset(group, 0x14u));
                            body = readPtr(addGuestOffset(bodyPtrs, static_cast<u32>(bi) * 4u));
                        }
                        callVoid(kFnAddChemicalBodyEntry, objArray, body, group, physics, actor,
                                 heap, 0u);
                        numBodies = readS32(addGuestOffset(group, 0x0cu));
                        ++addedCount;
                    }
                }
            }
        }

        bool needFallback = false;
        if (!compareGroupNameLiteral(resChemical, entryIdx, kStrMainGroupAddr)) {
            botw::GuestLocal<std::array<u8, 8>> keyStrBuf;
            u8* const keyStr = keyStrBuf.ptr()->data();
            writeU32(keyStr, kStrMainGroupAddr);
            writeU32(addGuestOffset(keyStr, 4u), kSafeStringVtblAddr);
            if (callPtr(kFnFindBodyGroupByName, physics, keyStr) != nullptr && addedCount == 0) {
                needFallback = true;
            }
        }

        if (needFallback) {
            botw::GuestLocal<std::array<u8, 8>> keyStrBuf;
            u8* const keyStr = keyStrBuf.ptr()->data();
            writeU32(keyStr, kStrMainGroupAddr);
            writeU32(addGuestOffset(keyStr, 4u), kSafeStringVtblAddr);
            u8* const fallbackGroup = callPtr(kFnFindBodyGroupByName, physics, keyStr);
            s32 numBodies = readS32(addGuestOffset(fallbackGroup, 0x0cu));
            for (s32 bi = 0; bi < numBodies; ++bi) {
                u8* body = nullptr;
                if (static_cast<u32>(bi) < static_cast<u32>(numBodies)) {
                    u8* const bodyPtrs = readPtr(addGuestOffset(fallbackGroup, 0x14u));
                    body = readPtr(addGuestOffset(bodyPtrs, static_cast<u32>(bi) * 4u));
                }
                callVoid(kFnAddChemicalBodyEntry, objArray, body, fallbackGroup, physics, actor,
                         heap, 0u);
                numBodies = readS32(addGuestOffset(fallbackGroup, 0x0cu));
                ++addedCount;
            }
        }

        if (addedCount <= 0) {
            compareGroupNameLiteral(resChemical, entryIdx, kStrEmptyGroupAddr);
        }
    }

    const s32 totalCount = readS32(objArray);
    if (totalCount > 0) {
        u8* allocHeap = heap;
        if (allocHeap == nullptr) {
            allocHeap = callPtr(kFnGetCurrentHeap, readGuestPtr(kGlobalHeapMgrAddr));
        }
        const u32 heapVtbl = readU32(addGuestOffset(allocHeap, 0x0cu));
        u8* buf = callPtr(readGuestU32(heapVtbl + 0x34u), allocHeap,
                          static_cast<u32>(totalCount) * 0x30u, 4u);
        if (buf != nullptr) {
            const u32 fVal0 = readGuestU32(kBodyInitVal0Addr);
            const u32 fVal1 = readGuestU32(kBodyInitVal1Addr);
            const u32 initCount = static_cast<u32>(totalCount);
            for (u32 i = 0u; i < initCount; ++i) {
                u8* const elem = addGuestOffset(buf, i * 0x30u);
                if (elem != nullptr) {
                    writeU32(addGuestOffset(elem, 0x18u), fVal0);
                    writeU32(addGuestOffset(elem, 0x28u), fVal1);
                    writeU32(addGuestOffset(elem, 0x2cu), fVal1);
                    writeU32(addGuestOffset(elem, 0x24u), fVal1);
                    writeU32(addGuestOffset(elem, 0x20u), fVal0);
                    writeU32(addGuestOffset(elem, 0x1cu), fVal0);
                }
            }
            writeU32(addGuestOffset(self, 0x1f4u), initCount);
            writePtr(addGuestOffset(self, 0x1f8u), buf);
        } else {
            buf = readPtr(addGuestOffset(self, 0x1f8u));
        }

        const u32 bufCount = readU32(addGuestOffset(self, 0x1f4u));
        for (u32 i = 0u; i < bufCount; ++i) {
            u8* const dst = addGuestOffset(buf, i * 0x30u);
            u8* src = nullptr;
            if (i < readU32(objArray)) {
                u8* const ptrs = readPtr(addGuestOffset(objArray, 0x08u));
                src = readPtr(addGuestOffset(ptrs, i * 4u));
            }
            writeU32(dst, readU32(src));
            writeU32(addGuestOffset(dst, 0x04u), readU32(addGuestOffset(src, 0x04u)));
            writeU32(addGuestOffset(dst, 0x08u), readU32(addGuestOffset(src, 0x08u)));
            writeU8(addGuestOffset(dst, 0x0cu), readU8(addGuestOffset(src, 0x0cu)));
            writeU8(addGuestOffset(dst, 0x0du), readU8(addGuestOffset(src, 0x0du)));
            for (u32 off = 0x10u; off <= 0x2cu; off += 4u) {
                writeU32(addGuestOffset(dst, off), readU32(addGuestOffset(src, off)));
            }
        }
    }

    callVoid(kFnInitChemicalModelAndAnim, self, heap);
#else
    (void)self;
    (void)entryIdx;
    (void)resChemical;
    (void)physics;
    (void)actor;
    (void)heap;
#endif
}

void syncChemicalRigidBodies_032a5ea8(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_032a9f50;

    const u32 flags = readU32(addGuestOffset(self, 0x18u));
    u8* const actor = readPtr(addGuestOffset(self, 0x04u));
    writeU32(addGuestOffset(self, 0x18u), flags & 0xfffffeffu);

    if (actor == nullptr) {
        const f32 prevX = readF32(addGuestOffset(self, 0x200u));
        const f32 prevZ = readF32(addGuestOffset(self, 0x208u));
        callVoid(kFnRefreshChemicalTransform, self, 0u);
        if (prevX == readF32(addGuestOffset(self, 0x200u)) &&
            prevZ == readF32(addGuestOffset(self, 0x208u))) {
            return;
        }
        callVoid(kFnNotifyChmObjUpdated, addGuestOffset(self, 0x28u));
        return;
    }

    u32 curAddr = readU32(addGuestOffset(self, 0x1f8u));
    const u32 endAddr = curAddr + readU32(addGuestOffset(self, 0x1f4u)) * 0x30u;

    if (((flags >> 13u) & 1u) != 0u) {
        for (; curAddr != endAddr; curAddr += 0x30u) {
            u8* const entry = guestPtr(curAddr);
            u8* const chmBody = readPtr(entry);
            u8* const physBody = readPtr(addGuestOffset(entry, 0x04u));
            if (chmBody == nullptr || readU8(addGuestOffset(entry, 0x0cu)) == 0u) {
                continue;
            }
            if ((readU32(addGuestOffset(physBody, 0x50u)) & 4u) != 0u) {
                callVoid(kFnClearBodyMotionFlag, chmBody);
            } else if (((readU32(addGuestOffset(self, 0x18u)) >> 12u) & 1u) == 0u) {
                if (callS32(kFnIsBodyInWorld, physBody) != 0) {
                    if (callS32(kFnIsBodyInWorld, chmBody) == 0 &&
                        callS32(kFnTestBodyPendingFlag, chmBody) == 0) {
                        callVoid(kFnAddBodyToWorld, chmBody);
                    }
                } else {
                    if (callS32(kFnIsBodyInWorld, chmBody) != 0 ||
                        callS32(kFnTestBodyPendingFlag, chmBody) != 0) {
                        callVoid(kFnRemoveBodyFromWorld, chmBody);
                    }
                }
            }
        }
        return;
    }

    if (curAddr != endAddr) {
        const f32 alignScale = readGuestF32(kConstAlignScaleAddr);
        botw::GuestLocal<std::array<u8, 0x34>> mtxBuf;
        u8* const mtx = mtxBuf.ptr()->data();

        for (; curAddr != endAddr; curAddr += 0x30u) {
            u8* const entry = guestPtr(curAddr);
            u8* const chmBody = readPtr(entry);
            u8* const physBody = readPtr(addGuestOffset(entry, 0x04u));

            u8* linkedBody = nullptr;
            bool hasFlag0c = false;
            if (chmBody != nullptr) {
                linkedBody = callPtr(kFnGetLinkedBody, chmBody);
                hasFlag0c = readU8(addGuestOffset(entry, 0x0cu)) != 0u;
            }

            if (chmBody != nullptr && hasFlag0c) {
                if (linkedBody != nullptr) {
                    if (callS32(kFnIsBodyInWorld, chmBody) == 0) {
                        notifyTrackedBody(self);
                        u8* const targetBody = callPtr(kFnGetLinkedBody, chmBody);
                        callVoid(kFnGetBodyTransform, mtx, targetBody);
                        callVoid(kFnSetBodyTransform, chmBody, mtx, 1u);
                        writeU32(addGuestOffset(self, 0x18u),
                                 readU32(addGuestOffset(self, 0x18u)) | 0x100u);
                    }
                } else {
                    if (callS32(kFnIsBodyInWorld, physBody) != 0 &&
                        callS32(kFnIsBodyInWorld, chmBody) != 0 &&
                        ((readU32(addGuestOffset(
                              readPtr(addGuestOffset(readPtr(addGuestOffset(self, 0x04u)), 0x3a0u)),
                              0x10u)) >>
                          3u) &
                         1u) == 0u) {
                        notifyTrackedBody(self);
                        callVoid(kFnGetBodyTransform, mtx, physBody);
                        callVoid(kFnAlignBodyToTransform, chmBody, mtx, alignScale);
                    } else {
                        notifyTrackedBody(self);
                        callVoid(kFnGetBodyTransform, mtx, physBody);
                        callVoid(kFnSetBodyTransform, chmBody, mtx, 1u);
                        writeU32(addGuestOffset(self, 0x18u),
                                 readU32(addGuestOffset(self, 0x18u)) | 0x100u);
                    }
                }

                const f32 ratio = readF32(addGuestOffset(physBody, 0x78u)) /
                                  readF32(addGuestOffset(entry, 0x10u));
                callVoid(kFnSetBodyScaleRatio, chmBody, ratio);

                if ((readU32(addGuestOffset(physBody, 0x50u)) & 4u) != 0u) {
                    callVoid(kFnClearBodyMotionFlag, chmBody);
                } else if (((readU32(addGuestOffset(self, 0x18u)) >> 12u) & 1u) == 0u) {
                    if (callS32(kFnIsBodyInWorld, physBody) != 0) {
                        if (callS32(kFnIsBodyInWorld, chmBody) == 0 &&
                            callS32(kFnTestBodyPendingFlag, chmBody) == 0) {
                            notifyTrackedBody(self);
                            callVoid(kFnAddBodyToWorld, chmBody);
                        }
                    } else {
                        if (callS32(kFnIsBodyInWorld, chmBody) != 0 ||
                            callS32(kFnTestBodyPendingFlag, chmBody) != 0) {
                            notifyTrackedBody(self);
                            callVoid(kFnRemoveBodyFromWorld, chmBody);
                        }
                    }
                }
            } else {
                const u32 rttiGuard = readGuestU32(kRttiGuardAddr);
                u8* const userTag = readPtr(addGuestOffset(chmBody, 0x60u));
                if (rttiGuard == 0u) {
                    writeGuestU32(kRttiGuardAddr, 1u);
                    writeGuestU32(kRttiTypeInfoAddr, kRttiPhysUserTagNameAddr);
                }
                if (userTag != nullptr) {
                    const u32 tagVtbl = readU32(userTag);
                    if (callS32(readGuestU32(tagVtbl + 0x0cu), userTag,
                                guestPtr(kRttiTypeInfoAddr)) != 0) {
                        u8* const tagActor = callPtr(kFnPhysicsUserTagGetActor, userTag, 0u, 0u);
                        if (tagActor != nullptr) {
                            u8* const tagPhys = readPtr(addGuestOffset(tagActor, 0x3a0u));
                            if (tagPhys != nullptr &&
                                ((readU32(addGuestOffset(tagPhys, 0x10u)) >> 3u) & 1u) != 0u) {
                                writeU32(addGuestOffset(self, 0x18u),
                                         readU32(addGuestOffset(self, 0x18u)) | 0x100u);
                            }
                            u8* const holder = callPtr(kFnGetActorBodyHolder, tagActor);
                            if (holder != nullptr && readU8(addGuestOffset(entry, 0x0du)) == 0u) {
                                u8* const holderBody = callPtr(kFnReadHolderBody, holder);
                                if (callS32(kFnIsBodyInWorld, holderBody) != 0) {
                                    u8* const target = callPtr(kFnReadHolderBody, holder);
                                    callVoid(kFnAttachLinkedBody, chmBody, target);
                                } else {
                                    if (callS32(kFnGetLinkedBody, chmBody) != 0) {
                                        callVoid(kFnDetachLinkedBody, chmBody);
                                    }
                                    u8* const curTagPhys =
                                        readPtr(addGuestOffset(tagActor, 0x3a0u));
                                    if (((readU32(addGuestOffset(curTagPhys, 0x10u)) >> 3u) & 1u) !=
                                        0u) {
                                        u8* const target = callPtr(kFnReadHolderBody, holder);
                                        callVoid(kFnGetBodyTransform, mtx, target);
                                        callVoid(kFnSetBodyTransform, chmBody, mtx, 1u);
                                    } else {
                                        u8* const target = callPtr(kFnReadHolderBody, holder);
                                        callVoid(kFnGetBodyTransform, mtx, target);
                                        callVoid(kFnAlignBodyToTransform, chmBody, mtx, alignScale);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    u8* const curActor = readPtr(addGuestOffset(self, 0x04u));
    if (readF32(addGuestOffset(self, 0x20cu)) == readF32(addGuestOffset(curActor, 0x274u)) &&
        readF32(addGuestOffset(self, 0x210u)) == readF32(addGuestOffset(curActor, 0x278u)) &&
        readF32(addGuestOffset(self, 0x214u)) == readF32(addGuestOffset(curActor, 0x27cu))) {
        return;
    }

    writeU32(addGuestOffset(self, 0x20cu), readU32(addGuestOffset(curActor, 0x274u)));
    writeU32(addGuestOffset(self, 0x210u), readU32(addGuestOffset(curActor, 0x278u)));
    writeU32(addGuestOffset(self, 0x214u), readU32(addGuestOffset(curActor, 0x27cu)));
    callVoid(kFnRefreshChemicalTransform, self, 0u);
    callVoid(kFnNotifyChmObjUpdated, addGuestOffset(self, 0x28u));
#else
    (void)self;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x032a49ec, &ksys::initChemicalRigidBodies_032a49ec);
BOTW_EXPORT(0x032a5ea8, &ksys::syncChemicalRigidBodies_032a5ea8);
