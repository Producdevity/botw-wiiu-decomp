#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstdint>
#include <utility>

namespace {

struct GuestSafeString {
    be<u32> cstr;
    be<u32> vtbl;
};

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

[[maybe_unused]] inline u32 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(p));
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const be<u16>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u8* readPtr(const u8* p) { return *reinterpret_cast<const gptr<u8>*>(p); }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<gptr<u8>*>(p) = v; }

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

[[maybe_unused]] inline void initFixedSafeString(u8* buf, u32 capacity, u32 vtblAddr) {
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, 0x10263950u);
    writeU32(buf + 0x08u, capacity);
    callVoid(0x030b0fbcu, buf);
    const u8 nul = static_cast<u8>(readGuestU8(0x10263a00u));
    writeU8(readPtr(buf + 0x00u), nul);
    writeU32(buf + 0x04u, vtblAddr);
}

[[maybe_unused]] inline void initStringParam(u8* paramObj, u8* field, u32 nameAddr) {
    botw::GuestLocal<GuestSafeString> paramName;
    paramName->cstr = nameAddr;
    paramName->vtbl = 0x10263910u;

    botw::GuestLocal<GuestSafeString> typeName;
    typeName->cstr = 0x10333469u;
    typeName->vtbl = 0x10263910u;

    callVoid(0x03acfe58u, field);
    writeU32(field + 0x0cu, 0x10263a00u);
    writeU32(field + 0x10u, 0x10263910u);
    writeU32(field + 0x08u, 0x103334fcu);
    callVoid(0x03acfdfcu, field, paramName.ptr(), paramName.ptr(), typeName.ptr(), paramObj);
    callVoid(0x030b0cb8u, field + 0x0cu, guestPtr(0x10549fecu));
}

[[maybe_unused]] inline void writeRingSlot(u8* owner, u32 value) {
    const u32 idx = readU32(owner + 0x118u);
    const s32 next = static_cast<s32>(idx + 1u);
    writeU32(owner + 0x118u, static_cast<u32>(next % 16));
    u8* slot = (idx < 0x10u) ? (owner + 0xd4u + idx * 4u) : (owner + 0xd4u);
    writeU32(slot, value);
}

[[maybe_unused]] inline void syncStateParams(u8* owner) {
    callVoid(0x03bc52e8u, readPtr(owner + 0x04u) + 0x50u, owner + 0x0cu);
    const f32 sentinel = readGuestF32(0x102e6340u);
    if (readF32(owner + 0x1cu) == sentinel && readF32(owner + 0x20u) == sentinel) {
        writeU8(readPtr(owner + 0x04u) + 0x54u, 0u);
    }
}

[[maybe_unused]] inline s32 initTrackSlotStandard(u8* mgr, u8* trackIdPtr, u32 slotIdx, u32 itemIdx,
                                                  u32 resolveFnAddr) {
    u8* slot = readPtr(mgr + 0x34u);
    if (slotIdx < readU32(mgr + 0x30u)) {
        slot += slotIdx * 0x1cu;
    }

    const u32 rawId = readU32(trackIdPtr);
    const s32 bank = static_cast<s32>(rawId) >> 16;
    u32 tableIdx = static_cast<u32>(static_cast<s32>(static_cast<s16>(rawId & 0xffffu)));
    if (bank != 0) {
        tableIdx = readU16(mgr + static_cast<u32>(bank) * 2u + 0x46u) + tableIdx;
    }

    u8* entry = readPtr(mgr + 0x44u);
    if (tableIdx < readU32(mgr + 0x40u)) {
        entry += tableIdx * 0x0cu;
    }

    const u32 itemCount = readU32(entry + 0x04u);
    if (itemCount == 0u) {
        writeU16(slot + 0x0cu, 0xffffu);
        return -1;
    }

    u8* itemList = readPtr(entry + 0x08u);
    if (itemIdx < itemCount) {
        itemList += itemIdx * 2u;
    }
    writeU16(slot + 0x0cu, readU16(itemList));

    const u32 targetAddr = readU32(slot + 0x04u) + readU32(mgr + 0x68u);
    u8* target = (targetAddr != 0u) ? guestPtr(targetAddr) : nullptr;
    if (target != nullptr) {
        callVoid(0x03bf6d10u, target);
        writeU32(target + 0x44u, 0u);
        writeU32(target + 0x34u, 0x103d20f8u);
    }
    writePtr(slot + 0x08u, target);

    u8* resData = readPtr(readPtr(entry + 0x00u));
    botw::GuestLocal<std::array<u8, 64>> params{};
    u8* p = params.ptr()->data();
    writeU32(p + 0x00u, 0xffffffffu);
    writeU32(p + 0x04u, 0xffffffffu);
    writeU32(p + 0x08u, 0xffffffffu);
    writeU32(p + 0x0cu, 0xffffffffu);
    writeU32(p + 0x10u, 0xffffffffu);
    writeU8(p + 0x14u, 1u);
    writeU8(p + 0x15u, 0u);
    writeU32(p + 0x18u, 0u);
    writeU32(p + 0x1cu, 0u);
    writeU32(p + 0x38u, 0u);
    writeU8(p + 0x3cu, 0u);

    const u16 flags = readU16(resData + 0x0cu);
    const u32 val14 = readU16(resData + 0x14u);
    const u32 val16 = readU16(resData + 0x16u);
    if ((flags & 0x100u) == 0u) {
        writeU32(p + 0x08u, val14);
    } else {
        writeU32(p + 0x0cu, val14);
    }
    writeU32(p + 0x10u, val16);
    writeU8(p + 0x15u, static_cast<u8>((flags & 1u) ^ 1u));

    callVoid(resolveFnAddr, mgr, p);
    writeU32(p + 0x38u, callU32(0x03c054d8u, p));
    writeU8(p + 0x3cu, 1u);
    callVoid(0x03c05348u, target, p, readU32(slot + 0x04u), readU32(mgr + 0x68u));
    callVoid(0x03c05aa4u, target, resData);
    writeU16(slot + 0x0eu, static_cast<u16>(readU16(slot + 0x0eu) | 1u));

    return (static_cast<s32>(itemIdx) < static_cast<s32>(itemCount) - 1)
               ? static_cast<s32>(itemIdx + 1u)
               : -1;
}

} // namespace

namespace ksys {

u8* ctorRigidBodySetParam038da704(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x98u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03ad417cu, self);
    writeU32(self + 0x24u, 0u);
    writeU32(self + 0x20u, 0x10333610u);
    callVoid(0x03ad4ed0u, self + 0x28u);
    writeU32(self + 0x40u, 0x1033358cu);

    initStringParam(self + 0x28u, self + 0x44u, 0x103335f0u);
    initStringParam(self + 0x28u, self + 0x58u, 0x103335d8u);

    botw::GuestLocal<GuestSafeString> intName;
    intName->cstr = 0x103335d4u;
    intName->vtbl = 0x10263910u;
    botw::GuestLocal<GuestSafeString> intType;
    intType->cstr = 0x10333468u;
    intType->vtbl = 0x10263910u;
    callVoid(0x03acfe58u, self + 0x6cu);
    writeU32(self + 0x74u, 0x1033346cu);
    callVoid(0x03acfdfcu, self + 0x6cu, intName.ptr(), intName.ptr(), intType.ptr(), self + 0x28u);
    writeU32(self + 0x78u, 1u);

    initStringParam(self + 0x28u, self + 0x7cu, 0x103335e0u);

    writeU32(self + 0x94u, 0u);
    writeU32(self + 0x90u, 0u);
    return self;
}

void pushSoundEvents03427b54(u8* owner) {
    const s32 active = callS32(0x03425458u, readGuestPtr(0x1046f5e8u));
    u8* lock = owner + 0x98u;

    callVoid(0x030bb668u, lock);
    writeRingSlot(owner, 4u);
    callVoid(0x030bb69cu, lock);
    writeU16(owner + 0x120u, static_cast<u16>(readU16(owner + 0x120u) | 0x800u));

    callVoid(0x030bb668u, lock);
    writeRingSlot(owner, 6u);
    callVoid(0x030bb69cu, lock);
    writeU16(owner + 0x120u, static_cast<u16>(readU16(owner + 0x120u) | 0x800u));

    callVoid(0x030bb668u, lock);
    writeRingSlot(owner, 1u);
    callVoid(0x030bb69cu, lock);
    callVoid(0x030bb668u, lock);

    writeRingSlot(owner, 5u);
    callVoid(0x030bb69cu, lock);

    if (active != 0) {
        writeU16(owner + 0x120u, static_cast<u16>(readU16(owner + 0x120u) | 0x800u));
        callVoid(0x030bb668u, lock);
        writeRingSlot(owner, 2u);
        callVoid(0x030bb69cu, lock);
    }
}

void updateStateParam0358da90(u8* owner, u8* curIdxPtr, u8* nextIdxPtr, s32 forceUpdate) {
    const u32 curIdx = readU32(curIdxPtr);
    const u32 nextIdx = readU32(nextIdxPtr);
    bool changed = false;
    botw::GuestLocal<be<u32>> idxArg(nextIdx);

    if (curIdx == nextIdx && forceUpdate == 0) {
        const f32 val = callF32(0x0358d7acu, owner, idxArg.ptr());
        if (readF32(owner + 0x20u) != val) {
            writeF32(owner + 0x20u, val);
            syncStateParams(owner);
        }
    } else {
        const u32 base = 0x104723d0u + nextIdx * 0x28u;
        const f32 a0 = readGuestF32(base + 0x00u);
        const f32 a1 = readGuestF32(base + 0x04u);
        writeF32(owner + 0x0cu, a0);
        writeF32(owner + 0x10u, ((a0 - a1) >= 0.0f) ? a0 : a1);

        const f32 b0 = readGuestF32(base + 0x08u);
        const f32 b1 = readGuestF32(base + 0x0cu);
        writeF32(owner + 0x14u, b0);
        writeF32(owner + 0x18u, ((b0 - b1) >= 0.0f) ? b0 : b1);

        botw::GuestLocal<be<u32>> idxArg2(nextIdx);
        writeF32(owner + 0x1cu, callF32(0x0358da3cu, owner, idxArg2.ptr()));
        writeU8(readPtr(owner + 0x04u) + 0xc8u, static_cast<u8>(readGuestU8(base + 0x26u)));
        changed = true;

        const f64 fArg1 = static_cast<f64>(readGuestF32(base + 0x1cu));
        const f64 fArg2 = (curIdx == nextIdx) ? static_cast<f64>(readGuestF32(0x102e5fc0u))
                                              : static_cast<f64>(readGuestF32(base + 0x20u));
        callVoid(0x03bb5860u, fArg1, fArg2, owner + 0x48u);

        const f32 valB = callF32(0x0358d7acu, owner, idxArg.ptr());
        if (readF32(owner + 0x20u) != valB) {
            writeF32(owner + 0x20u, valB);
            syncStateParams(owner);
        } else if (changed) {
            syncStateParams(owner);
        }
    }

    if (readF32(owner + 0x48u) != readF32(owner + 0x50u)) {
        callVoid(0x03bb5814u, owner + 0x48u);
    }
}

u32 configurePhysicsFlags03830b7c(u8* owner, u32 mode, u8* target) {
    if (target == nullptr) {
        return 0u;
    }

    u32 flagA = 0u;
    u32 flagB = 0u;
    if (mode < 2u) {
        flagA = mode;
        flagB = 0u;
    } else if (mode == 2u) {
        flagA = 0u;
        flagB = 1u;
    } else if (mode == 3u) {
        flagA = 1u;
        flagB = 1u;
    } else {
        return 0u;
    }

    callVoid(0x038289c0u, target, 0x19u, flagA, 0u);
    callVoid(0x038289c0u, target, 0x1au, flagB, 0u);

    u8* sub = readPtr(owner + 0x04u);
    u8* info = callPtr(readGuestU32(readU32(sub + 0xe8u) + 0x424u), sub);
    if (info != nullptr) {
        u8* info2 = callPtr(readGuestU32(readU32(sub + 0xe8u) + 0x424u), sub);
        u32 idx = readU8(info2 + 0x0fu);
        if (idx == 0u) {
            idx = readU8(info2 + 0x0du);
        }
        if (idx > 4u) {
            return 0u;
        }
        callVoid(0x038289c0u, target, 0x1bu, readGuestU32(0x105808b8u + idx * 4u), 0u);

        u8* info3 = callPtr(readGuestU32(readU32(sub + 0xe8u) + 0x424u), sub);
        const u32 idx2 = readU8(info3 + 0x0eu);
        callVoid(0x038289c0u, target, 0x1cu, readGuestU32(0x105808a0u + idx2 * 4u), 0u);
    }

    if (((readU16(owner + 0x0eu) >> 8) & 1u) != 0u && ((readU16(owner + 0x14u) >> 8) & 1u) != 0u) {
        callVoid(0x03c6fcf0u, owner + 0x98u);
        callVoid(0x038288fcu, target, 8u, 0u);
    }

    return 1u;
}

u32 writeCommandChunk0324ffcc(u8* owner, u32 entryIdx) {
    u32 offset = readU32(owner + 0x94cu);
    if (offset == 0u) {
        writeU32(owner + 0x950u, readU32(owner + 0x928u));
        u8* listObj = readPtr(owner + 0x91cu);
        u8* firstEntry = readPtr(listObj + 0x14u);

        botw::GuestLocal<std::array<be<u32>, 3>> header{};
        (*header)[0] = readU32(firstEntry);
        (*header)[1] = readU32(readPtr(readPtr(readGuestPtr(0x1046d5b0u) + 0x70cu)));
        (*header)[2] = readU8(firstEntry + 0x08u);

        callVoid(0x04004fd0u, readPtr(owner + 0x920u) + readU32(owner + 0x928u),
                 header.ptr()->data(), 0x0cu, 0u);
        offset = readU32(owner + 0x94cu);
        writeU32(owner + 0x928u, readU32(owner + 0x928u) + 0x0cu);
    }

    u8* listObj = readPtr(owner + 0x91cu);
    u8* item = nullptr;
    if (entryIdx < readU32(listObj + 0x18u)) {
        item = readPtr(readPtr(listObj + 0x20u) + entryIdx * 4u);
    }

    const s32 totalSize = readS32(item + 0x14u);
    s32 endOffset = static_cast<s32>(offset) + 0x1800;
    if (totalSize < endOffset) {
        endOffset = totalSize;
    }

    botw::GuestLocal<std::array<be<u32>, 2>> rangeArgs{};
    (*rangeArgs)[0] = readGuestU32(0x10298ee4u);
    (*rangeArgs)[1] = readGuestU32(0x10298ee8u);
    botw::GuestLocal<std::array<u8, 16>> outRange{};
    callVoid(0x0325a9a4u, outRange.ptr()->data(), owner, rangeArgs.ptr()->data());
    callVoid(0x03892408u, item, outRange.ptr()->data(), offset, static_cast<u32>(endOffset));

    if (static_cast<u32>(endOffset) != static_cast<u32>(totalSize)) {
        writeU32(owner + 0x94cu, readU32(owner + 0x94cu) + 0x1800u);
        return 0u;
    }

    if (readU8(readPtr(item + 0x04u) + 0x2eu) != 0u) {
        botw::GuestLocal<be<u32>> sentinel(0xffffffffu);
        callVoid(0x04004fd0u, readPtr(owner + 0x920u) + readU32(owner + 0x928u), sentinel.ptr(), 4u,
                 0u);
        writeU32(owner + 0x928u, readU32(owner + 0x928u) + 4u);
    }

    if (readS32(owner + 0x20u) != 3) {
        s32 count = readS32(owner + 0xc2cu);
        s32 cap = readS32(owner + 0xc30u);
        u8* node = nullptr;
        if (count < cap) {
            node = readPtr(owner + 0xc38u);
            if (node != nullptr) {
                cap = readS32(owner + 0xc30u);
                count = readS32(owner + 0xc2cu);
                writeU32(owner + 0xc38u, readU32(node));
            }
            if (count < cap) {
                writePtr(readPtr(owner + 0xc34u) + static_cast<u32>(count) * 4u, node);
                writeS32(owner + 0xc2cu, count + 1);
            }
        }
        writeU32(node + 0x00u, entryIdx);
        const u32 curPos = readU32(owner + 0x928u);
        writeU32(node + 0x04u, curPos - readU32(owner + 0x950u));
        const u32 pad = 0x40u - (curPos & 0x3fu);
        writeU32(node + 0x08u, pad);
        writeU32(owner + 0x928u, curPos + pad);
    }

    return 1u;
}

s32 initTrackSlotB0398e3c0(u8* mgr, u8* trackIdPtr, u32 slotIdx, u32 itemIdx) {
    return initTrackSlotStandard(mgr, trackIdPtr, slotIdx, itemIdx, 0x0398d478u);
}

u64 submitQuadDraw03691d18(u8* unusedOwner, u8* drawCtx, u8* rectParam) {
    (void)unusedOwner;
    u8* mgr = readPtr(readPtr(readPtr(readGuestPtr(0x1047bf14u) + 0x2c0u) + 0x25cu));
    u8* subA = readPtr(mgr + 0x18u);
    u8* subB = subA;
    if (readU32(mgr + 0x14u) > 1u) {
        subB += 0x1cu;
    }

    const u32 sumIdx =
        static_cast<u32>(readU16(subA + 0x18u)) + static_cast<u32>(readU16(subB + 0x18u));
    u8* entry;
    if (sumIdx == 0u) {
        entry = readPtr(mgr + 0x08u);
    } else {
        entry = readPtr(mgr + 0x10u);
        if (sumIdx - 1u < readU32(mgr + 0x0cu)) {
            entry += sumIdx * 0xacu - 0xacu;
        }
    }

    const f32 x0 = readF32(rectParam + 0x1cu);
    const f32 y0 = readF32(rectParam + 0x20u);
    const f32 x1 = readF32(rectParam + 0x24u);
    const f32 y1 = readF32(rectParam + 0x28u);
    const f32 half = readGuestF32(0x103042c4u);

    botw::GuestLocal<std::array<be<f32>, 4>> vecA{};
    (*vecA)[0] = x1 - x0;
    (*vecA)[1] = y1 - y0;
    (*vecA)[2] = ((x1 - x0) + (x0 + x0)) - half;
    (*vecA)[3] = -(((y1 - y0) + (y0 + y0)) - half);

    botw::GuestLocal<std::array<be<f32>, 4>> vecB{};
    (*vecB)[0] = x1 - x0;
    (*vecB)[1] = y1 - y0;
    (*vecB)[2] = x0;
    (*vecB)[3] = y0;

    u8* bindings = readPtr(entry + 0x34u);
    if (readS32(bindings) != -1) {
        callVoid(0x03a788f8u, bindings, drawCtx, 4u, vecA.ptr()->data());
        bindings = readPtr(entry + 0x34u);
    }

    u32 count = readU32(entry + 0x30u);
    u8* slot1 = (count < 2u) ? bindings : (bindings + 0x0cu);
    if (readS32(slot1) != -1) {
        callVoid(0x03a788f8u, slot1, drawCtx, 4u, vecB.ptr()->data());
        count = readU32(entry + 0x30u);
        bindings = readPtr(entry + 0x34u);
    }

    u8* slot2 = (count < 3u) ? bindings : (bindings + 0x18u);
    if (readS32(slot2) != -1) {
        callVoid(0x03a788f8u, slot2, drawCtx, 4u, vecB.ptr()->data());
    }

    u8* drawMgr = readGuestPtr(0x1047ebc0u);
    if (readU32(drawMgr + 0x1d8u) != 0u) {
        callVoid(0x040045f0u, readU32(drawMgr + 0x1c8u), readU32(drawMgr + 0x1d8u),
                 readU32(drawMgr + 0x1c4u), readU32(drawMgr + 0x1ccu) + readU32(drawMgr + 0x1d0u),
                 0u, 1u, 0u);
    }

    return (static_cast<u64>(readU32(rectParam + 0x34u)) << 32) | 1ull;
}

u32 lookupSectionEntry0399f82c(u8* owner, u32 sectionIdx, u8* keyStr) {
    if (sectionIdx > 5u) {
        return 0xffffffffu;
    }

    static constexpr std::array<u32, 6> kSectionOffsets = {0x2cu, 0x30u, 0x34u,
                                                           0x38u, 0x3cu, 0x40u};
    u8* header = readPtr(owner + 0x1cu);
    callVoid(readGuestU32(readU32(keyStr + 0x04u) + 0x1cu), keyStr);

    const u32 fieldOff = kSectionOffsets[sectionIdx];
    const s32 rel = readS32(header + fieldOff);
    u8* table = (rel != 0) ? (header + fieldOff + rel) : nullptr;
    return callU32(0x03c071b4u, table, readPtr(keyStr + 0x00u));
}

u8* ctor03841294(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x710u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03999278u, self);
    writeU32(self + 0x84u, 0x10326200u);
    writeU32(self + 0x74u, 0x10326210u);
    callVoid(0x04211384u, self + 0x88u, 0x0cu);
    callVoid(0x04211384u, self + 0x94u, 0x644u);
    callVoid(0x03840ea4u, self + 0x94u);
    callVoid(0x04211384u, self + 0x6d8u, 0x10u);
    callVoid(0x04211384u, self + 0x6e8u, 0x24u);
    callVoid(0x03841234u, self + 0x6e8u);

    writeU32(self + 0x70cu, 0u);
    writeU32(self + 0x88u, readGuestU32(0x10580ca8u));
    writeU32(self + 0x90u, 0u);
    writeU32(self + 0x8cu, readGuestU32(0x10580cacu));
    writeU32(self + 0x6b4u, 0u);
    writeU16(self + 0x6a4u, 0u);
    writeU16(self + 0x6a6u, 0xffffu);
    writeU32(self + 0x6b0u, 0u);
    writeU32(self + 0x6a8u, 0x03848f5cu);
    writePtr(self + 0x6a0u, self);
    writeU32(self + 0x6acu, 0x14u);
    writeU8(readPtr(self + 0x0a0u), static_cast<u8>(readGuestU8(0x10263a00u)));
    writeU32(self + 0x9cu, 0u);
    writeU32(self + 0x67cu, readGuestU32(0x10549dd0u));
    writeU32(self + 0x680u, readGuestU32(0x10549dd4u));
    writeU32(self + 0x694u, 0u);
    writeU32(self + 0x684u, readGuestU32(0x10549dd8u));
    writeU32(self + 0x698u, 0u);
    callVoid(0x03a4d6c8u, self + 0x688u);

    writeU32(self + 0x6c4u, 0u);
    writeU32(self + 0x6b8u, 1u);
    writeU32(self + 0x6bcu, 1u);
    writeU32(self + 0x6c0u, 1u);
    writePtr(self + 0x6ccu, self);
    writeU16(self + 0x6d0u, 0u);
    writeU16(self + 0x6d2u, 0xffffu);
    writeU32(self + 0x6d4u, 0x03847870u);
    writeU32(self + 0x6c8u, 0x10326020u);

    writeU32(self + 0x708u, 0u);
    writeU32(self + 0x6f0u, 0u);
    writeU32(self + 0x6e8u, 0u);
    writeU32(self + 0x6d8u, 0x180000u);
    writeU32(self + 0x70cu, readU32(self + 0x70cu) | 0x100040u);
    writeU32(self + 0x6e4u, readGuestU32(0x103260c0u));
    writeU32(self + 0x700u, 0u);
    writeU32(self + 0x704u, 0u);
    writeU32(self + 0x6f8u, 0u);
    writeU32(self + 0x6ecu, 0u);
    writeU32(self + 0x6f4u, 0u);
    writeU32(self + 0x6dcu, 0x480000u);
    writeU32(self + 0x6fcu, 0u);
    writeU32(self + 0x6e0u, 2u);
    return self;
}

u32 checkLineOfSight032ae1f8(u8* startPos, u8* actor, u8* endPos, u8* ignoreObj) {
    botw::GuestLocal<std::array<be<u32>, 3>> targetPos{};
    (*targetPos)[0] = readU32(endPos + 0x00u);
    (*targetPos)[1] = readU32(endPos + 0x04u);
    (*targetPos)[2] = readU32(endPos + 0x08u);

    if (actor != nullptr) {
        botw::GuestLocal<std::array<be<u32>, 3>> actorPos{};
        callVoid(0x03196594u, actorPos.ptr()->data(), actor);
        (*targetPos)[0] = (*actorPos)[0];
        (*targetPos)[1] = (*actorPos)[1];
        (*targetPos)[2] = (*actorPos)[2];

        u8* sub = readPtr(actor + 0x10u);
        if (sub != nullptr) {
            if (readGuestU32(0x10486578u) == 0u) {
                writeGuestU32(0x10486578u, 1u);
                writeGuestU32(0x104927e0u, 0x102a40a0u);
            }
            if (callS32(readGuestU32(readU32(sub) + 0x0cu), sub) != 0) {
                u8* inner = readPtr(sub + 0x04u);
                if (inner != nullptr) {
                    (*targetPos)[0] = readU32(inner + 0x2b0u);
                    (*targetPos)[1] = readU32(inner + 0x2b4u);
                    (*targetPos)[2] = readU32(inner + 0x2b8u);
                }
            }
        }
    }

    botw::GuestLocal<std::array<u8, 156>> raycast{};
    u8* rc = raycast.ptr()->data();

    botw::GuestLocal<be<u32>> opt0(0x0fu);
    callVoid(0x034cc1f8u, rc, 0u, opt0.ptr());

    botw::GuestLocal<be<u32>> opt1(7u);
    callVoid(0x034c9d94u, rc, opt1.ptr());

    for (const u32 layer : {2u, 8u, 9u, 12u}) {
        botw::GuestLocal<be<u32>> layerVal(layer);
        callVoid(0x034c9b4cu, rc, layerVal.ptr());
    }

    if (ignoreObj != nullptr) {
        callVoid(0x034c9f0cu, rc, ignoreObj);
    }

    callVoid(0x034c9dbcu, rc, startPos);
    callVoid(0x034c9dd8u, rc, targetPos.ptr()->data());
    if (callS32(0x034cc2ccu, rc, 0u) != 0) {
        callVoid(0x034cc278u, rc, 2u);
        return 1u;
    }

    callVoid(0x034c9dbcu, rc, targetPos.ptr()->data());
    callVoid(0x034c9dd8u, rc, startPos);
    const u32 hit = callU32(0x034cc2ccu, rc, 0u);
    callVoid(0x034cc278u, rc, 2u);
    return hit;
}

void initAttachTransform033e402c(u8* owner, u8* callParam1, u8* actorOrLock, s32 boneIdxA,
                                 s32 boneIdxB) {
    callVoid(0x030bb668u, actorOrLock);
    writeU16(owner + 0x2cu, 0xffffu);
    writeU16(owner + 0x2au, 0xffffu);
    writeU16(owner + 0x28u, 0xffffu);
    writePtr(owner + 0x24u, actorOrLock);
    writePtr(owner + 0x20u, callParam1);
    writeU8(owner + 0x1cu, static_cast<u8>(readU8(owner + 0x1cu) | 3u));

    u8* node = readPtr(actorOrLock + 0x4cu);
    u8* globalMgr = readGuestPtr(0x1047c318u);
    if (node != nullptr && globalMgr != nullptr && readPtr(globalMgr + 0x11cu) != nullptr) {
        u8* arrayBase = readPtr(globalMgr + 0x11cu) + 0x2d0u;
        const u32 nodeIdx = readU16(node + 0x04u);
        if (nodeIdx < 6000u) {
            arrayBase += nodeIdx * 0x124u;
        }

        u8* modelObj = readPtr(arrayBase + 0x0cu);
        if (modelObj != nullptr) {
            if (readU32(modelObj + 0x1cu) == 0u) {
                botw::GuestLocal<std::array<u8, 48>> mtx{};
                u8* m = mtx.ptr()->data();
                callVoid(readGuestU32(readU32(modelObj + 0x74u) + 0x84u), modelObj, m, boneIdxA);
                writeU32(owner + 0x38u, readU32(m + 0x2cu));
                writeU32(owner + 0x34u, readU32(m + 0x1cu));
                writeU32(owner + 0x30u, readU32(m + 0x0cu));

                if (boneIdxB >= 0) {
                    callVoid(readGuestU32(readU32(modelObj + 0x74u) + 0x84u), modelObj, m,
                             boneIdxB);
                    writeU32(owner + 0x3cu, readU32(m + 0x0cu));
                    writeU32(owner + 0x40u, readU32(m + 0x1cu));
                    writeU32(owner + 0x44u, readU32(m + 0x2cu));
                }
            } else {
                botw::GuestLocal<std::array<u8, 12>> vec0{};
                botw::GuestLocal<std::array<u8, 12>> vec1{};
                botw::GuestLocal<std::array<be<u32>, 3>> vec2{};
                botw::GuestLocal<std::array<u8, 48>> mtxA{};
                botw::GuestLocal<std::array<u8, 48>> mtxB{};

                callVoid(0x0313813cu, vec0.ptr()->data(), node);
                callVoid(0x031380f0u, vec1.ptr()->data(), node);
                (*vec2)[0] = readU32(node + 0x38u);
                (*vec2)[1] = readU32(node + 0x3cu);
                (*vec2)[2] = readU32(node + 0x40u);
                callVoid(0x0243f28cu, mtxA.ptr()->data(), vec0.ptr()->data(), vec1.ptr()->data(),
                         vec2.ptr()->data());

                u8* mb = mtxB.ptr()->data();
                callVoid(readGuestU32(readU32(modelObj + 0x74u) + 0x84u), modelObj, mb, boneIdxA);
                callVoid(0x03c6fe90u, mtxA.ptr()->data(), mb, mb);
                writeU32(owner + 0x38u, readU32(mb + 0x2cu));
                writeU32(owner + 0x34u, readU32(mb + 0x1cu));
                writeU32(owner + 0x30u, readU32(mb + 0x0cu));

                if (boneIdxB >= 0) {
                    callVoid(readGuestU32(readU32(modelObj + 0x74u) + 0x84u), modelObj, mb,
                             boneIdxB);
                    callVoid(0x03c6fe90u, mtxA.ptr()->data(), mb, mb);
                    writeU32(owner + 0x3cu, readU32(mb + 0x0cu));
                    writeU32(owner + 0x40u, readU32(mb + 0x1cu));
                    writeU32(owner + 0x44u, readU32(mb + 0x2cu));
                }
            }
        }
    }

    callVoid(0x030bb69cu, actorOrLock);
}

BOTW_EXPORT(0x038da704, &ctorRigidBodySetParam038da704);
BOTW_EXPORT(0x03427b54, &pushSoundEvents03427b54);
BOTW_EXPORT(0x0358da90, &updateStateParam0358da90);
BOTW_EXPORT(0x03830b7c, &configurePhysicsFlags03830b7c);
BOTW_EXPORT(0x0324ffcc, &writeCommandChunk0324ffcc);
BOTW_EXPORT(0x0398e3c0, &initTrackSlotB0398e3c0);
BOTW_EXPORT(0x03691d18, &submitQuadDraw03691d18);
BOTW_EXPORT(0x0399f82c, &lookupSectionEntry0399f82c);
BOTW_EXPORT(0x03841294, &ctor03841294);
BOTW_EXPORT(0x032ae1f8, &checkLineOfSight032ae1f8);
BOTW_EXPORT(0x033e402c, &initAttachTransform033e402c);

} // namespace ksys
