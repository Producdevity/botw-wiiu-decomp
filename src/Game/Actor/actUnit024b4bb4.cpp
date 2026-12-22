// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include <array>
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

BOTW_EXPORT(0x0249e400, &matchesWeaponTagList);
BOTW_EXPORT(0x024a80c0, &initWeaponComponents);

} // namespace uking
