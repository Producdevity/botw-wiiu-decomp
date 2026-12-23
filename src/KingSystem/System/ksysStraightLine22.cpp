#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"
#include "botw/types.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kGX2DrawIndexedEx2Addr = 0x040045f0u;
[[maybe_unused]] constexpr u32 kGX2SetPolygonControlAddr = 0x04004868u;
[[maybe_unused]] constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;
[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;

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

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<botw::be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestPtr(u32 addr, const u8* val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = botw::host_to_guest(val);
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}

[[maybe_unused]] inline u64 readU64(const u8* p) {
    return static_cast<u64>(*reinterpret_cast<const botw::be<u64>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<botw::be<u64>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writePtr(u8* p, const u8* v) {
    *reinterpret_cast<botw::gptr<const u8>*>(p) = v;
}

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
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

template <typename... Args> [[maybe_unused]] inline s32 callS32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0;
#endif
}

template <typename... Args> [[maybe_unused]] inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0ull;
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

template <typename... Args> [[maybe_unused]] inline void tailCallVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::tail_call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

[[maybe_unused]] inline f64 s32ToF64Sub(u32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(val ^ 0x80000000u);
    return std::bit_cast<f64>(bits) - bias;
}

template <typename ValT>
[[maybe_unused]] inline u32 setGdtArrayParam(u8* mgr, ValT value, const u8* name, u32 index,
                                             u32 setterAddr, u32 buf1Off, u32 buf2Off, u32 flagOff,
                                             u32 hasCopyOff, u32 readOnlyOff) {
    if (((readU32(mgr + 0x730u) >> 18u) & 1u) != 0u) {
        return 0u;
    }
    if (readU8(mgr + readOnlyOff) != 0u) {
        return 0u;
    }
    const u32 res = callU32(setterAddr, readPtr(readPtr(mgr + buf1Off)), value, name, index,
                            readU8(mgr + flagOff), 1u, 0u);
    if (res != 0u && readU8(mgr + hasCopyOff) != 0u) {
        callVoid(setterAddr, readPtr(readPtr(mgr + buf2Off)), value, name, index,
                 readU8(mgr + flagOff), 1u, 0u);
    }
    return res;
}

[[maybe_unused]] inline void addGdtS32Param(u8* mgr, s32 delta, const u8* name, u32 buf2Off,
                                            u32 flagOff, u32 addMode, u32 setFnAddr) {
    const u32 flags = readU32(mgr + 0x730u);
    if (((flags >> 18u) & 1u) != 0u) {
        return;
    }
    if (((flags >> 16u) & 1u) == 0u) {
        u8* subMgr = readPtr(mgr + 0x71cu);
        if (subMgr != nullptr) {
            callVoid(0x0324d670u, subMgr, static_cast<u32>(delta), name, 0xffffffffu, addMode);
        }
        return;
    }
    botw::GuestLocal<std::array<u8, 4>> outVal{};
    writeS32(outVal.ptr()->data(), 0);
    if (callU32(0x0320fadcu, readPtr(readPtr(mgr + buf2Off)), outVal.ptr()->data(), name,
                readU8(mgr + flagOff), 1u) != 0u) {
        callVoid(setFnAddr, mgr, static_cast<u32>(readS32(outVal.ptr()->data()) + delta), name);
    }
}

[[maybe_unused]] inline void readGdtColorVec3(u8* self, u8* outVec, u32 checkFnAddr, u32 vecOff,
                                              u32 tableVecOff) {
    if (callU32(checkFnAddr, self) == 0u) {
        u8* mgr = readGuestPtr(0x1046ce48u);
        if (mgr == nullptr) {
            writeU32(outVec + 0x00u, readGuestU32(0x10549dd0u));
            writeU32(outVec + 0x04u, readGuestU32(0x10549dd4u));
            writeU32(outVec + 0x08u, readGuestU32(0x10549dd8u));
        } else {
            const u32 idx = callU32(0x035d6b84u, self);
            u8* entry = mgr + 0x740u;
            if (idx < 4u) {
                entry += idx * 0x1cu;
            }
            writeU32(outVec + 0x00u, readU32(entry + tableVecOff + 0x00u));
            writeU32(outVec + 0x04u, readU32(entry + tableVecOff + 0x04u));
            writeU32(outVec + 0x08u, readU32(entry + tableVecOff + 0x08u));
        }
    } else {
        writeU32(outVec + 0x00u, readU32(self + vecOff + 0x00u));
        writeU32(outVec + 0x04u, readU32(self + vecOff + 0x04u));
        writeU32(outVec + 0x08u, readU32(self + vecOff + 0x08u));
    }
}

[[maybe_unused]] inline u32 applyGdtFlagChange2D(u8* self, u32 tableIdx, u32 entryIdx, u32 res,
                                                 const u8* changedBuf) {
    if (readU8(changedBuf) != 0u) {
        u8* subTable = nullptr;
        if (tableIdx < readU32(self + 0x70u)) {
            subTable = readPtr(readPtr(self + 0x78u) + tableIdx * 4u);
        }
        u8* flagEntry = nullptr;
        if (entryIdx < readU32(subTable)) {
            flagEntry = readPtr(readPtr(subTable + 0x08u) + entryIdx * 4u);
        }
        callVoid(0x03210780u, self, flagEntry, tableIdx, entryIdx);
        callVoid(0x0323229cu, guestPtr(0x1054c718u), flagEntry, entryIdx);
    }
    return res;
}

} // namespace

namespace ksys {

void updateXLinkTransform_0313c588(u8* self) {
    u8* xlink = readPtr(self + 0x08u);
    if (xlink == nullptr) {
        return;
    }
    if (readU8(self + 0x4cu) == 0u) {
        callVoid(0x03828b9cu, xlink);
        xlink = readPtr(self + 0x08u);
        writeU8(self + 0x4cu, 1u);
    }
    callVoid(0x0382a0b4u, xlink);

    u8* actor = readPtr(self + 0x40u);
    if (actor != nullptr) {
        callVoid(0x038288fcu, readPtr(self + 0x08u), 0u, 0u, readF32(self + 0x44u));

        botw::GuestLocal<std::array<u8, 12>> posVec{};
        botw::GuestLocal<std::array<u8, 12>> rotVec{};
        botw::GuestLocal<std::array<u8, 12>> velVec{};
        callVoid(0x0313813cu, posVec.ptr()->data(), readPtr(self + 0x40u));
        callVoid(0x031380f0u, rotVec.ptr()->data(), readPtr(self + 0x40u));

        u8* target = readPtr(self + 0x40u);
        writeU32(velVec.ptr()->data() + 0x00u, readU32(target + 0x38u));
        writeU32(velVec.ptr()->data() + 0x04u, readU32(target + 0x3cu));
        writeU32(velVec.ptr()->data() + 0x08u, readU32(target + 0x40u));
        callVoid(0x0243f28cu, self + 0x10u, posVec.ptr()->data(), rotVec.ptr()->data(),
                 velVec.ptr()->data());

        const f32 resetVal = readGuestF32(0x10285298u);
        writePtr(self + 0x40u, nullptr);
        writeF32(self + 0x44u, resetVal);
    }
}

u32 pushOrderBinaryParam_031d175c(u8* self, const u8* src, u32 size, const u8* name) {
    if (callU32(0x031d0ca8u, self, 6u, name, 0u) == 0u) {
        u8* entry = callPtr(0x031d0e20u, self, 6u, size, name);
        if (entry != nullptr && readPtr(entry + 0x08u) != nullptr) {
            callVoid(kOSBlockMoveAddr, readPtr(entry + 0x08u), src, size, 0u);
            writeU32(self + 0x0cu, readU32(self + 0x0cu) + 1u);
            return 1u;
        }
    }
    return 0u;
}

void addGdtParam1S32_03204944(u8* mgr, s32 delta, const u8* name) {
    addGdtS32Param(mgr, delta, name, 0x700u, 0x704u, 1u, 0x03203c7cu);
}

void addGdtParam2S32_03204a14(u8* mgr, s32 delta, const u8* name) {
    addGdtS32Param(mgr, delta, name, 0x710u, 0x714u, 0u, 0x0320400cu);
}

void destroyModelActorHolder_03288af0(u8* self, u32 freeFlag) {
    if (self == nullptr) {
        return;
    }
    writeU32(self + 0x000u, 0x102a2180u);
    writeU32(self + 0x0f0u, 0x102a2190u);
    writeU32(self + 0x0ecu, 0x102a21a8u);
    callVoid(0x039883bcu, self + 0x5e0u, 2u);
    callVoid(0x0378da14u, self + 0x5c4u);
    if ((toGuestAddr(self) + 0x598u) != 0u) {
        writeU32(self + 0x5acu, 0x102a77d4u);
        callVoid(0x032c37b4u, self + 0x598u);
        callVoid(0x0378da14u, self + 0x598u);
    }
    callVoid(0x030bb614u, self + 0x558u, 2u);
    callVoid(0x0378da14u, self + 0x53cu);
    callVoid(0x03796418u, self, 0u);
    if ((freeFlag & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u32 getActorModelAndNotify_0339fc38(u8* actor, u8* outTransform) {
    if (actor == nullptr) {
        return 0u;
    }
    botw::GuestLocal<std::array<u8, 12>> rotVec{};
    botw::GuestLocal<std::array<u8, 12>> posVec{};
    botw::GuestLocal<std::array<u8, 8>> idPair{};
    botw::GuestLocal<std::array<u8, 48>> notifyBuf{};

    callVoid(0x031380f0u, rotVec.ptr()->data(), actor);
    writeU32(posVec.ptr()->data() + 0x00u, readU32(actor + 0x38u));
    writeU32(posVec.ptr()->data() + 0x04u, readU32(actor + 0x3cu));
    writeU32(posVec.ptr()->data() + 0x08u, readU32(actor + 0x40u));
    callVoid(0x02000afcu, outTransform, rotVec.ptr()->data(), posVec.ptr()->data());

    const u32 modelId = callU32(0x037b6400u, actor);
    writeU32(idPair.ptr()->data() + 0x00u, modelId);
    if (modelId != 0u) {
        u8* worldMgr = readGuestPtr(0x1047c3d8u);
        if (worldMgr != nullptr && readPtr(worldMgr + 0xf0u) != nullptr) {
            writeU32(idPair.ptr()->data() + 0x04u, modelId);
            callVoid(0x034d3b80u, notifyBuf.ptr()->data(), readPtr(worldMgr + 0xf0u),
                     idPair.ptr()->data(), outTransform);
        }
    }
    return 1u;
}

void teardownPhysicsCloth_034b57d8(u8* self) {
    botw::GuestLocal<std::array<u8, 32>> scratch{};
    const u32 locked = callU32(0x034b5604u, self);
    if (locked != 0u) {
        callVoid(0x037fed84u, readGuestPtr(0x1047c3d8u), readPtr(self + 0x1cu), 0u, 0u, 0u);
    }
    if (readU8(self + 0x24u) != 0u) {
        callVoid(0x034b551cu, self);
        writeU8(self + 0x24u, 0u);
    }
    callVoid(0x034b54ecu, self, scratch.ptr()->data());
    callVoid(0x04067654u, readPtr(self + 0x00u));
    if (locked != 0u) {
        callVoid(0x037fef40u, readGuestPtr(0x1047c3d8u), readPtr(self + 0x1cu), 0u, 0u, 0u);
    }
}

void setMenuVisibility_0362ce1c(u8* self, u8 hidden, u32 animArg) {
    const u8 visible = static_cast<u8>(hidden ^ 1u);
    writeU8(self + 0x40u, visible);
    u8* pane = readPtr(self + 0x30u);
    if (pane != nullptr) {
        callVoid(0x0348da08u, pane, animArg, 1u);
    }
    writeU8(self + 0x41u, visible);
    callVoid(0x0362c8a8u, self);
    callVoid(0x0362c6d0u, self);

    u8* xlink = readPtr(self + 0x4cu);
    if (xlink != nullptr && readU32(xlink + 0x0cu) == readU32(self + 0x50u)) {
        u8* userInst = readPtr(xlink + 0x10u);
        u8* nameHolder = readPtr(xlink + 0x14u);
        callVoid(0x03b9f470u, userInst, guestPtr(0x102fd524u), readPtr(nameHolder));
        u8* curXlink = readPtr(self + 0x4cu);
        callVoid(0x03ba12a8u, userInst, curXlink, guestPtr(0x102fd524u),
                 readPtr(readPtr(curXlink + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(self + 0x4cu), 0xffffffffu);
    }
}

void cancelFadeTask_037e7074(u8* self) {
    if (callU32(0x037e5f50u, self) == 0u) {
        return;
    }
    writeU8(self + 0x00u, static_cast<u8>((readU8(self + 0x00u) & 0xfcu) | 4u));
    u8* task = nullptr;
    if (callU32(0x036295e4u, self + 0x0cu) == 0u) {
        task = readPtr(self + 0x08u);
    } else {
        callVoid(0x0362951cu, self + 0x0cu);
        task = readPtr(self + 0x08u);
        if (task == nullptr) {
            callVoid(0x037fbff0u);
            botw::GuestLocal<std::array<u8, 4>> codeBuf{};
            writeU32(codeBuf.ptr()->data(), 0xeu);
            callVoid(0x037e5f5cu, self, codeBuf.ptr()->data());
            return;
        }
    }
    if (task != nullptr) {
        callVoid(0x037fbff0u);
        writeU32(task + 0x08u, readU32(task + 0x08u) & 0xfffdffffu);
        callVoid(0x037eed08u, readGuestPtr(0x1047c3c8u), self);
    }
}

u8* constructTaskParam_0399c408(u8* self, const u8* namePtr, u32 priority, const u8* cfgPtr,
                                u32 groupId, u32 subId, u32 modeFlags, u32 userParam) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x3cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    u8* nameSlot = self;
    if (nameSlot == nullptr) {
        nameSlot = callPtr(0x0308e578u, 8u);
    }
    if (nameSlot != nullptr) {
        writeU32(nameSlot + 0x04u, kSafeStringVtblAddr);
        writeU32(nameSlot + 0x00u, readU32(namePtr));
    }
    writeU32(self + 0x08u, priority);
    const u32 cfgVal = readU32(cfgPtr);
    writeU32(self + 0x14u, groupId);
    writeU32(self + 0x0cu, cfgVal);
    writeU32(self + 0x2cu, 0u);
    writeU32(self + 0x10u, 0u);
    writeU32(self + 0x28u, 1u);
    writeU32(self + 0x30u, 0xffffffffu);
    writeU32(self + 0x24u, 0xfu);
    writeU32(self + 0x1cu, modeFlags);
    writeU32(self + 0x38u, 0u);
    writeU32(self + 0x18u, subId);
    writeU32(self + 0x34u, 0xffffffffu);
    writeU32(self + 0x20u, userParam);
    return self;
}

u32 bindToParentNode_03196444(u8* self, u8* parent) {
    if (readPtr(self + 0x4cu) == nullptr) {
        u8 flags = readU8(self + 0x04u);
        if (((flags >> 4u) & 1u) != 0u) {
            callVoid(0x031950b0u, self);
            flags = readU8(self + 0x04u);
        }
        writePtr(self + 0x4cu, parent);
        writeU8(self + 0x04u, static_cast<u8>(flags | 8u));
        if (callU32(0x031a49b8u, parent, self) == 0u) {
            writePtr(self + 0x4cu, nullptr);
            writeU8(self + 0x04u, static_cast<u8>(readU8(self + 0x04u) & 0xf7u));
            return 0u;
        }
    } else if (readPtr(self + 0x4cu) != parent) {
        return 0u;
    }
    return 1u;
}

u32 setGdtParam2Str64Array_032035ec(u8* mgr, const u8* value, const u8* name, u32 index) {
    return setGdtArrayParam(mgr, value, name, index, 0x0321c54cu, 0x70cu, 0x710u, 0x714u, 0x715u,
                            0x716u);
}

u32 setGdtParam1S32Array_03203f40(u8* mgr, s32 value, const u8* name, u32 index) {
    return setGdtArrayParam(mgr, value, name, index, 0x0321c458u, 0x6fcu, 0x700u, 0x704u, 0x705u,
                            0x706u);
}

u32 setGdtParam2BoolArray_03204498(u8* mgr, u32 value, const u8* name, u32 index) {
    return setGdtArrayParam(mgr, value, name, index, 0x0321c3f4u, 0x70cu, 0x710u, 0x714u, 0x715u,
                            0x716u);
}

u32 setGdtParam2S32Array_03204564(u8* mgr, s32 value, const u8* name, u32 index) {
    return setGdtArrayParam(mgr, value, name, index, 0x0321c458u, 0x70cu, 0x710u, 0x714u, 0x715u,
                            0x716u);
}

u32 setGdtParam2Vec3Array_03204744(u8* mgr, const u8* value, const u8* name, u32 index) {
    return setGdtArrayParam(mgr, value, name, index, 0x0321c54cu, 0x70cu, 0x710u, 0x714u, 0x715u,
                            0x716u);
}

void updateClothGravityForce_0330609c(u8* self) {
    callVoid(0x03307c30u, self);
    u8* target = callPtr(0x037966a8u, readPtr(self + 0x04u));
    if (target == nullptr) {
        return;
    }

    const u32 flags = readU32(self + 0x00u);
    if ((flags & 4u) == 0u) {
        callVoid(0x0344ba78u, target, guestPtr(0x10549dd0u));
        return;
    }

    const f32 zeroF = readGuestF32(0x102ad778u);
    const f32 oneF = readGuestF32(0x102ad774u);
    const f32 rawTimer = readF32(self + 0x1fcu);
    const f32 clampedTimer = (rawTimer >= 0.0f) ? rawTimer : zeroF;
    const f32 duration = readF32(self + 0x1f8u);
    const f32 norm = oneF - (clampedTimer / duration);
    const f32 deltaH = readF32(readPtr(self + 0x04u) + 0x214u) - readF32(self + 0x1f4u);

    f32 force = 0.0f;
    if ((flags & 0x10u) == 0u) {
        force = deltaH * norm;
    } else {
        force = duration * (norm - oneF) + deltaH;
    }
    const f32 negForce = -force;
    const f32 outY = (negForce >= 0.0f) ? zeroF : negForce;

    botw::GuestLocal<std::array<u8, 12>> forceVec{};
    writeF32(forceVec.ptr()->data() + 0x00u, zeroF);
    writeF32(forceVec.ptr()->data() + 0x04u, outY);
    writeF32(forceVec.ptr()->data() + 0x08u, zeroF);
    callVoid(0x0344ba78u, target, forceVec.ptr()->data());
}

u32 tryResetTargetLink_0331b684(u8* self, u32 unused, const u8* srcLink) {
    (void)unused;
    if (readU8(self + 0x44u) == 0u && readU32(self + 0x00u) == 0u &&
        readF32(self + 0x40u) <= readGuestF32(0x102aed64u)) {
        if (callU32(0x0331b230u, self) == 0u) {
            return 0u;
        }
        writeU8(self + 0x44u, 0u);
        writeU32(self + 0x40u, readGuestU32(0x102aee28u));
        callVoid(0x0378dce8u, self + 0x04u, srcLink);
        return 1u;
    }
    return 1u;
}

void refreshActorEntryState_0331d888(u8* self) {
    botw::GuestLocal<std::array<u8, 8>> keyStr{};
    writeU32(keyStr.ptr()->data() + 0x00u, 0x102af0a0u);
    writeU32(keyStr.ptr()->data() + 0x04u, kSafeStringVtblAddr);

    writeU32(self + 0x1cu, callU32(0x032965b8u, readGuestPtr(0x1046d688u), keyStr.ptr()->data()));
    callVoid(0x0331d7ccu, self);

    u8* mgr = readGuestPtr(0x1046d780u);
    writeU32(self + 0x00u, 0u);
    if (mgr != nullptr && (callU32(0x03314cd4u, mgr, readU32(self + 0x0cu)) != 0u ||
                           callU32(0x03317670u, mgr, readU32(self + 0x0cu)) != 0u ||
                           callU32(0x0378da58u, mgr + 0x40u, readU32(self + 0x0cu)) != 0u)) {
        writeU32(self + 0x04u, 1u);
    } else {
        writeU32(self + 0x04u, 0u);
    }
}

void setupPhysicsCallbacks_0332da78(u8* self) {
    botw::GuestLocal<std::array<u8, 8>> cbName{};
    writeU32(cbName.ptr()->data() + 0x00u, 0x102b1f84u);
    writeU32(cbName.ptr()->data() + 0x04u, kSafeStringVtblAddr);
    callVoid(0x0370e85cu, readPtr(self + 0x394u), cbName.ptr()->data());

    u8* physObj = readPtr(self + 0x3a0u);
    if (physObj != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> strA{};
        botw::GuestLocal<std::array<u8, 8>> strB{};
        writeU32(strA.ptr()->data() + 0x00u, 0x102b1f80u);
        writeU32(strA.ptr()->data() + 0x04u, kSafeStringVtblAddr);
        writeU32(strB.ptr()->data() + 0x00u, 0x102b1f8cu);
        writeU32(strB.ptr()->data() + 0x04u, kSafeStringVtblAddr);

        u8* bodyA = callPtr(0x034bcc24u, physObj, strA.ptr()->data(), strB.ptr()->data());
        if (bodyA != nullptr) {
            callVoid(0x03485e4cu, bodyA);
        }

        writeU32(strB.ptr()->data() + 0x00u, 0x102b1f8cu);
        writeU32(strB.ptr()->data() + 0x04u, kSafeStringVtblAddr);
        writeU32(strA.ptr()->data() + 0x00u, 0x102b1f8cu);
        writeU32(strA.ptr()->data() + 0x04u, kSafeStringVtblAddr);

        u8* bodyB =
            callPtr(0x034bcc24u, readPtr(self + 0x3a0u), strB.ptr()->data(), strA.ptr()->data());
        if (bodyB != nullptr) {
            callVoid(0x03485e4cu, bodyB);
        }
    }
}

u8* constructTimerNode_0351ba44(u8* self, const u8* paramPtr) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x2cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    const u32 argVal = readU32(paramPtr);
    u8* base = self;
    if (base == nullptr) {
        base = callPtr(0x0308e578u, 0x0cu);
    }
    if (base != nullptr) {
        writeU32(base + 0x08u, argVal);
        writeU8(base + 0x04u, 0u);
        writeU32(base + 0x00u, 0x102d5ce4u);
    }
    const f32 initRate = readGuestF32(0x102d5e00u);
    writeU32(self + 0x0cu, 0u);
    writeU32(self + 0x14u, 0u);
    const f32 initDur = readGuestF32(0x102d5e04u);
    writeU32(self + 0x00u, 0x102d5e24u);
    writeF32(self + 0x10u, initRate);
    callVoid(0x03bb5748u, self + 0x18u, initDur);
    callVoid(0x0351b8bcu, self, paramPtr);
    return self;
}

u32 drawPostEffectPass_03697610(u8* self, u8* drawCtx, u8* passParam, u8* target, u8* viewState,
                                u32 flag) {
    u8* drawMgr = readGuestPtr(0x1047bf14u);
    if (readU32(target + 0x04u) == 0u || (readU32(drawMgr + 0x944u) & 6u) != 6u) {
        return 0u;
    }
    if (flag != 0u) {
        if (((readU32(readPtr(readPtr(target + 0xbcu)) + 0x29e0u) >> 5u) & 1u) == 0u) {
            flag = 0u;
        }
    }
    u8* info = callPtr(0x036b6804u, target);
    return callU32(0x03696e08u, self, drawCtx, passParam, info + 0x18u, info, viewState, flag,
                   readGuestF32(0x1030461cu), readF32(drawMgr + 0x310u));
}

u32 tryTransitionActorFlags_0379edec(u8* self, u32 allowCancel) {
    if (callU32(0x03797790u, self, 0x16u) != 0u && allowCancel != 0u) {
        if (callU32(0x03797790u, self, 0x15u) != 0u) {
            return 0u;
        }
        return 1u;
    }
    callVoid(0x037978e4u, self, 0x16u);
    if (callU32(0x03399b54u) != 0u) {
        callVoid(0x037978e4u, self, 0x15u);
        return 0u;
    }
    callVoid(0x03799cd4u, self, 0x15u);
    return 1u;
}

u32 loadAglParamU32_03932214(u8* self, u8* resNode) {
    botw::GuestLocal<std::array<u8, 4>> listPtrBuf{};
    botw::GuestLocal<std::array<u8, 8>> keyStr{};

    u8* header = readPtr(resNode + 0x04u);
    u8* listPtr = header + static_cast<u32>(readU16(header + 0x0au)) * 4u;
    writePtr(listPtrBuf.ptr()->data(), listPtr);

    if ((readU32(listPtr + 0x04u) >> 16u) != 0u) {
        writeU32(keyStr.ptr()->data() + 0x00u, readGuestU32(0x1047d78cu));
        writeU32(keyStr.ptr()->data() + 0x04u, kSafeStringVtblAddr);

        const u32 hash = callU32(0x03acfdbcu, keyStr.ptr()->data());
        const s32 idx = callS32(0x03adea7cu, listPtrBuf.ptr()->data(), hash);
        if (idx == -1) {
            return 1u;
        }
        u8* curList = readPtr(listPtrBuf.ptr()->data());
        const u32 entryOff =
            static_cast<u32>(readU16(curList + 0x06u)) * 4u + static_cast<u32>(idx * 8);
        u8* entry = curList + entryOff;
        if ((toGuestAddr(curList) + entryOff) != 0u) {
            writeU32(self + 0x2cu, readU32(entry + (readU32(entry + 0x04u) & 0xffffffu) * 4u));
        }
    }
    return 1u;
}

void updateMappedChannels_03963e2c(u8* self, u8* dst, u32 channelKey) {
    const u32 key = callU32(0x03718e6cu, self, channelKey);
    const u8* map = callPtr(0x0385de60u, dst, key);

    const s32 ch0 = static_cast<s32>(static_cast<s8>(readU8(map + 0x00u)));
    if (ch0 >= 0) {
        u8* ptrSlot = readPtr(self + 0x08u);
        if (static_cast<u32>(ch0) < readU32(self + 0x04u)) {
            ptrSlot += static_cast<u32>(ch0) * 4u;
        }
        const u32 val0 = callU32(0x0394670cu, self, channelKey);
        callVoid(0x03719700u, readPtr(ptrSlot), dst, val0);
    }

    const s32 ch1 = static_cast<s32>(static_cast<s8>(readU8(map + 0x01u)));
    if (ch1 != -1) {
        u8* ptrSlot = readPtr(self + 0x08u);
        if (static_cast<u32>(ch1) < readU32(self + 0x04u)) {
            ptrSlot += static_cast<u32>(ch1) * 4u;
        }
        const u32 val1 = callU32(0x0394670cu, self, channelKey);
        callVoid(0x03719700u, readPtr(ptrSlot), dst, val1);
    }
}

void enterActorAction_031196dc(u8* self) {
    u8* actor = readPtr(self + 0x00u);
    writeU8(self + 0x0bu, static_cast<u8>(readU8(self + 0x0bu) | 4u));

    u8* modelObj = readPtr(actor + 0x394u);
    if (modelObj == nullptr) {
        callVoid(0x030ea2e0u, self);
        return;
    }

    const bool hasExtra = readU32(actor + 0x500u) != 0u;
    writeU8(self + 0x10u, hasExtra ? 1u : 0u);
    if (hasExtra) {
        u8* phys = readPtr(actor + 0x3a0u);
        if (phys != nullptr) {
            callVoid(0x034c08f0u, phys);
        }
        callVoid(0x037afa78u, actor, 2u, 1u);
        writeU32(actor + 0x364u, readU32(actor + 0x364u) | 0x10u);
    }

    botw::GuestLocal<std::array<u8, 8>> animName{};
    writeU32(animName.ptr()->data() + 0x00u, 0x10282734u);
    writeU32(animName.ptr()->data() + 0x04u, kSafeStringVtblAddr);
    callVoid(0x0370ea1cu, modelObj, animName.ptr()->data());
}

u32 waitActorSubTask_031215f4(u8* self) {
    u8* holder = readPtr(self + 0x140u);
    if (holder == nullptr) {
        return 1u;
    }
    u8* subTask = readPtr(holder + 0x28u);
    if (subTask != nullptr) {
        const u16 flags = readU16(self + 0x124u);
        if ((flags & 0x8000u) == 0u) {
            writeU16(self + 0x124u, static_cast<u16>(flags | 0x8000u));
            callVoid(0x0313e828u, subTask, 1u);
            callVoid(0x0313e684u, subTask);
        }
        if (callU32(0x0313e878u, subTask, 1u) == 0u) {
            return 0u;
        }
    }
    callVoid(0x03121594u, self);
    return 1u;
}

u32 resolveAndFormatEntry_0313ec98(u8* mgr, u32 type, u8* outStr) {
    u8* entry = nullptr;
    u32 usedFallback = 0u;
    if (type == 0u) {
        entry = callPtr(0x0313dc30u, mgr, 9u);
        usedFallback = (entry != nullptr) ? 1u : 0u;
    }
    if (entry == nullptr) {
        entry = callPtr(0x0313dc30u, mgr, type);
        if (entry == nullptr) {
            return 0u;
        }
    }

    botw::GuestLocal<std::array<u8, 12>> workBuf{};
    writeU8(workBuf.ptr()->data() + 0x08u, 0u);
    writeU8(workBuf.ptr()->data() + 0x00u, 0u);
    writeU32(workBuf.ptr()->data() + 0x04u, 0u);
    callVoid(0x0313ccdcu, entry, workBuf.ptr()->data());
    const u32 res = callU32(0x030e916cu, workBuf.ptr()->data(), outStr, usedFallback);
    callVoid(0x031f9d70u, workBuf.ptr()->data(), 2u);
    return res;
}

void triggerRagdollBlend_0335a710(u8* self, u32 resetFlag, s32 presetIdx, f32 duration) {
    const f32 zeroF = readGuestF32(0x102b4c6cu);
    u8* preset = nullptr;
    if (presetIdx == 7) {
        preset = readPtr(self + 0x164u);
    } else {
        preset = guestPtr(0x1046db74u) + presetIdx * 0x24;
        writePtr(self + 0x164u, preset);
    }

    u8* actor = readPtr(self + 0x04u);
    const s32 partIdx = static_cast<s32>(static_cast<s8>(readU8(actor + 0x9au)));
    if (resetFlag != 0u) {
        const f32 defVal = readGuestF32(0x102b4c68u);
        writeF32(self + 0xf4u, defVal);
        writeF32(self + 0xf8u, defVal);
        writeF32(self + 0xfcu, zeroF);
        tailCallVoid(0x034c3c64u, actor, partIdx, defVal);
        return;
    }

    const f32 endVal = readF32(preset + 0x20u);
    if (duration > zeroF) {
        const f32 startVal = readF32(preset + 0x1cu);
        writeF32(self + 0xf4u, startVal);
        writeF32(self + 0xf8u, startVal);
        writeF32(self + 0xfcu, -((startVal - endVal) / duration));
        tailCallVoid(0x034c3c64u, actor, partIdx, startVal);
        return;
    }

    writeF32(self + 0xf4u, endVal);
    writeF32(self + 0xf8u, endVal);
    writeF32(self + 0xfcu, zeroF);
    tailCallVoid(0x034c3c64u, actor, partIdx, endVal);
}

void drawMeshBatch_033f8b4c(u8* self) {
    u8* shader = readPtr(self + 0x08u);
    u8* drawCtx = readPtr(self + 0x04u);
    botw::GuestLocal<std::array<u8, 20>> uniformBuf{};
    callVoid(0x033f099cu, uniformBuf.ptr()->data());

    u8* regSlot = readPtr(shader + 0x34u);
    if (readU32(shader + 0x30u) > 0xbu) {
        regSlot += 0x84u;
    }
    if (readS32(regSlot) != -1) {
        callVoid(0x03a788f8u, regSlot, drawCtx, 4u, uniformBuf.ptr()->data());
    }
    callVoid(0x03a84740u, readGuestPtr(0x1047ec50u) + 0x5b0u, readPtr(self + 0x04u));

    u8* drawMgr = readGuestPtr(0x1047ebc0u);
    if (readU32(drawMgr + 0x3c8u) != 0u) {
        callVoid(kGX2DrawIndexedEx2Addr, readU32(drawMgr + 0x3b8u), readU32(drawMgr + 0x3c8u),
                 readU32(drawMgr + 0x3b4u), readU32(drawMgr + 0x3bcu) + readU32(drawMgr + 0x3c0u),
                 0u, 1u, 0u);
    }
}

u8* createHelperObject_034640e4(u8* heap, u32 initParam) {
    u8* mem = callPtr(0x0308e5a0u, 0x0cu, heap, 4u);
    if (mem == nullptr) {
        return nullptr;
    }
    u8* obj = callPtr(0x03463c90u, mem);
    if (obj == nullptr) {
        return nullptr;
    }
    if (callU32(0x03463d00u, obj, heap, initParam) == 0u) {
        callVoid(0x03464014u, obj, 3u);
        return nullptr;
    }
    return obj;
}

u8* constructClothDescriptor_034b53c8(u8* self, u32 ownerId, const u8* srcWords) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x2cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x28u, 0x102cbe70u);
    writeU32(self + 0x04u, readU32(srcWords + 0x00u));
    writeU32(self + 0x08u, readU32(srcWords + 0x04u));
    writeU32(self + 0x0cu, readU32(srcWords + 0x08u));
    writeU32(self + 0x10u, readU32(srcWords + 0x0cu));
    writeU32(self + 0x14u, readU32(srcWords + 0x10u));
    const u32 w5 = readU32(srcWords + 0x14u);
    writeU32(self + 0x1cu, ownerId);
    u8* subSlot = self + 0x20u;
    writeU32(self + 0x18u, w5);
    if ((toGuestAddr(self) + 0x20u) == 0u) {
        subSlot = callPtr(0x0308e578u, 4u);
    }
    if (subSlot != nullptr) {
        writeU32(subSlot, 0u);
    }
    writeU8(self + 0x24u, 0u);
    return self;
}

u32 setChannelBitMask_03713120(u8* self, u32 unused, u32 bitIdx, u32 enabled) {
    (void)unused;
    if (callU32(0x0370f0ccu, self, bitIdx) == 0u) {
        return 0u;
    }
    u8* slot = callPtr(0x0370f098u, self, 1u);
    if (slot == nullptr) {
        return 0u;
    }
    const u64 mask = 1ull << (bitIdx & 0x3fu);
    const u64 cur = readU64(slot);
    if (enabled == 0u) {
        writeU64(slot, cur & ~mask);
    } else {
        writeU64(slot, cur | mask);
    }
    return 1u;
}

void applyPolygonCullState_03787944(u8* self) {
    const u8 mode = readU8(readPtr(self + 0x10cu) + 0x89fu);
    if (mode == 0u) {
        callVoid(kGX2SetPolygonControlAddr, 0u, 0u, 0u, 0u, 2u, 2u, 1u, 1u, 1u);
    } else if (mode == 1u) {
        callVoid(kGX2SetPolygonControlAddr, 0u, 0u, 1u, 0u, 2u, 2u, 1u, 1u, 1u);
    } else if (mode == 2u) {
        callVoid(kGX2SetPolygonControlAddr, 0u, 1u, 0u, 0u, 2u, 2u, 1u, 1u, 1u);
    }
}

u8* findActorWithTag_0378df20(u8* linkRef, u8* queryCtx) {
    u8* actor = nullptr;
    if (readS32(linkRef + 0x04u) != -1) {
        u8* lock = callPtr(0x0378d87cu, readPtr(linkRef + 0x00u));
        actor = callPtr(0x0378d8dcu, readPtr(linkRef + 0x00u), readU32(linkRef + 0x04u),
                        readU8(linkRef + 0x08u));
        if (actor != nullptr) {
            botw::GuestLocal<std::array<u8, 8>> tagStr{};
            writeU32(tagStr.ptr()->data() + 0x00u, 0x10319c18u);
            writeU32(tagStr.ptr()->data() + 0x04u, kSafeStringVtblAddr);
            if (callU32(0x031f9e20u, queryCtx, actor, tagStr.ptr()->data(), 2u) != 1u) {
                actor = nullptr;
            }
        }
        if (lock != nullptr) {
            callVoid(0x030bb69cu, lock);
        }
    }
    return actor;
}

void dispatchHudPrompts_0387c5c0(u8* unused, u8* player) {
    (void)unused;
    callVoid(0x0378753cu, readGuestPtr(0x1047c210u));
    u8* promptData = readPtr(player + 0xf24u);
    writeU8(readGuestPtr(0x1047c210u) + 0x1ff0cu, 0u);
    if (promptData != nullptr) {
        u8* promptArg = readPtr(player + 0x38u);
        if (promptArg != nullptr) {
            callVoid(0x039fe174u, readPtr(player + 0x5d0u), 0xbu, promptArg);
        }
        if (readU32(player + 0x5acu) != 0u) {
            callVoid(0x039fe174u, readPtr(player + 0x5d0u), 0x0cu, readU32(promptData + 0x14u));
            callVoid(0x039fe174u, readPtr(player + 0x5d0u), 7u, readU32(promptData + 0x28u));
        }
        callVoid(0x039fe174u, readPtr(player + 0x5d0u), 6u, readU32(promptData + 0x58u));
        u8* subPrompt = readPtr(readPtr(player + 0xf2cu) + 0xb4u);
        if (subPrompt != nullptr) {
            callVoid(0x039fe174u, readPtr(player + 0x5d0u), 9u, subPrompt);
        }
    }
}

u8* allocTerrainOverlay_03882988(u8* unused, u8* heapArg, u32 alignArg) {
    (void)unused;
    u8* heap = callPtr(0x037d36f8u, heapArg);
    u32 prevHeap = 1u;
    if (heap != nullptr) {
        prevHeap = callU32(0x030aa420u, readGuestPtr(0x1046c8b0u), heap);
    }
    botw::GuestLocal<std::array<u8, 8>> allocTag{};
    u8* obj = callPtr(0x0308e5f8u, 0x20u, heap, alignArg, allocTag.ptr()->data());
    if (obj != nullptr) {
        callVoid(0x04211384u, obj, 0x20u);
        callVoid(0x037e591cu, obj);
        writeU32(obj + 0x00u, 0x1032bdf0u);
        writeU32(obj + 0x18u, 0x1032be60u);
    }
    if (prevHeap != 1u) {
        callVoid(0x030aa420u, readGuestPtr(0x1046c8b0u), prevHeap);
    }
    return obj;
}

void resetActorPropertyAndVec_0389d864(u8* self, u8* srcVec, const u8* valPtr) {
    const u32 propVal = readU32(valPtr);
    u8* owner = readPtr(self + 0x18u);
    u8* xlink = readPtr(owner + 0x398u);
    if (xlink != nullptr) {
        u8* userInst = readPtr(xlink + 0x40u);
        if (userInst != nullptr) {
            callVoid(0x03b9fc80u, userInst, 0u, propVal);
            owner = readPtr(self + 0x18u);
        }
    }

    const u64 pair = callU64(0x031abb78u, owner, guestPtr(0x1032f6e0u));
    const u32 targetAddr = static_cast<u32>(pair >> 32u);
    const u32 token = static_cast<u32>(pair & 0xffffffffull);
    if (targetAddr != 0u) {
        u8* target = guestPtr(targetAddr);
        if (readU32(target + 0x0cu) == token) {
            callVoid(0x03c6fe5cu, srcVec, target + 0x7cu);
            const f32 resetVal = readGuestF32(0x1032f5b0u);
            writeU32(target + 0x138u, readU32(target + 0x138u) | 8u);
            writeF32(target + 0x70u, resetVal);
            writeF32(target + 0x74u, resetVal);
            writeF32(target + 0x78u, resetVal);
        }
    }
}

u32 shouldEmitParticle_038ca9a0(u8* self) {
    const u32 weight = readGuestU32(0x1047cb2cu);
    const f64 bias = readGuestF64(0x10332438u);
    const f32 val = readF32(self + 0x20u);
    const f32 maxThresh = static_cast<f32>(s32ToF64Sub(readGuestU32(0x1047cb34u), bias));
    if (val < maxThresh) {
        const f32 minThresh = static_cast<f32>(s32ToF64Sub(readGuestU32(0x1047cb30u), bias));
        if (val <= minThresh) {
            return 0u;
        }
        const u32 randVal = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
        const u32 hi =
            static_cast<u32>((static_cast<u64>(randVal) * static_cast<u64>(weight)) >> 32u);
        if (hi != 0u) {
            return 0u;
        }
    }
    return 1u;
}

void updateActorTargetState_032a682c(u8* self) {
    u32 flags = readU32(self + 0x18u);
    if (((flags >> 1u) & 1u) != 0u) {
        flags |= 4u;
        writeU32(self + 0x18u, flags);
    }
    u8* actor = readPtr(self + 0x04u);
    if (actor != nullptr && callU32(0x03799e88u, actor) != 0u) {
        writeU32(self + 0x18u, readU32(self + 0x18u) | 2u);
        if (callU32(0x031a6ff4u, readPtr(self + 0x74u)) != 0u) {
            callVoid(0x03799e88u, readPtr(self + 0x04u));
        }
    } else {
        writeU32(self + 0x18u, readU32(self + 0x18u) & 0xfffffffdu);
    }
    callVoid(0x032a5ea8u, self);
    callVoid(0x032a3fe8u, self);
    writeU32(self + 0x230u, 0xffffffffu);
    callVoid(0x032a6540u, self);
}

void createGlobalPoolInstance_032c34a8(u8* heap) {
    if (readGuestPtr(0x1046d6e0u) != nullptr) {
        return;
    }
    u8* obj = callPtr(0x0308e5b4u, 0x2b0u, heap, 4u);
    if (obj == nullptr) {
        writeGuestU32(0x1046d6e0u, 0u);
        writeGuestPtr(0x1046d6e4u, nullptr);
    } else {
        callVoid(0x030a59d4u, obj, heap, 3u);
        writeU32(obj + 0x0cu, 0x102a77acu);
        writeGuestPtr(0x1046d6e4u, obj);
        callVoid(0x04211384u, obj + 0x10u, 0x2a0u);
        callVoid(0x0420cbd8u, obj + 0x10u, 8u, 0x54u, 0x032c2ea4u);
        writeGuestPtr(0x1046d6e0u, obj);
    }
}

} // namespace ksys

BOTW_EXPORT(0x0313c588, &ksys::updateXLinkTransform_0313c588);
BOTW_EXPORT(0x031d175c, &ksys::pushOrderBinaryParam_031d175c);
BOTW_EXPORT(0x03204944, &ksys::addGdtParam1S32_03204944);
BOTW_EXPORT(0x03204a14, &ksys::addGdtParam2S32_03204a14);
BOTW_EXPORT(0x03288af0, &ksys::destroyModelActorHolder_03288af0);
BOTW_EXPORT(0x0339fc38, &ksys::getActorModelAndNotify_0339fc38);
BOTW_EXPORT(0x034b57d8, &ksys::teardownPhysicsCloth_034b57d8);
BOTW_EXPORT(0x0362ce1c, &ksys::setMenuVisibility_0362ce1c);
BOTW_EXPORT(0x037e7074, &ksys::cancelFadeTask_037e7074);
BOTW_EXPORT(0x0399c408, &ksys::constructTaskParam_0399c408);
BOTW_EXPORT(0x03196444, &ksys::bindToParentNode_03196444);
BOTW_EXPORT(0x032035ec, &ksys::setGdtParam2Str64Array_032035ec);
BOTW_EXPORT(0x03203f40, &ksys::setGdtParam1S32Array_03203f40);
BOTW_EXPORT(0x03204498, &ksys::setGdtParam2BoolArray_03204498);
BOTW_EXPORT(0x03204564, &ksys::setGdtParam2S32Array_03204564);
BOTW_EXPORT(0x03204744, &ksys::setGdtParam2Vec3Array_03204744);
BOTW_EXPORT(0x0330609c, &ksys::updateClothGravityForce_0330609c);
BOTW_EXPORT(0x0331b684, &ksys::tryResetTargetLink_0331b684);
BOTW_EXPORT(0x0331d888, &ksys::refreshActorEntryState_0331d888);
BOTW_EXPORT(0x0332da78, &ksys::setupPhysicsCallbacks_0332da78);
BOTW_EXPORT(0x0351ba44, &ksys::constructTimerNode_0351ba44);
BOTW_EXPORT(0x03697610, &ksys::drawPostEffectPass_03697610);
BOTW_EXPORT(0x0379edec, &ksys::tryTransitionActorFlags_0379edec);
BOTW_EXPORT(0x03932214, &ksys::loadAglParamU32_03932214);
BOTW_EXPORT(0x03963e2c, &ksys::updateMappedChannels_03963e2c);
BOTW_EXPORT(0x031196dc, &ksys::enterActorAction_031196dc);
BOTW_EXPORT(0x031215f4, &ksys::waitActorSubTask_031215f4);
BOTW_EXPORT(0x0313ec98, &ksys::resolveAndFormatEntry_0313ec98);
BOTW_EXPORT(0x0335a710, &ksys::triggerRagdollBlend_0335a710);
BOTW_EXPORT(0x033f8b4c, &ksys::drawMeshBatch_033f8b4c);
BOTW_EXPORT(0x034640e4, &ksys::createHelperObject_034640e4);
BOTW_EXPORT(0x034b53c8, &ksys::constructClothDescriptor_034b53c8);
BOTW_EXPORT(0x03713120, &ksys::setChannelBitMask_03713120);
BOTW_EXPORT(0x03787944, &ksys::applyPolygonCullState_03787944);
BOTW_EXPORT(0x0378df20, &ksys::findActorWithTag_0378df20);
BOTW_EXPORT(0x0387c5c0, &ksys::dispatchHudPrompts_0387c5c0);
BOTW_EXPORT(0x03882988, &ksys::allocTerrainOverlay_03882988);
BOTW_EXPORT(0x0389d864, &ksys::resetActorPropertyAndVec_0389d864);
BOTW_EXPORT(0x038ca9a0, &ksys::shouldEmitParticle_038ca9a0);
BOTW_EXPORT(0x032a682c, &ksys::updateActorTargetState_032a682c);
BOTW_EXPORT(0x032c34a8, &ksys::createGlobalPoolInstance_032c34a8);
