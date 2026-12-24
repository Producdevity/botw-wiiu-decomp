#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"
#include "botw/types.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <type_traits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readGuestU16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*botw::guest_to_host<botw::be<u16>>(addr));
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

[[maybe_unused]] inline s32 readGuestS32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*botw::guest_to_host<botw::be<s32>>(addr));
#else
    (void)addr;
    return 0;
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

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestU16(u32 addr, u16 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u16>>(addr) = val;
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

[[maybe_unused]] inline void writeGuestS32(u32 addr, s32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<s32>>(addr) = val;
#else
    (void)addr;
    (void)val;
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

[[maybe_unused]] inline u32 guestAddrOf(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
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

[[maybe_unused]] inline u8* memberSlotOrAlloc(u8* base, u32 offset, u32 size) {
    if (guestAddrOf(base) + offset != 0u) {
        return base + offset;
    }
    return callPtr(0x0308e578u, size);
}

[[maybe_unused]] inline void initBufferedSafeString(u8* slot, u32 bufSize) {
    u8* const bufImpl = memberSlotOrAlloc(slot, 0u, 0x0cu);
    if (bufImpl != nullptr) {
        u8* const strBase = memberSlotOrAlloc(bufImpl, 0u, 8u);
        if (strBase != nullptr) {
            writePtr(strBase + 0x00u, slot + 0x0cu);
            writeU32(strBase + 0x04u, kSafeStringVtblAddr);
        }
        writeU32(bufImpl + 0x08u, bufSize);
        writeU32(bufImpl + 0x04u, kBufferedSafeStringVtblAddr);
        callVoid(0x030b0fbcu, bufImpl);
    }
}

[[maybe_unused]] inline u8* resolveActorHandle(u8* actorHandle, const u8* actorLink, u32 rttiAddr,
                                               u8** outLock) {
    u8* result = nullptr;
    if (readS32(actorLink + 0x04u) == -1) {
        result = callPtr(0x031f9dc0u, actorHandle, nullptr);
    } else {
        u8* const lock = callPtr(0x0378d87cu, readU32(actorLink + 0x00u));
        u8* actor = callPtr(0x0378d8dcu, readU32(actorLink + 0x00u), readU32(actorLink + 0x04u),
                            readU8(actorLink + 0x08u));
        if (actor != nullptr) {
            if (readGuestS32(0x10485cd8u) == 0) {
                writeGuestS32(0x10485cd8u, 1);
                writeGuestU32(0x10485cdcu, rttiAddr);
            }
            if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
                actor = nullptr;
            }
            result = callPtr(0x031f9dc0u, actorHandle, actor);
        }
        if (lock != nullptr) {
            *outLock = lock;
        }
    }
    return result;
}

[[maybe_unused]] inline u8* getModuleEntryIfActive(u32 index, u32 initFlagAddr, u32 rttiSlotAddr,
                                                   u32 rttiValueAddr) {
    u8* const mgr = readGuestPtr(0x1047e650u);
    u8* entryPtr = readPtr(mgr + 0x18u);
    if (index < readU32(mgr + 0x14u)) {
        entryPtr += index * 4u;
    }
    u8* const module = readPtr(entryPtr);
    if (readGuestS32(initFlagAddr) == 0) {
        writeGuestS32(initFlagAddr, 1);
        writeGuestU32(rttiSlotAddr, rttiValueAddr);
    }
    if (module != nullptr && vcallAt<s32>(module, 0x0cu, 0x14u) != 0) {
        return module;
    }
    return nullptr;
}

} // namespace

namespace uking::ui {

void exitPauseScreenState_02f59670(u8* self) {
    u8* const module = getModuleEntryIfActive(0x2cu, 0x104917d8u, 0x104917dcu, 0x1022e50cu);
    if (module != nullptr) {
        callVoid(0x02f4df08u, module, 1u, 0u);
        const u32 colorY = readGuestU32(0x10549db4u);
        const u32 colorX = readGuestU32(0x10549db0u);
        const u32 colorZ = readGuestU32(0x1022e774u);
        u8* const pane = readPtr(readPtr(self + 0x18u) + 0x0cu);
        writeU8(pane + 0x44u, readU8(pane + 0x44u) | 0x10u);
        writeU32(pane + 0x20u, colorY);
        writeU32(pane + 0x1cu, colorX);
        writeU32(pane + 0x24u, colorZ);
    }

    u8* const gameState = readGuestPtr(0x1046bdd8u);
    if (gameState != nullptr) {
        if (readS32(gameState + 0x40818u) == 3) {
            if (readS32(self + 0x9264u) != -1) {
                writeU32(self + 0x927cu, readU32(self + 0x9264u));
            }
            callVoid(0x02f523f8u, self, 0xffffffffu);
        } else if (callS32(0x02f52988u, self) != 0) {
            if (readS32(self + 0x9264u) != -1) {
                writeU32(self + 0x927cu, readU32(self + 0x9264u));
            }
            callVoid(0x02f52ae0u, self, 0xffffffffu);
        }
    }

    callVoid(0x02f581acu, self);
    const u32 tab = callU32(0x02f51834u, self);
    callVoid(0x02f577f4u, self, tab, 1u);
    callVoid(0x02e8821cu, readGuestPtr(0x10469878u), 0u);
    writeU8(self + 0x1cacu, 0u);
    callVoid(0x03625e5cu, self + 0xd0u, guestPtr(0x105327bcu));

    if (readGuestU8(0x1046a05cu) != 0u) {
        writeGuestU16(0x10533088u, readGuestU16(0x10533088u) & 0xfffeu);
        writeGuestU8(0x1046a05cu, 0u);
    }
}

void selectCompendiumTab_02ff2434(u8* self) {
    const u32 slotIdx = callU32(0x02fecd40u, self, readU32(self + 0x1b84u));
    u8* const slotBase = self + 0x1dbcu;
    u8* const slotObj = readPtr(slotBase + ((slotIdx < 3u) ? slotIdx * 4u : 0u));
    if (slotObj == nullptr) {
        return;
    }

    const u32 category = readU32(slotObj + 0xa4u);
    const u32 pageIdx = callU32(0x02f06b58u, slotObj);
    const u32 itemIdx = callU32(0x02f06b1cu, slotObj, readU32(self + 0x1b84u));
    u8* const selectedEntry = readPtr(self + 0x1b80u);
    if (readU8(selectedEntry + 0x14u) != 0u) {
        callVoid(0x02eba1f8u, readPtr(self + 0x1b68u), category, pageIdx);
        callVoid(0x02ff1cccu, self, selectedEntry);
        const s32 state = readS32(readPtr(self + 0x1b80u) + 0x08u);
        if (state != 2 && state == 1) {
            callVoid(0x02ff1d88u, self, category, slotIdx);
        }
        u8* const module = getModuleEntryIfActive(0x2fu, 0x1049175cu, 0x10491760u, 0x1024ac64u);
        if (module != nullptr) {
            callVoid(0x02fe3238u, module, readPtr(self + 0x1b80u), 0u);
        }
        callVoid(0x030797b8u, 0u);
    }

    callVoid(0x02eba4f0u, readPtr(self + 0x1b68u), category, pageIdx, 0u);
    callVoid(0x02f062e4u, slotObj, itemIdx);
    callVoid(0x02fef064u, self, itemIdx, 0u);
}

void startGameOverFade_02e41950(u8* self) {
    const s32 state = readS32(self + 0x28u);
    if (state == 6 || state == 7 || state == 0x16 || state == 0x17 || state == 0x1a ||
        state == 0x1b || state == 0x27 || state == 0x28 || state == 0x20) {
        return;
    }

    writeU32(self + 0x28u, 0x23u);
    callVoid(0x02e3d2b8u, self, readU32(self + 0x1cu));

    botw::GuestLocal<botw::be<u32>> saveMode;
    *saveMode.ptr() = 0u;
    if (callS32(0x02e3fe48u, self) != 0 || callS32(0x02e3fe70u, self, saveMode.ptr()) != 0) {
        callVoid(0x02e164a8u, 1u, 0u);
        callVoid(0x02e192e4u, 1u, 0u);
    }

    const s32 isTitle = callS32(0x02e19a34u, 0u);
    u8* const gdtMgr = readGuestPtr(0x1046d5b0u);
    if (isTitle == 0) {
        if (gdtMgr != nullptr) {
            writeU32(gdtMgr + 0x730u, readU32(gdtMgr + 0x730u) & 0xfff7ffffu);
            callVoid(0x03204db4u, gdtMgr);
        }
    } else if (gdtMgr != nullptr) {
        botw::GuestLocal<std::array<u8, 8u>> flagName;
        writeU32(flagName.ptr()->data() + 0x04u, kSafeStringVtblAddr);
        writeU32(flagName.ptr()->data() + 0x00u, 0x10214d68u);
        callVoid(0x03203b7cu, gdtMgr, 1u, flagName.ptr()->data());
        writeU32(flagName.ptr()->data() + 0x04u, kSafeStringVtblAddr);
        writeU32(flagName.ptr()->data() + 0x00u, 0x10214d78u);
        callVoid(0x03203b7cu, gdtMgr, 1u, flagName.ptr()->data());
        writeU32(flagName.ptr()->data() + 0x04u, kSafeStringVtblAddr);
        writeU32(flagName.ptr()->data() + 0x00u, 0x10214da0u);
        callVoid(0x03203b7cu, gdtMgr, 1u, flagName.ptr()->data());
        writeU32(flagName.ptr()->data() + 0x04u, kSafeStringVtblAddr);
        writeU32(flagName.ptr()->data() + 0x00u, 0x10214d88u);
        callVoid(0x03203b7cu, gdtMgr, 1u, flagName.ptr()->data());
    }

    if (callS32(0x02e19504u, 0u) == 0) {
        callVoid(0x02e19514u, 1u, 0u);
    }

    u8* const gdtMgrPost = readGuestPtr(0x1046d5b0u);
    if (gdtMgrPost != nullptr) {
        callVoid(0x03204e14u, gdtMgrPost);
    }

    const u64 bits = (static_cast<u64>(0x43300000u) << 32) |
                     static_cast<u64>(readU32(self + 0x194cu) ^ 0x80000000u);
    const f64 elapsed = std::bit_cast<f64>(bits) - readGuestF64(0x10214d60u);
    writeU16(self + 0x1970u, static_cast<u16>((readU16(self + 0x1970u) | 4u) & 0xfff7u));
    writeF32(self + 0x1940u, static_cast<f32>(elapsed));
}

u8* initSubScreenBase_02e7aad8(u8* mem) {
    u8* self = mem;
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1dcu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    u8* const subBase = memberSlotOrAlloc(self, 0u, 0x4cu);
    if (subBase != nullptr) {
        u8* const strWrap = memberSlotOrAlloc(subBase, 0u, 0x4cu);
        if (strWrap != nullptr) {
            initBufferedSafeString(strWrap, 0x40u);
            writeU32(strWrap + 0x04u, 0x10217b44u);
            writeU8(readPtr(strWrap + 0x00u), readGuestU8(0x10263a00u));
        }
        writeU32(subBase + 0x04u, 0x10217b74u);
    }

    writeU32(self + 0x5cu, 0xffffffffu);
    writeU32(self + 0x4cu, 0xffffffffu);
    writeU32(self + 0x50u, 0u);
    writeU32(self + 0x54u, 0xffffffffu);
    writeU32(self + 0x58u, 0xffffffffu);

    u8* const vec2Slot = memberSlotOrAlloc(self, 0x60u, 8u);
    if (vec2Slot != nullptr) {
        const u32 initVal = readGuestU32(0x10217bc0u);
        writeU32(vec2Slot + 0x04u, initVal);
        writeU32(vec2Slot + 0x00u, initVal);
    }

    u8* vec3Slot = memberSlotOrAlloc(self, 0x68u, 0x0cu);
    if (vec3Slot != nullptr) {
        vec3Slot = memberSlotOrAlloc(vec3Slot, 0u, 0x0cu);
        if (vec3Slot != nullptr) {
            const u32 zVal = readGuestU32(0x10217c54u);
            const u32 yVal = readGuestU32(0x10217c50u);
            const u32 xVal = readGuestU32(0x10217c4cu);
            writeU32(vec3Slot + 0x08u, zVal);
            writeU32(vec3Slot + 0x04u, yVal);
            writeU32(vec3Slot + 0x00u, xVal);
        }
    }

    if (guestAddrOf(self) + 0x74u == 0u) {
        callVoid(0x0308e578u, 8u);
    }

    callVoid(0x04211384u, self + 0x7cu, 0x10u);
    callVoid(0x04211384u, self + 0x8cu, 0x10u);
    writeU32(self + 0x9cu, 0u);
    callVoid(0x04211384u, self + 0xa0u, 0x130u);
    callVoid(0x0420cbd8u, self + 0xa0u, 4u, 0x4cu, 0x02e830ccu);
    writeU8(self + 0x1d8u, 0u);
    writeU8(self + 0x1d0u, 0u);
    writeU32(self + 0x1d4u, 0x1eu);
    callVoid(0x02e7a9c8u, self);
    return self;
}

u8* acquireLogEntry_030d35f8(u8* pool) {
    if (readS32(pool + 0x04u) <= readS32(pool + 0x00u)) {
        return nullptr;
    }

    u8* const entry = readPtr(pool + 0x0cu);
    if (entry != nullptr) {
        writePtr(pool + 0x0cu, readPtr(entry + 0x00u));

        u8* const firstStr = memberSlotOrAlloc(entry, 0u, 0x40cu);
        if (firstStr != nullptr) {
            initBufferedSafeString(firstStr, 0x400u);
            writeU32(firstStr + 0x04u, 0x1027c268u);
            writeU8(readPtr(firstStr + 0x00u), readGuestU8(0x10263a00u));
        }
        writeU32(entry + 0x04u, 0x1027c298u);

        u8* const secondStr = memberSlotOrAlloc(entry, 0x40cu, 0x40cu);
        if (secondStr != nullptr) {
            initBufferedSafeString(secondStr, 0x400u);
            writeU32(secondStr + 0x04u, 0x1027c268u);
            writeU8(readPtr(secondStr + 0x00u), readGuestU8(0x10263a00u));
        }
        writeU32(entry + 0x410u, 0x1027c298u);

        if (readS32(pool + 0x04u) <= readS32(pool + 0x00u)) {
            return entry;
        }
    } else if (readS32(pool + 0x04u) <= readS32(pool + 0x00u)) {
        return nullptr;
    }

    const s32 count = readS32(pool + 0x00u);
    writePtr(readPtr(pool + 0x08u) + static_cast<u32>(count) * 4u, entry);
    writeS32(pool + 0x00u, count + 1);
    return entry;
}

void syncCompendiumSelection_02ff7590(u8* self, const u8* eventArg) {
    const u32 tabId = readU32(eventArg + 0x28u);
    if (callS32(0x02fecd9cu, tabId) == 0) {
        return;
    }

    u8* selectedElem = nullptr;
    if (readPtr(self + 0x1b68u) != nullptr) {
        const u32 slotIdx = callU32(0x02fecd40u, self, tabId);
        u8* const slotBase = self + 0x1dbcu;
        u8* const slotObj = readPtr(slotBase + ((slotIdx < 3u) ? slotIdx * 4u : 0u));
        if (slotObj != nullptr) {
            const s32 pageIdx = callS32(0x02f06b58u, slotObj, tabId);
            if (pageIdx >= 0) {
                s32 category = readS32(slotObj + 0xa4u);
                if (category < 0) {
                    callVoid(0x02ff746cu, self, tabId);
                }
                selectedElem = callPtr(0x02ebb180u, readPtr(self + 0x1b68u), category, pageIdx);
            }
        }
    }

    u8* const prevElem = readPtr(self + 0x1b80u);
    writeU32(self + 0x1b84u, tabId);
    writePtr(self + 0x1b80u, selectedElem);

    u8* const module = getModuleEntryIfActive(0x2fu, 0x1049175cu, 0x10491760u, 0x1024ac64u);
    if (module != nullptr) {
        callVoid(0x02fe1938u, module, selectedElem, (prevElem != selectedElem) ? 1u : 0u);
    }
}

u8* initActorWatcherNode_02d46cb8(u8* mem, u32 param2) {
    u8* self = mem;
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1fcu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    u8* const baseObj = memberSlotOrAlloc(self, 0u, 0x14cu);
    if (baseObj != nullptr) {
        u8* const inner = memberSlotOrAlloc(baseObj, 0u, 0x20u);
        if (inner != nullptr) {
            writeU32(inner + 0x04u, 0u);
            writeU32(inner + 0x00u, param2);
            writeU32(inner + 0x1cu, 0x102ad6f0u);
            if (guestAddrOf(inner) + 0x08u == 0u) {
                if (callPtr(0x0308e578u, 0x0cu) != nullptr) {
                    callVoid(0x0378dca0u, inner + 0x08u);
                }
            } else {
                callVoid(0x0378dca0u, inner + 0x08u);
            }
            u8* const slot14 = memberSlotOrAlloc(inner, 0x14u, 4u);
            if (slot14 != nullptr) {
                writeU32(slot14, 0u);
            }
            u8* const slot18 = memberSlotOrAlloc(inner, 0x18u, 2u);
            if (slot18 != nullptr) {
                writeU16(slot18, 0u);
            }
        }
        writeU32(baseObj + 0x1cu, 0x101a9a3cu);
        callVoid(0x0420cbd8u, baseObj + 0x20u, 2u, 0x94u, 0x02d49268u);
        writeU8(baseObj + 0x148u, 0u);
    }

    writeU32(self + 0x1cu, 0x101e4788u);
    if (guestAddrOf(self) + 0x14cu == 0u) {
        if (callPtr(0x0308e578u, 0x0cu) != nullptr) {
            callVoid(0x0378dca0u, self + 0x14cu);
        }
    } else {
        callVoid(0x0378dca0u, self + 0x14cu);
    }

    callVoid(0x0312534cu, self + 0x158u);
    callVoid(0x039886b4u, self + 0x1c8u);
    writeU32(self + 0x1e8u, 0u);
    writeU32(self + 0x1ecu, 0u);
    const u32 initFloat = readGuestU32(0x101e46d4u);
    writeU32(self + 0x1f4u, initFloat);
    writeU32(self + 0x1f0u, initFloat);

    u8* tailByte = memberSlotOrAlloc(self, 0x1f8u, 1u);
    if (tailByte != nullptr) {
        tailByte = memberSlotOrAlloc(tailByte, 0u, 1u);
        if (tailByte != nullptr) {
            writeU8(tailByte, 0u);
        }
    }
    return self;
}

u32 evalPouchSlotAction_02b0df18(u8* self, u8* actionInfo, u8* slotIdxPtr) {
    u8* const owner = readPtr(self + 0x04u);
    botw::GuestLocal<std::array<u8, 4u>> flagBuf;
    writeU8(flagBuf.ptr()->data(), 0u);

    if (callS32(0x02b0dcd0u, self, actionInfo, flagBuf.ptr()->data(), slotIdxPtr) == 0) {
        writeU32(actionInfo + 0x0cu, 0u);
        return 0u;
    }

    const s32 slotIdx = readS32(slotIdxPtr);
    if (slotIdx < 0) {
        return 0u;
    }
    u8* const pouchItem = callPtr(0x032a1ca8u, readPtr(owner + 0x448u), slotIdx);
    if (pouchItem == nullptr) {
        return 0u;
    }

    const u32 actionKind = readU32(actionInfo + 0x00u);
    if (actionKind <= 1u) {
        return 1u;
    }

    if (actionKind == 2u) {
        if (callS32(0x02b0dad8u, self) != 0 ||
            (callS32(0x02b0da48u, self) != 0 &&
             (readU32(readPtr(pouchItem + 0x14u) + 0x19cu) & 1u) != 0u &&
             (readU8(pouchItem + 0x86u) & 1u) != 1u &&
             (static_cast<s32>(readU8(pouchItem + 0x148u)) < readS32(actionInfo + 0x04u) ||
              readU8(pouchItem + 0x148u) < 3u))) {
            if (readU8(flagBuf.ptr()->data()) == 0u) {
                writeU32(actionInfo + 0x0cu, 3u);
            }
            return 1u;
        }
    } else if (actionKind < 4u) {
        if (callS32(0x02b0dbf0u, self) != 0 || callS32(0x02b0da78u, self) != 0) {
            return 1u;
        }
    } else {
        if (actionKind != 4u) {
            return 1u;
        }
        if (callS32(0x02b0daa8u, self) != 0) {
            return 1u;
        }
    }

    writeU32(actionInfo + 0x0cu, 2u);
    return 1u;
}

u8* initActorSlotBinding_02b7dfe0(u8* mem, u8* actor) {
    u8* self = mem;
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x54u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    u8* const baseData = memberSlotOrAlloc(self, 0u, 0x40u);
    if (baseData != nullptr) {
        writeU32(baseData + 0x08u, 0u);
        writeU32(baseData + 0x00u, 0u);
        writeU32(baseData + 0x04u, 0u);
        writeU32(baseData + 0x10u, 0u);
        writeU32(baseData + 0x0cu, 0u);

        u8* const strA = memberSlotOrAlloc(baseData, 0x14u, 8u);
        if (strA != nullptr) {
            writeU32(strA + 0x00u, 0x10263a00u);
            writeU32(strA + 0x04u, kSafeStringVtblAddr);
        }

        u8* const strB = memberSlotOrAlloc(baseData, 0x1cu, 8u);
        if (strB != nullptr) {
            writeU32(strB + 0x00u, 0x10263a00u);
            writeU32(strB + 0x04u, kSafeStringVtblAddr);
        }

        writeU32(baseData + 0x24u, 0u);
        writeU32(baseData + 0x2cu, 0u);
        writeU32(baseData + 0x28u, 0u);
        writeU32(baseData + 0x34u, 0u);
        writeU32(baseData + 0x30u, 0u);
        writeU32(baseData + 0x3cu, 0u);
        writeU32(baseData + 0x38u, 0u);
    }

    if (readGuestS32(0x104867bcu) == 0) {
        writeGuestS32(0x104867bcu, 1);
        writeGuestU32(0x104867b8u, 0x101b09f4u);
    }

    u8* checkedActor = actor;
    if (checkedActor == nullptr ||
        vcallAt<s32>(checkedActor, 0xe8u, 0x0cu, guestPtr(0x104867b8u)) == 0) {
        checkedActor = nullptr;
    }
    writePtr(self + 0x40u, checkedActor);
    writeU16(self + 0x46u, 0xffffu);
    writeU16(self + 0x44u, 0xffffu);

    u8* const strC = memberSlotOrAlloc(self, 0x48u, 8u);
    if (strC != nullptr) {
        writeU32(strC + 0x00u, 0x10263a00u);
        writeU32(strC + 0x04u, kSafeStringVtblAddr);
    }
    writeU8(self + 0x50u, 0u);
    return self;
}

u32 getBoundHorseFlag_02bb76c0() {
    u8* const horseLink = callPtr(0x02bb7634u);
    if (callS32(0x0378da88u, horseLink) == 0) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* lock = nullptr;
    resolveActorHandle(actorHandle.ptr()->data(), horseLink, 0x101b6d90u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    const u32 result = callU32(0x030e2cb4u, actorHandle.ptr()->data(), 0u);
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    return result;
}

void destroyInventoryScreen_02f70038(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x0cu, 0x10231dd0u);
    writeU32(self + 0x10u, 0x10232300u);
    writeU32(self + 0xa8u, 0x10232310u);
    writeU32(self + 0xa4u, 0x10232328u);

    u8* const module = getModuleEntryIfActive(0x2cu, 0x104917d8u, 0x104917dcu, 0x1023115cu);
    if (module != nullptr) {
        callVoid(0x02f4df08u, module, 3u, 0u);
    }

    callVoid(0x0420cd64u, self + 0x1d68u, 3u, 0x9cu, 0x02f7949cu, 0u, 0u);
    callVoid(0x0420cd64u, self + 0x1b94u, 3u, 0x9cu, 0x02f7949cu, 0u, 0u);
    callVoid(0x03008534u, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void attachActorToTargetSlot_02b3f26c(u8* self, const u8* actorLink) {
    if (callS32(0x0378da88u, actorLink) == 0) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* lock = nullptr;
    resolveActorHandle(actorHandle.ptr()->data(), actorLink, 0x101ade24u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    const u32 target = callU32(0x030e0414u, actorHandle.ptr()->data());
    callVoid(0x02b38984u, self + 0x1cu, target, 1u);
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
}

u32 queryLinkedActorState_02c091fc(u8* self) {
    if (callS32(0x0378da88u, self + 0x544u) == 0) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* lock = nullptr;
    resolveActorHandle(actorHandle.ptr()->data(), self + 0x544u, 0x101bf638u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    const u32 result = callU32(0x02c031e0u, actorHandle.ptr()->data());
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    return result;
}

void updateWeaponPreviewStatus_02b16364(u8* self) {
    writeU8(self + 0x20u, 0u);
    writeU32(self + 0x04u, 0u);
    callVoid(0x02b15418u, self);
    callVoid(0x02b15528u, self);
    writeU8(self + 0x20u, readU8(self + 0x20u) & 0xfdu);

    u8* actor = callPtr(0x0378af6cu, readU32(self + 0x00u));
    if (readGuestS32(0x10485cd8u) == 0) {
        writeGuestS32(0x10485cd8u, 1);
        writeGuestU32(0x10485cdcu, 0x101ab6e4u);
    }
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
        actor = nullptr;
    }
    if (actor != nullptr && callS32(0x0339695cu, actor) != 0) {
        writeU32(self + 0x0cu, readGuestU32(0x101ab74cu));
    }

    u8* const holder = readPtr(readPtr(self + 0x00u) + 0x39cu);
    if (holder != nullptr) {
        u8* const container = readPtr(holder + 0x78u);
        if (container != nullptr) {
            u8* entryPtr = readPtr(container + 0x244u);
            if (0x1eu < readU32(container + 0x240u)) {
                entryPtr += 0x1eu * 4u;
            }
            u8* const entry = readPtr(entryPtr);
            if (entry != nullptr) {
                if (readU8(entry + 0x138u) != 0u) {
                    writeU8(self + 0x20u, readU8(self + 0x20u) | 8u);
                    return;
                }
                writeU8(self + 0x20u, readU8(self + 0x20u) & 0xf7u);
            }
        }
    }
}

u32 dispatchActorLinkAction_02b38a6c(u8* self, const u8* actorLink, u32 mode) {
    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* lock = nullptr;
    resolveActorHandle(actorHandle.ptr()->data(), actorLink, 0x101ad868u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    const u32 result = callU32(0x02b38a20u, self, actorHandle.ptr()->data(), mode);
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    return result;
}

u32 checkPlayerCanUseAction_02b624ec() {
    u8* const playerMgr = readGuestPtr(0x10463f38u);
    if (playerMgr == nullptr) {
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* lock = nullptr;
    resolveActorHandle(actorHandle.ptr()->data(), playerMgr + 0x34u, 0x101afe98u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    const u32 result = callU32(0x02d3ce78u, actorHandle.ptr()->data());
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    return result;
}

u32 checkPlayerHasEffect_02b628fc() {
    u8* const playerMgr = readGuestPtr(0x10463f38u);
    if (playerMgr == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> actorHandle;
    writeU8(actorHandle.ptr()->data() + 0x00u, 0u);
    writeU32(actorHandle.ptr()->data() + 0x04u, 0u);
    writeU8(actorHandle.ptr()->data() + 0x08u, 0u);

    u8* lock = nullptr;
    resolveActorHandle(actorHandle.ptr()->data(), playerMgr + 0x34u, 0x101afe98u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    const u32 result = callU32(0x02d40264u, actorHandle.ptr()->data());
    callVoid(0x031f9d70u, actorHandle.ptr()->data(), 2u);
    return result;
}

u32 resolveOwnedActorHandle_02d72f6c(u8* self, u8* outActorHandle) {
    u8* handleRes = nullptr;
    if (readS32(self + 0x2398u) == -1) {
        callVoid(0x031f9dc0u, outActorHandle, nullptr);
        return 0u;
    }

    u8* const lock = callPtr(0x0378d87cu, readU32(self + 0x2394u));
    u8* actor = callPtr(0x0378d8dcu, readU32(self + 0x2394u), readU32(self + 0x2398u),
                        readU8(self + 0x239cu));
    if (actor != nullptr) {
        if (readGuestS32(0x10485cd8u) == 0) {
            writeGuestS32(0x10485cd8u, 1);
            writeGuestU32(0x10485cdcu, 0x101e4e08u);
        }
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            actor = nullptr;
        }
        handleRes = callPtr(0x031f9dc0u, outActorHandle, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    if (handleRes != nullptr && callS32(0x030e0facu, outActorHandle) != 0) {
        return 1u;
    }
    return 0u;
}

void updateIntroAnimSequence_02f3fdc8(u8* self) {
    u8* anim = readPtr(self + 0x1b78u);
    if (anim == nullptr) {
        return;
    }

    if ((readU8(anim + 0x33u) & 1u) != 0u && readPtr(self + 0x1b7cu) != nullptr) {
        callVoid(0x02e7ef6cu, readPtr(self + 0x1b7cu));
        anim = readPtr(self + 0x1b78u);
        if (anim == nullptr) {
            return;
        }
    }

    const u32 maxFrameInt = callU32(0x03c457dcu, anim);
    const f32 maxFrame = static_cast<f32>(
        std::bit_cast<f64>((static_cast<u64>(0x43300000u) << 32) | static_cast<u64>(maxFrameInt)) -
        readGuestF64(0x1022bf48u));
    if (readF32(anim + 0x0cu) == maxFrame && readGuestS32(0x10469d58u) == 0) {
        if (readPtr(self + 0x1b80u) != nullptr) {
            callVoid(0x02e7e9bcu, readPtr(self + 0x1b80u), 1u);
        }
        if (((readU16(self + 0x182u) >> 6) & 1u) != 0u && callS32(0x03605df8u, self) != 0) {
            u8* const inputPtr = readPtr(self + 0x38u);
            if (inputPtr != nullptr && (readU32(inputPtr) & 2u) != 0u) {
                if (readPtr(self + 0x1b80u) != nullptr) {
                    callVoid(0x02e7b634u, readPtr(self + 0x1b80u));
                }
                vcallAt<void>(self, 0x0cu, 0x214u, guestPtr(0x1022c054u));
                callVoid(0x02f3fa48u, self);
                callVoid(0x03625e5cu, self + 0xd0u, guestPtr(0x10531780u));
            }
        }
    }
}

void updateDialogConfirmLabel_03014aa0(u8* self, u32 mode, s32 playConfirm) {
    if (playConfirm != 0) {
        u8* const subCtrl = readPtr(self + 0x1b6cu);
        if (subCtrl != nullptr) {
            vcallAt<void>(subCtrl, 0x14u, 0xd4u);
        }
    }

    botw::GuestLocal<std::array<u8, 8u>> labelKey;
    writeU32(labelKey.ptr()->data() + 0x04u, kSafeStringVtblAddr);

    if (mode == 3u) {
        writeU32(labelKey.ptr()->data() + 0x00u, 0x102518b0u);
        callVoid(0x03014918u, self, labelKey.ptr()->data(), playConfirm);
    } else if (mode == 5u) {
        writeU32(labelKey.ptr()->data() + 0x00u, 0x102518b8u);
        callVoid(0x03014918u, self, labelKey.ptr()->data(), playConfirm);
        callVoid(0x030149c8u, self, 0u);
        return;
    } else if (mode < 0x0bu || 0x0eu < mode) {
        writeU32(labelKey.ptr()->data() + 0x00u, 0x102518c0u);
        callVoid(0x03014918u, self, labelKey.ptr()->data(), playConfirm);
    } else {
        writeU32(labelKey.ptr()->data() + 0x00u, readGuestU32(0x1025189cu + mode * 4u));
        callVoid(0x03014918u, self, labelKey.ptr()->data(), playConfirm);
    }

    callVoid(0x030149c8u, self, 1u);
}

void syncBoneTransformPanes_02b31efc(u8* self) {
    u8* const boneAccessor = readPtr(readPtr(self + 0x04u) + 0x10u);
    if (boneAccessor == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x30u>> mtx;
    vcallAt<void>(boneAccessor, 0x00u, 0x24u, mtx.ptr()->data());

    u8* targetA = readPtr(self + 0x40u);
    if (targetA != nullptr) {
        u32 idA = readU32(self + 0x44u);
        if (readU32(targetA + 0x0cu) == idA) {
            bool proceed = true;
            if (readU32(targetA + 0x0cu) == idA) {
                if (callPtr(0x03b8474cu, targetA) != nullptr) {
                    proceed = false;
                } else {
                    targetA = readPtr(self + 0x40u);
                    if (targetA == nullptr) {
                        proceed = false;
                    } else {
                        idA = readU32(self + 0x44u);
                    }
                }
            }
            if (proceed && readU32(targetA + 0x0cu) == idA) {
                callVoid(0x03c6fe5cu, mtx.ptr()->data(), targetA + 0x7cu);
                const u32 fVal = readGuestU32(0x101acd14u);
                writeU32(targetA + 0x138u, readU32(targetA + 0x138u) | 8u);
                writeU32(targetA + 0x70u, fVal);
                writeU32(targetA + 0x74u, fVal);
                writeU32(targetA + 0x78u, fVal);
            }
        }
    }

    u8* const targetB = readPtr(self + 0x48u);
    if (targetB != nullptr && readU32(targetB + 0x0cu) == readU32(self + 0x4cu) &&
        readU32(targetB + 0x0cu) == readU32(self + 0x4cu)) {
        writeU32(targetB + 0x84u, readU32(mtx.ptr()->data() + 0x2cu));
        writeU32(targetB + 0x7cu, readU32(mtx.ptr()->data() + 0x0cu));
        writeU16(targetB + 0x54u, readU16(targetB + 0x54u) | 0x100u);
        writeU16(targetB + 0x56u, readU16(targetB + 0x56u) | 0x100u);
        writeU32(targetB + 0x80u, readU32(mtx.ptr()->data() + 0x1cu));
    }
}

BOTW_EXPORT(0x02f59670, &uking::ui::exitPauseScreenState_02f59670);
BOTW_EXPORT(0x02ff2434, &uking::ui::selectCompendiumTab_02ff2434);
BOTW_EXPORT(0x02e41950, &uking::ui::startGameOverFade_02e41950);
BOTW_EXPORT(0x02e7aad8, &uking::ui::initSubScreenBase_02e7aad8);
BOTW_EXPORT(0x030d35f8, &uking::ui::acquireLogEntry_030d35f8);
BOTW_EXPORT(0x02ff7590, &uking::ui::syncCompendiumSelection_02ff7590);
BOTW_EXPORT(0x02d46cb8, &uking::ui::initActorWatcherNode_02d46cb8);
BOTW_EXPORT(0x02b0df18, &uking::ui::evalPouchSlotAction_02b0df18);
BOTW_EXPORT(0x02b7dfe0, &uking::ui::initActorSlotBinding_02b7dfe0);
BOTW_EXPORT(0x02bb76c0, &uking::ui::getBoundHorseFlag_02bb76c0);
BOTW_EXPORT(0x02f70038, &uking::ui::destroyInventoryScreen_02f70038);
BOTW_EXPORT(0x02b3f26c, &uking::ui::attachActorToTargetSlot_02b3f26c);
BOTW_EXPORT(0x02c091fc, &uking::ui::queryLinkedActorState_02c091fc);
BOTW_EXPORT(0x02b16364, &uking::ui::updateWeaponPreviewStatus_02b16364);
BOTW_EXPORT(0x02b38a6c, &uking::ui::dispatchActorLinkAction_02b38a6c);
BOTW_EXPORT(0x02b624ec, &uking::ui::checkPlayerCanUseAction_02b624ec);
BOTW_EXPORT(0x02b628fc, &uking::ui::checkPlayerHasEffect_02b628fc);
BOTW_EXPORT(0x02d72f6c, &uking::ui::resolveOwnedActorHandle_02d72f6c);
BOTW_EXPORT(0x02f3fdc8, &uking::ui::updateIntroAnimSequence_02f3fdc8);
BOTW_EXPORT(0x03014aa0, &uking::ui::updateDialogConfirmLabel_03014aa0);
BOTW_EXPORT(0x02b31efc, &uking::ui::syncBoneTransformPanes_02b31efc);

} // namespace uking::ui
