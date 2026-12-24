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
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;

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

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline u32 guestAddrOf(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return *ptr;
#else
    (void)ptr;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
#else
    (void)ptr;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
#else
    (void)ptr;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
#else
    (void)ptr;
    return 0;
#endif
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
#else
    (void)ptr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

[[maybe_unused]] inline void writeU8(u8* ptr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *ptr = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u16>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u32>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<s32>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<f32>*>(ptr) = val;
#else
    (void)ptr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writePtr(u8* ptr, const u8* val) { writeU32(ptr, guestAddrOf(val)); }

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

[[maybe_unused]] inline void initSafeString(u8* str, u32 cstrAddr) {
    writeU32(str + 0x00u, cstrAddr);
    writeU32(str + 0x04u, kSafeStringVtblAddr);
}

[[maybe_unused]] inline void initBufferedSafeString(u8* buf, u32 cap, u32 finalVtblAddr) {
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, kBufferedSafeStringVtblAddr);
    writeU32(buf + 0x08u, cap);
    callVoid(0x030b0fbcu, buf);
    writeU8(readPtr(buf + 0x00u), readGuestU8(kNullCharAddr));
    writeU32(buf + 0x04u, finalVtblAddr);
}

[[maybe_unused]] inline void ensureActorLinkRtti(u32 strAddr) {
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, strAddr);
    }
}

[[maybe_unused]] inline void ensureRttiInit(u32 flagAddr, u32 slotAddr, u32 strAddr) {
    if (readGuestU32(flagAddr) == 0u) {
        writeGuestU32(flagAddr, 1u);
        writeGuestU32(slotAddr, strAddr);
    }
}

[[maybe_unused]] inline u8* resolveActorHandleFromLink3(u8* outHandle, const u8* link3Words,
                                                        u32 rttiStrAddr, s32* outCreated) {
    writeU8(outHandle + 0x00u, 0u);
    writeU32(outHandle + 0x04u, 0u);
    writeU8(outHandle + 0x08u, 0u);
    if (outCreated != nullptr) {
        *outCreated = 0;
    }

    if (readS32(link3Words + 0x04u) == -1) {
        u8* const res = callPtr(0x031f9dc0u, outHandle, nullptr);
        if (outCreated != nullptr) {
            *outCreated = (res != nullptr) ? 1 : 0;
        }
        return nullptr;
    }

    u8* const lock = callPtr(0x0378d87cu, readU32(link3Words + 0x00u));
    u8* actor = callPtr(0x0378d8dcu, readU32(link3Words + 0x00u), readU32(link3Words + 0x04u),
                        readU8(link3Words + 0x08u));
    u8* res = nullptr;
    if (actor != nullptr) {
        ensureActorLinkRtti(rttiStrAddr);
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            actor = nullptr;
        }
        res = callPtr(0x031f9dc0u, outHandle, actor);
    }
    if (outCreated != nullptr) {
        *outCreated = (res != nullptr) ? 1 : 0;
    }
    return lock;
}

[[maybe_unused]] inline u8* getSystemWindowAt(u8* mgr, u32 idx) {
    u8* entries = readPtr(mgr + 0x18u);
    if (idx < readU32(mgr + 0x14u)) {
        entries += idx * 4u;
    }
    return readPtr(entries);
}

} // namespace

namespace uking::ui {

void updateBonusEffectDisplay_02ed8cd4(u8* widget) {
    ensureRttiInit(0x10486624u, 0x10491878u, 0x1021e60cu);
    u8* const itemData = readPtr(widget + 0x08u);
    if (itemData == nullptr || vcallAt<s32>(itemData, 0x3cu, 0x0cu, guestPtr(0x10491878u)) == 0 ||
        itemData == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x48>> stackBuf;
    u8* const stack = stackBuf.ptr()->data();
    u8* const primaryEffect = readPtr(itemData + 0x40u);
    if (primaryEffect == nullptr) {
        u8* const secondaryEffect = readPtr(itemData + 0x44u);
        if (secondaryEffect == nullptr) {
            return;
        }
        u8* const nameBuf = stack + 0x20u;
        u8* const tmpStr = stack + 0x00u;
        callVoid(0x03a38bf4u, nameBuf);
        initSafeString(tmpStr, readU32(secondaryEffect + 0x08u));
        callVoid(0x03083a6cu, tmpStr, nameBuf);
        initSafeString(tmpStr, 0x1021f580u);
        callVoid(0x03082d88u, readPtr(widget + 0x00u), tmpStr, nameBuf);
        u8* const gaugePane = readPtr(widget + 0x1cu);
        if (gaugePane != nullptr) {
            const s32 level = readS32(secondaryEffect + 0x04u);
            vcallAt<void>(gaugePane, 0x14u, 0xbcu, static_cast<f32>(static_cast<f64>(level)));
            u8* const labelStr = stack + 0x28u;
            initSafeString(labelStr, 0x1021f5b0u);
            callVoid(0x03082f40u, readPtr(widget + 0x00u), labelStr, guestPtr(0x1021f568u));
        }
        return;
    }

    u8* const nameBuf = stack + 0x18u;
    u8* const tmpStr = stack + 0x00u;
    callVoid(0x03a38bf4u, nameBuf);
    initSafeString(tmpStr, readU32(primaryEffect + 0x08u));
    callVoid(0x03083a6cu, tmpStr, nameBuf);
    initSafeString(tmpStr, 0x1021f580u);
    callVoid(0x03082d88u, readPtr(widget + 0x00u), tmpStr, nameBuf);

    u8* const gaugePane = readPtr(widget + 0x1cu);
    if (gaugePane == nullptr) {
        return;
    }

    s32 level = readS32(primaryEffect + 0x04u);
    vcallAt<void>(gaugePane, 0x14u, 0xbcu, static_cast<f32>(static_cast<f64>(level)));

    if (readGuestU32(0x1052dafcu) == 0u) {
        writeGuestU32(0x1052dafcu, 1u);
        static constexpr std::array<u32, 8> kLabelAddrs = {
            0x1021f558u, 0x1021f58cu, 0x1021f570u, 0x1021f560u,
            0x1021f578u, 0x1021f598u, 0x1021f570u, 0x1021f5a4u,
        };
        for (u32 i = 0u; i < 8u; ++i) {
            writeGuestU32(0x1052d550u + i * 8u, kLabelAddrs[i]);
            writeGuestU32(0x1052d554u + i * 8u, kSafeStringVtblAddr);
        }
        callVoid(0x0420ce6cu, guestPtr(0x10469ae8u));
    }

    u8* const labelStr = stack + 0x20u;
    initSafeString(labelStr, 0x1021f5b0u);
    if (level < 0) {
        callVoid(0x03082e18u, readPtr(widget + 0x00u), labelStr, guestPtr(0x1052d550u));
        return;
    }
    if (7 < level) {
        level = 7;
    }
    callVoid(0x03082e18u, readPtr(widget + 0x00u), labelStr,
             guestPtr(0x1052d550u + static_cast<u32>(level) * 8u));
}

void sendActorLinkMessageAndClear_02b7db0c(u8* actor, u32 linkKey, u32 msgArg0, u32 msgArg1,
                                           u32 msgArg2, s32 keepLink) {
    ensureRttiInit(0x104867bcu, 0x104867b8u, 0x101b0960u);
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x104867b8u)) == 0 ||
        actor == nullptr) {
        return;
    }

    u8* const link = callPtr(0x031271f0u, actor + 0xbf0u, linkKey);
    if (callS32(0x0378da88u, link) == 0) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x20>> handleBuf;
    u8* const handle1 = handleBuf.ptr()->data();
    u8* const handle2 = handle1 + 0x0cu;

    u8* const lock1 = resolveActorHandleFromLink3(handle1, link, 0x101b0918u, nullptr);
    if (lock1 != nullptr) {
        callVoid(0x030bb69cu, lock1);
    }
    callVoid(0x030e0e24u, handle1, msgArg0, msgArg1, msgArg2, 0u, 1u, 2u, 0xffffffffu);

    u8* const lock2 = resolveActorHandleFromLink3(handle2, link, 0x101b0918u, nullptr);
    if (lock2 != nullptr) {
        callVoid(0x030bb69cu, lock2);
    }
    callVoid(0x02af79b0u, handle2, actor);

    if (keepLink != 0) {
        callVoid(0x031271a8u, actor + 0xbf0u, linkKey);
    }
    callVoid(0x031f9d70u, handle2, 2u);
    callVoid(0x031f9d70u, handle1, 2u);
}

u32 checkWeaponActorQueryMatch_02b8ada8(u8* query, u8* param) {
    ensureRttiInit(0x104865b4u, 0x10486c48u, 0x101b162cu);
    if (param == nullptr || vcallAt<s32>(param, 0x00u, 0x0cu, guestPtr(0x10486c48u)) == 0 ||
        param == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x10>> handleBuf;
    u8* const handle = handleBuf.ptr()->data();
    u8* const lock = resolveActorHandleFromLink3(handle, param + 0x04u, 0x101b161cu, nullptr);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }

    ensureRttiInit(0x104868f4u, 0x104868f8u, 0x101b164cu);
    u8* const resolved = readPtr(handle + 0x04u);
    if (resolved == nullptr || vcallAt<s32>(resolved, 0xe8u, 0x0cu, guestPtr(0x104868f8u)) == 0 ||
        resolved == nullptr || (readU8(query + 0x14u) != 0u && callS32(0x0202d128u, handle) == 0) ||
        (readU8(query + 0x15u) != 0u && callS32(0x0202d224u, handle) != 0)) {
        callVoid(0x031f9d70u, handle, 2u);
        return 0u;
    }

    callVoid(0x031f9d70u, handle, 2u);
    return 1u;
}

void formatTimeCounterText_03084144(u8* target, u8* pane, s32 mode, s32 seconds, s32 subSeconds) {
    botw::GuestLocal<std::array<u8, 0x30>> strBuf;
    u8* const str = strBuf.ptr()->data();
    initBufferedSafeString(str, 0x20u, 0x1025d838u);

    if (mode == 0) {
        callVoid(0x030b0e10u, str, guestPtr(0x1025de5cu), seconds);
    } else if (mode == 1) {
        if (5999 < seconds) {
            seconds = 5999;
            if (-1 < subSeconds) {
                subSeconds = 99;
            }
        }
        vcallAt<void>(guestPtr(0x105491dcu), 0x04u, 0x1cu);
        callVoid(0x030b0e10u, str, guestPtr(0x1025de68u), seconds / 60, readGuestPtr(0x105491dcu),
                 seconds % 60);
    } else if (mode == 2) {
        if (359999 < seconds) {
            seconds = 359999;
            if (-1 < subSeconds) {
                subSeconds = 99;
            }
        }
        const s32 hours = seconds / 3600;
        const s32 rem = seconds % 3600;
        const s32 mins = rem / 60;
        const s32 secs = rem % 60;
        vcallAt<void>(guestPtr(0x105491dcu), 0x04u, 0x1cu);
        u8* const sep1 = readGuestPtr(0x105491dcu);
        vcallAt<void>(guestPtr(0x105491dcu), 0x04u, 0x1cu);
        u8* const sep2 = readGuestPtr(0x105491dcu);
        callVoid(0x030b0e10u, str, guestPtr(0x1025de74u), hours, sep1, mins, sep2, secs);
    }

    if (-1 < subSeconds) {
        const u32 unitStr = callU32(0x0308405cu, 1u);
        callVoid(0x030b0f34u, str, guestPtr(0x1025de60u), unitStr, subSeconds);
    }
    callVoid(0x03082e18u, target, pane, str);
}

void buildItemStatusInfo_03087758(u8* item, u8* outInfo) {
    writeU32(outInfo + 0x00u, readU32(item + 0x10u));
    callVoid(0x0249c700u, outInfo + 0x08u, item);

    u8* const pouchMgr = readGuestPtr(0x1046ca84u);
    if (pouchMgr == nullptr) {
        return;
    }

    const s32 itemType = readS32(item + 0x08u);
    s32 value = 0;
    u32 flags = 0u;

    if (itemType == 3) {
        vcallAt<void>(item + 0x18u, 0x04u, 0x1cu);
        value = callS32(0x0310d504u, pouchMgr, readPtr(item + 0x18u));
        s32 bonus = 0;
        if ((readU32(outInfo + 0x08u) & 0x100u) != 0u) {
            bonus = readS32(outInfo + 0x0cu);
        }
        value += bonus;
        flags = readU32(outInfo + 0x08u);
        writeS32(outInfo + 0x04u, value);
    } else if (callS32(0x03084824u, item) == 0) {
        if (callS32(0x02b71a98u, item + 0x18u) == 0) {
            vcallAt<void>(item + 0x18u, 0x04u, 0x1cu);
            value = callS32(0x0310d4f0u, pouchMgr, readPtr(item + 0x18u));
        } else {
            value = (readU8(readGuestPtr(0x1046378cu) + 0xd9au) != 0u) ? 99999 : 1;
        }
        flags = readU32(outInfo + 0x08u);
        writeS32(outInfo + 0x04u, value);
    } else {
        const s32 arrowKind = callS32(0x03084840u, item);
        if (arrowKind == 1) {
            flags = readU32(outInfo + 0x08u);
            value = 0;
            writeS32(outInfo + 0x04u, 0);
        } else {
            vcallAt<void>(item + 0x18u, 0x04u, 0x1cu);
            if (arrowKind == 2) {
                value = callS32(0x0310d738u, pouchMgr, readPtr(item + 0x18u));
                flags = readU32(outInfo + 0x08u);
                writeS32(outInfo + 0x04u, value);
            } else {
                const s32 baseVal = callS32(0x0310d4f0u, pouchMgr, readPtr(item + 0x18u));
                const s32 extraVal = callS32(0x02e1a1b0u, 0u);
                flags = readU32(outInfo + 0x08u);
                value = baseVal + extraVal;
                writeS32(outInfo + 0x04u, value);
            }
        }
    }

    s32 addVal = 0;
    if ((flags & 1u) != 0u) {
        addVal = readS32(outInfo + 0x0cu);
    }
    writeS32(outInfo + 0x04u, value + addVal);

    if (itemType == 1) {
        const u32 curFlags = readU32(outInfo + 0x08u);
        if (((curFlags >> 4) & 1u) == 0u) {
            writeU32(outInfo + 0x10u, callU32(0x03087670u, item + 0x18u));
        } else {
            u32 bonusIcon = 0u;
            if ((curFlags & 0x10u) != 0u) {
                bonusIcon = readU32(outInfo + 0x0cu);
            }
            writeU32(outInfo + 0x10u, bonusIcon);
        }
    }
}

u8* allocFromUiHeap_030a76c4(u8* heap, u32 size, s32 alignment) {
    u8* const mgr = readGuestPtr(0x1046c8b0u);
    const u32 minSize = (size < 4u) ? 4u : size;
    const u32 signMask = static_cast<u32>(alignment >> 31);
    const u32 absAlign = (static_cast<u32>(alignment) ^ signMask) - signMask;
    if (((absAlign - 1u) & absAlign) != 0u) {
        if (mgr != nullptr) {
            u8* const handler = readPtr(mgr + 0x08u);
            if (handler != nullptr) {
                botw::GuestLocal<std::array<u8, 0x18>> errBuf;
                u8* const err = errBuf.ptr()->data();
                writePtr(err + 0x00u, heap);
                writeU32(err + 0x04u, size);
                writeS32(err + 0x08u, alignment);
                writeU32(err + 0x0cu, 0u);
                writeS32(err + 0x10u, alignment);
                vcallAt<void>(handler, 0x00u, 0x0cu, err);
                return nullptr;
            }
        }
        return nullptr;
    }

    const u32 alignedSize = (minSize + 3u) & 0xfffffffcu;
    if (alignedSize < size) {
        if (readGuestPtr(0x1046c8b0u) != nullptr) {
            u8* const handler = readPtr(readGuestPtr(0x1046c8b0u) + 0x08u);
            if (handler != nullptr) {
                botw::GuestLocal<std::array<u8, 0x18>> errBuf;
                u8* const err = errBuf.ptr()->data();
                writePtr(err + 0x00u, heap);
                writeU32(err + 0x04u, size);
                writeS32(err + 0x08u, alignment);
                writeU32(err + 0x0cu, alignedSize);
                writeS32(err + 0x10u, alignment);
                vcallAt<void>(handler, 0x00u, 0x0cu, err);
            }
        }
        return nullptr;
    }

    u8* lock = nullptr;
    if ((readU16(heap + 0x90u) & 1u) != 0u) {
        lock = heap + 0x54u;
        callVoid(0x030bb668u, lock);
    }

    s32 byteAlign = static_cast<s32>(static_cast<u32>(alignment) * readU32(heap + 0x50u));
    u8* header = nullptr;
    if (byteAlign < 0) {
        byteAlign = -byteAlign;
        if (byteAlign < 5) {
            header = callPtr(0x030a7314u, heap, alignedSize);
        } else {
            header = callPtr(0x030a754cu, heap, alignedSize, byteAlign);
        }
    } else if (byteAlign < 5) {
        header = callPtr(0x030a6e70u, heap, alignedSize);
    } else {
        header = callPtr(0x030a708cu, heap, alignedSize, byteAlign);
    }

    u8* result = nullptr;
    if (header == nullptr) {
        if (mgr != nullptr) {
            u8* const handler = readPtr(mgr + 0x08u);
            if (handler != nullptr) {
                botw::GuestLocal<std::array<u8, 0x18>> errBuf;
                u8* const err = errBuf.ptr()->data();
                writePtr(err + 0x00u, heap);
                writeU32(err + 0x04u, size);
                writeS32(err + 0x08u, alignment);
                writeU32(err + 0x0cu, alignedSize);
                writeS32(err + 0x10u, byteAlign);
                vcallAt<void>(handler, 0x00u, 0x0cu, err);
            }
        }
    } else {
        result = header + readU16(header + 0x0au) + 0x10u;
        writeU16(header + 0x08u, readU16(heap + 0x92u));
    }

    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    return result;
}

u32 isAnyInventoryOrShopMenuOpen_03054818() {
    u8* const mgr = readGuestPtr(0x1047e650u);
    if (mgr == nullptr) {
        return 0u;
    }

    u8* winA = getSystemWindowAt(mgr, 0x21u);
    ensureRttiInit(0x104916f8u, 0x10491804u, 0x10259f08u);
    if (winA == nullptr || vcallAt<s32>(winA, 0x0cu, 0x14u, guestPtr(0x10491804u)) == 0) {
        winA = nullptr;
    }

    u8* winB = getSystemWindowAt(mgr, 0x20u);
    ensureRttiInit(0x104917fcu, 0x10491800u, 0x10259f08u);
    if (winB == nullptr || vcallAt<s32>(winB, 0x0cu, 0x14u, guestPtr(0x10491800u)) == 0) {
        winB = nullptr;
    }

    u8* winC = getSystemWindowAt(mgr, 0x2au);
    ensureRttiInit(0x10486710u, 0x104917f0u, 0x10259f08u);
    if (winC == nullptr || vcallAt<s32>(winC, 0x0cu, 0x14u, guestPtr(0x104917f0u)) == 0) {
        winC = nullptr;
    }

    if ((winA == nullptr || callS32(0x02f75464u, winA) == 0) &&
        (winB == nullptr || (callS32(0x02f3f888u, winB) == 0 && callS32(0x02f3f8bcu, winB) == 0)) &&
        (winC == nullptr || callS32(0x02f6ab5cu, winC) == 0)) {
        return 0u;
    }
    return 1u;
}

void destroyPauseMenuScreen_02fe0ccc(u8* screen, u32 flags) {
    if (screen == nullptr) {
        return;
    }

    writeU32(screen + 0x0cu, 0x10249628u);
    writeU32(screen + 0xa8u, 0x10249b08u);
    writeU32(screen + 0x10u, 0x10249af8u);
    writeU32(screen + 0xa4u, 0x10249b20u);
    callVoid(0x0308ead0u, screen + 0x1ddcu);

    if (readPtr(screen + 0x1decu) != nullptr) {
        u8* const heap = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
        vcallAt<void>(heap, 0x0cu, 0x3cu, readPtr(screen + 0x1decu));
        writeU32(screen + 0x1de8u, 0u);
        writeU32(screen + 0x1decu, 0u);
    }

    u8* const win = getSystemWindowAt(readGuestPtr(0x1047e650u), 0x56u);
    ensureRttiInit(0x10486700u, 0x10486f80u, 0x10249248u);
    if (win != nullptr && vcallAt<s32>(win, 0x0cu, 0x14u, guestPtr(0x10486f80u)) != 0 &&
        win != nullptr) {
        vcallAt<void>(win, 0x0cu, 0x284u, 1u);
    }

    callVoid(0x02ece85cu, screen + 0x1f34u, 2u);
    callVoid(0x02e6cc74u, screen + 0x1df8u, 2u);
    callVoid(0x02e834f8u, screen + 0x1ca0u, 0u);
    callVoid(0x02e834f8u, screen + 0x1bdcu, 0u);
    callVoid(0x02f0b098u, screen + 0x1b98u, 2u);
    callVoid(0x02e70148u, screen + 0x1b6cu, 2u);
    callVoid(0x03008534u, screen, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, screen);
    }
}

u32 queryLinkedActorState_030e7bf0(u8* query) {
    u8* const actor = readPtr(query + 0x04u);
    if (actor == nullptr) {
        return 0u;
    }

    ensureActorLinkRtti(0x1027d3b0u);
    if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0 || actor == nullptr) {
        return 0u;
    }

    u8* const linkObj = vcallAt<u8*>(actor, 0xe8u, 0x414u);
    if (linkObj == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x10>> handleBuf;
    u8* const handle = handleBuf.ptr()->data();
    if (readS32(linkObj + 0x0cu) == -1) {
        callVoid(0x031f9dc0u, handle, nullptr);
        const u32 result = callU32(0x030e7b28u, handle);
        callVoid(0x031f9d70u, handle, 2u);
        return result;
    }

    u8* const lock = resolveActorHandleFromLink3(handle, linkObj + 0x08u, 0x1027d3b0u, nullptr);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    const u32 result = callU32(0x030e7b28u, handle);
    callVoid(0x031f9d70u, handle, 2u);
    return result;
}

void updateCameraTargetIndicator_02d24690(u8* indicator, u32 mode) {
    u8* const owner = readPtr(indicator + 0x00u);
    u8* const linkObj = vcallAt<u8*>(owner, 0xe8u, 0x414u);
    u8* target = nullptr;
    if (callS32(0x0378dbbcu, linkObj + 0x08u, readU32(linkObj + 0x00u)) == 0) {
        target = callPtr(0x0378de50u, linkObj + 0x08u, 0u, readU32(linkObj + 0x00u));
        ensureActorLinkRtti(0x101e12e8u);
        if (target == nullptr || vcallAt<s32>(target, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            target = nullptr;
        }
    }

    ensureRttiInit(0x10486d90u, 0x10486d94u, 0x101e1318u);
    if (target == nullptr || vcallAt<s32>(target, 0xe8u, 0x0cu, guestPtr(0x10486d94u)) == 0 ||
        target == nullptr) {
        callVoid(0x02d7f180u, readPtr(indicator + 0x00u), mode, 0u,
                 readF32(readPtr(indicator + 0x44u)), readF32(readPtr(indicator + 0x48u)),
                 readF32(readPtr(indicator + 0x4cu)), readGuestF32(0x101e1608u));
        return;
    }

    callVoid(0x02d7f180u, readPtr(indicator + 0x00u), mode, 1u, readF32(readPtr(indicator + 0x44u)),
             readF32(readPtr(indicator + 0x48u)), readF32(readPtr(indicator + 0x4cu)),
             -readF32(target + 0xa74u));
}

void triggerActorTargetEvent_02dc4c44(u8* actorHandleWrap) {
    callVoid(0x031c0bf4u, actorHandleWrap);
    u8* actor = callPtr(0x0378df20u, actorHandleWrap, 0u);
    ensureActorLinkRtti(0x101eb490u);
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
        actor = nullptr;
    }
    if (actor == nullptr) {
        return;
    }

    u8* const linkObj = vcallAt<u8*>(actor, 0xe8u, 0x414u);
    if (linkObj == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x10>> handleBuf;
    u8* const handle = handleBuf.ptr()->data();
    writeU8(handle + 0x00u, 0u);
    writeU32(handle + 0x04u, 0u);
    writeU8(handle + 0x08u, 0u);

    if (readS32(linkObj + 0x0cu) == -1) {
        callVoid(0x031f9dc0u, handle, nullptr);
        callVoid(0x031f9d70u, handle, 2u);
        return;
    }

    s32 hasTarget = 0;
    u8* const lock = resolveActorHandleFromLink3(handle, linkObj + 0x08u, 0x101eb490u, &hasTarget);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    if (hasTarget != 0) {
        callVoid(0x030e0c88u, handle, 0u);
    }
    callVoid(0x031f9d70u, handle, 2u);
}

s32 findEquippedSlotIndex_02b50c2c(u8* actor) {
    ensureRttiInit(0x104867bcu, 0x104867b8u, 0x101aef9cu);
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x104867b8u)) == 0) {
        actor = nullptr;
    }
    if (actor == nullptr) {
        return -1;
    }

    u8* const linkObj = vcallAt<u8*>(actor, 0xe8u, 0x314u);
    u8* target = callPtr(0x0378de50u, linkObj, 0u, 0u);
    ensureRttiInit(0x10486348u, 0x104864bcu, 0x101aef5cu);
    if (target == nullptr || vcallAt<s32>(target, 0xe8u, 0x0cu, guestPtr(0x104864bcu)) == 0) {
        target = nullptr;
    }
    if (target == nullptr) {
        return -1;
    }

    if (callS32(0x0378da58u, readPtr(actor + 0x83cu), target) != 0) {
        return 0;
    }
    u8* slot1 = readPtr(actor + 0x83cu);
    if (1u < readU32(actor + 0x838u)) {
        slot1 += 0x0cu;
    }
    if (callS32(0x0378da58u, slot1, target) != 0) {
        return 1;
    }
    return -1;
}

void bindRupeeAndIconTextures_02fb4938(u8* outPair, u8* itemNameStr) {
    if (outPair == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x150>> stackBuf;
    u8* const stack = stackBuf.ptr()->data();
    u8* const texKey1 = stack + 0x00u;
    u8* const texKey2 = stack + 0x08u;
    u8* const handle1 = stack + 0x10u;
    u8* const handle2 = stack + 0x18u;
    u8* const emptyHandle = stack + 0x20u;
    u8* const fmtBuf = stack + 0x28u;

    callVoid(0x03a38d9cu, outPair, callPtr(0x03a38bf4u, emptyHandle));
    initSafeString(texKey1, 0x102414acu);
    u8* const texMgr1 = callPtr(0x03a37d9cu, readGuestPtr(0x1047e628u), texKey1);
    if (texMgr1 == nullptr) {
        return;
    }

    initBufferedSafeString(fmtBuf, 0x100u, 0x10240e38u);
    vcallAt<void>(itemNameStr, 0x04u, 0x1cu);
    callVoid(0x030b0e10u, fmtBuf, guestPtr(0x102414a4u), readPtr(itemNameStr + 0x00u));
    vcallAt<void>(fmtBuf, 0x04u, 0x1cu);
    callVoid(0x03a38ad0u, texMgr1, handle1, readPtr(fmtBuf + 0x00u));
    callVoid(0x03a38d9cu, outPair, handle1);

    if (readPtr(outPair + 0x00u) != nullptr) {
        initSafeString(texKey2, 0x102414bcu);
        u8* const texMgr2 = callPtr(0x03a37d9cu, readGuestPtr(0x1047e628u), texKey2);
        if (texMgr2 != nullptr) {
            vcallAt<void>(fmtBuf, 0x04u, 0x1cu);
            callVoid(0x03a38ad0u, texMgr2, handle2, readPtr(fmtBuf + 0x00u));
            callVoid(0x03a38d9cu, outPair, handle2);
        }
    }
}

void commitKeyboardInput_02f85738(u8* screen) {
    const u32 padId = callU32(0x03089fc8u);
    callVoid(0x03089fdcu, readPtr(screen + 0x18u), padId);
    const u8 blocked = static_cast<u8>(callU32(0x03089910u));
    const u8 nul = readGuestU8(kNullCharAddr);

    if (blocked != 1u) {
        u8* const stateObj = readPtr(screen + 0x1b68u);
        const u8 state = readU8(stateObj + 0x55u);
        if (state == 0u) {
            if (readU8(readPtr(screen + 0x1b6cu)) == nul) {
                vcallAt<void>(screen, 0x0cu, 0x34u, 0xffffffffu);
                callVoid(0x03076d2cu);
                return;
            }
            if (callS32(0x03060e78u, screen + 0x1d84u) != 0) {
                u8* const curStateObj = readPtr(screen + 0x1b68u);
                const u8 curState = readU8(curStateObj + 0x55u);
                if (curState == 0u || curState == 3u) {
                    callVoid(0x03a31898u, curStateObj, 0u, 0u, 1u);
                    const f32 animDelay = readGuestF32(0x10234618u);
                    writeU8(readPtr(screen + 0x1b6cu), nul);
                    writeU8(readPtr(screen + 0x1c78u), nul);
                    callVoid(0x03060c94u, screen + 0x1d84u, animDelay);
                    u8* const submitPane = readPtr(screen + 0x1da4u);
                    if (submitPane != nullptr) {
                        if (callS32(0x03089a30u) == 0) {
                            vcallAt<void>(submitPane, 0x14u, 0xccu);
                            callVoid(0x03076d2cu);
                            return;
                        }
                        vcallAt<void>(submitPane, 0x14u, 0xd4u);
                        callVoid(0x03076d2cu);
                        return;
                    }
                }
            }
        } else if (state == 2u && callS32(0x03060e78u, screen + 0x1d84u) != 0) {
            callVoid(0x03a31b10u, readPtr(screen + 0x1b68u), 0u, 0u);
        }
    }
    callVoid(0x03076d2cu);
}

u32 getLinkedActorNameAndClear_030e4f2c(u8* query, u8* outPair) {
    u8* actor = readPtr(query + 0x04u);
    if (actor == nullptr) {
        return 0u;
    }

    ensureActorLinkRtti(0x1027d3b0u);
    if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0 || actor == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x08>> strBuf;
    u8* const str = strBuf.ptr()->data();
    initSafeString(str, 0x1027d598u);
    callVoid(0x030e3a98u, query, 1u, str);

    u8* const subObj = readPtr(actor + 0xf4u);
    ensureRttiInit(0x10486598u, 0x10486cb0u, 0x1027d3c0u);
    if (subObj != nullptr && vcallAt<s32>(subObj, 0x0cu, 0x14u, guestPtr(0x10486cb0u)) != 0 &&
        subObj != nullptr) {
        u8* const namePtr = callPtr(0x03492f78u, subObj);
        writeU32(outPair + 0x04u, 0u);
        writeU32(outPair + 0x00u, readU32(namePtr));
        return 1u;
    }
    return 0u;
}

u32 dispatchSaveLoadAction_030b7fa0(u8* mgr, u8* request, u8* nameStr, u8* extraArg) {
    botw::GuestLocal<std::array<u8, 0x38>> stackBuf;
    u8* const stack = stackBuf.ptr()->data();
    u8* const targetStr = stack + 0x00u;
    u8* const resolvedStr = stack + 0x08u;

    initSafeString(targetStr, kNullCharAddr);
    initBufferedSafeString(resolvedStr, 0x20u, 0x1027a6b4u);

    if (extraArg == nullptr) {
        if (callS32(0x03099da0u, resolvedStr, request) == 0) {
            return 0u;
        }
        extraArg = callPtr(0x030b7ea8u, mgr, resolvedStr);
        if (extraArg == nullptr) {
            nameStr = resolvedStr;
        }
    }

    callVoid(0x030b0cb8u, targetStr, nameStr);
    u8* handler = readPtr(request + 0x24u);
    if (handler == nullptr) {
        handler = callPtr(0x030b7cdcu, mgr, targetStr);
    }

    u8* const outFound = readPtr(request + 0x34u);
    if (outFound != nullptr) {
        writeU8(outFound, (extraArg != nullptr) ? 1u : 0u);
    }

    if (extraArg == nullptr) {
        return vcallAt<u32>(handler, 0x4cu, 0x2cu, request);
    }
    return vcallAt<u32>(handler, 0x4cu, 0x34u, request, extraArg);
}

void destroyGameSceneBase_02c45604(u8* scene, u32 flags) {
    if (scene == nullptr) {
        return;
    }

    writeU32(scene + 0x00u, 0x101c577cu);
    writeU32(scene + 0x04u, 0x101c587cu);
    writeGuestU8(0x10463e6du, 0u);
    callVoid(0x02db0360u, scene + 0x224u, 2u);

    const u32 sceneAddr = guestAddrOf(scene);
    if (static_cast<u32>(sceneAddr + 0x7cu) != 0u) {
        callVoid(0x037d3cd0u, scene + 0x7cu, 0u);
    }
    if (static_cast<u32>(sceneAddr + 0x08u) != 0u) {
        writeU32(scene + 0x10u, 0x101c4e40u);
        u8* const node = callPtr(0x037d6cd4u, scene + 0x08u);
        vcallAt<void>(node, 0x00u, 0x2cu, scene + 0x54u);
        callVoid(0x03626568u, scene + 0x54u, 2u);

        u8* const subObj = scene + 0x14u;
        if (static_cast<u32>(sceneAddr + 0x14u) == 0u) {
            writeGuestU32(0x2cu, 0x101c4f30u);
            callVoid(0x037d6c4cu, scene + 0x08u, 0u);
        } else {
            writeU32(subObj + 0x2cu, 0x101c4f00u);
            callVoid(0x03625d30u, subObj + 0x2cu, 0u);
            if (static_cast<u32>(guestAddrOf(subObj) + 0x18u) != 0u) {
                u8* const subInner = readPtr(subObj + 0x18u);
                vcallAt<void>(subInner, 0x00u, 0x1cu, subObj + 0x28u);
                vcallAt<void>(subInner, 0x00u, 0x1cu, subObj + 0x20u);
            }
            callVoid(0x037d6c4cu, scene + 0x08u, 0u);
        }
    }

    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, scene);
    }
}

u32 getHorseRiderModelFlag_02db32b0(u8* query) {
    u8* const actor = readPtr(query + 0x04u);
    botw::GuestLocal<std::array<u8, 0x10>> stackBuf;
    u8* const stack = stackBuf.ptr()->data();
    u8* const actorNameStr = stack + 0x00u;
    u8* const outSize = stack + 0x08u;
    u8* const maxSize = stack + 0x0cu;

    initSafeString(actorNameStr, readU32(actor + 0x04u));
    vcallAt<void>(actorNameStr, 0x04u, 0x1cu);

    u8* target = nullptr;
    if (callS32(0x0310e844u, readGuestPtr(0x1046ca84u), readPtr(actorNameStr + 0x00u),
                0xf2bc0087u) != 0 &&
        readGuestPtr(0x1047c244u) != nullptr) {
        writeU32(outSize, 0x0cu);
        writeU32(maxSize, 0x0cu);
        target = callPtr(0x0378f924u, readGuestPtr(0x1047c244u), query + 0x70u, maxSize);
        ensureActorLinkRtti(0x101e9c40u);
        if (target == nullptr || vcallAt<s32>(target, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            target = nullptr;
        }
    }
    if (target == nullptr) {
        target = readPtr(query + 0x04u);
    }

    u8* const subA = readPtr(target + 0x39cu);
    if (subA == nullptr) {
        return 0u;
    }
    u8* const subB = readPtr(subA + 0x68u);
    if (subB == nullptr) {
        return 0u;
    }
    vcallAt<void>(subB + 0x260u, 0x04u, 0x1cu);
    return readU32(subB + 0x260u);
}

u32 checkActorBitflagOrState_030e959c(u8* query, u32 bitIdx) {
    u8* const actor = readPtr(query + 0x04u);
    if (actor == nullptr) {
        return 0u;
    }

    ensureRttiInit(0x10487028u, 0x10487024u, 0x1027d3b0u);
    if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10487024u)) != 0 && actor != nullptr) {
        return callU32(0x0311f618u, actor, (bitIdx == 9u) ? 1u : 0u);
    }

    ensureActorLinkRtti(0x1027d3b0u);
    if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0 && actor != nullptr) {
        const u32 shift = bitIdx & 0x3fu;
        const u32 mask = (shift < 32u) ? (1u << shift) : 0u;
        return ((readU32(actor + 0x498u) & mask) != 0u) ? 1u : 0u;
    }
    return 0u;
}

} // namespace uking::ui

BOTW_EXPORT(0x02ed8cd4, &uking::ui::updateBonusEffectDisplay_02ed8cd4);
BOTW_EXPORT(0x02b7db0c, &uking::ui::sendActorLinkMessageAndClear_02b7db0c);
BOTW_EXPORT(0x02b8ada8, &uking::ui::checkWeaponActorQueryMatch_02b8ada8);
BOTW_EXPORT(0x03084144, &uking::ui::formatTimeCounterText_03084144);
BOTW_EXPORT(0x03087758, &uking::ui::buildItemStatusInfo_03087758);
BOTW_EXPORT(0x030a76c4, &uking::ui::allocFromUiHeap_030a76c4);
BOTW_EXPORT(0x03054818, &uking::ui::isAnyInventoryOrShopMenuOpen_03054818);
BOTW_EXPORT(0x02fe0ccc, &uking::ui::destroyPauseMenuScreen_02fe0ccc);
BOTW_EXPORT(0x030e7bf0, &uking::ui::queryLinkedActorState_030e7bf0);
BOTW_EXPORT(0x02d24690, &uking::ui::updateCameraTargetIndicator_02d24690);
BOTW_EXPORT(0x02dc4c44, &uking::ui::triggerActorTargetEvent_02dc4c44);
BOTW_EXPORT(0x02b50c2c, &uking::ui::findEquippedSlotIndex_02b50c2c);
BOTW_EXPORT(0x02fb4938, &uking::ui::bindRupeeAndIconTextures_02fb4938);
BOTW_EXPORT(0x02f85738, &uking::ui::commitKeyboardInput_02f85738);
BOTW_EXPORT(0x030e4f2c, &uking::ui::getLinkedActorNameAndClear_030e4f2c);
BOTW_EXPORT(0x030b7fa0, &uking::ui::dispatchSaveLoadAction_030b7fa0);
BOTW_EXPORT(0x02c45604, &uking::ui::destroyGameSceneBase_02c45604);
BOTW_EXPORT(0x02db32b0, &uking::ui::getHorseRiderModelFlag_02db32b0);
BOTW_EXPORT(0x030e959c, &uking::ui::checkActorBitflagOrState_030e959c);
