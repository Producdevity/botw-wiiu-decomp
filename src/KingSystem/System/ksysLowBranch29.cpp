#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cmath>
#include <cstdint>
#include <type_traits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;

[[maybe_unused]] constexpr u32 kOperatorNewAddr = 0x0308e578u;
[[maybe_unused]] constexpr u32 kOperatorDeleteAddr = 0x0308e6d0u;
[[maybe_unused]] constexpr u32 kSafeStringFormatAddr = 0x030b0e10u;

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

[[maybe_unused]] inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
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

[[maybe_unused]] inline u32 toGuestAddr(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline bool memberNonNull(const u8* base, u32 off) {
    return (toGuestAddr(base) + off) != 0u;
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline s16 readS16(const u8* p) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline s8 readS8(const u8* p) { return static_cast<s8>(*p); }

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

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

[[maybe_unused]] inline u32 readActorParamTableField(u8* self, u32 fallbackFn, u32 tableIdx,
                                                     u32 fieldOff, bool isByte) {
    u8* const actor = readPtr(self + 0x04u);
    if (actor == nullptr) {
        return 0u;
    }
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, 0x102a1808u);
    }
    if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
        return 0u;
    }
    u8* const comp = readPtr(actor + 0x39cu);
    if (readU8(readPtr(comp + 0x08u)) == readGuestU8(kNullCharAddr)) {
        botw::GuestLocal<std::array<u8, 8>> safeStr;
        u8* const s = safeStr.ptr()->data();
        writeU32(s + 0x00u, readU32(actor + 0x04u));
        writeU32(s + 0x04u, kSafeStringVtblAddr);
        vcallAt<void>(s, 0x04u, 0x1cu);
        return callU32(fallbackFn, readGuestPtr(0x1046ca84u), readPtr(s + 0x00u));
    }
    u8* const data = readPtr(comp + 0x78u);
    u8* entryPtr = readPtr(data + 0x244u);
    if (tableIdx < readU32(data + 0x240u)) {
        entryPtr += tableIdx * 4u;
    }
    u8* const entry = readPtr(entryPtr);
    return isByte ? static_cast<u32>(readU8(entry + fieldOff)) : readU32(entry + fieldOff);
}

[[maybe_unused]] inline void dispatchIndexedSubControllerPair(u8* self, u32 rttiAddr) {
    botw::GuestLocal<std::array<u8, 8>> keyBuf{};
    u8* const keys = keyBuf.ptr()->data();
    writeU32(keys + 0x00u, 19u);
    u8* const objA = callPtr(0x035123f0u, self + 0x04u, keys + 0x00u);
    if (readGuestU32(0x10494184u) == 0u) {
        writeGuestU32(0x104941f8u, rttiAddr);
    }
    writeGuestU32(0x10494184u, 1u);
    if (objA != nullptr && vcallAt<s32>(objA, 0x00u, 0x14u, guestPtr(0x104941f8u)) != 0) {
        callVoid(0x03520570u, objA);
    }

    writeU32(keys + 0x04u, 20u);
    u8* const objB = callPtr(0x035123f0u, self + 0x04u, keys + 0x04u);
    if (readGuestU32(0x10494198u) == 0u) {
        writeGuestU32(0x104941ecu, rttiAddr);
    }
    writeGuestU32(0x10494198u, 1u);
    if (objB != nullptr && vcallAt<s32>(objB, 0x00u, 0x14u, guestPtr(0x104941ecu)) != 0) {
        callVoid(0x035213bcu, objB);
    }
}

} // namespace

namespace ksys {

void updateWindAudioFlag_035ec8dc(u8* self) {
    bool active = false;
    u8* const root = readGuestPtr(0x1047e650u);
    u8* elemPtr = readPtr(root + 0x18u);
    if (0x2cu < readU32(root + 0x14u)) {
        elemPtr += 0x2cu * 4u;
    }
    u8* const obj = readPtr(elemPtr);
    if (obj != nullptr && (callS32(0x03a3e880u, obj) != 0 || callS32(0x03a3e8acu, obj) != 0)) {
        active = true;
    }

    botw::GuestLocal<std::array<u8, 0x14u>> stackBuf;
    u8* const b = stackBuf.ptr()->data();
    writeU32(b + 0x00u, 0u);
    writeU32(b + 0x04u, 0x102f2c00u);
    writeU32(b + 0x08u, kSafeStringVtblAddr);

    const s32 found =
        callS32(0x03a2f0fcu, readPtr(readGuestPtr(0x1047e650u) + 0x320u), b + 0x00u, b + 0x04u);
    u8* const audioObj = readPtr(self + 0x1c0u);
    if (found != 0 || active) {
        if (audioObj != nullptr) {
            vcallAt<void>(audioObj, 0x14u, 0xbcu, readGuestF32(0x102f2bf8u));
        }
    } else if (audioObj != nullptr) {
        vcallAt<void>(audioObj, 0x14u, 0xbcu, readGuestF32(0x102f2bfcu));
    }
}

u32 resolvePrimarySlotActorHandle_0330c3ac(u8* actor, u8* handleOut) {
    u8* const slotSpec = vcallAt<u8*>(actor, 0xe8u, 0x414u);
    if (slotSpec == nullptr) {
        return 0u;
    }

    u32 res = 0u;
    if (readS32(slotSpec + 0x0cu) == -1) {
        callVoid(0x031f9dc0u, handleOut, nullptr);
    } else {
        u8* const lock = callPtr(0x0378d87cu, readPtr(slotSpec + 0x08u));
        u8* target = callPtr(0x0378d8dcu, readPtr(slotSpec + 0x08u), readU32(slotSpec + 0x0cu),
                             readU8(slotSpec + 0x10u));
        if (target != nullptr) {
            if (readGuestU32(0x10485cd8u) == 0u) {
                writeGuestU32(0x10485cd8u, 1u);
                writeGuestU32(0x10485cdcu, 0x102ade9cu);
            }
            if (vcallAt<s32>(target, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
                target = nullptr;
            }
            res = callU32(0x031f9dc0u, handleOut, target);
        }
        if (lock != nullptr) {
            callVoid(0x030bb69cu, lock);
        }
    }
    return res;
}

u32 handleActorSleepWakeMessage_033ad29c(u8* actor, u8* msg) {
    if (readU8(actor + 0x54u) == 3u || (readU32(actor + 0x64u) & 1u) != 0u) {
        return 0u;
    }

    u8* const typeObj1 = vcallAt<u8*>(msg, 0x00u, 0x24u);
    if (readU32(typeObj1) == 0x03000001u) {
        writeU8(actor + 0x53eu, static_cast<u8>(readU8(actor + 0x53eu) | 1u));
        writeU32(actor + 0x364u, readU32(actor + 0x364u) | 0x20u);
        return 1u;
    }

    u8* const typeObj2 = vcallAt<u8*>(msg, 0x00u, 0x24u);
    if (readU32(typeObj2) == 0x03000002u) {
        writeU8(actor + 0x53eu, static_cast<u8>(readU8(actor + 0x53eu) & 0xfeu));
        writeU32(actor + 0x364u, readU32(actor + 0x364u) & 0xffffffdfu);
        return 1u;
    }

    return callU32(0x0379851cu, actor, msg);
}

u32 dispatchStateTreeTransition_038679d8(u8* self, u8* ctx, u8* node) {
    botw::GuestLocal<botw::be<u32>> idxLocal;
    if (callS32(0x039466a8u, self, idxLocal.ptr(), ctx, node) == 0) {
        return 1u;
    }

    if (readGuestU32(0x10489e7cu) == 0u) {
        writeGuestU32(0x10489e7cu, 1u);
        writeGuestU32(0x10496674u, 0x10328cb0u);
    }

    if (node == nullptr || vcallAt<s32>(node, 0x54u, 0x0cu, guestPtr(0x10496674u)) == 0 ||
        readU8(node + 0x88u) == 0u) {
        const u32 idx = static_cast<u32>(*idxLocal.ptr());
        const u32 count = readU32(self + 0x04u);
        if (idx == count - 1u) {
            u8* entryPtr = readPtr(self + 0x08u);
            if (idx < count) {
                entryPtr += idx * 4u;
            }
            u8* const entry = readPtr(entryPtr);
            const u32 arg = callU32(0x0394670cu, self, node);
            return vcallAt<u32>(entry, 0x00u, 0xc4u, ctx, arg);
        }
    }
    return 0u;
}

void getTargetActorPosition_0328c47c(u8* self, u8* outVec3) {
    u8* actor = readPtr(self + 0x04u);
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, 0x102a1808u);
        }
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            actor = nullptr;
        }
    }

    if (readGuestU32(0x10486328u) == 0u) {
        writeGuestU32(0x10486328u, 1u);
        writeGuestU32(0x1048632cu, 0x102a1818u);
    }
    if (actor != nullptr && vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x1048632cu)) != 0) {
        callVoid(0x0328aaccu, actor, outVec3);
        return;
    }

    writeF32(outVec3 + 0x00u, readGuestF32(0x10549dd0u));
    writeF32(outVec3 + 0x04u, readGuestF32(0x10549dd4u));
    writeF32(outVec3 + 0x08u, readGuestF32(0x10549dd8u));
}

u32 flushPendingResource_035f88b4(u8* self) {
    u8* const res = readPtr(self + 0x1cu);
    if (res == nullptr) {
        return 1u;
    }
    if (callS32(0x037e72a8u, res) == 0) {
        return 0u;
    }

    u8* handle = callPtr(0x037e61a8u, readPtr(self + 0x1cu));
    if (readGuestU32(0x10485eecu) == 0u) {
        writeGuestU32(0x10485eecu, 1u);
        writeGuestU32(0x104868ecu, 0x102f6890u);
    }
    if (handle == nullptr || vcallAt<s32>(handle, 0x00u, 0x0cu, guestPtr(0x104868ecu)) == 0) {
        handle = nullptr;
    }

    callVoid(0x035f87bcu, readGuestPtr(0x1047b04cu), readU32(handle + 0x04u),
             readU32(handle + 0x08u));

    u8* const resAfter = readPtr(self + 0x1cu);
    if (resAfter != nullptr) {
        vcallAt<void>(resAfter, 0x2cu, 0x1cu, 3u);
    }
    writeU32(self + 0x1cu, 0u);
    return 1u;
}

void soundTriggerCalc_0326b5bc(u8* self) {
    if (readU8(readPtr(self + 0x14u)) == readGuestU8(kNullCharAddr)) {
        return;
    }

    s32 timer = readS32(self + 0x24u);
    if (timer < 0) {
        if (vcallAt<s32>(self, 0x0cu, 0x2cu) == 0 && vcallAt<s32>(self, 0x0cu, 0x24u) == 0) {
            u8* const ev = readPtr(self + 0x28u);
            const u32 evId = readU32(self + 0x2cu);
            if (ev == nullptr || readU32(ev + 0x0cu) != evId) {
                callVoid(0x030ea2ccu, self);
            } else if (readU8(self + 0x30u) == 0u) {
                if (readU32(ev + 0x0cu) == evId && callS32(0x03b958dcu, ev) != 0) {
                    timer = readS32(self + 0x24u);
                    writeU8(self + 0x30u, 1u);
                    writeS32(self + 0x24u, timer - 1);
                    return;
                }
            } else if (readU32(ev + 0x0cu) != evId || callS32(0x03b958dcu, ev) == 0) {
                callVoid(0x030ea2ccu, self);
            }
        }
        timer = readS32(self + 0x24u);
    } else if (timer <= 0) {
        if (callS32(0x0326b068u, self) == 0) {
            callVoid(0x030ea2e0u, self);
        }
        timer = readS32(self + 0x24u);
    }

    writeS32(self + 0x24u, timer - 1);
}

u32 getActorParamTableFieldA_0328b8c8(u8* self) {
    return readActorParamTableField(self, 0x0310d7bcu, 0x18u, 0x3cu, false);
}

u32 getActorParamTableFieldB_0328bbc0(u8* self) {
    return readActorParamTableField(self, 0x0310d91cu, 0x1au, 0x44u, false);
}

u32 getActorParamTableFieldC_0328be24(u8* self) {
    return readActorParamTableField(self, 0x0310d944u, 0x1bu, 0x7cu, false);
}

u32 getActorParamTableFlag_0328c05c(u8* self) {
    return readActorParamTableField(self, 0x0310d8f4u, 0x19u, 0x60u, true);
}

u32 getActorParamTableFieldD_0328c5a4(u8* self) {
    return readActorParamTableField(self, 0x0310d8a4u, 0x19u, 0x40u, false);
}

u32 evaluateTargetActorReaction_03365708(u8* self, u8* targetActor) {
    u8* const info = readPtr(readPtr(self + 0x00u) + 0x398u);
    bool emitSound = true;
    if (info != nullptr) {
        u8* const sub = readPtr(info + 0x44u);
        if (sub != nullptr && ((readU32(info + 0x90u) >> 1u) & 1u) != 0u) {
            const u32 kind = readU32(readPtr(sub + 0x38u) + 0x58u);
            if (kind == 3u || kind == 6u || (kind > 9u && kind < 14u)) {
                emitSound = false;
            }
        }
    }

    u8* const stateA = vcallAt<u8*>(targetActor, 0xe8u, 0x2bcu);
    if (stateA != nullptr) {
        u8* const stateB = vcallAt<u8*>(targetActor, 0xe8u, 0x2bcu);
        if (stateB != nullptr && readU32(stateB) == 0u) {
            if (emitSound) {
                callVoid(0x0359baa8u, targetActor, guestPtr(0x102b54c4u), 0u);
            }
            return 1u;
        }
    }

    if (emitSound) {
        callVoid(0x0359baa8u, targetActor, guestPtr(0x102b54dcu), 0u);
    }
    return 0u;
}

u8* getActorLinkComponentOrDefault_032efc90(u8* self) {
    u8* actor = readPtr(self + 0x04u);
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, 0x102ab6b0u);
        }
        if (vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) == 0) {
            actor = nullptr;
        }
    }

    if (readGuestU32(0x1048688cu) == 0u) {
        writeGuestU32(0x1048688cu, 1u);
        writeGuestU32(0x104868f0u, 0x102ab6c0u);
    }
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x104868f0u)) == 0) {
        return guestPtr(0x10549fecu);
    }

    callVoid(0x030bb668u, actor + 0x578u);
    callVoid(0x030bb69cu, actor + 0x578u);
    return actor + 0x5d4u;
}

u8* createPackedKeyEntry_0333bbd8(u8* self, u8* arg0Ptr, u32 slotIdx, u8* arg3Ptr, u8* arg4Ptr,
                                  u32 flag) {
    const u32 val0 = readU32(arg0Ptr);
    const u32 val3 = readU32(arg3Ptr);
    const u32 val4 = readU32(arg4Ptr);

    if (self == nullptr) {
        self = callPtr(kOperatorNewAddr, 0x0cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x08u, 0x102b3138u);
    if (self != nullptr) {
        writeU32(self + 0x00u, 0u);
    }

    botw::GuestLocal<botw::be<u32>> keyLocal;
    *keyLocal.ptr() = val0;
    u8* const strObj = callPtr(0x0333bb9cu, keyLocal.ptr(), slotIdx);
    vcallAt<void>(strObj, 0x04u, 0x1cu);
    writeU32(self + 0x04u, readU32(strObj));

    const u32 packed = val0 | (slotIdx << 6u) | (val3 << 10u) | (val4 << 15u);
    if (flag == 0u) {
        writeU32(self + 0x00u, packed & 0x7fffffffu);
    } else {
        writeU32(self + 0x00u, packed | 0x80000000u);
    }
    return self;
}

void destroyModelResourceNode_039794d0(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x0cu, 0x1034839cu);
    writeU32(self + 0x10u, 0x1034845cu);
    u8* const sub = readPtr(self + 0x1a4u);
    if (sub != nullptr) {
        vcallAt<void>(sub, 0x00u, 0x14u, 3u);
        writeU32(self + 0x1a4u, 0u);
    }
    if (readPtr(self + 0x814u) != nullptr) {
        callVoid(0x03ac4e2cu, readGuestPtr(0x1047eb9cu), readPtr(self + 0x814u));
    }
    if (memberNonNull(self, 0x99cu)) {
        writeU32(self + 0x9a8u, 0x10348318u);
        writeU32(self + 0x9acu, 0x10348328u);
        callVoid(0x03abdcd4u, self + 0x99cu);
        callVoid(0x030a5ab4u, self + 0x99cu, 0u);
    }
    callVoid(0x03a774c4u, self + 0x6bcu, 2u);
    callVoid(0x03a75b14u, self + 0x67cu, 2u);
    callVoid(0x0397affcu, self + 0x36cu, 2u);
    callVoid(0x03ae5730u, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(kOperatorDeleteAddr, self);
    }
}

void cleanupXLinkStateAndEmit_0362a9f8(u8* self, s32 mode) {
    u8* const child = readPtr(self + 0x00u);
    if (child != nullptr) {
        vcallAt<void>(child, 0x08u, 0xe4u, 3u);
        writeU32(self + 0x00u, 0u);
    }

    u8* const linkObj = readPtr(self + 0x04u);
    if (linkObj != nullptr &&
        (callS32(0x03485c18u, linkObj) != 0 || callS32(0x03486c10u, readPtr(self + 0x04u)) != 0)) {
        if (mode != 0) {
            callVoid(0x0348ec20u, readPtr(self + 0x04u));
        } else {
            callVoid(0x03485f68u, readPtr(self + 0x04u));
        }
    }

    u8* const ev = readPtr(self + 0x48u);
    if (ev != nullptr && readU32(ev + 0x0cu) == readU32(self + 0x4cu)) {
        u8* const owner = readPtr(ev + 0x10u);
        u8* const namePtr = readPtr(readPtr(ev + 0x14u));
        callVoid(0x03b9f470u, owner, guestPtr(0x102fd50cu), namePtr);
        u8* const evAgain = readPtr(self + 0x48u);
        callVoid(0x03ba12a8u, owner, evAgain, guestPtr(0x102fd50cu),
                 readPtr(readPtr(evAgain + 0x14u)));
        callVoid(0x03b95ad8u, readPtr(self + 0x48u), 0xffffffffu);
    }
}

void enterPauseOrWorldStop_03414828(u8 flag) {
    writeGuestU32(0x1046f560u, readGuestU32(0x1046f560u) + 1u);
    callVoid(0x037f328cu, readGuestPtr(0x1047c3c8u));
    callVoid(0x0315102cu, readGuestPtr(0x1046cd00u));

    botw::GuestLocal<std::array<u8, 8>> stackBuf;
    u8* const b = stackBuf.ptr()->data();
    writeU8(b + 0x00u, flag);
    callVoid(0x034edafcu, readGuestPtr(0x1046ff74u), b + 0x00u);

    if (((readU8(readGuestPtr(0x1046ff74u) + 0x10u) >> 1u) & 1u) != 0u) {
        vcallAt<void>(readGuestPtr(0x1046f578u), 0x00u, 0x154u);
    }
    callVoid(0x033798fcu, readGuestPtr(0x1046e0d8u), b + 0x01u);

    const s32 state = static_cast<s32>(readGuestU32(0x1046f57cu));
    if (state != 4 && readGuestU32(0x1046f550u) == 0u && callS32(0x03414668u) != 0) {
        writeU8(readGuestPtr(0x1047c244u) + 0x112u, 1u);
    }
    callVoid(0x0340849cu, readGuestPtr(0x1046f428u));
    if (state != 4) {
        callVoid(0x03191b3cu, readGuestPtr(0x1046cf88u));
        callVoid(0x031c8dfcu, readGuestPtr(0x1046d3acu));
    }
    callVoid(0x03414690u);
}

void releaseStageSubSystems_036a081c(u8* self) {
    if (((readU32(self + 0x4acu) >> 3u) & 1u) != 0u) {
        botw::GuestLocal<std::array<u8, 24>> handleBuf{};
        u8* const h = handleBuf.ptr()->data();
        if (readU32(self + 0xdcu) != 0u) {
            writeU32(h + 0x00u, readU32(self + 0xdcu));
            writeU32(h + 0x04u, readU32(self + 0xe0u));
            writeU32(h + 0x08u, readU32(self + 0xe4u));
            callVoid(0x03a4d6dcu, h + 0x00u);
        }
        if (readU32(self + 0x258u) != 0u) {
            writeU32(h + 0x0cu, readU32(self + 0x258u));
            writeU32(h + 0x10u, readU32(self + 0x25cu));
            writeU32(h + 0x14u, readU32(self + 0x260u));
            callVoid(0x03a4d6dcu, h + 0x0cu);
        }
    }

    if (readPtr(self + 0x18u) != nullptr) {
        u8* const heap = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
        vcallAt<void>(heap, 0x0cu, 0x3cu, readPtr(self + 0x18u));
        writeU32(self + 0x14u, 0u);
        writeU32(self + 0x18u, 0u);
    }
    if (readPtr(self + 0x28u) != nullptr) {
        u8* const heap = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
        vcallAt<void>(heap, 0x0cu, 0x3cu, readPtr(self + 0x28u));
        writeU32(self + 0x24u, 0u);
        writeU32(self + 0x28u, 0u);
    }
    writeU32(self + 0x4acu, 0u);
}

u32 isPlayerRideableReady_034ff8ac(u8* actorPtrSlot) {
    u8* actor = readPtr(actorPtrSlot);
    if (readGuestU32(0x10493fe0u) == 0u) {
        writeGuestU32(0x10493fe0u, 1u);
        writeGuestU32(0x10493fe4u, 0x102d14dcu);
    }

    u8* env = nullptr;
    if (actor == nullptr || vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10493fe4u)) == 0) {
        env = readPtr(readGuestPtr(0x1047c390u) + 0x1cu);
        actor = nullptr;
    } else {
        if (readU8(actor + 0x54cu) == 0u) {
            return 0u;
        }
        env = readPtr(readGuestPtr(0x1047c390u) + 0x1cu);
    }

    if ((env == nullptr ||
         (readU8(env + 0x58u) == 0u && readF32(env + 0x8cu) > readGuestF32(0x102d1508u))) &&
        actor != nullptr && readU8(actor + 0x544u) == 0u) {
        return 1u;
    }
    return 0u;
}

void setActorPauseMasked_037977dc(u8* actor, s32 enable) {
    u8* physics = nullptr;
    if (callS32(0x03797790u, actor, 0x2bu) == 0) {
        if (enable == 0) {
            if (((readU32(actor + 0x364u) >> 10u) & 1u) == 0u) {
                return;
            }
            physics = readPtr(actor + 0x3a0u);
            writeU32(actor + 0x364u, readU32(actor + 0x364u) & 0xfffffbffu);
        } else {
            physics = readPtr(actor + 0x3a0u);
            writeU32(actor + 0x364u, readU32(actor + 0x364u) | 0x400u);
        }
    } else {
        physics = readPtr(actor + 0x3a0u);
        enable = 1;
        writeU32(actor + 0x364u, readU32(actor + 0x364u) | 0x400u);
    }

    if (physics != nullptr) {
        const u32 flag = (readS32(readGuestPtr(0x1046d3acu) + 0x175d4u) < 2) ? 1u : 0u;
        callVoid(0x034c034cu, physics, enable, flag);
        callVoid(0x037966bcu, actor);
    }
    vcallAt<void>(actor, 0xe8u, 0x15cu, enable);
    if (readPtr(actor + 0x450u) != nullptr) {
        callVoid(0x03368f24u, readPtr(actor + 0x450u), enable);
    }
}

u32 checkLinkedActorJointConfig_0385a008(u8* self, u32 slot) {
    u8* const actor = callPtr(0x0378de50u, self, 0u, slot);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, 0x10327fe8u);
    }

    if (actor != nullptr && vcallAt<s32>(actor, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0 &&
        readPtr(actor + 0x330u) != nullptr) {
        const u8 flags = readU8(self + 0x7cu);
        if (((flags >> 1u) & 1u) == 0u) {
            if (readS16(self + 0x0cu) == -1 || readS16(self + 0x0eu) == -1) {
                return 0u;
            }
        }
        if (((flags >> 2u) & 1u) != 0u ||
            (readS16(self + 0x2cu) != -1 && readS16(self + 0x2eu) != -1)) {
            return 1u;
        }
    }
    return 0u;
}

s32 evaluateDualIndexDispatch_03963c34(u8* self, u8* ctxA, u8* ctxB, u8* ctxC) {
    const u32 subId = callU32(0x03718e6cu, self, ctxC);
    u8* const pair = callPtr(0x0385de60u, ctxB, subId);

    const u32 idx0 = static_cast<u32>(static_cast<s32>(readS8(pair + 0x00u)));
    u8* arr0 = readPtr(self + 0x08u);
    if (idx0 < readU32(self + 0x04u)) {
        arr0 += idx0 * 4u;
    }
    u8* const target0 = readPtr(arr0);
    const u32 val_0 = callU32(0x0394670cu, self, ctxC);
    s32 res = vcallAt<s32>(target0, 0x00u, 0xf4u, ctxA, ctxB, val_0);

    const s32 idx1Signed = static_cast<s32>(readS8(pair + 0x01u));
    if (idx1Signed != -1) {
        const u32 idx1 = static_cast<u32>(idx1Signed);
        u8* arr1 = readPtr(self + 0x08u);
        if (idx1 < readU32(self + 0x04u)) {
            arr1 += idx1 * 4u;
        }
        u8* const target1 = readPtr(arr1);
        const u32 val_1 = callU32(0x0394670cu, self, ctxC);
        const s32 res1 = vcallAt<s32>(target1, 0x00u, 0xf4u, ctxA, ctxB, val_1);
        if (res1 >= 0) {
            res = res1;
        }
    }
    return res;
}

void destroyAudioPlayerNode_0356b140(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x00u, 0x102e3644u);
    u8* const ev = readPtr(self + 0x13c4u);
    if (ev != nullptr && readU32(ev + 0x0cu) == readU32(self + 0x13c8u)) {
        callVoid(0x03b95524u, ev);
    }
    callVoid(0x0356b0d8u, self);

    u8* const sub = readPtr(self + 0x13ecu);
    if (sub != nullptr) {
        vcallAt<void>(sub, 0x0cu, 0x0cu, 3u);
        writeU32(self + 0x13ecu, 0u);
    }
    if (readPtr(self + 0x11bcu) != nullptr) {
        u8* const heap = callPtr(0x030a9eb8u, readGuestPtr(0x1046c8b0u));
        vcallAt<void>(heap, 0x0cu, 0x3cu, readPtr(self + 0x11bcu));
        writeU32(self + 0x11b8u, 0u);
        writeU32(self + 0x11bcu, 0u);
    }
    callVoid(0x0308ead0u, self + 0x11c0u);
    callVoid(0x030bb614u, self + 0x1364u, 2u);
    callVoid(0x030bb614u, self + 0x81cu, 2u);
    if ((flags & 1u) != 0u) {
        callVoid(kOperatorDeleteAddr, self);
    }
}

void updateActorSleepLink_033ad534(u8* actor) {
    if (readS8(actor + 0x5d8u) == 1) {
        callVoid(0x033ad4fcu, actor);
        return;
    }
    if ((readU8(actor + 0x53eu) & 1u) != 0u) {
        writeU32(actor + 0x364u, readU32(actor + 0x364u) | 0x20u);
        return;
    }

    u8* const linked = callPtr(0x0378de50u, actor + 0x540u, 0u, 0u);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, 0x102ba314u);
    }
    if (linked != nullptr && vcallAt<s32>(linked, 0xe8u, 0x0cu, guestPtr(0x10485cdcu)) != 0) {
        callVoid(0x0339f71cu, actor, linked);
    }
}

void syncChannelEntryState_03571ca0(u8* self) {
    if (readU8(self + 0x04u) == 0u) {
        return;
    }

    const s32 active = callS32(0x031ca674u, readGuestPtr(0x1046d3acu));
    u8* const mgr = callPtr(0x03571ad8u);
    const u32 idx = readU32(self + 0x00u);
    u8* entry = readPtr(mgr + 0x08u);
    if (idx < readU32(mgr + 0x04u)) {
        entry += idx * 0xa0u;
    }

    botw::GuestLocal<botw::be<u32>> idxLocal;
    if (active == 0) {
        if (vcallAt<s32>(entry, 0x00u, 0x14u) == 0) {
            *idxLocal.ptr() = readU32(self + 0x00u);
            u8* const mgr2 = callPtr(0x03571ad8u);
            callVoid(0x03579e04u, mgr2, idxLocal.ptr(), 0u);
        }
    } else {
        if (vcallAt<s32>(entry, 0x00u, 0x14u) != 0) {
            *idxLocal.ptr() = readU32(self + 0x00u);
            u8* const mgr2 = callPtr(0x03571ad8u);
            callVoid(0x0357a9ccu, mgr2, idxLocal.ptr());
        }
    }
}

u32 updateActorPhysicsAndModelState_0379afc8(u8* actor, s32 mode) {
    u8* const physics = readPtr(actor + 0x3a0u);
    u32 changed = 0u;
    if (physics != nullptr) {
        if (mode == 0) {
            if (callS32(0x034c0c28u, physics) == 0) {
                callVoid(0x034c0ab8u, physics);
                changed = 1u;
            }
        } else {
            if (callS32(0x034c0b60u, physics) == 0) {
                changed = 1u;
            }
        }
        if (callS32(0x034c41b8u, physics) != 0) {
            callVoid(0x034c4118u, physics);
        }
    }

    const u32 subA = callU32(0x0312a090u, actor + 0x3a4u);
    changed |= subA;

    u8* const modelComp = vcallAt<u8*>(actor, 0xe8u, 0x16cu);
    if (modelComp != nullptr) {
        callVoid(0x034666c4u, modelComp);
        const u32 ptrA = readU32(modelComp + 0x10u) & 0xfffffffcu;
        if (ptrA != 0u) {
            callVoid(0x03478e04u, guestPtr(ptrA), modelComp);
        }
        if (readPtr(modelComp + 0x0cu) != nullptr) {
            callVoid(0x03478e04u, readPtr(modelComp + 0x0cu), modelComp);
        }
    }

    const u32 subB = vcallAt<u32>(actor, 0xe8u, 0x17cu);
    return changed | subB;
}

u32 evaluateModelBoneTransform_03864428(u8* self, u8* modelComp, u8* indices) {
    const s16 idx0 = readS16(indices + 0x00u);
    if (idx0 == -1) {
        return 0u;
    }
    const s16 idx1 = readS16(indices + 0x02u);
    if (idx1 == -1) {
        return 0u;
    }

    u8* const info = callPtr(0x0385f450u, modelComp);
    if (info == nullptr) {
        return 0u;
    }
    u8* const bone = callPtr(0x03864390u, self, modelComp);
    if (bone == nullptr || (readU32(bone + 0x0cu) & 0x7000u) != 0x1000u) {
        return 0u;
    }

    const u32 idx0U = static_cast<u32>(static_cast<s32>(idx0));
    u8* entryPtr = nullptr;
    if (idx0U < readU32(info + 0x1cu)) {
        entryPtr = readPtr(readPtr(info + 0x24u) + idx0U * 4u);
    }
    u8* const obj = readPtr(entryPtr);

    botw::GuestLocal<std::array<u8, 8>> outBuf;
    vcallAt<void>(obj, 0x74u, 0x44u, outBuf.ptr()->data(), static_cast<s32>(idx1));
    return callU32(0x037105dcu, bone, outBuf.ptr()->data());
}

} // namespace ksys

BOTW_EXPORT(0x035ec8dc, &ksys::updateWindAudioFlag_035ec8dc);
BOTW_EXPORT(0x0330c3ac, &ksys::resolvePrimarySlotActorHandle_0330c3ac);
BOTW_EXPORT(0x033ad29c, &ksys::handleActorSleepWakeMessage_033ad29c);
BOTW_EXPORT(0x038679d8, &ksys::dispatchStateTreeTransition_038679d8);
BOTW_EXPORT(0x0328c47c, &ksys::getTargetActorPosition_0328c47c);
BOTW_EXPORT(0x035f88b4, &ksys::flushPendingResource_035f88b4);
BOTW_EXPORT(0x0326b5bc, &ksys::soundTriggerCalc_0326b5bc);
BOTW_EXPORT(0x0328b8c8, &ksys::getActorParamTableFieldA_0328b8c8);
BOTW_EXPORT(0x0328bbc0, &ksys::getActorParamTableFieldB_0328bbc0);
BOTW_EXPORT(0x0328be24, &ksys::getActorParamTableFieldC_0328be24);
BOTW_EXPORT(0x0328c05c, &ksys::getActorParamTableFlag_0328c05c);
BOTW_EXPORT(0x0328c5a4, &ksys::getActorParamTableFieldD_0328c5a4);
BOTW_EXPORT(0x03365708, &ksys::evaluateTargetActorReaction_03365708);
BOTW_EXPORT(0x032efc90, &ksys::getActorLinkComponentOrDefault_032efc90);
BOTW_EXPORT(0x0333bbd8, &ksys::createPackedKeyEntry_0333bbd8);
BOTW_EXPORT(0x039794d0, &ksys::destroyModelResourceNode_039794d0);
BOTW_EXPORT(0x0362a9f8, &ksys::cleanupXLinkStateAndEmit_0362a9f8);
BOTW_EXPORT(0x03414828, &ksys::enterPauseOrWorldStop_03414828);
BOTW_EXPORT(0x036a081c, &ksys::releaseStageSubSystems_036a081c);
BOTW_EXPORT(0x034ff8ac, &ksys::isPlayerRideableReady_034ff8ac);
BOTW_EXPORT(0x037977dc, &ksys::setActorPauseMasked_037977dc);
BOTW_EXPORT(0x0385a008, &ksys::checkLinkedActorJointConfig_0385a008);
BOTW_EXPORT(0x03963c34, &ksys::evaluateDualIndexDispatch_03963c34);
BOTW_EXPORT(0x0356b140, &ksys::destroyAudioPlayerNode_0356b140);
BOTW_EXPORT(0x033ad534, &ksys::updateActorSleepLink_033ad534);
BOTW_EXPORT(0x03571ca0, &ksys::syncChannelEntryState_03571ca0);
BOTW_EXPORT(0x0379afc8, &ksys::updateActorPhysicsAndModelState_0379afc8);
BOTW_EXPORT(0x03864428, &ksys::evaluateModelBoneTransform_03864428);
