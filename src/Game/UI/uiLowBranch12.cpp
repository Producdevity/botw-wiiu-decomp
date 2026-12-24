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

[[maybe_unused]] inline s8 readS8(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return *reinterpret_cast<const s8*>(ptr);
#else
    (void)ptr;
    return 0;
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

[[maybe_unused]] inline void initMapSubArrayBlock(u8* slot) {
    callVoid(0x04211384u, slot, 0x14cu);
    u8* const sub = memberSlotOrAlloc(slot, 0u, 0x14cu);
    if (sub != nullptr) {
        callVoid(0x0420cbd8u, sub, 6u, 0x0cu, 0x030fe6b0u);
        callVoid(0x0420cbd8u, sub + 0x48u, 6u, 0x0cu, 0x030fe6b0u);
        callVoid(0x0420cbd8u, sub + 0x90u, 6u, 0x0cu, 0x030fe6b0u);
        callVoid(0x0420cbd8u, sub + 0xd8u, 6u, 0x0cu, 0x030fe6b0u);
        if (guestAddrOf(sub) + 0x120u == 0u) {
            callVoid(0x0308e578u, 0x0cu);
        }
        u8* const tail = memberSlotOrAlloc(sub, 0x148u, 2u);
        if (tail != nullptr) {
            writeU16(tail, 0u);
        }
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
    if (module != nullptr && vcallAt<s32>(module, 0x0cu, 0x14u, guestPtr(rttiSlotAddr)) != 0) {
        return module;
    }
    return nullptr;
}

} // namespace

namespace uking::ui {

u8* constructUiMapSubData_030f2ad8(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x2cafcu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    u8* const head = (self != nullptr) ? self : callPtr(0x0308e578u, 2u);
    if (head != nullptr) {
        writeU16(head, 0u);
    }
    writeU8(self + 0x02u, 0u);
    writeU8(self + 0x03u, 0u);
    writeU8(self + 0x04u, 0u);

    callVoid(0x04211384u, self + 0x08u, 0x29800u);
    callVoid(0x0420cbd8u, self + 0x08u, 0x200u, 0x14cu, 0x030fef14u);

    u8* const base = self + 0x29808u;
    initMapSubArrayBlock(base + 0x004u);
    initMapSubArrayBlock(base + 0x150u);

    callVoid(0x04211384u, base + 0x29cu, 0x1a0u);
    callVoid(0x0420cbd8u, base + 0x29cu, 0x1au, 0x10u, 0x030fefe0u);
    if (guestAddrOf(base) + 0x43cu == 0u) {
        callVoid(0x0308e578u, 0x0cu);
    }

    writeU32(base + 0x448u, readGuestU32(0x1027e204u));
    u8* const mgr = readGuestPtr(0x1046e110u);
    writeU32(base + 0x450u, readU32(mgr + 0x20u));

    callVoid(0x04211384u, base + 0x454u, 0x5c0u);
    callVoid(0x0420cbd8u, base + 0x454u, 0x10u, 0x5cu, 0x030ff030u);
    callVoid(0x04211384u, base + 0xa18u, 0x40u);
    callVoid(0x04211384u, base + 0xa5cu, 0x800u);
    callVoid(0x0420cbd8u, base + 0xa5cu, 0x40u, 0x20u, 0x030ff0b0u);
    callVoid(0x04211384u, base + 0x1260u, 0x80u);
    callVoid(0x0420cbd8u, base + 0x1260u, 4u, 0x20u, 0x030ff130u);
    callVoid(0x04211384u, base + 0x12e8u, 0x2000u);
    callVoid(0x0420cbd8u, base + 0x12e8u, 0x80u, 0x40u, 0x030ff240u);

    u8* const tailFlag = memberSlotOrAlloc(base, 0x32f0u, 1u);
    if (tailFlag != nullptr) {
        writeU8(tailFlag, 0u);
    }

    const u32 fZero = readGuestU32(0x1027e200u);
    writeU32(base + 0x000u, 0u);
    writeU32(base + 0x44cu, 0u);
    writeU32(base + 0x444u, fZero);
    writeU32(base + 0x43cu, fZero);
    writeU32(base + 0x440u, fZero);

    u8* const subObj = readPtr(base + 0x450u);
    if (subObj != nullptr && readU8(subObj + 0x10u) != 0u) {
        writeGuestU8(0x1054b028u, static_cast<u8>(readGuestU8(0x1054b028u) | 0x80u));
    }

    writeU32(base + 0x32ecu, fZero);
    writeU32(base + 0x0a58u, 0u);
    writeU32(base + 0x125cu, 0u);
    writeU32(base + 0x12e4u, 0u);
    writeU32(base + 0x0a14u, 0u);
    writeU32(base + 0x12e0u, 0u);
    writeU32(base + 0x32e8u, 0u);
    writeU16(self, static_cast<u16>(readU16(self) | 0x10u));
    return self;
}

void updateMapScrollBounds_02fe286c(u8* self) {
    if (readPtr(self + 0x1dbcu) == nullptr) {
        return;
    }

    callVoid(0x02fe2744u, self, self + 0x1dc0u, self + 0x1dc4u, self + 0x1dc8u);
    callVoid(0x02f30bfcu, readPtr(self + 0x1dbcu), readU32(self + 0x1dc0u),
             readU32(self + 0x1dc4u));
    callVoid(0x02f30ce8u, readPtr(self + 0x1dbcu));

    const u32 mode = readU32(self + 0x1dccu);
    u32 stateArg = 0u;
    if (mode == 2u) {
        if (callF32(0x03089c10u, readU32(self + 0x1dc4u)) > readF32(self + 0x1dd0u)) {
            writeU8(self + 0x1dd8u, static_cast<u8>(readU8(self + 0x1dd8u) | 1u));
            callVoid(0x02f30cb0u, readPtr(self + 0x1dbcu), 0u);
            callVoid(0x02f30cc4u, readPtr(self + 0x1dbcu), 1u);
            return;
        }
        writeU8(self + 0x1dd8u, static_cast<u8>(readU8(self + 0x1dd8u) & 0xfeu));
    } else if (mode == 1u) {
        if (callF32(0x03089ba4u, readU32(self + 0x1dc0u)) < readF32(self + 0x1dd0u)) {
            writeU8(self + 0x1dd8u, static_cast<u8>(readU8(self + 0x1dd8u) | 1u));
            callVoid(0x02f30cb0u, readPtr(self + 0x1dbcu), 0u);
            callVoid(0x02f30cc4u, readPtr(self + 0x1dbcu), 0u);
            return;
        }
        writeU8(self + 0x1dd8u, static_cast<u8>(readU8(self + 0x1dd8u) & 0xfeu));
    } else if (mode == 3u) {
        u8 flags = readU8(self + 0x1dd8u);
        bool triggered = false;
        if (((flags >> 3) & 1u) != 1u) {
            if (readS32(self + 0x1dc8u) < readS32(self + 0x1dd4u)) {
                writeU8(self + 0x1dd8u, static_cast<u8>(flags | 1u));
                triggered = true;
            } else if (((flags >> 1) & 1u) == 0u) {
                flags = static_cast<u8>(flags & 0xfeu);
                writeU8(self + 0x1dd8u, flags);
            } else {
                botw::GuestLocal<botw::be<u32>> inputMask(0u);
                callVoid(0x030867fcu, inputMask.ptr(), guestPtr(0x10549fecu));
                if (((static_cast<u32>(*inputMask.ptr()) >> 4) & 1u) != 1u) {
                    writeU8(self + 0x1dd8u, static_cast<u8>(readU8(self + 0x1dd8u) | 1u));
                    triggered = true;
                } else {
                    flags = static_cast<u8>(readU8(self + 0x1dd8u) & 0xfeu);
                    writeU8(self + 0x1dd8u, flags);
                }
            }
        }
        if (triggered || (flags & 1u) != 0u) {
            callVoid(0x02f30cb0u, readPtr(self + 0x1dbcu), 1u);
            callVoid(0x02f30cc4u, readPtr(self + 0x1dbcu), 2u);
            return;
        }
    } else if (mode == 4u) {
        u8 flags = readU8(self + 0x1dd8u);
        if (((flags >> 2) & 1u) != 0u) {
            botw::GuestLocal<botw::be<u32>> inputMask(0u);
            callVoid(0x030867fcu, inputMask.ptr(), guestPtr(0x10549fecu));
            if (((static_cast<u32>(*inputMask.ptr()) >> 3) & 1u) == 1u) {
                flags = static_cast<u8>(readU8(self + 0x1dd8u) & 0xfeu);
                writeU8(self + 0x1dd8u, flags);
            } else {
                flags = static_cast<u8>(readU8(self + 0x1dd8u) | 1u);
                writeU8(self + 0x1dd8u, flags);
            }
        }
        if ((flags & 1u) != 0u) {
            stateArg = 2u;
        }
    }

    callVoid(0x02f30cb0u, readPtr(self + 0x1dbcu), stateArg);
    callVoid(0x02f30cc4u, readPtr(self + 0x1dbcu), 2u);
}

u8* constructUiShopScreen_0301c168(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x1d58u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03008710u, self);
    writeU32(self + 0x000cu, 0x10253014u);
    writeU32(self + 0x0010u, 0x102534e4u);
    writeU32(self + 0x00a8u, 0x102534f4u);
    writeU32(self + 0x00a4u, 0x1025350cu);

    writeU32(self + 0x1b78u, 0u);
    writeU32(self + 0x1b70u, 0u);
    writeU32(self + 0x1b88u, 0u);
    writeU32(self + 0x1b80u, 0u);
    writeU32(self + 0x1b84u, 0u);
    writeU32(self + 0x1b74u, 0u);
    writeU32(self + 0x1b7cu, 0u);
    writeU32(self + 0x1b68u, 0u);
    writeU32(self + 0x1b6cu, 0u);

    u8* const listNode = memberSlotOrAlloc(self, 0x1b8cu, 0x0cu);
    if (listNode != nullptr) {
        u8* const innerNode = memberSlotOrAlloc(listNode, 0u, 0x0cu);
        if (innerNode != nullptr) {
            writeU32(innerNode + 0x04u, 0u);
            writeU32(innerNode + 0x00u, 0u);
            writeU32(innerNode + 0x08u, 0u);
        }
    }

    writeU32(self + 0x1b98u, 0u);
    writeU32(self + 0x1b9cu, 0u);
    callVoid(0x02f2de78u, self + 0x1ba0u);
    writeU32(self + 0x1bacu, 0u);
    callVoid(0x0305d6b0u, self + 0x1bb0u);

    u8* const evt = memberSlotOrAlloc(self, 0x1cf4u, 0x10u);
    if (evt != nullptr) {
        u8* const evtBase = memberSlotOrAlloc(evt, 0u, 0x10u);
        if (evtBase != nullptr) {
            writePtr(evtBase + 0x04u, self);
            writeU32(evtBase + 0x00u, 0x10252de4u);
            writeU16(evtBase + 0x08u, 0u);
            writeU16(evtBase + 0x0au, 0xffffu);
            writeU32(evtBase + 0x0cu, 0x0301e924u);
        }
        writeU32(evt + 0x00u, 0x10252dfcu);
    }

    u8* const labelSlot = memberSlotOrAlloc(self, 0x1d04u, 0x54u);
    if (labelSlot == nullptr) {
        return self;
    }

    u8* const strOuter = memberSlotOrAlloc(labelSlot, 0u, 0x4cu);
    if (strOuter != nullptr) {
        u8* const strInner = memberSlotOrAlloc(strOuter, 0u, 0x4cu);
        if (strInner != nullptr) {
            initBufferedSafeString(strInner, 0x40u);
            writeU32(strInner + 0x04u, 0x10252ca4u);
            writeU8(readPtr(strInner), readGuestU8(0x10263a00u));
        }
        writeU32(strOuter + 0x04u, 0x10252cd4u);
    }
    writeU32(labelSlot + 0x4cu, 0xffffffffu);
    writeU32(labelSlot + 0x50u, 1u);
    return self;
}

u8* constructUiMessageDialog_02dbd9b4(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xe0u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    u8* const outer = memberSlotOrAlloc(self, 0x10u, 0x94u);
    if (outer != nullptr) {
        u8* const nodeA = memberSlotOrAlloc(outer, 0u, 0x58u);
        if (nodeA != nullptr) {
            u8* const nodeB = memberSlotOrAlloc(nodeA, 0u, 0x50u);
            if (nodeB != nullptr) {
                u8* const nodeC = memberSlotOrAlloc(nodeB, 0u, 0x50u);
                if (nodeC != nullptr) {
                    u8* const linkNode = memberSlotOrAlloc(nodeC, 0u, 0x10u);
                    if (linkNode != nullptr) {
                        writeU32(linkNode + 0x04u, 0u);
                        writePtr(linkNode + 0x08u, nodeC);
                        writeU32(linkNode + 0x00u, 0u);
                        writeU32(linkNode + 0x0cu, 0u);
                    }
                    callVoid(0x030a594cu, nodeC + 0x10u);
                    writeU32(nodeC + 0x4cu, 0x1027a5dcu);
                    writeU32(nodeC + 0x1cu, 0x1027a614u);

                    u8* const strOuter = memberSlotOrAlloc(nodeC, 0x20u, 0x2cu);
                    if (strOuter != nullptr) {
                        u8* const strInner = memberSlotOrAlloc(strOuter, 0u, 0x2cu);
                        if (strInner != nullptr) {
                            initBufferedSafeString(strInner, 0x20u);
                            writeU32(strInner + 0x04u, 0x101ea83cu);
                            writeU8(readPtr(strInner), readGuestU8(0x10263a00u));
                        }
                        writeU32(strOuter + 0x04u, 0x101ea86cu);
                    }
                }
                writeU32(nodeB + 0x4cu, 0x1027a624u);
                writeU32(nodeB + 0x1cu, 0x1027a664u);
            }
            writeU32(nodeA + 0x54u, 0u);
            writeU32(nodeA + 0x50u, readGuestU32(0x101ea994u));
            writeU32(nodeA + 0x1cu, 0x101ea8b4u);
            writeU32(nodeA + 0x4cu, 0x101ea8f4u);
        }
        writeU32(outer + 0x4cu, 0x101ea944u);
        writeU32(outer + 0x1cu, 0x101ea8d4u);
        callVoid(0x037fc164u, outer + 0x58u);
    }

    callVoid(0x037e5ec0u, self + 0xa4u);
    writeU32(self + 0xd8u, 0u);
    writeU32(self + 0xd4u, 0u);
    writeU8(self + 0xdcu, 0u);
    return self;
}

u8* constructUiItemInfo_02b563e0(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xbcu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, 0u);

    u8* const slotA = memberSlotOrAlloc(self, 0x04u, 0x5cu);
    if (slotA != nullptr) {
        u8* const innerA = memberSlotOrAlloc(slotA, 0u, 0x5cu);
        if (innerA != nullptr) {
            initBufferedSafeString(innerA, 0x50u);
            writeU32(innerA + 0x04u, 0x101af580u);
            writeU8(readPtr(innerA), readGuestU8(0x10263a00u));
        }
        writeU32(slotA + 0x04u, 0x101af5b0u);
    }

    u8* const slotB = memberSlotOrAlloc(self, 0x60u, 0x4cu);
    if (slotB != nullptr) {
        u8* const innerB = memberSlotOrAlloc(slotB, 0u, 0x4cu);
        if (innerB != nullptr) {
            initBufferedSafeString(innerB, 0x40u);
            writeU32(innerB + 0x04u, 0x101af518u);
            writeU8(readPtr(innerB), readGuestU8(0x10263a00u));
        }
        writeU32(slotB + 0x04u, 0x101af548u);
    }

    writeU8(self + 0xacu, 1u);
    writeU8(self + 0xadu, 1u);

    u8* const vec = memberSlotOrAlloc(self, 0xb0u, 0x0cu);
    if (vec != nullptr) {
        const u32 fVal = readGuestU32(0x101af5e8u);
        writeU32(vec + 0x00u, fVal);
        writeU32(vec + 0x08u, fVal);
        writeU32(vec + 0x04u, fVal);
    }
    return self;
}

u32 stepPointerVelocity_02e7394c(f32 dt, u8* state) {
    const f32 zero = readGuestF32(0x10217ad0u);
    const f32 k = readGuestF32(0x10469720u);
    const u32 dir = readU32(state + 0x58u);

    bool negate = false;
    bool useX = false;
    f32 base = zero;
    f32 delta = 0.0f;
    f32 nextPos = 0.0f;

    if (dir == 0u || dir == 1u) {
        negate = (dir == 0u);
        useX = false;
        f32 vel = readF32(state + 0x54u);
        base = readF32(state + 0x50u);
        if (negate) {
            vel = -vel;
        }
        delta = std::fmaf(-base, k, vel);
        nextPos = std::fmaf(delta, dt, base);
        if (negate) {
            nextPos = -nextPos;
        }
    } else if (dir == 2u || dir == 3u) {
        negate = (dir == 3u);
        useX = true;
        f32 vel = readF32(state + 0x54u);
        base = readF32(state + 0x4cu);
        if (negate) {
            vel = -vel;
        }
        delta = std::fmaf(-base, k, vel);
        nextPos = std::fmaf(delta, dt, base);
        if (negate) {
            nextPos = -nextPos;
        }
    } else {
        delta = std::fmaf(-zero, k, zero);
        nextPos = std::fmaf(delta, dt, zero);
    }

    f32 maxVal = readGuestF32(0x10469724u);
    if (nextPos > maxVal) {
        if (negate) {
            maxVal = -maxVal;
        }
        delta = maxVal - base;
    }

    if (useX) {
        writeF32(state + 0x4cu, readF32(state + 0x4cu) + delta);
    } else {
        writeF32(state + 0x50u, readF32(state + 0x50u) + delta);
    }

    const f32 one = readGuestF32(0x10217af4u);
    f32 scale = one;
    if (dt > zero) {
        scale = one / dt;
    }
    f32 damp = readGuestF32(0x1046971cu) * scale;
    if (damp >= zero) {
        if (damp > one) {
            damp = one;
        }
        writeF32(state + 0x54u, readF32(state + 0x54u) * damp);
    } else {
        writeF32(state + 0x54u, readF32(state + 0x54u) * zero);
    }

    if (readF32(state + 0x4cu) == readGuestF32(0x10549db0u) &&
        readF32(state + 0x50u) == readGuestF32(0x10549db4u)) {
        return 1u;
    }
    return 0u;
}

void setMapIconPairState_02f31ac4(u8* self, u32 state, s32 force) {
    if (force == 0 && state == readU32(self + 0x120u)) {
        return;
    }

    u8* const nodeA = readPtr(self + 0xe8u);
    if (state == 2u) {
        if (nodeA != nullptr) {
            if (force == 0) {
                const u8 st = readU8(nodeA + 0x55u);
                if (st == 2u || st == 1u) {
                    callVoid(0x03a31b10u, nodeA, 0u, 0u);
                }
            } else {
                callVoid(0x03a31b10u, nodeA, 0u, 1u);
            }
        }
        u8* const nodeB = readPtr(self + 0xecu);
        if (nodeB != nullptr) {
            if (force == 0) {
                const u8 st = readU8(nodeB + 0x55u);
                if (st == 2u || st == 1u) {
                    callVoid(0x03a31b10u, nodeB, 0u, 0u);
                }
            } else {
                callVoid(0x03a31b10u, nodeB, 0u, 1u);
            }
        }
    } else {
        u8* primary = nodeA;
        u8* secondary = readPtr(self + 0xecu);
        if (state == 1u) {
            primary = secondary;
            secondary = nodeA;
        }
        if (primary != nullptr) {
            if (force == 0) {
                const u8 st = readU8(primary + 0x55u);
                if (st == 3u || st == 0u) {
                    callVoid(0x03a31898u, primary, 0u, 0u, 1u);
                }
            } else {
                callVoid(0x03a31898u, primary, 0u, 1u, 1u);
            }
        }
        if (secondary != nullptr) {
            if (force == 0) {
                const u8 st = readU8(secondary + 0x55u);
                if (st == 2u || st == 1u) {
                    callVoid(0x03a31b10u, secondary, 0u, 0u);
                }
            } else {
                callVoid(0x03a31b10u, secondary, 0u, 1u);
            }
        }
    }

    writeU32(self + 0x120u, state);
}

u32 dispatchControlDirectionInput_02e7fb64(u8* self) {
    const u32 dir = readU32(self + 0x94u);
    const u32 mask = readU32(self + 0x20u);

    if (dir == 0u) {
        if ((mask & 1u) != 0u) {
            callVoid(0x02e7d128u, self, 0u);
            return 1u;
        }
        if (((mask >> 1) & 1u) != 0u) {
            callVoid(0x02e7d1bcu, self, 0u);
            return 1u;
        }
        if (((mask >> 4) & 1u) != 0u) {
            callVoid(0x02e7d3a8u, self, 0u);
            return 1u;
        }
        if (((mask >> 5) & 1u) != 0u) {
            callVoid(0x02e7d474u, self, 0u);
            return 1u;
        }
    } else if (dir == 1u) {
        if ((mask & 1u) != 0u) {
            callVoid(0x02e7d1bcu, self, 0u);
            return 1u;
        }
        if (((mask >> 1) & 1u) != 0u) {
            callVoid(0x02e7d128u, self, 0u);
            return 1u;
        }
        if (((mask >> 4) & 1u) != 0u) {
            callVoid(0x02e7d474u, self, 0u);
            return 1u;
        }
        if (((mask >> 5) & 1u) != 0u) {
            callVoid(0x02e7d3a8u, self, 0u);
            return 1u;
        }
    } else if (dir == 2u) {
        if (((mask >> 2) & 1u) != 0u) {
            callVoid(0x02e7d128u, self, 0u);
            return 1u;
        }
        if (((mask >> 3) & 1u) != 0u) {
            callVoid(0x02e7d1bcu, self, 0u);
            return 1u;
        }
        if (((mask >> 6) & 1u) != 0u) {
            callVoid(0x02e7d3a8u, self, 0u);
            return 1u;
        }
        if (((mask >> 7) & 1u) != 0u) {
            callVoid(0x02e7d474u, self, 0u);
            return 1u;
        }
    } else if (dir == 3u) {
        if (((mask >> 2) & 1u) != 0u) {
            callVoid(0x02e7d1bcu, self, 0u);
            return 1u;
        }
        if (((mask >> 3) & 1u) != 0u) {
            callVoid(0x02e7d128u, self, 0u);
            return 1u;
        }
        if (((mask >> 6) & 1u) != 0u) {
            callVoid(0x02e7d474u, self, 0u);
            return 1u;
        }
        if (((mask >> 7) & 1u) != 0u) {
            callVoid(0x02e7d3a8u, self, 0u);
            return 1u;
        }
    }
    return 0u;
}

void stepAlbumPageIndex_02efdd8c(u8* self, s32 forward) {
    u8* const base = self + 0x86b0u;
    if (forward == 0) {
        const s8 next = static_cast<s8>(readU8(base + 0x56u) - 1u);
        writeU32(base, 7u);
        if (next >= 0) {
            writeU8(base + 0x56u, static_cast<u8>(next));
        } else {
            writeU32(base, 8u);
            writeU8(base + 0x56u, 0u);
        }
    } else {
        const s8 next = static_cast<s8>(readU8(base + 0x56u) + 1u);
        writeU32(base, 6u);
        if (next < 3) {
            writeU8(base + 0x56u, static_cast<u8>(next));
        } else {
            writeU32(base, 8u);
            writeU8(base + 0x56u, 2u);
        }
    }

    u8* const module = getModuleEntryIfActive(0x2cu, 0x104917d8u, 0x104917dcu, 0x1022145cu);
    if (module != nullptr) {
        callVoid(0x02f4d618u, module, 0u);
        callVoid(0x03a3fd18u, module);
    }
}

u32 syncActorPosToVec_02e59eac(const u8* actorLink, u8* outVec) {
    botw::GuestLocal<std::array<u8, 12>> handle{};
    handle.ptr()->fill(0);
    u8* lock = nullptr;
    resolveActorHandle(handle.ptr()->data(), actorLink, 0x102161d8u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    u8* const actorPtr = callPtr(0x030e3a9cu, handle.ptr()->data());
    callVoid(0x03c6fe5cu, actorPtr, outVec);
    callVoid(0x031f9d70u, handle.ptr()->data(), 2u);
    return 1u;
}

void updateEquipSlotCacheState_02b4cfe0(u8* self, u32 slotIdx) {
    u8* const entry = (slotIdx < 9u) ? (self + slotIdx * 0x10u) : self;
    if (readU8(entry + 0x0cu) != 0u) {
        return;
    }

    botw::GuestLocal<botw::be<u32>> itemId(readU32(entry + 0x00u));
    u8* const info = vcallAt<u8*>(self, 0x150u, 0x5cu, itemId.ptr());
    if (readU32(entry + 0x04u) == readU32(info + 0x04u)) {
        writeU8(entry + 0x0cu, 1u);
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> handle{};
    handle.ptr()->fill(0);
    const s32 ok = callS32(0x02b481a0u, readU32(self + 0x94u), slotIdx + 2u, handle.ptr()->data());
    if (ok == 0 || callS32(0x030e0f04u, handle.ptr()->data()) != 0) {
        writeU8(entry + 0x0cu, 1u);
    }
    callVoid(0x031f9d70u, handle.ptr()->data(), 2u);
}

void resolveUiActorRef_02e56994(u8* ctx, u8* outHandle) {
    if (outHandle == nullptr) {
        return;
    }
    callVoid(0x02dc8834u, readGuestPtr(0x1046407cu), outHandle);
    if (readS32(outHandle + 0x04u) != 0) {
        return;
    }

    u8* const link = callPtr(0x031f6990u, ctx);
    if (callS32(0x0378da88u, link) == 0) {
        return;
    }

    u8* lock = nullptr;
    resolveActorHandle(outHandle, link, 0x102161d8u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
}

void copyGlobalTargetPos_02b19750(u8* outBox) {
    botw::GuestLocal<std::array<u8, 12>> handle{};
    handle.ptr()->fill(0);
    u8* const globalObj = readGuestPtr(0x10463f38u);
    u8* lock = nullptr;
    resolveActorHandle(handle.ptr()->data(), globalObj + 0x34u, 0x101ab90cu, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    u8* const actorPtr = callPtr(0x030e3a9cu, handle.ptr()->data());
    callVoid(0x03c6fe5cu, actorPtr, outBox + 0x2cu);
    callVoid(0x031f9d70u, handle.ptr()->data(), 2u);
}

u32 queryActorSlotItemStatus_02b70fc4(const u8* actorLink, u32 arg) {
    botw::GuestLocal<std::array<u8, 12>> handle{};
    handle.ptr()->fill(0);
    u8* lock = nullptr;
    resolveActorHandle(handle.ptr()->data(), actorLink, 0x101afe98u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    const u32 result = callU32(0x02b70f5cu, handle.ptr()->data(), arg);
    callVoid(0x031f9d70u, handle.ptr()->data(), 2u);
    return result;
}

u32 queryActorSlotSubStatus_02b72174(const u8* actorLink, u32 arg) {
    botw::GuestLocal<std::array<u8, 12>> handle{};
    handle.ptr()->fill(0);
    u8* lock = nullptr;
    resolveActorHandle(handle.ptr()->data(), actorLink, 0x101afe98u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    const u32 result = callU32(0x02af6c38u, handle.ptr()->data(), arg);
    callVoid(0x031f9d70u, handle.ptr()->data(), 2u);
    return result;
}

u32 evalActorHandlePredicate_02e57648(u32 arg, const u8* actorLink) {
    botw::GuestLocal<std::array<u8, 12>> handle{};
    handle.ptr()->fill(0);
    u8* lock = nullptr;
    resolveActorHandle(handle.ptr()->data(), actorLink, 0x102161d8u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    const u32 result = callU32(0x02e5754cu, arg, handle.ptr()->data());
    callVoid(0x031f9d70u, handle.ptr()->data(), 2u);
    return result;
}

u32 getOwnerActorLabel_02d45824(const u8* self) {
    botw::GuestLocal<std::array<u8, 12>> handle{};
    handle.ptr()->fill(0);
    u8* link = readPtr(readPtr(self + 0x08u) + 0x488u);
    if (link == nullptr) {
        link = callPtr(0x037b4dd0u);
    }
    u8* lock = nullptr;
    resolveActorHandle(handle.ptr()->data(), link, 0x101e3ee0u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    const u32 result = callU32(0x030e742cu, handle.ptr()->data());
    callVoid(0x031f9d70u, handle.ptr()->data(), 2u);
    return result;
}

void updatePauseScreenStatus_02f61730(u8* self) {
    u8 state = 0u;
    u8* const ctrl = readGuestPtr(0x10463798u);
    if (((readU32(ctrl + 0x4cu) >> 4) & 1u) != 0u && callS32(0x02a2d920u, ctrl, 5u) != 0) {
        state = 1u;
    }

    const bool changed = (state != 0u && state != readU8(self + 0x21b8u));
    if (callS32(0x02e90d74u, readGuestPtr(0x104698f8u)) != 0) {
        u8 flagA = 0u;
        if (callS32(0x03a3e8e8u, self) != 0 && callS32(0x03089a80u) != 0) {
            flagA = 1u;
        }
        u8 flagB = 0u;
        u8* const uiState = readGuestPtr(0x1046bdd8u);
        const u32 uiMask = readU32(uiState + 0x40814u);
        if ((uiMask & 0x8000u) != 0u && (uiMask & 0x2000u) != 0u) {
            flagB = 1u;
        }
        if ((flagA | flagB) != 0u || changed) {
            vcallAt<void>(self, 0x0cu, 0x34u, 0xfffffffcu);
            callVoid(0x0308a348u, readU32(readPtr(self + 0x18u) + 0x0cu));
        }
    }
    writeU8(self + 0x21b8u, state);
}

u32 canPauseGameInput_02f66050(const u8* self) {
    u8* const module = getModuleEntryIfActive(0x3eu, 0x10491e58u, 0x10491e54u, 0x1022f5d0u);
    if (module != nullptr) {
        if (callS32(0x03a3e880u, module) != 0 || callS32(0x03a3e8acu, module) != 0) {
            return 0u;
        }
    }
    if (readS32(self + 0x1b6cu) != 0 && callS32(0x02f2bfccu, readPtr(self + 0x1b6cu)) != 0) {
        return 0u;
    }
    u8* const sub = readPtr(self + 0x21acu);
    if (sub != nullptr) {
        const s32 st = readS32(sub + 0x8cu);
        if (st == 7 || st == 1 || st == 3 || st == 5) {
            return 0u;
        }
    }
    return 1u;
}

void toggleAlbumEditMode_02efdef4(u8* self) {
    const u8 nextFlag = static_cast<u8>(readU8(self + 0x870bu) ^ 1u);
    writeU8(self + 0x870bu, nextFlag);
    callVoid(0x02ea9d94u, readGuestPtr(0x104698f8u));
    if ((nextFlag & 1u) == 0u) {
        writeU32(self + 0x86b0u, 5u);
        writeU8(self + 0x870au, 0u);
    } else {
        writeU32(self + 0x86b0u, 4u);
        callVoid(0x02efdec4u, self);
    }

    u8* const module = getModuleEntryIfActive(0x2cu, 0x104917d8u, 0x104917dcu, 0x1022145cu);
    if (module != nullptr) {
        callVoid(0x02f4d618u, module, 0u);
        callVoid(0x03a3fd18u, module);
    }
}

void notifyGlobalPlayerActor_02b144e4(u8* self, u32 arg) {
    botw::GuestLocal<std::array<u8, 12>> handle{};
    handle.ptr()->fill(0);
    u8* const link = callPtr(0x02b13538u, self);
    u8* lock = nullptr;
    resolveActorHandle(handle.ptr()->data(), link, 0x101ab57cu, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    callVoid(0x0247a354u, handle.ptr()->data(), arg);
    callVoid(0x031f9d70u, handle.ptr()->data(), 2u);
}

u32 initUiCaptureBuffer_02c57a04(u8* self, const u8* target) {
    if (readGuestS32(0x10490cecu) == 0) {
        writeGuestS32(0x10490cecu, 1);
        writeGuestU32(0x10490e48u, 0x101c6d24u);
    }
    if (target == nullptr || vcallAt<s32>(target, 0x04u, 0x0cu, guestPtr(0x10490e48u)) == 0) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 8>> nameView{};
    writeU32(nameView.ptr()->data() + 0x00u, 0x101c6d44u);
    writeU32(nameView.ptr()->data() + 0x04u, kSafeStringVtblAddr);

    u8* const heap =
        callPtr(0x030a5fa0u, nullptr, nameView.ptr()->data(), readU32(target + 0x08u), 4u, 1u, 0u);
    writePtr(self + 0x04u, heap);

    u8* const buf = callPtr(0x0308e5a0u, 0x10u, heap, 4u);
    if (buf == nullptr) {
        writeU32(self + 0x08u, 0u);
    } else {
        writeU32(buf + 0x04u, 0u);
        writeU32(buf + 0x0cu, 0x101c6d34u);
        writeU32(buf + 0x08u, 0u);
        writeU32(buf + 0x00u, 0u);
        writePtr(self + 0x08u, buf);
    }
    return 1u;
}

u8* resolveGlobalUiActor_02e5b6b0(u8* outHandle) {
    u8* const globalObj = readGuestPtr(0x10463f38u);
    if (globalObj == nullptr) {
        return nullptr;
    }
    u8* lock = nullptr;
    u8* const res = resolveActorHandle(outHandle, globalObj + 0x40u, 0x102161d8u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    return (readS32(globalObj + 0x44u) == -1) ? nullptr : res;
}

void dispatchActorHandleCallback_02e562bc(u32 arg, const u8* actorLink) {
    botw::GuestLocal<std::array<u8, 12>> handle{};
    handle.ptr()->fill(0);
    u8* lock = nullptr;
    resolveActorHandle(handle.ptr()->data(), actorLink, 0x102161d8u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    callVoid(0x02e56268u, arg, handle.ptr()->data());
    callVoid(0x031f9d70u, handle.ptr()->data(), 2u);
}

u32 checkActorDualPartsFlag_02c1b7bc(u8* actor, s32 requireBoth) {
    if (readGuestS32(0x10486d90u) == 0) {
        writeGuestS32(0x10486d90u, 1);
        writeGuestU32(0x10486d94u, 0x101c078cu);
    }
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10486d94u)) == 0) {
        return callU32(0x02c1b6c0u, actor, 0u);
    }

    const u8 flagA = readU8(readPtr(actor + 0x9dcu) + 0x129u);
    if (requireBoth == 0) {
        if (flagA == 0u && readU8(readPtr(actor + 0x9e0u) + 0x129u) == 0u) {
            return 0u;
        }
        return 1u;
    }
    if (flagA != 0u && readU8(readPtr(actor + 0x9e0u) + 0x129u) != 0u) {
        return 1u;
    }
    return 0u;
}

u32 queryActorSlotFlagA_02b66480(const u8* actorLink) {
    botw::GuestLocal<std::array<u8, 12>> handle{};
    handle.ptr()->fill(0);
    u8* lock = nullptr;
    resolveActorHandle(handle.ptr()->data(), actorLink, 0x101afe98u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    const u32 result = callU32(0x02b662a0u, handle.ptr()->data());
    callVoid(0x031f9d70u, handle.ptr()->data(), 2u);
    return result;
}

u32 queryActorSlotFlagB_02b71914(const u8* actorLink) {
    botw::GuestLocal<std::array<u8, 12>> handle{};
    handle.ptr()->fill(0);
    u8* lock = nullptr;
    resolveActorHandle(handle.ptr()->data(), actorLink, 0x101afe98u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    const u32 result = callU32(0x0202d128u, handle.ptr()->data());
    callVoid(0x031f9d70u, handle.ptr()->data(), 2u);
    return result;
}

void clearActorSlotHandle_02b85af4(const u8* actorLink) {
    botw::GuestLocal<std::array<u8, 12>> handle{};
    handle.ptr()->fill(0);
    u8* lock = nullptr;
    resolveActorHandle(handle.ptr()->data(), actorLink, 0x101b0de8u, &lock);
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    callVoid(0x030e0984u, handle.ptr()->data(), 0u);
    callVoid(0x031f9d70u, handle.ptr()->data(), 2u);
}

u32 getActorOrFallbackPos_030e4cdc(u8* self, u8* outPos) {
    u8* const actor = readPtr(self + 0x04u);
    if (actor != nullptr) {
        if (readGuestS32(0x10485cd8u) == 0) {
            writeGuestS32(0x10485cd8u, 1);
            writeGuestU32(0x10485cdcu, 0x1027d3b0u);
        }
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0) {
            botw::GuestLocal<std::array<u8, 8>> argStr{};
            writeU32(argStr.ptr()->data() + 0x00u, 0x1027d550u);
            writeU32(argStr.ptr()->data() + 0x04u, kSafeStringVtblAddr);
            callVoid(0x030e3a98u, self, 1u, argStr.ptr()->data());
            u8* const sub = readPtr(actor + 0xf4u);
            if (sub != nullptr) {
                callVoid(0x034898ecu, sub, outPos);
                return 1u;
            }
        }
    }

    u8* const mtx = callPtr(0x030e3a9cu, self);
    writeU32(outPos + 0x00u, readU32(mtx + 0x0cu));
    writeU32(outPos + 0x04u, readU32(mtx + 0x1cu));
    writeU32(outPos + 0x08u, readU32(mtx + 0x2cu));
    return 0u;
}

void initUiTargetActorEffect_02b0d350(u8* self) {
    if (callS32(0x02b0d320u, self) == 0 || readU8(self + 0x10u) != 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 20>> param{};
    writeU32(param.ptr()->data() + 0x04u, callU32(0x02b0d2ecu, self));
    writeU32(param.ptr()->data() + 0x00u, 4u);
    writeU32(param.ptr()->data() + 0x10u, 0xffffffffu);
    writeU32(param.ptr()->data() + 0x08u, 4u);
    writeU32(param.ptr()->data() + 0x0cu, 0x180u);
    callVoid(0x02af8df4u, self, param.ptr()->data());

    u8* const actor = readPtr(self + 0x04u);
    if (readGuestS32(0x10487aa4u) == 0) {
        writeGuestS32(0x10487aa4u, 1);
        writeGuestU32(0x10487aa0u, 0x101ab120u);
    }
    if (actor != nullptr && vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10487aa0u)) != 0) {
        if (((readU16(actor + 0xea4u) >> 9) & 1u) == 0u) {
            writeU32(actor + 0xf00u, readU32(actor + 0xf00u) | 0x4000000u);
        }
    }

    if (callS32(0x0383f634u, self + 0x38u) == 0) {
        callVoid(0x0383e968u, readPtr(self + 0x04u), guestPtr(0x101ab130u), 2u, self + 0x38u);
    }
}

BOTW_EXPORT(0x030f2ad8, &uking::ui::constructUiMapSubData_030f2ad8);
BOTW_EXPORT(0x02fe286c, &uking::ui::updateMapScrollBounds_02fe286c);
BOTW_EXPORT(0x0301c168, &uking::ui::constructUiShopScreen_0301c168);
BOTW_EXPORT(0x02dbd9b4, &uking::ui::constructUiMessageDialog_02dbd9b4);
BOTW_EXPORT(0x02b563e0, &uking::ui::constructUiItemInfo_02b563e0);
BOTW_EXPORT(0x02e7394c, &uking::ui::stepPointerVelocity_02e7394c);
BOTW_EXPORT(0x02f31ac4, &uking::ui::setMapIconPairState_02f31ac4);
BOTW_EXPORT(0x02e7fb64, &uking::ui::dispatchControlDirectionInput_02e7fb64);
BOTW_EXPORT(0x02efdd8c, &uking::ui::stepAlbumPageIndex_02efdd8c);
BOTW_EXPORT(0x02e59eac, &uking::ui::syncActorPosToVec_02e59eac);
BOTW_EXPORT(0x02b4cfe0, &uking::ui::updateEquipSlotCacheState_02b4cfe0);
BOTW_EXPORT(0x02e56994, &uking::ui::resolveUiActorRef_02e56994);
BOTW_EXPORT(0x02b19750, &uking::ui::copyGlobalTargetPos_02b19750);
BOTW_EXPORT(0x02b70fc4, &uking::ui::queryActorSlotItemStatus_02b70fc4);
BOTW_EXPORT(0x02b72174, &uking::ui::queryActorSlotSubStatus_02b72174);
BOTW_EXPORT(0x02e57648, &uking::ui::evalActorHandlePredicate_02e57648);
BOTW_EXPORT(0x02d45824, &uking::ui::getOwnerActorLabel_02d45824);
BOTW_EXPORT(0x02f61730, &uking::ui::updatePauseScreenStatus_02f61730);
BOTW_EXPORT(0x02f66050, &uking::ui::canPauseGameInput_02f66050);
BOTW_EXPORT(0x02efdef4, &uking::ui::toggleAlbumEditMode_02efdef4);
BOTW_EXPORT(0x02b144e4, &uking::ui::notifyGlobalPlayerActor_02b144e4);
BOTW_EXPORT(0x02c57a04, &uking::ui::initUiCaptureBuffer_02c57a04);
BOTW_EXPORT(0x02e5b6b0, &uking::ui::resolveGlobalUiActor_02e5b6b0);
BOTW_EXPORT(0x02e562bc, &uking::ui::dispatchActorHandleCallback_02e562bc);
BOTW_EXPORT(0x02c1b7bc, &uking::ui::checkActorDualPartsFlag_02c1b7bc);
BOTW_EXPORT(0x02b66480, &uking::ui::queryActorSlotFlagA_02b66480);
BOTW_EXPORT(0x02b71914, &uking::ui::queryActorSlotFlagB_02b71914);
BOTW_EXPORT(0x02b85af4, &uking::ui::clearActorSlotHandle_02b85af4);
BOTW_EXPORT(0x030e4cdc, &uking::ui::getActorOrFallbackPos_030e4cdc);
BOTW_EXPORT(0x02b0d350, &uking::ui::initUiTargetActorEffect_02b0d350);

} // namespace uking::ui
