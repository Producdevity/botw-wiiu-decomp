// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <type_traits>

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

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

template <typename Ret, typename... Args>
[[maybe_unused]] inline Ret callGuest(u32 target, Args... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<Ret>(target, args...);
#else
    (void)target;
    ((void)args, ...);
    if constexpr (!std::is_void_v<Ret>) {
        return Ret{};
    }
#endif
}

template <typename Ret, typename... Args>
[[maybe_unused]] inline Ret callVtable(u32 obj, u32 vtableOffset, u32 slotOffset, Args... args) {
#if BOTW_GUEST_LAYOUT
    const u32 vtbl = readGuestU32(obj + vtableOffset);
    const u32 fnAddr = readGuestU32(vtbl + slotOffset);
    return botw::abi::call<Ret>(fnAddr, obj, args...);
#else
    (void)obj;
    (void)vtableOffset;
    (void)slotOffset;
    ((void)args, ...);
    if constexpr (!std::is_void_v<Ret>) {
        return Ret{};
    }
#endif
}

[[maybe_unused]] inline bool guestStringsEqual(u32 lhsAddr, u32 rhsAddr, u8 nulChar) {
    u32 pLhs = lhsAddr;
    u32 pRhs = rhsAddr;
    for (u32 rem = 0x80001u; rem != 0u; --rem) {
        const u8 cLhs = readGuestU8(pLhs++);
        const u8 cRhs = readGuestU8(pRhs++);
        if (cLhs != cRhs) {
            return false;
        }
        if (cLhs == nulChar) {
            return true;
        }
    }
    return false;
}

[[maybe_unused]] inline s32 boundedGuestStrlen(u32 strAddr, u8 nulChar) {
    s32 len = 0;
    u32 cursor = strAddr;
    while (readGuestU8(cursor) != nulChar) {
        ++len;
        ++cursor;
        if (len > 0x80000) {
            return 0;
        }
    }
    return len;
}

[[maybe_unused]] inline u16 Unit024b4bb4ReadU16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u16>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline void Unit024b4bb4WriteU16(u32 addr, u16 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u16>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline f32 Unit024b4bb4ReadF32(u32 addr) {
    return std::bit_cast<f32>(readGuestU32(addr));
}

[[maybe_unused]] inline void Unit024b4bb4WriteF32(u32 addr, f32 val) {
    writeGuestU32(addr, std::bit_cast<u32>(val));
}

[[maybe_unused]] inline f32 Unit024b4bb4FabsBits(f32 val) {
    return std::bit_cast<f32>(std::bit_cast<u32>(val) & 0x7fffffffu);
}

[[maybe_unused]] inline u32 Unit024b4bb4GetParamEntry(u32 actor) {
    const u32 paramGroup = readGuestU32(readGuestU32(actor + 0x39cu) + 0x78u);
    u32 tablePtr = readGuestU32(paramGroup + 0x244u);
    if (readGuestU32(paramGroup + 0x240u) > 9u) {
        tablePtr += 0x24u;
    }
    return readGuestU32(tablePtr);
}

[[maybe_unused]] inline f32 Unit024b4bb4ReadCoreDeltaTime() {
    const u32 coreIdx = callGuest<u32>(0x04005070u);
    const u32 slot = readGuestU32(0x1054aba0u + (coreIdx << 2u));
    const u32 base = readGuestU32(0x1047c258u) + 0xc0u;
    const u32 entryAddr = (slot < 3u) ? (base + (slot << 2u)) : base;
    return Unit024b4bb4ReadF32(readGuestU32(entryAddr));
}

[[maybe_unused]] inline void Unit024b4bb4WriteScaledVec3(u32 dstAddr, u32 srcAddr, f32 scale) {
    const f32 x = Unit024b4bb4ReadF32(srcAddr) * scale;
    const f32 y = Unit024b4bb4ReadF32(srcAddr + 4u) * scale;
    const f32 z = Unit024b4bb4ReadF32(srcAddr + 8u) * scale;
    Unit024b4bb4WriteF32(dstAddr, x);
    Unit024b4bb4WriteF32(dstAddr + 4u, y);
    Unit024b4bb4WriteF32(dstAddr + 8u, z);
}

[[maybe_unused]] inline void Unit024b4bb4CopyVec3Raw(u32 dstAddr, u32 srcAddr) {
    const u32 x = readGuestU32(srcAddr);
    const u32 y = readGuestU32(srcAddr + 4u);
    const u32 z = readGuestU32(srcAddr + 8u);
    writeGuestU32(dstAddr, x);
    writeGuestU32(dstAddr + 4u, y);
    writeGuestU32(dstAddr + 8u, z);
}

[[maybe_unused]] inline void Unit024b4bb4BroadcastRawVec3(u32 dstAddr, u32 valBits) {
    writeGuestU32(dstAddr, valBits);
    writeGuestU32(dstAddr + 4u, valBits);
    writeGuestU32(dstAddr + 8u, valBits);
}

[[maybe_unused]] inline bool Unit024b4bb4SafeStrEq(u32 lhsObj, u32 rhsObj, u8 nulChar) {
    callVtable<void>(lhsObj, 4u, 0x1cu);
    callVtable<void>(lhsObj, 4u, 0x1cu);
    const u32 lhsPtr = readGuestU32(lhsObj);
    callVtable<void>(rhsObj, 4u, 0x1cu);
    const u32 rhsPtr = readGuestU32(rhsObj);
    if (lhsPtr == rhsPtr) {
        return true;
    }
    return guestStringsEqual(lhsPtr, rhsPtr, nulChar);
}

[[maybe_unused]] inline void Unit024b4bb4EnsureGlobalType(u32 guardAddr, u32 typePtrAddr,
                                                          u32 value) {
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(typePtrAddr, value);
        writeGuestU32(guardAddr, 1u);
    }
}

[[maybe_unused]] inline u32 Unit024b4bb4AllocIfZero(u32 candidate, u32 size) {
    if (candidate != 0u) {
        return candidate;
    }
    return callGuest<u32>(0x0308e578u, size);
}

[[maybe_unused]] inline void Unit024b4bb4InitSlotTracker(u32 slotAddr, u32 finalVtable) {
    const u32 tracker = Unit024b4bb4AllocIfZero(slotAddr, 0x24u);
    if (tracker == 0u) {
        return;
    }
    writeGuestU32(tracker + 0x20u, 0x100c4c18u);
    const u32 inner = Unit024b4bb4AllocIfZero(tracker, 0xcu);
    if (inner != 0u) {
        callGuest<void>(0x0378dca0u, inner);
    }
    const u32 range = Unit024b4bb4AllocIfZero(tracker + 0xcu, 0x10u);
    if (range != 0u) {
        writeGuestU32(range + 0x08u, 0u);
        writeGuestU32(range + 0x0cu, 0u);
        writeGuestU32(range + 0x04u, 0xffffffffu);
        writeGuestU32(range + 0x00u, 0xffffffffu);
    }
    writeGuestU8(tracker + 0x1cu, 0u);
    writeGuestU32(tracker + 0x20u, finalVtable);
}

[[maybe_unused]] inline void Unit024b4bb4UpdateFlagBit(u32 actor, u16 mask, bool enabled) {
    const u16 oldFlags = Unit024b4bb4ReadU16(actor + 0xa16u);
    const bool wasEnabled = (oldFlags & mask) != 0u;
    u16 nextFlags = oldFlags;
    if (enabled != wasEnabled) {
        nextFlags |= 1u;
    }
    if (enabled) {
        nextFlags |= mask;
    } else {
        nextFlags &= static_cast<u16>(~mask);
    }
    Unit024b4bb4WriteU16(actor + 0xa16u, nextFlags);
}

[[maybe_unused]] inline void Unit024b4bb4PlayAnim(u32 animCtrl, u32 strObjAddr, f32 blendTime) {
    callGuest<void>(0x0370dcf8u, animCtrl, strObjAddr, 0u, 0u, 1u, blendTime, blendTime);
}

[[maybe_unused]] inline f32 Unit024b4bb4DampAxis(f32 target, f32 cur, f32 factor, f32 maxMove,
                                                 f32 minMove, f32 zeroVal) {
    const f32 diff = target - cur;
    const f32 absDiff = Unit024b4bb4FabsBits(diff);
    if (!(absDiff > minMove)) {
        return target;
    }
    const f32 step = absDiff * factor;
    if (step > maxMove) {
        return (diff < zeroVal) ? (cur - maxMove) : (cur + maxMove);
    }
    if (step < minMove) {
        return (diff < zeroVal) ? (cur - minMove) : (cur + minMove);
    }
    return std::fmaf(diff, factor, cur);
}

} // namespace

namespace uking {

u32 matchesWeaponTagList(u8* actorPtr, u8* targetStrPtr) {
    const u32 actor = toGuestAddr(actorPtr);
    const u32 targetStr = toGuestAddr(targetStrPtr);
    if (targetStr == 0u) {
        return 0u;
    }

    const u32 actorParam = readGuestU32(readGuestU32(actor + 0x39cu) + 0x78u);
    u32 tagTablePtr = readGuestU32(actorParam + 0x244u);
    if (readGuestU32(actorParam + 0x240u) > 9u) {
        tagTablePtr += 0x24u;
    }
    const u32 tagHolder = readGuestU32(tagTablePtr);
    const u32 tagListStr = tagHolder + 0xfcu;
    const u32 targetSub = targetStr + 4u;

    botw::GuestLocal<std::array<u8, 96>> stackBuf{};
    const u32 baseAddr = toGuestAddr(stackBuf.ptr()->data());
    const u32 tokenStr = baseAddr + 48u;
    const u32 tokenBuf = baseAddr + 60u;
    writeGuestU32(tokenStr, tokenBuf);
    writeGuestU32(tokenStr + 4u, 0x10263950u);
    writeGuestU32(tokenStr + 8u, 0x20u);
    callGuest<void>(0x030b0fbcu, tokenStr);

    const u8 nulChar = readGuestU8(0x10263a00u);
    writeGuestU8(readGuestU32(tokenStr), nulChar);
    writeGuestU32(tokenStr + 4u, 0x100c4b48u);

    const u32 delimStr = baseAddr + 32u;
    writeGuestU32(delimStr, 0x100c4fdeu);
    writeGuestU32(delimStr + 4u, 0x10263910u);

    const u32 iterDelimStr = baseAddr + 16u;
    const u32 sliceStr = baseAddr + 40u;

    const u32 savedTagListAddr = baseAddr + 24u;
    const u32 savedCursorAddr = baseAddr + 28u;
    writeGuestU32(savedTagListAddr, tagListStr);
    writeGuestU32(savedCursorAddr, 0u);

#if BOTW_GUEST_LAYOUT
    for (;;) {
        callVtable<void>(tagListStr, 4u, 0x1cu);
        const s32 tagListLen = boundedGuestStrlen(readGuestU32(tagListStr), nulChar);
        const u32 curObj = readGuestU32(savedTagListAddr);
        const s32 curPos = static_cast<s32>(readGuestU32(savedCursorAddr));
        if (curObj == tagListStr && curPos == tagListLen + 1) {
            return 0u;
        }

        writeGuestU32(iterDelimStr, readGuestU32(delimStr));
        writeGuestU32(iterDelimStr + 4u, 0x10263910u);
        writeGuestU32(baseAddr + 8u, curObj);
        writeGuestU32(baseAddr + 12u, static_cast<u32>(curPos));

        callVtable<void>(curObj, 4u, 0x1cu);
        const s32 curObjLen = boundedGuestStrlen(readGuestU32(curObj), nulChar);

        s32 endPos = curPos;
        s32 startPos = 0;
        s32 copyLen = 0;
        u32 srcBase = 0u;
        if (curPos < 0 || curObjLen < curPos) {
            startPos = static_cast<s32>(readGuestU32(savedCursorAddr));
            copyLen = endPos - startPos - 1;
            callVtable<void>(curObj, 4u, 0x1cu);
            srcBase = readGuestU32(curObj);
        } else {
            for (;; ++endPos) {
                const u32 curBuf = readGuestU32(curObj);
                const u8 ch = readGuestU8(curBuf + static_cast<u32>(endPos));
                if (ch == nulChar) {
                    break;
                }
                callVtable<void>(iterDelimStr, 4u, 0x1cu);
                const u32 delims = readGuestU32(iterDelimStr);
                bool foundDelim = false;
                for (s32 d = 0; d < 0x80001; ++d) {
                    const u8 dCh = readGuestU8(delims + static_cast<u32>(d));
                    if (dCh == nulChar) {
                        break;
                    }
                    if (dCh == ch) {
                        foundDelim = true;
                        break;
                    }
                }
                if (foundDelim) {
                    break;
                }
            }
            startPos = static_cast<s32>(readGuestU32(savedCursorAddr));
            const u32 latestObj = readGuestU32(savedTagListAddr);
            copyLen = endPos - startPos;
            callVtable<void>(latestObj, 4u, 0x1cu);
            srcBase = readGuestU32(latestObj);
        }

        const s32 srcLen = boundedGuestStrlen(srcBase, nulChar);
        if (startPos < 0 || srcLen < startPos) {
            writeGuestU32(sliceStr, readGuestU32(0x10549fecu));
            writeGuestU32(sliceStr + 4u, 0x10263910u);
        } else {
            writeGuestU32(sliceStr, srcBase + static_cast<u32>(startPos));
            writeGuestU32(sliceStr + 4u, 0x10263910u);
        }
        callGuest<void>(readGuestU32(0x1026392cu), sliceStr);

        const u32 dstPtr = readGuestU32(tokenStr);
        const u32 srcPtr = readGuestU32(sliceStr);
        if (dstPtr != srcPtr) {
            if (copyLen < 0) {
                callVtable<void>(sliceStr, 4u, 0x1cu);
                copyLen = boundedGuestStrlen(readGuestU32(sliceStr), nulChar);
            }
            const s32 cap = static_cast<s32>(readGuestU32(tokenStr + 8u));
            if (cap <= copyLen) {
                copyLen = cap - 1;
            }
            callGuest<void>(0x04004fd0u, dstPtr, srcPtr, static_cast<u32>(copyLen), 0u);
            writeGuestU8(dstPtr + static_cast<u32>(copyLen), nulChar);
        }

        for (s32 attempt = 0; attempt < 6; ++attempt) {
            callVtable<void>(targetSub, 4u, 0x1cu);
            callVtable<void>(targetSub, 4u, 0x1cu);
            const u32 targetPtr = readGuestU32(targetSub);
            callVtable<void>(tokenStr, 4u, 0x1cu);
            const u32 tokenPtr = readGuestU32(tokenStr);
            if (targetPtr == tokenPtr || guestStringsEqual(targetPtr, tokenPtr, nulChar)) {
                return 1u;
            }
        }

        const u32 postObj = readGuestU32(savedTagListAddr);
        s32 nextPos = static_cast<s32>(readGuestU32(savedCursorAddr));
        callVtable<void>(postObj, 4u, 0x1cu);
        const s32 postLen = boundedGuestStrlen(readGuestU32(postObj), nulChar);
        if (nextPos >= 0 && nextPos <= postLen) {
            for (;; ++nextPos) {
                const u32 curBuf = readGuestU32(readGuestU32(savedTagListAddr));
                const u8 ch = readGuestU8(curBuf + static_cast<u32>(nextPos));
                if (ch == nulChar) {
                    break;
                }
                callVtable<void>(delimStr, 4u, 0x1cu);
                const u32 delims = readGuestU32(delimStr);
                bool foundDelim = false;
                for (s32 d = 0; d < 0x80001; ++d) {
                    const u8 dCh = readGuestU8(delims + static_cast<u32>(d));
                    if (dCh == nulChar) {
                        break;
                    }
                    if (dCh == ch) {
                        foundDelim = true;
                        break;
                    }
                }
                if (foundDelim) {
                    break;
                }
            }
            writeGuestU32(savedCursorAddr, static_cast<u32>(nextPos + 1));
        }
    }
#else
    (void)tagListStr;
    (void)targetSub;
    (void)nulChar;
    (void)delimStr;
    (void)iterDelimStr;
    (void)sliceStr;
    return 0u;
#endif
}

u32 initWeaponComponents(u8* actorPtr, u8* heapPtr, u8* initParamPtr) {
    const u32 actor = toGuestAddr(actorPtr);
    const u32 heap = toGuestAddr(heapPtr);
    const u32 initParam = toGuestAddr(initParamPtr);
    callGuest<void>(0x024a7850u, actor);
    if (callGuest<u32>(0x02c12a80u, actor + 0x9b8u, heap) == 0u) {
        return 0u;
    }

    const u32 actorInfo = readGuestU32(actor + 0xf4u);
    if (actorInfo != 0u && readGuestU32(actorInfo + 0x64u) != 0u) {
        const u32 subObj = callGuest<u32>(0x0308e5a0u, 0x24u, heap, 4u);
        if (subObj == 0u) {
            writeGuestU32(actor + 0x9b4u, 0u);
            return 0u;
        }
        writeGuestU32(subObj + 0x10u, 0u);
        writeGuestU32(subObj + 0x08u, 0u);
        writeGuestU32(subObj + 0x0cu, 0u);
        writeGuestU32(subObj + 0x00u, actor);
        writeGuestU32(subObj + 0x04u, 0x101c0240u);
        writeGuestU32(subObj + 0x14u, 0u);
        writeGuestU32(subObj + 0x18u, 0u);
        writeGuestU32(subObj + 0x1cu, 0u);
        writeGuestU32(subObj + 0x20u, 0u);
        writeGuestU32(actor + 0x9b4u, subObj);
        if (callVtable<u32>(subObj, 4u, 0x24u, heap, 0u) == 0u) {
            return 0u;
        }
    }

    if (callGuest<u32>(0x024a7884u, actor, heap) == 0u) {
        return 0u;
    }

    u32 paramMgr = 0u;
    if (callGuest<u32>(0x033b1408u, actor) != 0u) {
        const u32 mem = callGuest<u32>(0x0308e5a0u, 0x19cu, heap, 4u);
        if (mem != 0u) {
            paramMgr = callGuest<u32>(0x02ae51ccu, mem, actor);
        }
    } else if (callVtable<u32>(actor, 0xe8u, 0x75cu) != 0u) {
        const u32 mem = callGuest<u32>(0x0308e5a0u, 0x5cu, heap, 4u);
        if (mem != 0u) {
            paramMgr = callGuest<u32>(0x0200452cu, mem, actor);
        }
    } else if (callVtable<u32>(actor, 0xe8u, 0x754u) != 0u) {
        const u32 mem = callGuest<u32>(0x0308e5a0u, 0x60u, heap, 4u);
        if (mem != 0u) {
            paramMgr = callGuest<u32>(0x02483f08u, mem, actor);
        }
    } else {
        const u32 mem = callGuest<u32>(0x0308e5a0u, 0x5cu, heap, 4u);
        if (mem != 0u) {
            paramMgr = callGuest<u32>(0x024b6648u, mem, actor);
        }
    }
    writeGuestU32(actor + 0xa00u, paramMgr);

    const s32 slotCount = callVtable<s32>(paramMgr, 0x1cu, 0x94u);
    bool doCallback = true;
    if (slotCount != 0) {
        s32 arrCount = 0;
        u32 arrPtr = 0u;
        if (slotCount > 0) {
            u32 allocHeap = heap;
            if (allocHeap == 0u) {
                allocHeap = callGuest<u32>(0x030aa1acu, readGuestU32(0x1046c8b0u));
            }
            arrPtr = callVtable<u32>(allocHeap, 0xcu, 0x34u, static_cast<u32>(slotCount) << 2u, 4u);
            if (arrPtr != 0u) {
                writeGuestU32(paramMgr + 0xcu, static_cast<u32>(slotCount));
                writeGuestU32(paramMgr + 0x10u, arrPtr);
                arrCount = slotCount;
            } else {
                arrCount = static_cast<s32>(readGuestU32(paramMgr + 0xcu));
                arrPtr = readGuestU32(paramMgr + 0x10u);
            }
        } else {
            arrCount = static_cast<s32>(readGuestU32(paramMgr + 0xcu));
            arrPtr = readGuestU32(paramMgr + 0x10u);
        }

        if (arrCount > 0) {
            writeGuestU32(arrPtr, 0u);
            u32 offset = 4u;
            arrPtr = readGuestU32(paramMgr + 0x10u);
            for (s32 rem = arrCount - 1; rem > 0; --rem) {
                writeGuestU32(arrPtr + offset, 0u);
                offset += 4u;
                arrPtr = readGuestU32(paramMgr + 0x10u);
            }
        }
        if (arrPtr == 0u) {
            doCallback = false;
        }
    }

    if (doCallback && callVtable<u32>(paramMgr, 0x1cu, 0xbcu, heap) != 0u) {
        callVtable<void>(paramMgr, 0x1cu, 0x9cu, heap);
    }

    if (readGuestU32(actor + 0x3a0u) != 0u && callGuest<u32>(0x033b1408u, actor) == 0u &&
        callVtable<u32>(actor, 0xe8u, 0x764u) == 0u &&
        callVtable<u32>(actor, 0xe8u, 0x734u) != 0u &&
        callGuest<u32>(0x024a7900u, actor, heap) == 0u) {
        return 0u;
    }

    if (callGuest<u32>(0x024a7e88u, actor) != 0u) {
        const u32 obj = callGuest<u32>(0x0308e5a0u, 8u, heap, 4u);
        if (obj != 0u) {
            callGuest<void>(0x0378c550u, obj);
        }
        writeGuestU32(actor + 0x96cu, obj);
        if (obj == 0u) {
            return 0u;
        }
    }

    if (callGuest<u32>(0x024a7f04u, actor) != 0u) {
        const u32 mem = callGuest<u32>(0x0308e5a0u, 0x14u, heap, 4u);
        const u32 obj = (mem != 0u) ? callGuest<u32>(0x024a7f38u, mem, actor) : 0u;
        writeGuestU32(actor + 0x970u, obj);
        if (obj == 0u) {
            return 0u;
        }
    }

    callGuest<void>(0x024a7fdcu, actor, heap);
    writeGuestU32(actor + 0xadcu, callGuest<u32>(0x02af2e7cu, actor, heap));
    return callGuest<u32>(0x033b91d0u, actor, heap, initParam);
}

u8* constructWeaponActor(u8* actorPtr, u8* initArgPtr) {
    u32 actor = toGuestAddr(actorPtr);
    const u32 initArg = toGuestAddr(initArgPtr);
    if (actor == 0u) {
        actor = callGuest<u32>(0x0308e578u, 0xb5cu);
        if (actor == 0u) {
            return nullptr;
        }
    }

    callGuest<void>(0x033b05b8u, actor, initArg);

    const u32 valZeroBits = readGuestU32(0x100c4f90u);
    const u32 valOneBits = readGuestU32(0x100c4f94u);
    writeGuestU32(actor + 0x0e8u, 0x100c54acu);
    writeGuestU32(actor + 0x0ecu, 0x100c5494u);
    writeGuestU32(actor + 0x000u, 0x100c546cu);
    writeGuestU32(actor + 0x0f0u, 0x100c547cu);

    const u32 sub0 = Unit024b4bb4AllocIfZero(actor + 0x72cu, 0x80u);
    if (sub0 != 0u) {
        callGuest<void>(0x030bb49cu, sub0);
        const u32 body0 = Unit024b4bb4AllocIfZero(sub0 + 0x3cu, 0x40u);
        if (body0 != 0u) {
            writeGuestU32(body0 + 0x00u, 0xffffffffu);
            const u32 flagWord = Unit024b4bb4AllocIfZero(body0 + 0x04u, 4u);
            if (flagWord != 0u) {
                writeGuestU32(flagWord, 0u);
            }
            const u32 vec0 = Unit024b4bb4AllocIfZero(body0 + 0x08u, 0xcu);
            if (vec0 != 0u) {
                Unit024b4bb4BroadcastRawVec3(vec0, valZeroBits);
            }
            const u32 vec1 = Unit024b4bb4AllocIfZero(body0 + 0x14u, 0xcu);
            if (vec1 != 0u) {
                Unit024b4bb4BroadcastRawVec3(vec1, valZeroBits);
            }
            const u32 inner0 = Unit024b4bb4AllocIfZero(body0 + 0x20u, 0xcu);
            if (inner0 != 0u) {
                callGuest<void>(0x0378dca0u, inner0);
            }
            writeGuestU32(body0 + 0x2cu, valOneBits);
            writeGuestU32(body0 + 0x30u, valOneBits);
            writeGuestU32(body0 + 0x34u, 0xffffffffu);
            writeGuestU8(body0 + 0x38u, 0u);
            writeGuestU32(body0 + 0x3cu, 0u);
        }
        writeGuestU8(sub0 + 0x7cu, 0u);
    }

    const u32 sub1 = Unit024b4bb4AllocIfZero(actor + 0x7acu, 0x44u);
    if (sub1 != 0u) {
        callGuest<void>(0x030bb49cu, sub1);
        writeGuestU8(sub1 + 0x40u, 0u);
        writeGuestU32(sub1 + 0x3cu, 0xffffffffu);
    }

    const u32 sub2 = Unit024b4bb4AllocIfZero(actor + 0x7f0u, 0x48u);
    if (sub2 != 0u) {
        callGuest<void>(0x030bb49cu, sub2);
        const u32 body2 = Unit024b4bb4AllocIfZero(sub2 + 0x3cu, 0xcu);
        if (body2 != 0u) {
            writeGuestU32(body2 + 0x00u, 0u);
            writeGuestU32(body2 + 0x04u, valZeroBits);
            writeGuestU8(body2 + 0x08u, 0u);
        }
    }

    const u32 sub3 = Unit024b4bb4AllocIfZero(actor + 0x838u, 0x6cu);
    if (sub3 != 0u) {
        callGuest<void>(0x030bb49cu, sub3);
        const u32 body3 = Unit024b4bb4AllocIfZero(sub3 + 0x3cu, 0x2cu);
        if (body3 != 0u) {
            writeGuestU32(body3 + 0x00u, 0xffffffffu);
            const u32 word3 = Unit024b4bb4AllocIfZero(body3 + 0x04u, 4u);
            if (word3 != 0u) {
                writeGuestU32(word3, 0u);
            }
            writeGuestU32(body3 + 0x08u, valOneBits);
            writeGuestU32(body3 + 0x0cu, valOneBits);
            writeGuestU32(body3 + 0x10u, 0xffffffffu);
            const u32 byte3 = Unit024b4bb4AllocIfZero(body3 + 0x14u, 1u);
            if (byte3 != 0u) {
                writeGuestU8(byte3, 0u);
            }
            writeGuestU32(body3 + 0x18u, 1u);
            writeGuestU32(body3 + 0x1cu, 1u);
            writeGuestU32(body3 + 0x20u, 0u);
            writeGuestU32(body3 + 0x24u, 1u);
            writeGuestU8(body3 + 0x28u, 0u);
        }
        writeGuestU8(sub3 + 0x68u, 0u);
    }

    const u32 sub4 = Unit024b4bb4AllocIfZero(actor + 0x8a4u, 0x44u);
    if (sub4 != 0u) {
        callGuest<void>(0x030bb49cu, sub4);
        writeGuestU8(sub4 + 0x40u, 0u);
        writeGuestU32(sub4 + 0x3cu, 0xffffffffu);
    }

    const u32 sub5 = Unit024b4bb4AllocIfZero(actor + 0x8e8u, 0x48u);
    if (sub5 != 0u) {
        callGuest<void>(0x030bb49cu, sub5);
        const u32 body5 = Unit024b4bb4AllocIfZero(sub5 + 0x3cu, 0xcu);
        if (body5 != 0u) {
            writeGuestU32(body5 + 0x00u, valZeroBits);
            writeGuestU8(body5 + 0x04u, 0u);
            writeGuestU8(body5 + 0x08u, 0u);
        }
    }

    writeGuestU32(actor + 0x930u, 0u);
    writeGuestU32(actor + 0x934u, 0xffffffffu);
    writeGuestU32(actor + 0x938u, 0xffffffffu);

    const u32 sub6 = Unit024b4bb4AllocIfZero(actor + 0x93cu, 0x24u);
    if (sub6 != 0u) {
        writeGuestU32(sub6 + 0x00u, 0u);
        writeGuestU32(sub6 + 0x04u, 0xffffffffu);
        const u32 byte6 = Unit024b4bb4AllocIfZero(sub6 + 0x08u, 1u);
        if (byte6 != 0u) {
            writeGuestU8(byte6, 0u);
        }
        writeGuestU32(sub6 + 0x0cu, valOneBits);
        writeGuestU32(sub6 + 0x10u, valOneBits);
        writeGuestU8(sub6 + 0x14u, 0u);
        writeGuestU8(sub6 + 0x15u, 0u);
        writeGuestU32(sub6 + 0x18u, 1u);
        writeGuestU32(sub6 + 0x1cu, 1u);
        writeGuestU32(sub6 + 0x20u, 1u);
    }

    callGuest<void>(0x0378c550u, actor + 0x960u);
    const u32 valTwoBits = readGuestU32(0x100c4f98u);
    writeGuestU32(actor + 0x968u, 0u);
    writeGuestU32(actor + 0x96cu, 0u);
    writeGuestU32(actor + 0x970u, 0u);

    const u32 vecA = Unit024b4bb4AllocIfZero(actor + 0x974u, 0xcu);
    if (vecA != 0u) {
        writeGuestU32(vecA + 0x00u, valZeroBits);
        writeGuestU32(vecA + 0x04u, valZeroBits);
        writeGuestU32(vecA + 0x08u, valTwoBits);
    }

    writeGuestU32(actor + 0x980u, 0u);
    writeGuestU32(actor + 0x984u, 0xffffffffu);
    writeGuestU32(actor + 0x988u, 0u);
    Unit024b4bb4CopyVec3Raw(actor + 0x990u, actor + 0x274u);
    writeGuestU32(actor + 0x99cu, 0u);
    writeGuestU32(actor + 0x9a0u, 0u);
    writeGuestU32(actor + 0x9a4u, 0u);
    writeGuestU32(actor + 0x9a8u, 0u);
    writeGuestU32(actor + 0x9acu, 0u);
    writeGuestU32(actor + 0x9b0u, 0u);
    writeGuestU32(actor + 0x9b4u, 0u);

    callGuest<void>(0x02c1285cu, actor + 0x9b8u, actor);

    writeGuestU32(actor + 0x9f8u, valZeroBits);
    writeGuestU32(actor + 0x9fcu, valZeroBits);
    writeGuestU32(actor + 0xa00u, 0u);

    const u32 observer = Unit024b4bb4AllocIfZero(actor + 0xa04u, 0x10u);
    if (observer != 0u) {
        writeGuestU32(observer + 0x00u, 0x100c4d68u);
        writeGuestU32(observer + 0x04u, actor);
        writeGuestU32(observer + 0x08u, 0x0000ffffu);
        writeGuestU32(observer + 0x0cu, 0x024b2bf8u);
    }

    const u32 flags0 = Unit024b4bb4AllocIfZero(actor + 0xa14u, 2u);
    if (flags0 != 0u) {
        Unit024b4bb4WriteU16(flags0, 0u);
    }
    const u32 flags1 = Unit024b4bb4AllocIfZero(actor + 0xa16u, 2u);
    if (flags1 != 0u) {
        Unit024b4bb4WriteU16(flags1, 0u);
    }

    const u32 str0 = Unit024b4bb4AllocIfZero(actor + 0xa18u, 8u);
    if (str0 != 0u) {
        writeGuestU32(str0 + 0x00u, 0x10263a00u);
        writeGuestU32(str0 + 0x04u, 0x10263910u);
    }
    const u32 str1 = Unit024b4bb4AllocIfZero(actor + 0xa20u, 8u);
    if (str1 != 0u) {
        writeGuestU32(str1 + 0x00u, 0x10263a00u);
        writeGuestU32(str1 + 0x04u, 0x10263910u);
    }

    Unit024b4bb4InitSlotTracker(actor + 0xa28u, 0x100c4c18u);
    writeGuestU32(actor + 0xa48u, 0x101acff8u);
    Unit024b4bb4InitSlotTracker(actor + 0xa4cu, 0x100c4ca8u);
    Unit024b4bb4InitSlotTracker(actor + 0xa70u, 0x100c4c88u);
    Unit024b4bb4InitSlotTracker(actor + 0xa94u, 0x100c4c68u);

    writeGuestU8(actor + 0xab8u, 0u);
    writeGuestU8(actor + 0xab9u, 0u);
    const u32 slotA = Unit024b4bb4AllocIfZero(actor + 0xabcu, 0xcu);
    if (slotA != 0u) {
        callGuest<void>(0x0378dca0u, slotA);
    }

    writeGuestU8(actor + 0xac8u, 0u);
    writeGuestU8(actor + 0xac9u, 0u);
    writeGuestU8(actor + 0xacbu, 0u);
    const u32 sub8 = Unit024b4bb4AllocIfZero(actor + 0xaccu, 0x10u);
    if (sub8 != 0u) {
        writeGuestU32(sub8 + 0x00u, actor);
        writeGuestU32(sub8 + 0x04u, 0xffffffffu);
        writeGuestU32(sub8 + 0x08u, 0xffffffffu);
        writeGuestU8(sub8 + 0x0cu, 0u);
        writeGuestU8(sub8 + 0x0du, 0u);
    }

    writeGuestU32(actor + 0xadcu, 0u);
    const u32 wordB = Unit024b4bb4AllocIfZero(actor + 0xae0u, 4u);
    if (wordB != 0u) {
        writeGuestU32(wordB, 0u);
    }
    writeGuestU32(actor + 0xae4u, 0u);
    const u32 vecB = Unit024b4bb4AllocIfZero(actor + 0xae8u, 0xcu);
    if (vecB != 0u) {
        writeGuestU32(vecB + 0x00u, valZeroBits);
        writeGuestU32(vecB + 0x04u, valZeroBits);
        writeGuestU32(vecB + 0x08u, valTwoBits);
    }

    writeGuestU8(actor + 0xaf4u, 0u);
    writeGuestU32(actor + 0xaf8u, 0u);
    const u32 slotB = Unit024b4bb4AllocIfZero(actor + 0xafcu, 0xcu);
    if (slotB != 0u) {
        callGuest<void>(0x0378dca0u, slotB);
    }

    writeGuestU8(actor + 0xb08u, 0u);
    writeGuestU8(actor + 0xb09u, 0u);
    writeGuestU8(actor + 0xb0au, 0u);
    writeGuestU32(actor + 0xb0cu, 0u);
    writeGuestU8(actor + 0xb10u, 0u);
    writeGuestU32(actor + 0xb14u, 0u);
    writeGuestU8(actor + 0xb18u, 0u);
    writeGuestU32(actor + 0xb1cu, valZeroBits);
    writeGuestU32(actor + 0xb20u, 0u);
    writeGuestU32(actor + 0xb24u, 0u);
    writeGuestU32(actor + 0xb28u, 0u);
    writeGuestU32(actor + 0xb2cu, valZeroBits);
    writeGuestU8(actor + 0xb30u, 0u);

    const u32 wordC = Unit024b4bb4AllocIfZero(actor + 0xb34u, 4u);
    if (wordC != 0u) {
        writeGuestU32(wordC, 0u);
    }
    writeGuestU32(actor + 0xb38u, valZeroBits);
    writeGuestU8(actor + 0xb3cu, 0u);

    const u32 vec4 = Unit024b4bb4AllocIfZero(actor + 0xb40u, 0x10u);
    if (vec4 != 0u) {
        writeGuestU32(vec4 + 0x00u, valZeroBits);
        writeGuestU32(vec4 + 0x04u, valZeroBits);
        writeGuestU32(vec4 + 0x08u, valZeroBits);
        writeGuestU32(vec4 + 0x0cu, valZeroBits);
    }

    writeGuestU32(actor + 0xb50u, valZeroBits);
    writeGuestU32(actor + 0xb54u, valZeroBits);
    writeGuestU8(actor + 0xb58u, 0u);

#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(actor);
#else
    return actorPtr;
#endif
}

void updateWeaponVelocityScale(u8* actorPtr) {
    const u32 actor = toGuestAddr(actorPtr);
    const u32 baseScaleAddr = actor + 0x990u;
    const u32 outScaleAddr = actor + 0x274u;

    if (callVtable<u32>(actor, 0xe8u, 0x4b4u) != 0u) {
        if (callVtable<u32>(actor, 0xe8u, 0x4ecu) != 0u ||
            ((readGuestU32(actor + 0x364u) >> 9u) & 1u) != 0u ||
            (((readGuestU8(actor + 0x6a8u) >> 2u) & 1u) != 0u &&
             callVtable<u32>(actor, 0xe8u, 0x4b4u) != 0u) ||
            callGuest<u32>(0x0339488cu, actor + 0x610u, 0xbc723f22u) != 0u) {
            const u32 entry = Unit024b4bb4GetParamEntry(actor);
            Unit024b4bb4WriteScaledVec3(outScaleAddr, baseScaleAddr,
                                        Unit024b4bb4ReadF32(entry + 0x2cu));
            return;
        }

        if (callVtable<u32>(actor, 0xe8u, 0x4f4u) != 0u) {
            const u32 owner = callVtable<u32>(actor, 0xe8u, 0x4a4u);
            const f32 factor =
                callGuest<f32>(0x033b9934u, actor, owner, readGuestU32(actor + 0x6acu));
            Unit024b4bb4WriteScaledVec3(outScaleAddr, baseScaleAddr, factor);
            return;
        }

        if (callGuest<u32>(0x033b1408u, actor) != 0u) {
            const u32 entry = Unit024b4bb4GetParamEntry(actor);
            Unit024b4bb4BroadcastRawVec3(outScaleAddr, readGuestU32(entry + 0x3cu));
            return;
        }

        const u32 entry = Unit024b4bb4GetParamEntry(actor);
        const f32 baseFactor = Unit024b4bb4ReadF32(entry + 0x3cu);
        const f32 scaledX = Unit024b4bb4ReadF32(baseScaleAddr) * baseFactor;
        const f32 scaledY = Unit024b4bb4ReadF32(baseScaleAddr + 4u) * baseFactor;
        const f32 scaledZ = Unit024b4bb4ReadF32(baseScaleAddr + 8u) * baseFactor;
        botw::GuestLocal<be<u32>> slotLocal{};
        *slotLocal.ptr() = readGuestU32(actor + 0x938u);
        const u32 owner = callVtable<u32>(actor, 0xe8u, 0x4a4u);
        const f32 mul = callGuest<f32>(0x02b65fc8u, owner, toGuestAddr(slotLocal.ptr()));
        Unit024b4bb4WriteF32(outScaleAddr, scaledX * mul);
        Unit024b4bb4WriteF32(outScaleAddr + 4u, scaledY * mul);
        Unit024b4bb4WriteF32(outScaleAddr + 8u, scaledZ * mul);
        return;
    }

    if (((Unit024b4bb4ReadU16(actor + 0xa14u) >> 4u) & 1u) != 0u) {
        const u32 entry = Unit024b4bb4GetParamEntry(actor);
        Unit024b4bb4WriteScaledVec3(outScaleAddr, baseScaleAddr,
                                    Unit024b4bb4ReadF32(entry + 0x2cu));
        return;
    }

    const bool hasHolderFlag = readGuestU32(actor + 0xfcu) != 0u ||
                               (readGuestU32(actor + 0x4fcu) != 0u &&
                                ((readGuestU32(readGuestU32(actor + 0x4fcu)) >> 17u) & 1u) != 0u);
    const u32 equipMgr = readGuestU32(actor + 0x328u);
    if (hasHolderFlag && equipMgr != 0u) {
        const u32 holder = callGuest<u32>(0x03125ad0u, equipMgr, actor);
        if (holder == 0u) {
            return;
        }
        if (callGuest<u32>(0x03396334u, holder) != 0u) {
            const u32 entry = Unit024b4bb4GetParamEntry(actor);
            Unit024b4bb4WriteScaledVec3(outScaleAddr, baseScaleAddr,
                                        Unit024b4bb4ReadF32(entry + 0x2cu));
            return;
        }
        if (callGuest<u32>(0x03396614u, holder) != 0u ||
            callGuest<u32>(0x03396900u, holder) != 0u) {
            const u32 owner = callVtable<u32>(actor, 0xe8u, 0x4a4u);
            const f32 factor =
                callGuest<f32>(0x033b9934u, actor, owner, readGuestU32(actor + 0x6acu));
            Unit024b4bb4WriteScaledVec3(outScaleAddr, baseScaleAddr, factor);
            return;
        }
        if (callGuest<u32>(0x033b1408u, actor) != 0u) {
            const u32 entry = Unit024b4bb4GetParamEntry(actor);
            Unit024b4bb4BroadcastRawVec3(outScaleAddr, readGuestU32(entry + 0x3cu));
            return;
        }

        const u32 entry = Unit024b4bb4GetParamEntry(actor);
        const f32 baseFactor = Unit024b4bb4ReadF32(entry + 0x3cu);
        const f32 scaledX = Unit024b4bb4ReadF32(baseScaleAddr) * baseFactor;
        const f32 scaledY = Unit024b4bb4ReadF32(baseScaleAddr + 4u) * baseFactor;
        const f32 scaledZ = Unit024b4bb4ReadF32(baseScaleAddr + 8u) * baseFactor;
        botw::GuestLocal<be<u32>> slotLocal{};
        *slotLocal.ptr() = readGuestU32(actor + 0x938u);
        const f32 mul = callGuest<f32>(0x02b65fc8u, holder, toGuestAddr(slotLocal.ptr()));
        Unit024b4bb4WriteF32(outScaleAddr, scaledX * mul);
        Unit024b4bb4WriteF32(outScaleAddr + 4u, scaledY * mul);
        Unit024b4bb4WriteF32(outScaleAddr + 8u, scaledZ * mul);
        return;
    }

    if (callVtable<u32>(actor, 0xe8u, 0x6dcu) != 0u ||
        callGuest<u32>(0x03394870u, actor, 0x72d6e7a4u) != 0u ||
        callGuest<u32>(0x024a901cu, actor) != 0u) {
        Unit024b4bb4CopyVec3Raw(outScaleAddr, 0x10549e00u);
        return;
    }

    const u32 entry = Unit024b4bb4GetParamEntry(actor);
    const f32 scaleA = Unit024b4bb4ReadF32(entry + 0x2cu);
    const f32 scaleB = Unit024b4bb4ReadF32(entry + 0x3cu);
    const f32 half = Unit024b4bb4ReadF32(0x100c4ffcu);
    f32 targetFactor = (scaleA + scaleB) * half;
    if (callGuest<u32>(0x033b1408u, actor) != 0u) {
        targetFactor = Unit024b4bb4ReadF32(0x100c4f94u);
    }

    const f32 oneVal = Unit024b4bb4ReadF32(0x100c4f94u);
    const f32 minRatio = Unit024b4bb4ReadF32(0x100c50a4u);
    const f32 zeroVal = Unit024b4bb4ReadF32(0x100c4f90u);

    for (u32 axis = 0u; axis < 3u; ++axis) {
        const u32 baseAddr = baseScaleAddr + (axis << 2u);
        const u32 curAddr = outScaleAddr + (axis << 2u);
        const f32 baseVal = Unit024b4bb4ReadF32(baseAddr);
        const f32 target = baseVal * targetFactor;
        const f32 dampingRate = oneVal - Unit024b4bb4ReadF32(actor + 0xb54u);
        const f32 minBase = baseVal * minRatio;

        const f32 dtFactor = Unit024b4bb4ReadCoreDeltaTime();
        const f32 factor = oneVal - callGuest<f32>(0x0421067cu, dampingRate, dtFactor);

        const f32 dtMax = Unit024b4bb4ReadCoreDeltaTime();
        const f32 maxMove = baseVal * dtMax;

        const f32 dtMin = Unit024b4bb4ReadCoreDeltaTime();
        const f32 cur = Unit024b4bb4ReadF32(curAddr);
        const f32 minMove = minBase * dtMin;

        const f32 next = Unit024b4bb4DampAxis(target, cur, factor, maxMove, minMove, zeroVal);
        Unit024b4bb4WriteF32(curAddr, next);
    }
}

void applyWeaponDropImpulse(u8* actorPtr) {
    const u32 actor = toGuestAddr(actorPtr);
    const u32 bodyHandle = readGuestU32(actor + 0x99cu);
    if (bodyHandle == 0u) {
        return;
    }
    const u32 worldMgr = readGuestU32(0x1047bf14u);
    if (worldMgr == 0u || ((readGuestU32(worldMgr + 0x944u) >> 1u) & 1u) == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 544>> stackFrame{};
    const u32 baseAddr = toGuestAddr(stackFrame.ptr()->data());
    const u32 posAddr = baseAddr + 8u;
    const u32 boxAddr = baseAddr + 44u;
    const u32 posAltAddr = baseAddr + 56u;
    const u32 velAddr = baseAddr + 80u;
    const u32 dirAddr = baseAddr + 20u;
    const u32 tmpVecAddr = baseAddr + 32u;
    const u32 p0Addr = baseAddr + 312u;
    const u32 p1Addr = baseAddr + 324u;
    const u32 matAddr = baseAddr + 336u;
    const u32 queryAddr = baseAddr + 384u;

    callGuest<void>(0x0348957cu, bodyHandle, posAddr);
    f32 dropDist = callGuest<f32>(0x0249fd34u, actor);

    bool useAltBody = false;
    u32 targetBody = readGuestU32(actor + 0x0f4u);
    const u32 altBody = readGuestU32(actor + 0xb0cu);
    if (altBody != 0u && (callGuest<u32>(0x03486c10u, altBody) != 0u ||
                          callGuest<u32>(0x03485c18u, altBody) != 0u)) {
        targetBody = altBody;
        useAltBody = true;
    }

    const f32 half = Unit024b4bb4ReadF32(0x100c4ffcu);
    const u32 initMaxBits = readGuestU32(0x100c4ff8u);
    const u32 initMinBits = readGuestU32(0x100c4ff4u);
    f32 extraOffset = Unit024b4bb4ReadF32(0x100c5168u);

    if (targetBody != 0u) {
        Unit024b4bb4EnsureGlobalType(0x10487348u, 0x10487344u, 0x100c4d28u);
        if (callVtable<u32>(targetBody, 0xcu, 0x14u, 0x10487344u) != 0u) {
            Unit024b4bb4BroadcastRawVec3(boxAddr, initMinBits);
            Unit024b4bb4BroadcastRawVec3(boxAddr + 12u, initMaxBits);
            callGuest<void>(0x0348c6c4u, targetBody, boxAddr);
            const f32 zSpan =
                Unit024b4bb4ReadF32(boxAddr + 20u) - Unit024b4bb4ReadF32(boxAddr + 8u);
            dropDist = zSpan + Unit024b4bb4ReadF32(0x100c50d4u);
        } else {
            Unit024b4bb4EnsureGlobalType(0x10486ce0u, 0x10486cdcu, 0x100c4d28u);
            if (callVtable<u32>(targetBody, 0xcu, 0x14u, 0x10486cdcu) != 0u) {
                callGuest<void>(0x03491490u, targetBody, p0Addr, p1Addr);
                const f32 segLen = callGuest<f32>(0x03c6fd44u, p0Addr, p1Addr);
                const f32 radius = callGuest<f32>(0x03491480u, targetBody);
                dropDist = (segLen * half) + radius;
            } else {
                Unit024b4bb4BroadcastRawVec3(boxAddr, initMinBits);
                Unit024b4bb4BroadcastRawVec3(boxAddr + 12u, initMaxBits);
                callGuest<void>(0x0348c6c4u, targetBody, boxAddr);
                const f32 zSpan =
                    Unit024b4bb4ReadF32(boxAddr + 20u) - Unit024b4bb4ReadF32(boxAddr + 8u);
                dropDist = zSpan + extraOffset;
            }
        }
    }

    bool flagA = false;
    bool flagB = false;

    callGuest<void>(0x03488a84u, matAddr, readGuestU32(actor + 0x99cu));
    writeGuestU32(velAddr, readGuestU32(matAddr + 8u));
    writeGuestU32(velAddr + 4u, readGuestU32(matAddr + 24u));
    writeGuestU32(velAddr + 8u, readGuestU32(matAddr + 40u));

    const u32 owner = callVtable<u32>(actor, 0xe8u, 0x4a4u);
    Unit024b4bb4EnsureGlobalType(0x10486320u, 0x10486324u, 0x100c4d58u);
    bool handledOwner = false;
    if (owner != 0u && callVtable<u32>(owner, 0xe8u, 0xcu, 0x10486324u) != 0u) {
        const u32 rideState = callGuest<u32>(0x02d3535cu, owner);
        if (rideState == 1u) {
            flagA = true;
            flagB = true;
            callGuest<void>(0x03488a84u, tmpVecAddr, readGuestU32(actor + 0x99cu));
            const f32 velX = Unit024b4bb4ReadF32(velAddr);
            const f32 velY = Unit024b4bb4ReadF32(velAddr + 4u);
            const f32 velZ = Unit024b4bb4ReadF32(velAddr + 8u);
            Unit024b4bb4WriteF32(posAddr, Unit024b4bb4ReadF32(posAddr) + (velX * dropDist));
            Unit024b4bb4WriteF32(posAddr + 4u,
                                 Unit024b4bb4ReadF32(posAddr + 4u) + (velY * dropDist));
            Unit024b4bb4WriteF32(posAddr + 8u,
                                 Unit024b4bb4ReadF32(posAddr + 8u) + (velZ * dropDist));
            writeGuestU32(posAddr + 4u, readGuestU32(owner + 0x214u));
            handledOwner = true;
        } else if (rideState == 2u) {
            flagB = true;
            handledOwner = true;
        } else {
            handledOwner = true;
        }
    }

    if (!handledOwner && useAltBody) {
        flagA = true;
        callGuest<void>(0x03488aecu, readGuestU32(actor + 0xb0cu), dirAddr);
        callGuest<void>(0x0348957cu, readGuestU32(actor + 0xb0cu), posAltAddr);
        const f32 speedMul = Unit024b4bb4ReadF32(0x100c516cu);
        const f32 scaledX = Unit024b4bb4ReadF32(dirAddr) * speedMul;
        const f32 scaledY = Unit024b4bb4ReadF32(dirAddr + 4u) * speedMul;
        const f32 scaledZ = Unit024b4bb4ReadF32(dirAddr + 8u) * speedMul;
        const f32 dt = Unit024b4bb4ReadCoreDeltaTime();
        Unit024b4bb4WriteF32(posAddr, Unit024b4bb4ReadF32(posAltAddr) + (scaledX * dt));
        Unit024b4bb4WriteF32(posAddr + 4u, Unit024b4bb4ReadF32(posAltAddr + 4u) + (scaledY * dt));
        Unit024b4bb4WriteF32(posAddr + 8u, Unit024b4bb4ReadF32(posAltAddr + 8u) + (scaledZ * dt));

        const u32 maskAAddr = baseAddr + 180u;
        const u32 maskBAddr = baseAddr + 184u;
        const u32 maskCAddr = baseAddr + 188u;
        writeGuestU32(maskAAddr, 15u);
        callGuest<void>(0x034cc1f8u, queryAddr, 0u, maskAAddr);
        callGuest<void>(0x034c9df4u, queryAddr, posAltAddr, posAddr);
        writeGuestU32(maskBAddr, 8u);
        callGuest<void>(0x034c9b4cu, queryAddr, maskBAddr);
        writeGuestU32(maskCAddr, 12u);
        callGuest<void>(0x034c9b4cu, queryAddr, maskCAddr);
        callGuest<void>(0x034cc2ccu, queryAddr, 0u);
        if (readGuestU8(queryAddr + 32u) != 0u) {
            callGuest<void>(0x034c9f68u, queryAddr, posAddr);
        }
        callGuest<void>(0x034cc278u, queryAddr, 2u);
    }

    const f32 zeroVal = Unit024b4bb4ReadF32(0x100c4f90u);
    if (!(dropDist > zeroVal)) {
        return;
    }

    dropDist *= Unit024b4bb4ReadF32(actor + 0x948u);
    if (useAltBody && callVtable<u32>(actor, 0xe8u, 0x744u) != 0u) {
        const u32 holdOwner = callVtable<u32>(actor, 0xe8u, 0x4a4u);
        if (holdOwner != 0u) {
            const f32 ox = Unit024b4bb4ReadF32(holdOwner + 0x200u);
            const f32 oy = Unit024b4bb4ReadF32(holdOwner + 0x210u);
            const f32 oz = Unit024b4bb4ReadF32(holdOwner + 0x220u);
            Unit024b4bb4WriteF32(posAddr, Unit024b4bb4ReadF32(posAddr) + (ox * extraOffset));
            Unit024b4bb4WriteF32(posAddr + 4u,
                                 Unit024b4bb4ReadF32(posAddr + 4u) + (oy * extraOffset));
            Unit024b4bb4WriteF32(posAddr + 8u,
                                 Unit024b4bb4ReadF32(posAddr + 8u) + (oz * extraOffset));
        }
    }

    const u32 entry = Unit024b4bb4GetParamEntry(actor);
    const bool skipTrail = (entry != 0u && readGuestU8(entry + 0x9cu) != 0u) ||
                           readGuestU32(actor + 0x940u) == 4u ||
                           (useAltBody && callVtable<u32>(actor, 0xe8u, 0x74cu) != 0u);
    if (!skipTrail) {
        const f32 radiusScale =
            flagA ? Unit024b4bb4ReadF32(0x100c5170u) : Unit024b4bb4ReadF32(0x100c5174u);
        const f32 paramVal =
            flagB ? Unit024b4bb4ReadF32(0x100c4fe8u) : Unit024b4bb4ReadF32(0x100c5178u);
        const u32 fxMgr = callGuest<u32>(0x036f3c04u, worldMgr);
        callGuest<void>(0x037004f0u, fxMgr, posAddr, 1u, 1u, 1u, dropDist * radiusScale, paramVal);
    }

    if (flagA) {
        extraOffset = Unit024b4bb4ReadF32(0x100c4f94u);
    }
    const f32 velX = Unit024b4bb4ReadF32(velAddr);
    const f32 velY = Unit024b4bb4ReadF32(velAddr + 4u);
    const f32 velZ = Unit024b4bb4ReadF32(velAddr + 8u);
    Unit024b4bb4WriteF32(posAddr, Unit024b4bb4ReadF32(posAddr) + (velX * extraOffset));
    Unit024b4bb4WriteF32(posAddr + 4u, Unit024b4bb4ReadF32(posAddr + 4u) + (velY * extraOffset));
    Unit024b4bb4WriteF32(posAddr + 8u, Unit024b4bb4ReadF32(posAddr + 8u) + (velZ * extraOffset));

    dropDist *= Unit024b4bb4ReadF32(flagA ? 0x100c517cu : 0x100c5180u);
    if (callVtable<u32>(actor, 0xe8u, 0x74cu) != 0u) {
        if (targetBody == 0u) {
            dropDist = Unit024b4bb4ReadF32(0x100c50a0u);
        } else {
            Unit024b4bb4BroadcastRawVec3(boxAddr, initMinBits);
            Unit024b4bb4BroadcastRawVec3(boxAddr + 12u, initMaxBits);
            callGuest<void>(0x0348c6c4u, targetBody, boxAddr);
            const f32 midX =
                (Unit024b4bb4ReadF32(boxAddr) + Unit024b4bb4ReadF32(boxAddr + 12u)) * half;
            const f32 midY =
                (Unit024b4bb4ReadF32(boxAddr + 4u) + Unit024b4bb4ReadF32(boxAddr + 16u)) * half;
            const f32 maxZ = Unit024b4bb4ReadF32(boxAddr + 20u);
            const f32 midZ = (Unit024b4bb4ReadF32(boxAddr + 8u) + maxZ) * half;
            Unit024b4bb4WriteF32(tmpVecAddr, midX - midX);
            Unit024b4bb4WriteF32(tmpVecAddr + 4u, midY - midY);
            Unit024b4bb4WriteF32(tmpVecAddr + 8u, maxZ - midZ);
            const f32 extentLen = callGuest<f32>(0x03c6fcf0u, tmpVecAddr) + half;
            const f32 scaledX = velX * extentLen;
            const f32 scaledY = velY * extentLen;
            const f32 scaledZ = velZ * extentLen;
            callGuest<void>(0x0348c7d0u, targetBody, boxAddr);
            const f32 centerX =
                (Unit024b4bb4ReadF32(boxAddr) + Unit024b4bb4ReadF32(boxAddr + 12u)) * half;
            const f32 centerY =
                (Unit024b4bb4ReadF32(boxAddr + 4u) + Unit024b4bb4ReadF32(boxAddr + 16u)) * half;
            const f32 centerZ =
                (Unit024b4bb4ReadF32(boxAddr + 8u) + Unit024b4bb4ReadF32(boxAddr + 20u)) * half;
            Unit024b4bb4WriteF32(posAddr, centerX + scaledX);
            Unit024b4bb4WriteF32(posAddr + 4u, centerY + scaledY);
            Unit024b4bb4WriteF32(posAddr + 8u, centerZ + scaledZ);
        }
    }

    const u32 fxMgr = callGuest<u32>(0x036f3c04u, worldMgr);
    callGuest<void>(0x036ff498u, fxMgr, posAddr, dropDist, zeroVal);
}

void updateWeaponAnimState(u8* statePtr) {
    const u32 state = toGuestAddr(statePtr);
    const u32 actor = readGuestU32(state);
    if (actor == 0u) {
        return;
    }

    const u32 actorAnimCtrl = readGuestU32(actor + 0x394u);
    const u32 owner = callVtable<u32>(actor, 0xe8u, 0x4a4u);

    botw::GuestLocal<std::array<u8, 176>> stackFrame{};
    const u32 baseAddr = toGuestAddr(stackFrame.ptr()->data());
    const u32 strAAddr = baseAddr + 8u;
    const u32 strBAddr = baseAddr + 16u;
    const u32 pairAAddr = baseAddr + 40u;
    const u32 pairBAddr = baseAddr + 48u;
    const u32 curStrAddr = baseAddr + 56u;
    const u32 cmpStrAddr = baseAddr + 80u;
    const u32 nulChar = readGuestU8(0x10263a00u);

    bool useDefaultMode = true;
    if (owner != 0u && readGuestU8(state + 13u) != 0u) {
        if (callGuest<u32>(0x03396334u, owner) != 0u) {
            useDefaultMode = false;
        } else {
            const u32 ownerStr = callGuest<u32>(0x03798bf0u, owner);
            writeGuestU32(cmpStrAddr, 0x100c518cu);
            writeGuestU32(cmpStrAddr + 4u, 0x10263910u);
            if (Unit024b4bb4SafeStrEq(ownerStr, cmpStrAddr, static_cast<u8>(nulChar)) ||
                callVtable<u32>(actor, 0xe8u, 0x70cu) != 0u ||
                callGuest<u32>(0x0339488cu, actor + 0x610u, 0xbc723f22u) != 0u ||
                callVtable<u32>(actor, 0xe8u, 0x474u) != 0u) {
                useDefaultMode = false;
            }
        }
    }

    const f32 blendTime = Unit024b4bb4ReadF32(0x100c4f98u);
    const u32 curActor = readGuestU32(state);

    if (useDefaultMode) {
        const u32 entry = Unit024b4bb4GetParamEntry(curActor);
        if (entry != 0u && readGuestU8(entry + 0x148u) != 0u &&
            ((Unit024b4bb4ReadU16(curActor + 0xa14u) >> 1u) & 1u) == 0u) {
            writeGuestU32(strAAddr, 0x100c5184u);
            writeGuestU32(strAAddr + 4u, 0x10263910u);
            if (callGuest<u32>(0x0370d704u, actorAnimCtrl, strAAddr) != 0u) {
                const u32 activeStr = callGuest<u32>(0x0370e458u, actorAnimCtrl, 0u, 0u);
                writeGuestU32(curStrAddr, 0x100c5184u);
                writeGuestU32(curStrAddr + 4u, 0x10263910u);
                if (!Unit024b4bb4SafeStrEq(activeStr, curStrAddr, static_cast<u8>(nulChar))) {
                    writeGuestU32(strBAddr, 0x100c5184u);
                    writeGuestU32(strBAddr + 4u, 0x10263910u);
                    Unit024b4bb4PlayAnim(actorAnimCtrl, strBAddr, blendTime);
                }
                writeGuestU8(state + 12u, 1u);
                return;
            }
        }

        if (readGuestU8(state + 12u) == 0u) {
            writeGuestU32(strAAddr, 0x100c5188u);
            writeGuestU32(strAAddr + 4u, 0x10263910u);
            if (callGuest<u32>(0x0370d704u, actorAnimCtrl, strAAddr) != 0u) {
                writeGuestU32(strBAddr, 0x100c5188u);
                writeGuestU32(strBAddr + 4u, 0x10263910u);
                Unit024b4bb4PlayAnim(actorAnimCtrl, strBAddr, blendTime);
            } else {
                callGuest<void>(0x0370d910u, actorAnimCtrl, 0u, 0u, 1u);
            }
            writeGuestU8(state + 12u, 1u);
        }
        return;
    }

    if (callVtable<u32>(curActor, 0xe8u, 0x4ccu) != 0u) {
        writeGuestU32(strAAddr, 0x100c5184u);
        writeGuestU32(strAAddr + 4u, 0x10263910u);
        if (callGuest<u32>(0x0370d704u, actorAnimCtrl, strAAddr) != 0u) {
            const u32 activeStr = callGuest<u32>(0x0370e458u, actorAnimCtrl, 0u, 0u);
            writeGuestU32(curStrAddr, 0x100c5184u);
            writeGuestU32(curStrAddr + 4u, 0x10263910u);
            if (!Unit024b4bb4SafeStrEq(activeStr, curStrAddr, static_cast<u8>(nulChar))) {
                writeGuestU8(state + 12u, 0u);
                writeGuestU32(strBAddr, 0x100c5184u);
                writeGuestU32(strBAddr + 4u, 0x10263910u);
                Unit024b4bb4PlayAnim(actorAnimCtrl, strBAddr, blendTime);
            }
        }
        return;
    }

    const u32 ownerAnimCtrl = readGuestU32(owner + 0x394u);
    const s32 outerStart = (callVtable<u32>(readGuestU32(state), 0xe8u, 0x70cu) != 0u) ? 3 : 2;
    const u8 loopNulChar = readGuestU8(0x10263a00u);
    bool matchedSavedSlot = false;

    for (s32 outerIdx = outerStart; outerIdx >= 0; --outerIdx) {
        for (s32 innerIdx = 2; innerIdx >= 0; --innerIdx) {
            writeGuestU32(pairAAddr, readGuestU32(0x100c4a58u));
            writeGuestU32(pairAAddr + 4u, readGuestU32(0x100c4a5cu));
            bool slotValid = true;
            if (callGuest<u32>(0x03712d8cu, ownerAnimCtrl, static_cast<u32>(outerIdx),
                               static_cast<u32>(innerIdx), pairAAddr) == 0u) {
                writeGuestU32(pairBAddr, readGuestU32(0x100c4a70u));
                writeGuestU32(pairBAddr + 4u, readGuestU32(0x100c4a74u));
                if (callGuest<u32>(0x0370f324u, ownerAnimCtrl, 0x53u, 0u,
                                   static_cast<u32>(outerIdx), static_cast<u32>(innerIdx),
                                   pairBAddr, 1u) == 0u) {
                    const u32 slotName =
                        callGuest<u32>(0x0370e458u, ownerAnimCtrl, static_cast<u32>(outerIdx),
                                       static_cast<u32>(innerIdx));
                    writeGuestU32(strAAddr, 0x100c519cu);
                    writeGuestU32(strAAddr + 4u, 0x10263910u);
                    if (!Unit024b4bb4SafeStrEq(slotName, strAAddr, loopNulChar)) {
                        slotValid = false;
                    }
                }
            }

            if (!slotValid) {
                continue;
            }

            if (readGuestU32(state + 8u) == static_cast<u32>(outerIdx) &&
                readGuestU32(state + 4u) == static_cast<u32>(innerIdx)) {
                matchedSavedSlot = true;
            }

            const u32 animStr = callGuest<u32>(
                0x0370e458u, ownerAnimCtrl, static_cast<u32>(outerIdx), static_cast<u32>(innerIdx));
            bool isSpecialName = false;
            if (callVtable<u32>(readGuestU32(state), 0xe8u, 0x70cu) != 0u) {
                writeGuestU32(cmpStrAddr, 0x100c51d8u);
                writeGuestU32(cmpStrAddr + 4u, 0x10263910u);
                if (Unit024b4bb4SafeStrEq(animStr, cmpStrAddr, loopNulChar)) {
                    isSpecialName = true;
                } else {
                    writeGuestU32(cmpStrAddr, 0x100c51bcu);
                    writeGuestU32(cmpStrAddr + 4u, 0x10263910u);
                    if (Unit024b4bb4SafeStrEq(animStr, cmpStrAddr, loopNulChar)) {
                        isSpecialName = true;
                    } else {
                        writeGuestU32(cmpStrAddr, 0x100c51acu);
                        writeGuestU32(cmpStrAddr + 4u, 0x10263910u);
                        if (Unit024b4bb4SafeStrEq(animStr, cmpStrAddr, loopNulChar)) {
                            isSpecialName = true;
                        }
                    }
                }
            }

            if (isSpecialName && readGuestU32(readGuestU32(state) + 0x768u) != 1u) {
                continue;
            }
            if (callGuest<u32>(0x0370d704u, actorAnimCtrl, animStr) == 0u) {
                continue;
            }

            if (callGuest<u32>(0x03396334u, owner) != 0u &&
                callVtable<u32>(readGuestU32(state), 0xe8u, 0x754u) != 0u) {
                Unit024b4bb4EnsureGlobalType(0x10486320u, 0x10486324u, 0x100c4d58u);
                const bool hasOwnerFlag = callVtable<u32>(owner, 0xe8u, 0xcu, 0x10486324u) != 0u &&
                                          ((readGuestU32(owner + 0x8e0u) >> 23u) & 1u) != 0u;
                const u32 activeStr = callGuest<u32>(0x0370e458u, actorAnimCtrl, 0u, 0u);
                writeGuestU32(curStrAddr, 0x100c5188u);
                writeGuestU32(curStrAddr + 4u, 0x10263910u);
                if (hasOwnerFlag) {
                    if (Unit024b4bb4SafeStrEq(activeStr, curStrAddr, loopNulChar)) {
                        return;
                    }
                } else if (Unit024b4bb4SafeStrEq(activeStr, curStrAddr, loopNulChar)) {
                    writeGuestU32(cmpStrAddr, 0x100c51c8u);
                    writeGuestU32(cmpStrAddr + 4u, 0x10263910u);
                    if (Unit024b4bb4SafeStrEq(animStr, cmpStrAddr, loopNulChar)) {
                        return;
                    }
                }
            }

            writeGuestU32(state + 4u, static_cast<u32>(innerIdx));
            writeGuestU8(state + 12u, 0u);
            writeGuestU32(state + 8u, static_cast<u32>(outerIdx));
            Unit024b4bb4PlayAnim(actorAnimCtrl, animStr, blendTime);
            return;
        }
    }

    if (readGuestU8(state + 12u) == 0u &&
        callVtable<u32>(readGuestU32(state), 0xe8u, 0x70cu) == 0u) {
        bool shouldReset = true;
        if (!matchedSavedSlot &&
            callGuest<u32>(0x0370e3bcu, ownerAnimCtrl, readGuestU32(state + 8u),
                           readGuestU32(state + 4u)) == 0u) {
            const u32 activeStr = callGuest<u32>(0x0370e458u, actorAnimCtrl, 0u, 0u);
            writeGuestU32(curStrAddr, 0x100c5184u);
            writeGuestU32(curStrAddr + 4u, 0x10263910u);
            shouldReset = Unit024b4bb4SafeStrEq(activeStr, curStrAddr, loopNulChar);
        }

        if (shouldReset) {
            writeGuestU32(strAAddr, 0x100c5188u);
            writeGuestU32(strAAddr + 4u, 0x10263910u);
            if (callGuest<u32>(0x0370d704u, actorAnimCtrl, strAAddr) != 0u) {
                writeGuestU32(strBAddr, 0x100c5188u);
                writeGuestU32(strBAddr + 4u, 0x10263910u);
                Unit024b4bb4PlayAnim(actorAnimCtrl, strBAddr, blendTime);
            } else {
                callGuest<void>(0x0370d910u, actorAnimCtrl, 0u, 0u, 1u);
            }
            writeGuestU8(state + 12u, 1u);
        }
    }
}

void refreshWeaponUiFlags(u8* actorPtr) {
    const u32 actor = toGuestAddr(actorPtr);
    const u8 nulChar = readGuestU8(0x10263a00u);

    botw::GuestLocal<std::array<u8, 64>> stackFrame{};
    const u32 baseAddr = toGuestAddr(stackFrame.ptr()->data());
    const u32 strAAddr = baseAddr + 8u;
    const u32 strBAddr = baseAddr + 16u;
    const u32 itemAAddr = baseAddr + 24u;
    const u32 itemBAddr = baseAddr + 36u;

    const bool hasOwnerCheck =
        callVtable<u32>(actor, 0xe8u, 0x4ecu) != 0u ||
        callGuest<u32>(0x033be418u, callVtable<u32>(actor, 0xe8u, 0x4a4u)) != 0u;
    if (!hasOwnerCheck || callVtable<u32>(actor, 0xe8u, 0x4ccu) == 0u) {
        Unit024b4bb4WriteU16(actor + 0xa16u, 0u);
        if (callVtable<u32>(actor, 0xe8u, 0x754u) == 0u) {
            return;
        }
        writeGuestU32(strBAddr, 0x10263a00u);
        writeGuestU32(strBAddr + 4u, 0x10263910u);
        const u32 owner = callVtable<u32>(actor, 0xe8u, 0x4a4u);
        Unit024b4bb4EnsureGlobalType(0x10486320u, 0x10486324u, 0x100c4d58u);
        if (owner == 0u || callVtable<u32>(owner, 0xe8u, 0xcu, 0x10486324u) == 0u) {
            return;
        }
        writeGuestU8(itemBAddr, 0u);
        writeGuestU32(itemBAddr + 4u, 0u);
        writeGuestU8(itemBAddr + 8u, 0u);
        callVtable<void>(owner, 0xe8u, 0x8acu, itemBAddr, 1u);
        const u32 namePtr = callGuest<u32>(0x030e0578u, itemBAddr);
        callGuest<void>(0x030b0cb8u, strBAddr, namePtr);
        if (!Unit024b4bb4SafeStrEq(actor + 0xa20u, strBAddr, nulChar)) {
            Unit024b4bb4WriteU16(actor + 0xa16u,
                                 static_cast<u16>(Unit024b4bb4ReadU16(actor + 0xa16u) | 1u));
        }
        callGuest<void>(0x030b0cb8u, actor + 0xa20u, strBAddr);
        callGuest<void>(0x031f9d70u, itemBAddr, 2u);
        return;
    }

    if (callVtable<u32>(actor, 0xe8u, 0x75cu) != 0u ||
        callVtable<u32>(actor, 0xe8u, 0x754u) != 0u) {
        writeGuestU32(strAAddr, 0x10263a00u);
        writeGuestU32(strAAddr + 4u, 0x10263910u);
        const u32 owner = callVtable<u32>(actor, 0xe8u, 0x4a4u);
        Unit024b4bb4EnsureGlobalType(0x10486330u, 0x10486334u, 0x100c4d48u);
        if (owner != 0u && callVtable<u32>(owner, 0xe8u, 0xcu, 0x10486334u) != 0u) {
            writeGuestU8(itemAAddr, 0u);
            writeGuestU32(itemAAddr + 4u, 0u);
            writeGuestU8(itemAAddr + 8u, 0u);
            const u32 info = callVtable<u32>(owner, 0xe8u, 0x314u);
            if (callGuest<u32>(0x0378da88u, info) != 0u) {
                if (readGuestU32(info + 4u) == 0xffffffffu) {
                    callGuest<void>(0x031f9dc0u, itemAAddr, 0u);
                } else {
                    const u32 lockTarget = callGuest<u32>(0x0378d87cu, readGuestU32(info));
                    const u32 itemObj =
                        callGuest<u32>(0x0378d8dcu, readGuestU32(info), readGuestU32(info + 4u),
                                       readGuestU8(info + 8u));
                    if (itemObj != 0u) {
                        Unit024b4bb4EnsureGlobalType(0x10485cd8u, 0x10485cdcu, 0x100c4bf8u);
                        const u32 resolved =
                            (callVtable<u32>(itemObj, 0xe8u, 0xcu, 0x10485cdcu) != 0u) ? itemObj
                                                                                       : 0u;
                        callGuest<void>(0x031f9dc0u, itemAAddr, resolved);
                    }
                    if (lockTarget != 0u) {
                        callGuest<void>(0x030bb69cu, lockTarget);
                    }
                }
            }
            const u32 namePtr = callGuest<u32>(0x030e0578u, itemAAddr);
            callGuest<void>(0x030b0cb8u, strAAddr, namePtr);
            if (!Unit024b4bb4SafeStrEq(actor + 0xa18u, strAAddr, nulChar)) {
                Unit024b4bb4WriteU16(actor + 0xa16u,
                                     static_cast<u16>(Unit024b4bb4ReadU16(actor + 0xa16u) | 1u));
            }
            callGuest<void>(0x030b0cb8u, actor + 0xa18u, strAAddr);
            if (callVtable<u32>(actor, 0xe8u, 0x71cu) == 0u) {
                const bool flagSet = callGuest<u32>(0x033ba664u, itemAAddr) != 0u;
                Unit024b4bb4UpdateFlagBit(actor, 0x10u, flagSet);
            }
            callGuest<void>(0x031f9d70u, itemAAddr, 2u);
        }
    } else if (callVtable<u32>(actor, 0xe8u, 0x744u) != 0u ||
               callVtable<u32>(actor, 0xe8u, 0x73cu) != 0u) {
        const bool flagSet = callVtable<u32>(actor, 0xe8u, 0x4d4u) != 0u;
        Unit024b4bb4UpdateFlagBit(actor, 0x02u, flagSet);
    } else if (callVtable<u32>(actor, 0xe8u, 0x74cu) != 0u) {
        const bool flag4 = callVtable<u32>(actor, 0xe8u, 0x4dcu) != 0u;
        Unit024b4bb4UpdateFlagBit(actor, 0x04u, flag4);
        const bool flag2 = callVtable<u32>(actor, 0xe8u, 0x4d4u) != 0u;
        Unit024b4bb4UpdateFlagBit(actor, 0x02u, flag2);
    }

    if (callVtable<u32>(actor, 0xe8u, 0x71cu) != 0u) {
        return;
    }
    const bool flag8 = callVtable<u32>(actor, 0xe8u, 0x4e4u) != 0u;
    Unit024b4bb4UpdateFlagBit(actor, 0x08u, flag8);
}

BOTW_EXPORT(0x0249bd7c, &constructWeaponActor);
BOTW_EXPORT(0x0249e400, &matchesWeaponTagList);
BOTW_EXPORT(0x024a80c0, &initWeaponComponents);
BOTW_EXPORT(0x024a9160, &updateWeaponVelocityScale);
BOTW_EXPORT(0x024aaab4, &applyWeaponDropImpulse);
BOTW_EXPORT(0x024ab744, &updateWeaponAnimState);
BOTW_EXPORT(0x024ad31c, &refreshWeaponUiFlags);

} // namespace uking
