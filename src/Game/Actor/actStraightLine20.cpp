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
[[maybe_unused]] constexpr u32 kOSGetCoreIdAddr = 0x04005070u;

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(ptr));
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(ptr));
}

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const be<u16>*>(ptr));
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(ptr));
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const gptr<u8>*>(ptr));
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
    const u32 target = static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<be<u32>*>(ptr) = val; }

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) { *reinterpret_cast<be<u16>*>(ptr) = val; }

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) { *reinterpret_cast<be<f32>*>(ptr) = val; }

[[maybe_unused]] inline void writePtr(u8* ptr, u8* val) { *reinterpret_cast<gptr<u8>*>(ptr) = val; }

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr + 0x00u, cstrAddr);
    writeU32(ptr + 0x04u, kSafeStringVtable);
}

[[maybe_unused]] inline void copyGuestPair(u8* dst, u32 srcAddr) {
    writeU32(dst + 0x00u, readGuestU32(srcAddr + 0x00u));
    writeU32(dst + 0x04u, readGuestU32(srcAddr + 0x04u));
}

[[maybe_unused]] inline void copyVec3(u8* dst, const u8* src) {
    writeU32(dst + 0x00u, readU32(src + 0x00u));
    writeU32(dst + 0x04u, readU32(src + 0x04u));
    writeU32(dst + 0x08u, readU32(src + 0x08u));
}

[[maybe_unused]] inline void copyActorPos(u8* dst, const u8* actor) {
    writeU32(dst + 0x00u, readU32(actor + 0x204u));
    writeU32(dst + 0x04u, readU32(actor + 0x214u));
    writeU32(dst + 0x08u, readU32(actor + 0x224u));
}

[[maybe_unused]] inline bool hasSubObj(const u8* self, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(botw::host_to_guest(self) + offset) != 0u;
#else
    return (self + offset) != nullptr;
#endif
}

[[maybe_unused]] inline f32 ppcS32BiasToF32(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | (rawVal ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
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

[[maybe_unused]] inline void releaseEffectSlot(u8* slot, u32 strAddr) {
    u8* handle = readPtr(slot);
    if (handle != nullptr && readU32(handle + 0x0cu) == readU32(slot + 0x04u)) {
        u8* owner = readPtr(handle + 0x10u);
        callVoid(0x03b9f470u, owner, guestPtr(strAddr), readU32(readPtr(handle + 0x14u)));
        u8* curHandle = readPtr(slot);
        callVoid(0x03ba12a8u, owner, curHandle, guestPtr(strAddr),
                 readU32(readPtr(curHandle + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(slot), 0xffffffffu);
    }
}

[[maybe_unused]] inline u8* allocPoolNode(u8* self, const u8* entry) {
    if (readS32(self + 0x14u) <= readS32(self + 0x08u)) {
        return nullptr;
    }

    u8* node = readPtr(self + 0x0cu);
    if (node == nullptr) {
        callVoid(0x0308e7e8u, self, 0x0cu);
        writeU32(self + 0x08u, readU32(self + 0x08u) + 1u);
        return nullptr;
    }

    writePtr(self + 0x0cu, readPtr(node + 0x00u));
    copyVec3(node, entry);
    writeU32(node + 0x0cu, 0u);
    writeU32(node + 0x10u, 0u);
    callVoid(0x0308e7e8u, self, node + 0x0cu);
    writeU32(self + 0x08u, readU32(self + 0x08u) + 1u);
    return node;
}

} // namespace

namespace uking {

void updateHeightAction0298778c(u8* self) {
    s32 stepIdx = readS32(self + 0x48u);
    const s32 maxIdx = readS32(readPtr(self + 0x30u));
    u8* actor = nullptr;

    if (maxIdx > 0) {
        if (stepIdx != 0) {
            if (stepIdx != maxIdx) {
                const s32 rnd = static_cast<s32>(callU32(0x030c499cu, readGuestPtr(0x1046c948u)));
                if (rnd < 0) {
                    stepIdx += 1;
                    actor = readPtr(self);
                } else {
                    stepIdx -= 1;
                    actor = readPtr(self);
                }
            } else {
                stepIdx -= 1;
                actor = readPtr(self);
            }
        } else {
            stepIdx += 1;
            actor = readPtr(self);
        }
    } else {
        actor = readPtr(self);
    }

    botw::GuestLocal<std::array<u8, 0x69c>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* keyStr = buf + 0x00u;
    u8* vec = buf + 0x08u;
    u8* paramPack = buf + 0x14u;

    copyActorPos(vec, actor);
    const f32 nextY = callF32(0x02986f28u, self, static_cast<u32>(stepIdx));
    writeF32(vec + 0x04u, nextY);

    callVoid(0x0420cbd8u, paramPack, 0x20u, 0x34u, 0x02987d28u);
    writeU32(paramPack + 0x680u, 0u);
    writeSafeString(keyStr, 0x10174568u);
    callVoid(0x030ec7dcu, paramPack, vec, keyStr, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x10174574u), paramPack);
    callVoid(0x0420cd64u, paramPack, 0x20u, 0x34u, 0x02987dc4u, 0u, 0u);
}

void destroyActorSub02024dd4(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x000u, 0x10005d3cu);
    writeU32(self + 0x0ecu, 0x10005d64u);
    writeU32(self + 0x0f0u, 0x10005d4cu);
    callVoid(0x0378da14u, self + 0xcc0u);
    callVoid(0x0378da14u, self + 0xc9cu);
    if (hasSubObj(self, 0xbfcu)) {
        callVoid(0x0333bcecu, self + 0xc64u, 2u);
        callVoid(0x0333bcecu, self + 0xc58u, 2u);
    }
    callVoid(0x0378da14u, self + 0xb28u);
    callVoid(0x0378da14u, self + 0xb1cu);
    callVoid(0x03126a1cu, self + 0xb0cu, 2u);
    callVoid(0x0378da14u, self + 0xaecu);
    callVoid(0x0247d668u, self + 0xac0u, 2u);
    callVoid(0x0200bfecu, self + 0xa60u, 6u, 0x10u, 0x0202e310u, 0u, 0u);
    callVoid(0x0378da14u, self + 0xa00u);
    if (hasSubObj(self, 0x998u)) {
        writeU32(self + 0x9b8u, 0x101a9828u);
    }
    callVoid(0x033bcc70u, self + 0x930u, 2u);
    writeU32(self + 0x8f4u, 0x101c039cu);
    callVoid(0x0332d9f0u, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void selectModeFlags02588274(u8* unusedObj, u32 mode) {
    (void)unusedObj;
    if (mode == 0u) {
        callVoid(0x02e1a840u, 1u, 0u);
        callVoid(0x02e1a870u, 0u, 0u);
        callVoid(0x02e1a850u, 0u, 0u);
        callVoid(0x02e1a860u, 0u, 0u);
        return;
    }
    if (mode == 1u) {
        callVoid(0x02e1a870u, 1u, 0u);
        callVoid(0x02e1a840u, 0u, 0u);
        callVoid(0x02e1a850u, 0u, 0u);
        callVoid(0x02e1a860u, 0u, 0u);
        return;
    }
    if (mode < 3u) {
        callVoid(0x02e1a850u, 1u, 0u);
        callVoid(0x02e1a840u, 0u, 0u);
        callVoid(0x02e1a870u, 0u, 0u);
        callVoid(0x02e1a860u, 0u, 0u);
        return;
    }
    if (mode == 3u) {
        callVoid(0x02e1a860u, 1u, 0u);
        callVoid(0x02e1a840u, 0u, 0u);
        callVoid(0x02e1a870u, 0u, 0u);
        callVoid(0x02e1a850u, 0u, 0u);
    }
}

u32 allocPair02afada4(u8* pairOut, u8* heap) {
    u8* first = callPtr(0x0308e5a0u, 0x18u, heap, 4u);
    if (first == nullptr) {
        writeU32(pairOut + 0x00u, 0u);
        return 0u;
    }

    writeU32(first + 0x00u, 0x101a9838u);
    writeU32(first + 0x08u, 0u);
    writeU32(first + 0x10u, 0xffffffffu);
    writeU32(first + 0x0cu, 0u);
    writeU32(first + 0x14u, 0xffffffffu);
    writeU32(first + 0x04u, 0u);
    writePtr(pairOut + 0x00u, first);

    u8* second = callPtr(0x0308e5a0u, 0x18u, heap, 4u);
    if (second == nullptr) {
        writeU32(pairOut + 0x04u, 0u);
        return 0u;
    }

    writeU32(second + 0x00u, 0x101a9838u);
    writeU32(second + 0x08u, 0u);
    writeU32(second + 0x10u, 0xffffffffu);
    writeU32(second + 0x0cu, 0u);
    writeU32(second + 0x14u, 0xffffffffu);
    writeU32(second + 0x04u, 0u);
    writePtr(pairOut + 0x04u, second);
    return 1u;
}

void updateSwitchState021a4724(u8* self) {
    u8* target = callPtr(0x021a467cu, self);
    if (target == nullptr) {
        callVoid(0x030ea2e0u, self);
        *(self + 0x0bu) = static_cast<u8>(*(self + 0x0bu) | 4u);
        return;
    }

    const u32 idx = readU32(readPtr(self + 0x10u));
    if (idx < 3u) {
        callVoid(0x035f2a94u, target, static_cast<u32>(readGuestU8(0x1003e12cu + idx)));
        const u32 mode = readU32(readPtr(self + 0x14u));
        if (mode == 0u) {
            callVoid(0x035f2888u, target, 1u);
            return;
        }
        if (mode == 1u) {
            callVoid(0x035f2888u, target, 0u);
            return;
        }
    }

    callVoid(0x030ea2e0u, self);
    *(self + 0x0bu) = static_cast<u8>(*(self + 0x0bu) | 4u);
}

void cleanupEffects02678218(u8* self) {
    callVoid(0x0267ac70u, self);
    callVoid(0x0379884cu, readPtr(self), readU32(self + 0x48u));
    releaseEffectSlot(self + 0x2cu, 0x10106910u);
    releaseEffectSlot(self + 0x34u, 0x10106928u);
}

void updateHoldTimer024c72bc(u8* self) {
    if (((readU32(self + 0x1acu) >> 5) & 1u) != 1u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x20>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* str = buf + 0x00u;
    u8* vec = buf + 0x10u;

    *(str + 0x00u) = 0u;
    *(str + 0x08u) = 0u;
    writeU32(str + 0x04u, 0u);
    callVoid(0x02d41c94u, str);

    const u8* pos = callPtr(0x030e3b74u, str);
    copyVec3(vec, pos);
    callVoid(0x029505e4u, readPtr(self), vec);

    u8* timeMgr = readGuestPtr(0x1047c258u);
    if (((readU32(self + 0x1acu) >> 6) & 1u) != 0u) {
        const u32 coreId = callU32(kOSGetCoreIdAddr);
        u32 slotIdx = readGuestU32(0x1054aba0u + coreId * 4u);
        u32 tableOffset = 0xd8u;
        if (slotIdx < 3u) {
            tableOffset += slotIdx * 4u;
        }
        const f32 nextTimer = readF32(self + 0x150u) + readF32(readPtr(timeMgr + tableOffset));
        writeF32(self + 0x150u, nextTimer);
        if (readGuestF32(0x100c8720u) < nextTimer) {
            writeU32(self + 0x1acu, readU32(self + 0x1acu) & 0xffffff9fu);
            callVoid(0x02950880u, readPtr(self));
        }
    }

    callVoid(0x031f9d70u, str, 2u);
}

void updateAnimMasks023f00e8(u8* self, u32 resetFlag, u32 altMode) {
    u8* actor = readPtr(self);
    u8* holder = readPtr(actor + 0x3a0u);
    if (holder == nullptr) {
        return;
    }

    u8* animCtrl = readPtr(holder + 0x58u);
    if (animCtrl == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x1c>> localBuf;
    u8* masks = localBuf.ptr()->data();

    if (resetFlag != 0u) {
        callVoid(0x03812d64u, animCtrl);
        writeU32(masks + 0x00u, 5u);
        callVoid(0x0380fce0u, animCtrl, masks + 0x00u);
        return;
    }

    if (altMode == 0u) {
        writeU32(masks + 0x04u, 5u);
        callVoid(0x0380fce0u, animCtrl, masks + 0x04u);
        writeU32(masks + 0x08u, 3u);
        callVoid(0x03812c28u, animCtrl, masks + 0x08u);
        writeU32(masks + 0x0cu, 4u);
        callVoid(0x03812c28u, animCtrl, masks + 0x0cu);
        writeU32(masks + 0x10u, 5u);
        callVoid(0x03812c28u, animCtrl, masks + 0x10u);
        writeU32(masks + 0x14u, 0x0du);
        callVoid(0x03812c28u, animCtrl, masks + 0x14u);
        return;
    }

    writeU32(masks + 0x18u, 0x13u);
    callVoid(0x0380fce0u, animCtrl, masks + 0x18u);
}

void updateTargetTrack0215f5e4(u8* self) {
    callVoid(0x02176a28u, self);
    u8* mgr = readGuestPtr(0x10463748u);
    if (readPtr(self + 0x58u) != nullptr && mgr != nullptr && callU32(0x02a19f40u, mgr) != 0u) {
        const f32 diff = readF32(mgr + 0xa70u) - readF32(readPtr(self + 0x88u));
        const f32 rawVal =
            std::fmaf(diff * readF32(self + 0x90u), readF32(self + 0x8cu), readF32(self + 0x94u));
        writeF32(self + 0x48u, rawVal);
        const f32 clamped = callF32(0x037cd910u, rawVal);
        writeF32(self + 0x48u, clamped);
        writeU32(self + 0x70u, readU32(mgr + 0xaa4u));

        botw::GuestLocal<std::array<u8, 0x48>> localBuf;
        u8* buf = localBuf.ptr()->data();
        u8* argVec = buf + 0x00u;
        u8* tmpVec = buf + 0x0cu;
        u8* matOut = buf + 0x18u;

        callVoid(0x02017804u, matOut, self + 0x38u);
        callVoid(0x020227f0u, tmpVec, matOut);
        copyVec3(argVec, tmpVec);
        const u32 belowThresh = readF32(self + 0x4cu) < readGuestF32(0x100317a4u) ? 1u : 0u;
        callVoid(0x02177454u, self, argVec, belowThresh);
        if (*(mgr + 0xab5u) != 0u) {
            callVoid(0x0215f3c4u, self);
        }
    }
}

u8 checkTagFlag020dd968(u8* self, u8* targetObj) {
    if (callU32(0x03286cbcu, self + 0x10u) != 0u || targetObj == nullptr) {
        return 1u;
    }

    const u32 tagKind = callU32(0x03487148u, targetObj);
    if (tagKind != 0x31u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x10>> localBuf;
    u8* str = localBuf.ptr()->data();
    *(str + 0x00u) = 0u;
    writeU32(str + 0x04u, 0u);
    *(str + 0x08u) = 0u;

    callVoid(0x0339e4d4u, str, targetObj);
    if (readU32(str + 0x04u) == 0u) {
        callVoid(0x031f9d70u, str, 2u);
        return 1u;
    }

    const u32 found = callU32(0x030e0270u, str);
    callVoid(0x031f9d70u, str, 2u);
    return static_cast<u8>((found ^ 1u) & 0xffu);
}

u8 checkActionState025816a0(u8* self) {
    botw::GuestLocal<std::array<u8, 0x10>> localBuf;
    u8* strA = localBuf.ptr()->data() + 0x00u;
    u8* strB = localBuf.ptr()->data() + 0x08u;

    writeSafeString(strA, 0x100e4800u);
    if (callU32(0x037b82e8u, self, strA) != 0u) {
        return static_cast<u8>((callU32(0x025811b4u, self) ^ 1u) & 0xffu);
    }

    writeSafeString(strB, 0x100e4808u);
    if (callU32(0x037b82e8u, self, strB) != 0u) {
        return static_cast<u8>((callU32(0x02581238u, self) ^ 1u) & 0xffu);
    }

    u8 noneActive = 0u;
    if (callU32(0x025811b4u, self) == 0u && callU32(0x02581238u, self) == 0u) {
        noneActive = 1u;
    }
    return static_cast<u8>(noneActive ^ 1u);
}

void triggerChannelAction020137f8(u8* self, u32 channel) {
    if (readU32(self + 0x16dcu) != 3u) {
        return;
    }

    bool triggered = false;
    if (callU32(0x02013290u, self, channel) == 0u) {
        botw::GuestLocal<std::array<u8, 0x08>> strBuf;
        u8* keyStr = strBuf.ptr()->data();
        writeSafeString(keyStr, 0x10003654u);
        if (callU32(0x020132acu, self, keyStr, channel) != 0u) {
            triggered = true;
        }
    }

    if (triggered) {
        const u32 shift = channel & 0x3fu;
        const u32 bitSet = static_cast<u32>(static_cast<u64>(0x10u) << shift);
        const u32 bitClrA = static_cast<u32>(static_cast<u64>(0x800u) << shift);
        const u32 bitClrB = static_cast<u32>(static_cast<u64>(0x8000u) << shift);

        writeU32(self + 0x16dcu, 3u);
        const u32 flags = (readU32(self + 0x1804u) | bitSet) & ~bitClrA & ~bitClrB;
        writeU32(self + 0x1804u, flags);
        callVoid(0x0200f7e0u, self, channel);
        writeU32(self + 0x1804u, readU32(self + 0x1804u) | 0x00100000u);
    }
}

u32 checkTargetInRange027946f4(u8* self, u8* targetActor) {
    u8* mgr = readGuestPtr(0x10463578u);
    if (mgr != nullptr && callU32(0x029fc380u, mgr, targetActor, 0u) != 0u) {
        botw::GuestLocal<std::array<u8, 0x0c>> posBuf;
        u8* pos = posBuf.ptr()->data();
        copyActorPos(pos, readPtr(self));
        const f32 dist = callF32(0x03c6fd44u, targetActor, pos);
        if (dist < readF32(readPtr(self + 0x2cu)) &&
            callF32(0x029fc4c4u, mgr, targetActor) < readGuestF32(0x1012db60u)) {
            return 1u;
        }
    }
    return 0u;
}

void cleanupEffectAndLink0294113c(u8* self) {
    releaseEffectSlot(self + 0x30u, 0x1016c134u);

    u8* target = readPtr(readPtr(self) + 0xf4u);
    if (target != nullptr) {
        callVoid(0x0348cfa4u, target, readGuestF32(0x1016c150u));

        botw::GuestLocal<std::array<u8, 0x0c>> localBuf;
        u8* buf = localBuf.ptr()->data();
        const u32 tag = callU32(0x03487148u, target);
        writeU32(buf + 0x00u, tag);
        writeU32(buf + 0x04u, 0x0fu);
        writeU32(buf + 0x08u, tag);
        u8* slotVal = callPtr(0x02b6768cu, readPtr(self), 0u);
        callVoid(0x03487678u, target, buf + 0x00u, buf + 0x04u, slotVal);
    }
}

u8* allocPoolNode025ede54(u8* self, const u8* entry) { return allocPoolNode(self, entry); }

u8* allocPoolNode02711b18(u8* self, const u8* entry) { return allocPoolNode(self, entry); }

u32 tryStartRequest029f0a9c(u8* self, const u8* vecPtr) {
    u8* lock = self + 0x58u;
    callVoid(0x030bb668u, lock);

    const u32 busy = callU32(0x029fbd38u, readGuestPtr(0x10463578u));
    const u32 val = readGuestU32(0x10184d18u);
    if (busy == 0u && readU32(self + 0x94u) != 5u) {
        if (readU32(self + 0x94u) == 0u) {
            *(self + 0x04u) = 0u;
            writeU32(self + 0x44u, val);
            *(self + 0x06u) = 0u;
            writeU32(self + 0x94u, 1u);
            *(self + 0x05u) = 0u;
            *(self + 0x07u) = 0u;
            copyVec3(self + 0x08u, vecPtr);
            *(self + 0x99u) = 0u;
            callVoid(0x030bb69cu, lock);
            return 1u;
        }
        writeU32(self + 0x94u, 5u);
    }

    callVoid(0x030bb69cu, lock);
    return 0u;
}

u32 submitActorPos02a3fe10(u8* self, u32 modeFlag) {
    if (readU32(self + 0x40u) != 2u || readPtr(self + 0x58u) == nullptr ||
        callU32(0x0378da88u, self + 0x14u) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x10>> localBuf;
    u8* buf = localBuf.ptr()->data();
    u8* modeByte = buf + 0x00u;
    u8* posVec = buf + 0x04u;

    *modeByte = modeFlag == 0u ? 0u : 2u;
    copyActorPos(posVec, readPtr(self + 0x58u));
    return callU32(0x02a3f8c4u, self, posVec, modeByte);
}

u8* constructObj0209456c(u8* self, u8* owner) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x50u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    u8* header = self;
    if (header == nullptr) {
        header = callPtr(0x0308e578u, 0x14u);
    }
    if (header != nullptr) {
        writeU32(header + 0x00u, readGuestU32(0x100134a0u));
        writeU32(header + 0x04u, readGuestU32(0x100134a4u));
        writeU32(header + 0x08u, readGuestU32(0x100134a8u));
        writeU32(header + 0x0cu, readGuestU32(0x100134acu));
        writeU32(header + 0x10u, readGuestU32(0x100134b0u));
    }

    writePtr(self + 0x28u, owner);
    const u32 defaultF = readGuestU32(0x10012ad8u);
    const f32 initVal = readGuestF32(0x1001344cu);

    *(self + 0x23u) = 0u;
    writeU32(self + 0x18u, defaultF);
    *(self + 0x22u) = 0u;
    *(self + 0x24u) = 0u;
    writeU32(self + 0x1cu, defaultF);
    *(self + 0x20u) = 0u;
    *(self + 0x21u) = 0u;
    writeU32(self + 0x14u, defaultF);

    botw::GuestLocal<be<u32>> zeroArg(0u);
    callVoid(0x03bb5df0u, self + 0x2cu, zeroArg.ptr(), initVal, initVal);
    return self;
}

void searchZokuchoTarget029a4f18(u8* self) {
    u8* mgr = readGuestPtr(0x1047c244u);
    if (mgr == nullptr || callU32(0x0378da88u, self + 0x48u) != 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x50>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* foundActor = buf + 0x00u;
    u8* searchKind = buf + 0x0cu;
    u8* delegate = buf + 0x10u;
    u8* filter = buf + 0x20u;

    writeU32(foundActor, 0u);
    callVoid(0x033927c8u, filter, guestPtr(0x101779cdu), readPtr(self), foundActor,
             guestPtr(0x10549dd0u));

    writeU32(delegate + 0x00u, 0x101779acu);
    writePtr(delegate + 0x04u, filter);
    writeU16(delegate + 0x08u, 0u);
    writeU16(delegate + 0x0au, 0xffffu);
    writeU32(delegate + 0x0cu, 0x03392aa4u);
    writeU32(searchKind, 8u);

    callVoid(0x0378fb68u, mgr, guestPtr(0x104f5d84u), delegate, searchKind);

    const u32 found = readU32(foundActor);
    if (found != 0u) {
        callVoid(0x0378dce8u, self + 0x48u, found, 0u);
    }
}

void enterStateAndDispatch028e8068(u8* self) {
    const u32 defaultState = readGuestU32(0x1015bd8cu);
    u8* actor = readPtr(self);
    const u32 timerVal = readU32(readPtr(self + 0x20u));

    writeU32(self + 0x34u, timerVal);
    writeU32(self + 0x38u, defaultState);
    writeU32(self + 0x30u, timerVal);
    *(self + 0x2eu) = 0u;

    u8* sub = readPtr(actor + 0x38cu);
    if (sub != nullptr) {
        *(self + 0x2cu) = static_cast<u8>(callU32(0x0317f544u, sub) & 0xffu);
        u8 flag = 0u;
        u8* inner = readPtr(sub + 0x1c4u);
        if (inner != nullptr && *(inner + 0x34u) != 0u) {
            flag = 1u;
        }
        *(self + 0x2du) = flag;
        callVoid(0x0317f638u, sub);
        actor = readPtr(self);
    }

    if (readU32(readPtr(actor + 0x390u) + 0xacu) == 5u) {
        callVoid(0x037b8284u, self, guestPtr(0x1015bd90u), nullptr);
        return;
    }

    callVoid(0x028e7fe0u, self);
}

void updateSubMasks023f55f0(u8* self, u32 resetFlag) {
    u8* holder = readPtr(readPtr(self) + 0x3a0u);
    if (holder == nullptr) {
        return;
    }

    u8* animCtrl = readPtr(holder + 0x58u);
    if (animCtrl == nullptr) {
        return;
    }

    if (resetFlag != 0u) {
        callVoid(0x03812d64u, animCtrl);
        return;
    }

    botw::GuestLocal<std::array<u8, 0x18>> maskBuf;
    u8* masks = maskBuf.ptr()->data();

    callVoid(0x03812d08u, animCtrl);
    writeU32(masks + 0x00u, 8u);
    callVoid(0x03812c98u, animCtrl, masks + 0x00u);
    writeU32(masks + 0x04u, 9u);
    callVoid(0x03812c98u, animCtrl, masks + 0x04u);
    writeU32(masks + 0x08u, 10u);
    callVoid(0x03812c98u, animCtrl, masks + 0x08u);
    writeU32(masks + 0x0cu, 2u);
    callVoid(0x03812c98u, animCtrl, masks + 0x0cu);
    writeU32(masks + 0x10u, 0x0cu);
    callVoid(0x03812c98u, animCtrl, masks + 0x10u);
    writeU32(masks + 0x14u, 0u);
    callVoid(0x03812c98u, animCtrl, masks + 0x14u);
}

void updateFollowTarget024735dc(u8* self) {
    botw::GuestLocal<std::array<u8, 0x1c>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* curPos = buf + 0x00u;
    u8* distLimit = buf + 0x0cu;
    u8* targetPos = buf + 0x10u;

    copyActorPos(curPos, readPtr(self));
    writeU32(distLimit, readGuestU32(0x100be9ccu));

    if (callU32(0x024730c4u, self, distLimit, targetPos, curPos) == 0u) {
        callVoid(0x024701d8u, self, readF32(distLimit));
    }

    if (callU32(0x033a5e98u, self + 0x10u) == 0u) {
        callVoid(0x02473170u, self);
        return;
    }

    if (readF32(readPtr(self + 0xb0u)) < callF32(0x03c6fd44u, targetPos, curPos)) {
        callVoid(0x024731d0u, self, targetPos, curPos);
        return;
    }

    callVoid(0x02470c10u, self);
}

void updateFollowTarget026ef824(u8* self) {
    botw::GuestLocal<std::array<u8, 0x1c>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* curPos = buf + 0x00u;
    u8* distLimit = buf + 0x0cu;
    u8* targetPos = buf + 0x10u;

    copyActorPos(curPos, readPtr(self));
    writeU32(distLimit, readGuestU32(0x101189f8u));

    if (callU32(0x026ef4f4u, self, distLimit, targetPos, curPos) != 0u) {
        callVoid(0x026ee37cu, self, readF32(distLimit));
    }

    if (callU32(0x033a5e98u, self + 0x30u) == 0u) {
        callVoid(0x026ef5a0u, self);
        return;
    }

    if (readF32(readPtr(self + 0x20u)) < callF32(0x03c6fd44u, targetPos, curPos)) {
        callVoid(0x026ef69cu, self, targetPos, curPos);
        return;
    }

    callVoid(0x026eec1cu, self);
}

f32 getParamFloatByName029bf5b4(u8* self, const u8* nameStr) {
    if (callU32(0x03394870u, nameStr, 0x399f6f14u) != 0u) {
        return readF32(readPtr(self + 0x2cu));
    }
    if (callU32(0x03394870u, nameStr, 0xfcc7dc5au) != 0u) {
        return readF32(readPtr(self + 0x24u));
    }
    if (callU32(0x03394870u, nameStr, 0x7f961a16u) != 0u) {
        return readF32(readPtr(self + 0x20u));
    }
    return readF32(readPtr(self + 0x28u));
}

void getActorPosOrNan02a3f110(u8* outVec, u8* self) {
    if (callU32(0x0378da88u, self + 0x14u) != 0u) {
        u8* actor = readPtr(self + 0x58u);
        if (actor != nullptr) {
            copyActorPos(outVec, actor);
            return;
        }
    }

    if (readGuestU32(0x10485d38u) == 0u) {
        writeGuestU32(0x10485d38u, 1u);
        writeGuestU32(0x10486b1cu, 0x7fc00000u);
    }

    const u32 nanVal = readGuestU32(0x10486b1cu);
    writeU32(outVec + 0x00u, nanVal);
    writeU32(outVec + 0x04u, nanVal);
    writeU32(outVec + 0x08u, nanVal);
}

void syncTransformPos020ab3b8(u8* self) {
    botw::GuestLocal<std::array<u8, 0x58>> localBuf;
    u8* buf = localBuf.ptr()->data();

    u8* posOut = buf + 0x00u;
    u8* rotOut = buf + 0x0cu;
    u8* lockPos = buf + 0x18u;
    u8* matBuf = buf + 0x24u;

    u8* tracker = readPtr(self + 0x7f4u);
    callVoid(0x03488a30u, tracker, matBuf);
    writeU32(posOut + 0x00u, readU32(matBuf + 0x0cu));
    writeU32(posOut + 0x04u, readU32(matBuf + 0x1cu));
    writeU32(posOut + 0x08u, readU32(matBuf + 0x2cu));

    callVoid(0x03488aecu, tracker, rotOut);
    writeU32(rotOut + 0x04u, readGuestU32(0x10012ad8u));

    if (std::isnan(readF32(posOut + 0x00u)) || std::isnan(readF32(posOut + 0x04u)) ||
        std::isnan(readF32(posOut + 0x08u))) {
        return;
    }

    u8* target = readPtr(self + 0x101cu);
    u8* lock = target + 0x198u;
    callVoid(0x030bb668u, lock);
    copyVec3(lockPos, target + 0x1fcu);
    callVoid(0x030bb69cu, lock);

    callVoid(0x03467a54u, target, posOut, lockPos, rotOut, lockPos);
}

void enterAlertState02afd83c(u8* self) {
    if (callU32(0x02afd80cu, self) == 0u) {
        return;
    }

    u8* owner = callPtr(0x02af8fd8u, self);
    if (owner != nullptr) {
        botw::GuestLocal<std::array<u8, 0x14>> msgBuf;
        u8* msg = msgBuf.ptr()->data();
        writeU32(msg + 0x00u, 4u);
        writeU32(msg + 0x04u, readU32(owner + 0x76cu));
        writeU32(msg + 0x08u, 0u);
        writeU32(msg + 0x0cu, 0u);
        writeU32(msg + 0x10u, 0xffffffffu);
        callVoid(0x02af8df4u, self, msg);
    }

    writeF32(self + 0x10u, ppcS32BiasToF32(readU32(owner + 0x77cu), 0x101a9d18u));

    if (callU32(0x0383f634u, self + 0x14u) == 0u) {
        callVoid(0x0383e968u, readPtr(self + 0x04u), guestPtr(0x101a9d30u), 2u, self + 0x14u);
    }

    writeU16(self + 0x00u, static_cast<u16>(readU16(self + 0x00u) | 0x10u));
}

u32 checkAnyAnimFinished02229d24(u8* self) {
    u8* animCtrl = readPtr(readPtr(self) + 0x394u);
    if (animCtrl == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x10>> localBuf;
    u8* buf = localBuf.ptr()->data();
    u8* strA = buf + 0x00u;
    u8* strB = buf + 0x08u;

    copyGuestPair(strA, 0x1005bd20u);
    if (callU32(0x0370f324u, animCtrl, 3u, 0u, readU32(readPtr(self + 0x18u)),
                readU32(readPtr(self + 0x14u)), strA, 1u) != 0u) {
        return 1u;
    }

    copyGuestPair(strB, 0x1005bd28u);
    return callU32(0x0370f324u, animCtrl, 3u, 0u, readU32(readPtr(self + 0x18u)),
                   readU32(readPtr(self + 0x14u)), strB, 1u) != 0u
               ? 1u
               : 0u;
}

void resetActorState02481ed8(u8* self) {
    callVoid(0x0201b6f4u, self);
    if (readPtr(self + 0xcd0u) != nullptr) {
        callVoid(0x02480f64u, self, 0u);
    }

    callVoid(0x02b54020u, self);
    u8* sub = callPtr(0x037966a8u, self);
    if (sub != nullptr) {
        botw::GuestLocal<std::array<u8, 0x08>> localBuf;
        u8* ids = localBuf.ptr()->data();
        writeU32(ids + 0x00u, 2u);
        callVoid(0x0344ba94u, sub, ids + 0x00u);
        writeU32(ids + 0x04u, 0x0cu);
        callVoid(0x0344ba94u, sub, ids + 0x04u);
        callVoid(0x0344f624u, sub, 0u);
        callVoid(0x0344f0b8u, sub, 0u);
    }

    writeU32(self + 0xe8cu, 2u);
    writeU32(self + 0xe90u, 2u);

    u8* linkHolder = readPtr(self + 0xf18u);
    if (linkHolder != nullptr) {
        callVoid(0x02a3e6d0u, linkHolder);
        u8* targetHolder = readPtr(self + 0x3a0u);
        if (targetHolder != nullptr) {
            callVoid(0x034c44a4u, targetHolder, readU32(readPtr(linkHolder) + 0x0cu));
        }
    }
}

u32 checkOrPlayAnim02953354(u8* self, u32 slot, u32 unkFlag, u32 paramA, u32 paramB) {
    u8* animCtrl = readPtr(self + 0x394u);
    botw::GuestLocal<std::array<u8, 0x18>> strBuf;
    u8* buf = strBuf.ptr()->data();

    u8* strCheck = buf + 0x00u;
    u8* strPlay = buf + 0x08u;
    u8* strNext = buf + 0x10u;

    copyGuestPair(strCheck, 0x1016d3b4u);
    if (callU32(0x0370f324u, animCtrl, slot, unkFlag, paramA, paramB, strCheck, 1u) != 0u) {
        return 1u;
    }

    copyGuestPair(strPlay, 0x1016d39cu);
    if (callU32(0x03712d8cu, animCtrl, 0u, 0u, strPlay) != 0u) {
        copyGuestPair(strNext, 0x1016d3acu);
        if (callU32(0x0370f324u, animCtrl, slot, unkFlag, paramA, paramB, strNext, 1u) != 0u) {
            return 1u;
        }
    }

    return 0u;
}

void releaseEffectAndFlag0296d3b0(u8* self) {
    u8* handle = readPtr(self + 0x30u);
    if (handle != nullptr && readU32(handle + 0x0cu) == readU32(self + 0x34u)) {
        callVoid(0x0296d1a8u, self, self + 0x30u);
        releaseEffectSlot(self + 0x30u, 0x1017073cu);
        u8* flagPtr = readGuestPtr(0x1047c210u) + 0x1353cu;
        writeU32(flagPtr, readU32(flagPtr) & 0xffffefffu);
    }
}

u8* constructStateObj024df708(u8* self, u8* initArg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x50u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x037b7cf0u, self, initArg);
    writeU32(self + 0x2cu, 0u);
    writeU32(self + 0x0cu, 0x100cbba0u);
    writeU32(self + 0x20u, 0u);
    writeU32(self + 0x30u, 0u);
    writeU32(self + 0x24u, 0u);
    writeU32(self + 0x28u, 0u);

    u8* subObj = hasSubObj(self, 0x34u) ? (self + 0x34u) : callPtr(0x0308e578u, 0x14u);
    if (subObj != nullptr) {
        writeU32(subObj + 0x0cu, 0u);
        writeU32(subObj + 0x04u, 0u);
        writeU32(subObj + 0x10u, 0x100cba20u);
        writeU32(subObj + 0x08u, 0u);
        writeU32(subObj + 0x00u, 0u);
    }

    *(self + 0x4du) = 0u;
    const u32 defaultF = readGuestU32(0x100cbab8u);
    writeU32(self + 0x44u, 0x101b22b4u);
    writeU32(self + 0x48u, defaultF);
    *(self + 0x4eu) = 0u;
    *(self + 0x4cu) = 0u;
    return self;
}

u32 checkActionAny025685dc(u8* self) {
    if (callU32(0x0256a01cu, self) != 0u) {
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 0x18>> strBuf;
    u8* buf = strBuf.ptr()->data();

    u8* strA = buf + 0x00u;
    writeSafeString(strA, 0x100e18e8u);
    if (callU32(0x037b82e8u, self, strA) != 0u) {
        return 1u;
    }

    u8* strB = buf + 0x08u;
    writeSafeString(strB, 0x100e18f8u);
    if (callU32(0x037b82e8u, self, strB) != 0u) {
        return 1u;
    }

    u8* strC = buf + 0x10u;
    writeSafeString(strC, 0x100e1904u);
    return callU32(0x037b82e8u, self, strC) != 0u ? 1u : 0u;
}

} // namespace uking

BOTW_EXPORT(0x0298778c, &uking::updateHeightAction0298778c);
BOTW_EXPORT(0x02024dd4, &uking::destroyActorSub02024dd4);
BOTW_EXPORT(0x02588274, &uking::selectModeFlags02588274);
BOTW_EXPORT(0x02afada4, &uking::allocPair02afada4);
BOTW_EXPORT(0x021a4724, &uking::updateSwitchState021a4724);
BOTW_EXPORT(0x02678218, &uking::cleanupEffects02678218);
BOTW_EXPORT(0x024c72bc, &uking::updateHoldTimer024c72bc);
BOTW_EXPORT(0x023f00e8, &uking::updateAnimMasks023f00e8);
BOTW_EXPORT(0x0215f5e4, &uking::updateTargetTrack0215f5e4);
BOTW_EXPORT(0x020dd968, &uking::checkTagFlag020dd968);
BOTW_EXPORT(0x025816a0, &uking::checkActionState025816a0);
BOTW_EXPORT(0x020137f8, &uking::triggerChannelAction020137f8);
BOTW_EXPORT(0x027946f4, &uking::checkTargetInRange027946f4);
BOTW_EXPORT(0x0294113c, &uking::cleanupEffectAndLink0294113c);
BOTW_EXPORT(0x025ede54, &uking::allocPoolNode025ede54);
BOTW_EXPORT(0x02711b18, &uking::allocPoolNode02711b18);
BOTW_EXPORT(0x029f0a9c, &uking::tryStartRequest029f0a9c);
BOTW_EXPORT(0x02a3fe10, &uking::submitActorPos02a3fe10);
BOTW_EXPORT(0x0209456c, &uking::constructObj0209456c);
BOTW_EXPORT(0x029a4f18, &uking::searchZokuchoTarget029a4f18);
BOTW_EXPORT(0x028e8068, &uking::enterStateAndDispatch028e8068);
BOTW_EXPORT(0x023f55f0, &uking::updateSubMasks023f55f0);
BOTW_EXPORT(0x024735dc, &uking::updateFollowTarget024735dc);
BOTW_EXPORT(0x026ef824, &uking::updateFollowTarget026ef824);
BOTW_EXPORT(0x029bf5b4, &uking::getParamFloatByName029bf5b4);
BOTW_EXPORT(0x02a3f110, &uking::getActorPosOrNan02a3f110);
BOTW_EXPORT(0x020ab3b8, &uking::syncTransformPos020ab3b8);
BOTW_EXPORT(0x02afd83c, &uking::enterAlertState02afd83c);
BOTW_EXPORT(0x02229d24, &uking::checkAnyAnimFinished02229d24);
BOTW_EXPORT(0x02481ed8, &uking::resetActorState02481ed8);
BOTW_EXPORT(0x02953354, &uking::checkOrPlayAnim02953354);
BOTW_EXPORT(0x0296d3b0, &uking::releaseEffectAndFlag0296d3b0);
BOTW_EXPORT(0x024df708, &uking::constructStateObj024df708);
BOTW_EXPORT(0x025685dc, &uking::checkActionAny025685dc);
