#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;
[[maybe_unused]] constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
[[maybe_unused]] constexpr u32 kNullCharAddr = 0x10263a00u;

[[maybe_unused]] constexpr u32 kGx2DrawIndexedEx2Addr = 0x040045f0u;
[[maybe_unused]] constexpr u32 kCafeOsUnknown4b20Addr = 0x04004b20u;
[[maybe_unused]] constexpr u32 kOsGetCoreIdAddr = 0x04005070u;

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

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline s8 readS8(const u8* p) { return static_cast<s8>(*p); }

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeS32(u8* p, s32 v) { *reinterpret_cast<botw::be<s32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeS16(u8* p, s16 v) { *reinterpret_cast<botw::be<s16>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writePtr(u8* p, u8* v) { *reinterpret_cast<botw::gptr<u8>*>(p) = v; }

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

[[maybe_unused]] inline void initSafeString(u8* buf, u32 cstrAddr) {
    writeU32(buf + 0x00u, cstrAddr);
    writeU32(buf + 0x04u, kSafeStringVtblAddr);
}

[[maybe_unused]] inline void initEmptyPair(u8* pair) {
    if (pair != nullptr || (pair = callPtr(0x0308e578u, 8u)) != nullptr) {
        writeU32(pair + 0x04u, 0u);
        writeU32(pair + 0x00u, 0u);
    }
}

[[maybe_unused]] inline void initEmptyListHead(u8* head) {
    writeU32(head + 0x00u, 0u);
    writeU32(head + 0x04u, 0u);
    writeU32(head + 0x08u, 0u);
}

template <u32 ResolveChannelFn, u32 LookupObjFn, u32 ValueOffset>
[[maybe_unused]] inline f32 evalMappedChannelStep(u8* table, u32 contextArg, const u8* channelBytes,
                                                  s32 useDirect) {
    const u32 idxA = callU32(ResolveChannelFn, table, contextArg, readU8(channelBytes + 0x00u));
    u8* const objA = callPtr(LookupObjFn, table, idxA);
    const u32 idxB = callU32(ResolveChannelFn, table, contextArg, readU8(channelBytes + 0x01u));
    u8* const objB = callPtr(LookupObjFn, table, idxB);

    const f32 baseVal = readGuestF32(0x102ea39cu);
    const f32 denom = readGuestF32(0x102ea7b8u);
    const s32 step = static_cast<s32>(readU8(channelBytes + 0x02u)) - 1;
    const f32 frac = static_cast<f32>(static_cast<f64>(step)) / denom;

    if (useDirect != 0) {
        const f32 v0 = (objA != nullptr) ? readF32(objA + ValueOffset) : baseVal;
        const f32 v1 = (objB != nullptr) ? readF32(objB + ValueOffset) : baseVal;
        return (v1 - v0) * frac + v0;
    }

    const f32 activeVal = readGuestF32(0x102ea314u);
    const f32 v0 = (objA != nullptr && baseVal < readF32(objA + ValueOffset)) ? activeVal : baseVal;
    const f32 v1 = (objB != nullptr && baseVal < readF32(objB + ValueOffset)) ? activeVal : baseVal;
    return (v1 - v0) * frac + v0;
}

[[maybe_unused]] inline f32 sanitizeFiniteF32(f32 value) {
    return std::isfinite(value) ? value : readGuestF32(0x10322d44u);
}

[[maybe_unused]] inline void destroyRefHandle(u8* self, u32 objOff, u32 holderOff, u32 flagOff,
                                              u32 vtblAddr) {
    writeU32(self + objOff - 0x10u, vtblAddr);
    if (readU8(self + flagOff) != 0u) {
        u8* const target = readPtr(self + objOff);
        if (target != nullptr) {
            writeU32(self + objOff, 0u);
            callVoid(0x0308e808u, self + holderOff);
            writeS32(target + 0x08u, readS32(target + 0x08u) - 1);
        }
        writeU8(self + flagOff, 0u);
    }
    callVoid(0x030a5ab4u, self + objOff - 0x1cu, 0u);
}

[[maybe_unused]] inline void resetSoundSlotHandle(u8* self, u32 handleOff, u32 nameAddr,
                                                  u32 callbackAddr, u32 argVal, u32 statusOff) {
    u8* const handle = callPtr(0x0354ed84u, self + 0x0cu, guestPtr(nameAddr));
    writePtr(self + handleOff, handle);
    if (handle != nullptr && callS32(0x03510f04u, handle, self + 0x0cu) != 0) {
        u8* const curHandle = readPtr(self + handleOff);
        u8* slot = readPtr(curHandle + 0x04u);
        if (slot != nullptr) {
            u32 expectedId = readU32(curHandle + 0x08u);
            if (readU32(slot + 0x0cu) == expectedId) {
                writeU32(slot, readU32(slot) & ~2u);
                slot = readPtr(curHandle + 0x04u);
                if (slot == nullptr) {
                    return;
                }
                expectedId = readU32(curHandle + 0x08u);
            }
            if (readU32(slot + 0x0cu) == expectedId) {
                u8* const baseObj = callPtr(0x03b8f1e0u, slot);
                if (baseObj != nullptr && toGuestAddr(baseObj + 0x34u) != 0u) {
                    u8* const stream = callPtr(0x03baa29cu, baseObj + 0x34u);
                    if (stream != nullptr) {
                        u8* const target = callPtr(0x03baa29cu, baseObj + 0x34u);
                        callVoid(0x03baa4b0u, target, callbackAddr, argVal, self);
                        writeU32(self + statusOff, 0xffffffffu);
                    }
                }
            }
        }
    }
}

[[maybe_unused]] inline u32 bitMaskFromShift(u32 shiftVal) {
    const u32 shift = shiftVal & 0x3fu;
    return (shift < 32u) ? (1u << shift) : 0u;
}

[[maybe_unused]] inline void applyXlinkParamVec(u8* param2, u32 targetFn) {
    u8* const mgr = callPtr(0x03519d98u);
    if (mgr == nullptr) {
        return;
    }
    u8* const holder = callPtr(0x0359c1d0u, readPtr(param2 + 0x00u));
    if (holder == nullptr) {
        return;
    }
    u8* const data = readPtr(holder + 0x04u);
    if (data == nullptr) {
        return;
    }
    botw::GuestLocal<std::array<u8, 0x0c>> vecBuf{};
    writeU32(vecBuf.ptr()->data() + 0x00u, readU32(data + 0x204u));
    writeU32(vecBuf.ptr()->data() + 0x04u, readU32(data + 0x214u));
    writeU32(vecBuf.ptr()->data() + 0x08u, readU32(data + 0x224u));
    callVoid(targetFn, mgr, readU32(data + 0x50u), vecBuf.ptr()->data());
}

} // namespace

namespace ksys {

f32 evalMappedChannelStepA035c6a94(u8* table, u32 contextArg, const u8* channelBytes,
                                   s32 useDirect) {
    return evalMappedChannelStep<0x035c66ccu, 0x035c69f8u, 0x124u>(table, contextArg, channelBytes,
                                                                   useDirect);
}

f32 evalMappedChannelStepB035c6c08(u8* table, u32 contextArg, const u8* channelBytes,
                                   s32 useDirect) {
    return evalMappedChannelStep<0x035c67e0u, 0x035c6a2cu, 0x16cu>(table, contextArg, channelBytes,
                                                                   useDirect);
}

f32 evalMappedChannelStepC035c6d7c(u8* table, u32 contextArg, const u8* channelBytes,
                                   s32 useDirect) {
    return evalMappedChannelStep<0x035c68f4u, 0x035c6a60u, 0x130u>(table, contextArg, channelBytes,
                                                                   useDirect);
}

void updateComponentStateFlags037e6980(u8* self) {
    u8* const node = readPtr(self + 0x08u);
    if (node != nullptr && callS32(0x037f588cu, node) != 0) {
        const u32 flags = readU32(node + 0x08u);
        u32 stateCode = 3u;
        if (((flags >> 8u) & 1u) != 0u) {
            stateCode = 1u;
        } else if (((flags >> 9u) & 1u) != 0u) {
            stateCode = 2u;
        } else if (((flags >> 10u) & 1u) != 0u) {
            stateCode = 9u;
        } else if (((flags >> 11u) & 1u) != 0u) {
            stateCode = 10u;
        } else if (((flags >> 12u) & 1u) != 0u) {
            stateCode = 11u;
        } else if (((flags >> 13u) & 1u) != 0u) {
            stateCode = 12u;
        } else if (((flags >> 14u) & 1u) != 0u) {
            stateCode = 13u;
        }
        botw::GuestLocal<std::array<u8, 4>> codeBuf{};
        writeU32(codeBuf.ptr()->data(), stateCode);
        callVoid(0x037e5f5cu, self, codeBuf.ptr()->data());
    }
    callVoid(0x037e6568u, self);
    callVoid(0x037e5f68u, self);
}

u32 createAndLoadNamedResource0357f7d8(u8* self) {
    u8* const firstPtr = readPtr(self + 0x00u);
    if (firstPtr == nullptr) {
        return 0u;
    }
    const u32 nameAddr = callU32(0x03ba004cu, firstPtr);
    if (nameAddr == 0u) {
        return 0u;
    }
    if (readU32(self + 0x08u) != 0u) {
        return 0u;
    }

    u8* const resMgr = readPtr(readGuestPtr(0x1047c390u) + 0x30u);
    u8* const handle = callPtr(0x0308e5a0u, 0x10u, readPtr(resMgr + 0x0cu), 4u);
    if (handle == nullptr) {
        writePtr(self + 0x04u, nullptr);
    } else {
        writeU32(handle + 0x00u, 0x102e6accu);
        writeU32(handle + 0x04u, 0u);
        writeU32(handle + 0x08u, 0u);
        writeU8(handle + 0x0cu, 0u);
        writePtr(self + 0x04u, handle);
    }

    botw::GuestLocal<std::array<u8, 8>> nameSafe{};
    initSafeString(nameSafe.ptr()->data(), nameAddr);
    if (callS32(0x03593ce8u, resMgr, nameSafe.ptr()->data(), handle, readPtr(resMgr + 0x0cu), 0u,
                0u, 0u) == 0) {
        callVoid(0x035940e0u, resMgr, readPtr(self + 0x04u));
        writePtr(self + 0x04u, nullptr);
        return 0u;
    }

    writeU32(self + 0x08u, 1u);
    return 1u;
}

u32 tryActivateActorSpecial0379e288(u8* actor) {
    if (callS32(0x03797790u, actor, 0x31u) != 0) {
        return 0u;
    }
    callVoid(0x0379c1b4u, actor, 0x31u, 1u);

    u8* const sysMgr = readGuestPtr(0x1047c318u);
    if (sysMgr == nullptr) {
        return 0u;
    }
    u8* const subMgr = readPtr(sysMgr + 0x130u);
    if (subMgr == nullptr || callS32(0x03155b3cu, subMgr, actor) == 0) {
        return 0u;
    }
    u8* const comp = readPtr(actor + 0x404u);
    if (comp == nullptr) {
        return 0u;
    }

    callVoid(0x0379c1b4u, actor, 0x1au, 1u);
    callVoid(0x030ee678u, comp);
    callVoid(0x030f02d0u, comp, 1u);

    u8* const notifyMgr = readGuestPtr(0x1046ff38u);
    if (notifyMgr != nullptr) {
        callVoid(0x034e3344u, notifyMgr, actor);
    }

    callVoid(0x03153660u, subMgr, actor, 1u);
    if (callS32(0x03394870u, actor, 0x0fee9a49u) != 0) {
        u8* const extraObj = readPtr(actor + 0xf8u);
        if (extraObj == nullptr) {
            return 0u;
        }
        callVoid(0x03485e4cu, extraObj);
    }

    if (callS32(0x03155f3cu, subMgr, actor) != 0) {
        callVoid(0x0378a24cu, actor, 1u);
    }
    return 1u;
}

u8* allocPooledStreamEntry0355f8d8(u8* pool) {
    if (readU32(pool + 0x20u) == 0u) {
        return nullptr;
    }

    u8* const mutex = pool + 0x38u;
    callVoid(0x030bb668u, mutex);
    if (readS32(pool + 0x18u) < readS32(pool + 0x24u)) {
        u8* const entry = readPtr(pool + 0x1cu);
        if (entry == nullptr) {
            callVoid(0x0308e7e8u, pool + 0x10u, 0x20u);
            writeS32(pool + 0x18u, readS32(pool + 0x18u) + 1);
        } else {
            writePtr(pool + 0x1cu, readPtr(entry));
            initEmptyListHead(entry);
            writePtr(entry + 0x08u, entry);
            writeU32(entry + 0x0cu, 0u);
            writeU32(entry + 0x10u, 0x103cf094u);

            writeU32(entry + 0x20u, 0u);
            writeU32(entry + 0x24u, 0u);
            writeU32(entry + 0x10u, 0x102e2b90u);
            callVoid(0x0308e7e8u, pool + 0x10u, entry + 0x20u);
            writeS32(pool + 0x18u, readS32(pool + 0x18u) + 1);
        }
        if (entry != nullptr) {
            callVoid(0x03bd73a0u, readPtr(pool + 0x2cu), entry);
            callVoid(0x030bb69cu, mutex);
            return entry;
        }
    }
    callVoid(0x030bb69cu, mutex);
    return nullptr;
}

bool isHourWithinWindow03639898(const u8* self, s32 durationHours) {
    u8* const timeObj = readGuestPtr(0x1047be88u);
    u8* const clockArg =
        (readU32(timeObj + 0x45cu) != 0u) ? readPtr(readPtr(timeObj + 0x464u)) : nullptr;
    const s32 curHour = callS32(0x0365e214u, clockArg);
    const s32 startHour = readS32(self + 0x40u) % 24;
    const s32 endHour = (readS32(self + 0x44u) + durationHours) % 24;

    if (startHour <= endHour) {
        if (endHour <= startHour) {
            return curHour == startHour;
        }
        return startHour <= curHour && curHour < endHour;
    }

    if (curHour < startHour) {
        if (curHour < 0) {
            return false;
        }
    } else if (curHour < 24) {
        return true;
    }
    return curHour < endHour;
}

void createSingletonTracker03823b80(u8* heap) {
    if (readGuestU32(0x1047c448u) != 0u) {
        return;
    }

    u8* const obj = callPtr(0x0308e5b4u, 0x88u, heap, 4u);
    if (obj == nullptr) {
        writeGuestU32(0x1047c448u, 0u);
        writeGuestU32(0x1047c44cu, 0u);
        return;
    }

    callVoid(0x030a59d4u, obj, heap, 3u);
    writeU32(obj + 0x0cu, 0x103232f8u);
    writeGuestU32(0x1047c44cu, toGuestAddr(obj));

    u8* const listNode = obj + 0x10u;
    writePtr(listNode + 0x04u, listNode);
    writeU32(listNode + 0x08u, 0u);
    writePtr(listNode + 0x00u, listNode);
    writeU32(listNode + 0x0cu, 0xffffffffu);

    writeU32(obj + 0x20u, 0u);
    writeU32(obj + 0x24u, 0u);
    callVoid(0x030bb49cu, obj + 0x28u);
    writeU32(obj + 0x64u, 0u);

    u8* const tailPair = obj + 0x68u;
    writeU32(tailPair + 0x04u, 0u);
    writeU32(tailPair + 0x08u, 0u);
    writeU32(tailPair + 0x00u, 0u);
    writeU32(tailPair + 0x0cu, 0u);

    writeU32(obj + 0x80u, 0u);
    writeU8(obj + 0x84u, 0u);
    writeU32(obj + 0x7cu, 0u);
    writeU32(obj + 0x78u, 0u);
    writeGuestU32(0x1047c448u, toGuestAddr(obj));
}

void destroySceneSubsystem035a1750(u8* self, u32 deleteFlag) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0xa70u, 0x102e9300u);
    if (readPtr(self + 0x3f4u) != nullptr) {
        callVoid(0x034d6450u, readPtr(self + 0x3f4u));
    }
    if (readPtr(self + 0x3f8u) != nullptr) {
        callVoid(0x034d6450u, readPtr(self + 0x3f8u));
    }

    u8* const subBlock = self + 0x5c4u;
    if (toGuestAddr(subBlock) != 0u) {
        callVoid(0x03a842bcu, self + 0x778u, 2u);
        callVoid(0x03a757e4u, self + 0x758u, 2u);
        callVoid(0x03a84994u, self + 0x5fcu, 2u);
        if (toGuestAddr(self) + 0x5e0u != 0u) {
            callVoid(0x03a4da8cu, self + 0x5e0u, 0u);
        }
        if (toGuestAddr(subBlock) != 0u) {
            callVoid(0x03a4da8cu, subBlock, 0u);
        }
    }

    if (toGuestAddr(self) + 0x204u != 0u) {
        writeU32(self + 0x210u, 0x102e909cu);
        writeU32(self + 0x214u, 0x102e90acu);
        callVoid(0x03abdcd4u, self + 0x204u);
        callVoid(0x030a5ab4u, self + 0x204u, 0u);
    }

    if (toGuestAddr(self) + 0x1cu != 0u) {
        writeU32(self + 0x28u, 0x102e909cu);
        writeU32(self + 0x2cu, 0x102e90acu);
        callVoid(0x03abdcd4u, self + 0x1cu);
        callVoid(0x030a5ab4u, self + 0x1cu, 0u);
    }

    if ((deleteFlag & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

u32 tryPrepareAudioTargets034f12a4(u8* self) {
    botw::GuestLocal<std::array<u8, 8>> keyPair{};
    writeU32(keyPair.ptr()->data() + 0x00u, readGuestU32(0x10555660u));
    writeU32(keyPair.ptr()->data() + 0x04u, readGuestU32(0x10555664u));
    if (callS32(0x03626f88u, self + 0x0cu, keyPair.ptr()->data()) == 0) {
        return 0u;
    }

    s32 okA = 1;
    if (readU32(self + 0x4cu) != 0u && (readU32(self + 0x54u) & 1u) == 0u) {
        okA = callS32(0x038e4318u, self + 0x4cu);
    }
    s32 okB = 1;
    if (readU32(self + 0x5cu) != 0u) {
        okB = callS32(0x038e4318u, self + 0x5cu);
    }
    if (okA != 0 && okB != 0) {
        return 1u;
    }

    if ((readU32(self + 0x54u) & 1u) != 0u && ((readU8(self + 0x08u) >> 6u) & 1u) != 1u) {
        callVoid(0x038e439cu, self + 0x4cu);
    }
    if ((readU32(self + 0x64u) & 1u) != 0u) {
        callVoid(0x038e439cu, self + 0x5cu);
    }
    callVoid(0x03626ff0u, self + 0x0cu);
    return 0u;
}

u8* constructSoundParamBlock0399b9ec(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x200u)) == nullptr) {
        return nullptr;
    }

    writeU8(self + 0x00u, 0u);
    writeU8(self + 0x01u, 0u);
    writeU32(self + 0x1fcu, 0x1034b47cu);
    writeU8(self + 0x02u, 0u);
    writeU8(self + 0x03u, 0u);
    writeU8(self + 0x04u, 0xffu);
    initEmptyPair(self + 0x08u);

    writeU32(self + 0x1a8u, 0u);
    writeU32(self + 0x1acu, 0u);
    writeU32(self + 0x1b4u, 0u);
    writeU32(self + 0x1d4u, readGuestU32(0x1054a51cu));
    writeU32(self + 0x1d8u, readGuestU32(0x1054a520u));
    writeU32(self + 0x1dcu, readGuestU32(0x1054a524u));
    writeU32(self + 0x1e0u, readGuestU32(0x1054a528u));

    const u32 defaultScalar = readGuestU32(0x1034b474u);
    writeU32(self + 0x1e4u, defaultScalar);
    writeU32(self + 0x1e8u, defaultScalar);

    writeU32(self + 0x1ecu, 0x1034b3b0u);
    writeU32(self + 0x1f0u, 1u);

    callVoid(0x0399b8d8u, self);
    return self;
}

void resetPrimaryStreamHandle0351e768(u8* self) {
    u8* const handle = callPtr(0x0354ed84u, self + 0x0cu, guestPtr(0x10555d70u));
    writePtr(self + 0x160u, handle);
    if (handle != nullptr && callS32(0x03510f04u, handle, self + 0x0cu) != 0) {
        u8* const curHandle = readPtr(self + 0x160u);
        u8* slot = readPtr(curHandle + 0x04u);
        if (slot != nullptr) {
            u32 expectedId = readU32(curHandle + 0x08u);
            if (readU32(slot + 0x0cu) == expectedId) {
                writeU32(slot, readU32(slot) & ~2u);
                slot = readPtr(curHandle + 0x04u);
                if (slot == nullptr) {
                    goto done;
                }
                expectedId = readU32(curHandle + 0x08u);
            }
            if (readU32(slot + 0x0cu) == expectedId) {
                u8* const baseObj = callPtr(0x03b8f1e0u, slot);
                if (baseObj != nullptr && toGuestAddr(baseObj + 0x34u) != 0u) {
                    u8* const stream = baseObj + 0x34u;
                    if (callS32(0x03ba9c30u, stream) != 0) {
                        u8* const target = callPtr(0x03baa330u, stream);
                        callVoid(0x03bad778u, target, 0x0351e74cu, self);
                        botw::GuestLocal<std::array<u8, 4>> argBuf{};
                        writeU32(argBuf.ptr()->data(), 2u);
                        callVoid(0x03bad560u, target, argBuf.ptr()->data());
                    }
                }
            }
        }
    }
done:
    writeU32(self + 0x180u, 0xffffffffu);
    writeU8(self + 0x184u, readU8(self + 0x184u) | 7u);
    callVoid(0x0351e594u, self);
}

u32 canDispatchActorAction0379e018(u8* actor, u32 actionId) {
    if (((readU32(actor + 0x364u) >> 9u) & 1u) != 0u) {
        if (readS8(readGuestPtr(0x1047c244u) + 0x113u) == 1) {
            return 0u;
        }
        if (callS32(0x0339242cu) != 0) {
            return 0u;
        }
        return 1u;
    }

    if (actionId == readGuestU32(0x1047c2acu)) {
        callVoid(0x0378a9a8u, actor, actionId);
    }

    if (callS32(0x03797790u, actor, 0x3fu) != 0 && callS32(0x03797790u, actor, 0x1cu) == 0 &&
        (actionId != readGuestU32(0x1047c2a4u) || callS32(0x03797790u, actor, 0x1du) != 0)) {
        const u32 bit = bitMaskFromShift(actionId);
        if ((static_cast<u32>(readU8(actor + 0x42du)) & bit & 0xffu) != 0u) {
            return 1u;
        }
    }
    return callU32(0x0378a9a8u, actor, actionId);
}

u8* getResolvedSoundName034f42c0(const u8* self, u8* outSafeStr) {
    if (readU8(self + 0x04u) == 0u) {
        u8* const inner = readPtr(self + 0x08u);
        if (inner == nullptr) {
            if (outSafeStr != nullptr || (outSafeStr = callPtr(0x0308e578u, 8u)) != nullptr) {
                initSafeString(outSafeStr, readGuestU32(0x10549fecu));
                return outSafeStr;
            }
        } else {
            const s32 rel = readS32(inner + 0xa8u);
            const u32 cstrAddr =
                (rel != 0) ? (toGuestAddr(inner + 0xa8u) + static_cast<u32>(rel)) : 0u;
            if (outSafeStr != nullptr || (outSafeStr = callPtr(0x0308e578u, 8u)) != nullptr) {
                initSafeString(outSafeStr, cstrAddr);
            }
        }
    } else if (outSafeStr != nullptr || (outSafeStr = callPtr(0x0308e578u, 8u)) != nullptr) {
        initSafeString(outSafeStr, readU32(self + 0x20u));
        return outSafeStr;
    }
    return outSafeStr;
}

void updateActorModelTransform037a7af8(u8* actor) {
    u8* const model = readPtr(actor + 0x398u);
    if (model == nullptr || callS32(0x03797790u, actor, 0x0cu) == 0) {
        return;
    }

    u8* handle = readPtr(actor + 0x4c4u);
    u32 expectedId = readU32(actor + 0x4c8u);
    if (readU8(model + 0x57u) == 0u) {
        if (handle != nullptr && readU32(handle + 0x0cu) == expectedId) {
            goto apply_mtx;
        }
        callVoid(0x0383e88cu, model, guestPtr(0x1031a9f8u), 2u, actor + 0x4c4u);
        handle = readPtr(actor + 0x4c4u);
        if (handle != nullptr && readU32(handle + 0x0cu) == readU32(actor + 0x4c8u)) {
            expectedId = readU32(actor + 0x4c8u);
            goto apply_mtx;
        }
        callVoid(0x0383e88cu, readPtr(actor + 0x398u), guestPtr(0x1031a9f0u), 2u, actor + 0x4c4u);
    }

    handle = readPtr(actor + 0x4c4u);
    if (handle == nullptr) {
        return;
    }
    expectedId = readU32(actor + 0x4c8u);

apply_mtx:
    if (readU32(handle + 0x0cu) == expectedId) {
        botw::GuestLocal<std::array<u8, 0x30>> rotMtx{};
        botw::GuestLocal<std::array<u8, 0x30>> worldMtx{};
        callVoid(0x03c700fcu, rotMtx.ptr()->data(), readF32(actor + 0x274u),
                 readF32(actor + 0x278u), readF32(actor + 0x27cu));
        callVoid(0x03c6fe90u, actor + 0x1f8u, rotMtx.ptr()->data(), worldMtx.ptr()->data());
        callVoid(0x0383f49cu, actor + 0x4c4u, worldMtx.ptr()->data());
    }
}

u8* createAnimParameterPair0392f104(u16 tagId, const u8* spec) {
    u8* const obj = callPtr(0x0308e5a0u, 0x60u, readPtr(spec + 0x04u), 4u);
    if (obj == nullptr) {
        return nullptr;
    }

    const u16 paramVal = static_cast<u16>(readU32(spec + 0x0cu));
    writeU16(obj + 0x02u, paramVal);
    writeU16(obj + 0x00u, tagId);
    writeU32(obj + 0x54u, 0x1033ac54u);
    callVoid(0x03ad417cu, obj + 0x04u);

    u8* const innerObj = obj + 0x28u;
    writeU32(obj + 0x24u, 0x1033ac0cu);
    if (toGuestAddr(innerObj) != 0u) {
        callVoid(0x03ad417cu, innerObj);
        writeU32(innerObj + 0x20u, 0x1033ac0cu);
        initEmptyPair(innerObj + 0x24u);
    }

    writeU32(obj + 0x54u, 0x1033ade0u);
    initEmptyPair(obj + 0x58u);
    return obj;
}

void resetSecondaryStreamHandle03536064(u8* self) {
    u8* const handle = callPtr(0x0354ed84u, self + 0x0cu, guestPtr(0x10555ff8u));
    writePtr(self + 0x1acu, handle);
    if (handle == nullptr || callS32(0x03510f04u, handle, self + 0x0cu) == 0) {
        return;
    }

    u8* const curHandle = readPtr(self + 0x1acu);
    u8* slot = readPtr(curHandle + 0x04u);
    if (slot == nullptr) {
        return;
    }

    u32 expectedId = readU32(curHandle + 0x08u);
    if (readU32(slot + 0x0cu) == expectedId) {
        writeU32(slot, readU32(slot) & ~2u);
        slot = readPtr(curHandle + 0x04u);
        if (slot == nullptr) {
            return;
        }
        expectedId = readU32(curHandle + 0x08u);
    }

    if (readU32(slot + 0x0cu) == expectedId) {
        u8* const baseObj = callPtr(0x03b8f1e0u, slot);
        if (baseObj != nullptr && toGuestAddr(baseObj + 0x34u) != 0u) {
            u8* const stream = baseObj + 0x34u;
            if (callS32(0x03baa29cu, stream) != 0) {
                const u32 userArg = readU32(readPtr(self + 0x134u) + 0x25cu);
                u8* const target = callPtr(0x03baa29cu, stream);
                callVoid(0x03baa4b0u, target, 0x03536054u, userArg, self);
                writeU32(self + 0x18cu, 0xffffffffu);
            }
        }
    }
}

u32 isBoundsDegenerateOrZero03192288(const u8* self) {
    if (callS32(0x037d1604u, self + 0x34u) != 0 || callS32(0x037d1604u, self + 0x40u) != 0 ||
        callS32(0x037d1604u, self + 0x4cu) != 0) {
        return 1u;
    }

    const f32 zeroVal = readGuestF32(0x1028c09cu);
    if (readF32(self + 0x4cu) == zeroVal && readF32(self + 0x50u) == zeroVal &&
        readF32(self + 0x54u) == zeroVal) {
        return 1u;
    }

    if (readF32(self + 0x34u) == readF32(self + 0x40u) &&
        readF32(self + 0x38u) == readF32(self + 0x44u) &&
        readF32(self + 0x3cu) == readF32(self + 0x48u)) {
        return 1u;
    }
    return 0u;
}

void createProductReporter034de050(u8* owner, u8* heap) {
    u8* const reporter = callPtr(0x0308e5a0u, 0xf8u, heap, 4u);
    if (reporter == nullptr) {
        writePtr(owner + 0x14u, nullptr);
        return;
    }

    writeU32(reporter + 0xf4u, 0x102ce0a4u);
    writeU32(reporter + 0x00u, 0u);

    callVoid(0x0420cbd8u, reporter + 0x04u, 4u, 0x10u, 0x034de380u);

    const u32 defaultFloat = readGuestU32(0x102ce0f4u);
    writeU32(reporter + 0x48u, defaultFloat);
    writeU32(reporter + 0x4cu, defaultFloat);
    writeU32(reporter + 0x44u, defaultFloat);

    writeU32(reporter + 0x50u, readGuestU32(0x10549dd0u));
    writeU32(reporter + 0x54u, readGuestU32(0x10549dd4u));
    writeU32(reporter + 0x58u, readGuestU32(0x10549dd8u));

    writeU8(reporter + 0x60u, 0u);
    writeU32(reporter + 0x68u, 0u);
    writeU8(reporter + 0x61u, 0u);
    writeU32(reporter + 0x64u, 0u);

    callVoid(0x04211384u, reporter + 0x70u, 0x48u);

    u8* const node = reporter + 0xb8u;
    if (toGuestAddr(node) != 0u) {
        callVoid(0x030a594cu, node);
        writeU32(node + 0x0cu, 0x102ce0b4u);
        u8* const nodeLink = node + 0x10u;
        if (toGuestAddr(nodeLink) != 0u) {
            writeU32(nodeLink + 0x04u, 0u);
            writePtr(nodeLink + 0x08u, node);
            writeU32(nodeLink + 0x00u, 0u);
            writeU32(nodeLink + 0x0cu, 0u);
        }
        writeU32(node + 0x20u, 0u);
        writeU8(node + 0x38u, 0u);

        u8* const delegate = node + 0x24u;
        if (toGuestAddr(delegate) != 0u) {
            writePtr(delegate + 0x04u, reporter);
            writeU32(delegate + 0x00u, 0x102ce0c4u);
            writeU32(delegate + 0x08u, 0xffffu);
            writeU32(delegate + 0x0cu, 0x034de548u);
            writeU32(delegate + 0x00u, 0x102ce0dcu);
        }
        writePtr(node + 0x20u, delegate);
    }

    callVoid(0x034dc08cu, reporter, heap);
    writePtr(owner + 0x14u, reporter);
    if (reporter != nullptr) {
        writeU8(reporter + 0x61u, 1u);
    }
}

void initXlinkAssetBinding0382af8c(u8* self, u8* heap) {
    if (readU32(self + 0x40u) != 0u) {
        callVoid(0x03881f9cu, readGuestPtr(0x1047c210u) + 0x13a78u, heap);
    }

    u8* const asset = readPtr(self + 0x44u);
    if (asset == nullptr) {
        return;
    }

    if (readS32(self + 0x94u) != 3) {
        u8* const handle = callPtr(0x0308e5a0u, 0x10u, heap, 4u);
        if (handle == nullptr) {
            writePtr(self + 0x6cu, nullptr);
        } else {
            writeU32(handle + 0x00u, 0x102e6accu);
            writeU32(handle + 0x04u, 0u);
            writeU32(handle + 0x08u, 0u);
            writeU8(handle + 0x0cu, 0u);
            writePtr(self + 0x6cu, handle);
        }

        const u32 nameAddr = callU32(0x03ba004cu, readPtr(self + 0x44u));
        botw::GuestLocal<std::array<u8, 8>> nameSafe{};
        initSafeString(nameSafe.ptr()->data(), nameAddr);
        u8* const resMgr = readPtr(readGuestPtr(0x1047c390u) + 0x30u);
        callVoid(0x035936e0u, resMgr, nameSafe.ptr()->data(), readPtr(self + 0x6cu), heap, 0u);
        callVoid(0x03b913a4u, readPtr(self + 0x44u), readPtr(self + 0x6cu));

        u8* const owner = readPtr(self + 0x04u);
        if (owner != nullptr) {
            u8* const subData = readPtr(owner + 0x528u);
            if (subData != nullptr) {
                u8* const allocBlock = callPtr(0x0308e5a0u, 0x118u, heap, 4u);
                u8* const constructed =
                    (allocBlock != nullptr) ? callPtr(0x038ff9e0u, allocBlock) : nullptr;
                writePtr(self + 0x74u, constructed);
                callVoid(0x038ffcb4u, constructed, heap, subData);
            }
        }
    }

    callVoid(0x03b9f1c8u, readPtr(self + 0x44u), heap);
}

u8* createGlobalAudioTracker0338cbb8(u8* heap) {
    u8* const existing = readGuestPtr(0x1046e110u);
    if (existing != nullptr) {
        return existing;
    }

    u8* const obj = callPtr(0x0308e5b4u, 0x84u, heap, 4u);
    const u32 subAddr = (obj != nullptr) ? (toGuestAddr(obj) + 4u) : 4u;
    if (subAddr != 0u) {
        u8* const subPtr = guestPtr(subAddr);
        callVoid(0x030a59d4u, subPtr, heap, 3u);
        writeU32(subPtr + 0x0cu, 0x102b8024u);
    }
    writeGuestU32(0x1046e114u, subAddr);
    if (obj == nullptr) {
        writeGuestU32(0x1046e110u, 0u);
        return nullptr;
    }

    writeU32(obj + 0x18u, 0u);
    writeU32(obj + 0x14u, 0u);
    writeU32(obj + 0x00u, 0x102b8034u);
    writeU32(obj + 0x30u, 0u);
    writeU32(obj + 0x1cu, 0u);
    writeU32(obj + 0x20u, 0u);
    writeU32(obj + 0x28u, 0u);
    writeU32(obj + 0x2cu, 0u);
    writeU32(obj + 0x24u, 0u);

    u8* const strObj = obj + 0x34u;
    writePtr(strObj + 0x00u, strObj + 0x0cu);
    writeU32(strObj + 0x08u, 0x40u);
    writeU32(strObj + 0x04u, kBufferedSafeStringVtblAddr);
    callVoid(0x030b0fbcu, strObj);
    writeU32(strObj + 0x04u, 0x102b7f20u);
    writeU8(readPtr(strObj), readGuestU8(kNullCharAddr));
    writeU32(strObj + 0x04u, 0x102b7f50u);

    writeU8(obj + 0x80u, 0u);
    writeGuestU32(0x1046e110u, toGuestAddr(obj));
    return obj;
}

void resolveSlotLabelAndIndex03610afc(const u8* self, u8* target, s32 writeIndex, u8* outIndex,
                                      u32 silentFlag) {
    u32 slotIdx = readU8(self + 0x08u);
    const bool isExtended = (5u < slotIdx);
    if (isExtended) {
        slotIdx = (slotIdx - 6u) & 0xffu;
    }

    if (silentFlag == 0u) {
        const u32 labelPtr =
            (slotIdx < 6u) ? readGuestU32(0x102faf54u + slotIdx * 4u) : readGuestU32(0x102faf54u);
        botw::GuestLocal<std::array<u8, 8>> labelStr{};
        initSafeString(labelStr.ptr()->data(), labelPtr);
        callVoid(0x0339f8dcu, target, labelStr.ptr()->data(), isExtended ? 1u : 0u);
    }

    if (writeIndex == 0) {
        return;
    }

    const u8 modeByte = readU8(self + 0x09u);
    const u32 activeFlag = (silentFlag ^ 1u) & 0xffu;
    if (modeByte == 0u) {
        if (!isExtended) {
            return;
        }
        const u32 tableAddr = (slotIdx < 6u) ? (0x10558598u + slotIdx * 4u) : 0x10558598u;
        const u32 entryVal = readGuestU32(tableAddr);
        if (outIndex == nullptr) {
            callVoid(0x0359bd80u, target, entryVal & 0xffu, activeFlag, silentFlag);
        } else {
            writeS16(outIndex, static_cast<s16>(static_cast<s8>(entryVal & 0xffu)));
        }
    } else if (modeByte != 1u) {
        const u32 mapped = static_cast<u32>(modeByte) - 2u;
        if (outIndex != nullptr) {
            writeS16(outIndex, static_cast<s16>(mapped));
        } else {
            callVoid(0x0359bd80u, target, mapped & 0xffu, activeFlag, silentFlag);
        }
    }
}

u8* constructParamObj038995e0(u8* self) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x70u)) == nullptr) {
        return nullptr;
    }

    callVoid(0x03ad417cu, self);
    writeU32(self + 0x20u, 0x1032efc4u);
    initEmptyPair(self + 0x24u);
    initEmptyPair(self + 0x2cu);
    callVoid(0x03ad4ed0u, self + 0x34u);
    writeU32(self + 0x4cu, 0x1032ee70u);

    auto initParamNode = [self](u32 nodeOff, u32 nameAddr) {
        u8* const node = self + nodeOff;
        callVoid(0x03acfe58u, node);
        writeU32(node + 0x08u, 0x1032ed50u);

        botw::GuestLocal<std::array<u8, 8>> nameStr{};
        botw::GuestLocal<std::array<u8, 8>> descStr{};
        initSafeString(nameStr.ptr()->data(), nameAddr);
        initSafeString(descStr.ptr()->data(), 0x1032ecacu);
        callVoid(0x03acfdfcu, node, nameStr.ptr()->data(), nameStr.ptr()->data(),
                 descStr.ptr()->data(), self + 0x34u);
        writeU32(node + 0x0cu, 0u);
    };

    initParamNode(0x50u, 0x1032ef48u);
    initParamNode(0x60u, 0x1032ef60u);
    return self;
}

u8* constructSoundEntryNode038df608(u8* self, const u8* spec, u8* heap) {
    if (self == nullptr && (self = callPtr(0x0308e578u, 0x30u)) == nullptr) {
        return nullptr;
    }

    writeU32(self + 0x2cu, 0x1033420cu);
    callVoid(0x0378dca0u, self);

    writeU8(self + 0x10u, 0u);
    writeU32(self + 0x0cu, readU32(spec + 0x14u));
    writeU8(self + 0x11u, 0u);
    writePtr(self + 0x20u, heap);
    writeU32(self + 0x14u, readU32(spec + 0x00u));
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x24u, 0u);
    writeU32(self + 0x28u, readU32(spec + 0x04u));

    const u32 hash = callU32(0x030c5d30u, readPtr(spec + 0x00u));
    writeU32(self + 0x18u, hash);

    if (readPtr(spec + 0x08u) != nullptr) {
        callVoid(0x0378dce8u, self, readPtr(spec + 0x08u), 0u);
    }

    u8* const argA = readPtr(spec + 0x0cu);
    if (argA != nullptr) {
        u8* const memA = callPtr(0x0308e5a0u, 8u, readPtr(self + 0x20u), 4u);
        u8* const objA = (memA != nullptr) ? callPtr(0x0396be78u, memA, argA) : nullptr;
        writePtr(self + 0x24u, objA);
    }

    u8* const argB = readPtr(spec + 0x10u);
    u8* const memB = callPtr(0x0308e5a0u, 8u, readPtr(self + 0x20u), 4u);
    if (argB == nullptr) {
        u8* const objB = (memB != nullptr) ? callPtr(0x0396bd98u, memB) : nullptr;
        writePtr(self + 0x1cu, objB);
    } else {
        u8* const objB = (memB != nullptr) ? callPtr(0x0396be78u, memB, argB) : nullptr;
        writePtr(self + 0x1cu, objB);
    }
    writeU8(self + 0x10u, readU8(spec + 0x18u));
    writeU8(self + 0x11u, readU8(spec + 0x19u));
    return self;
}

} // namespace ksys

BOTW_EXPORT(0x035c6a94, &ksys::evalMappedChannelStepA035c6a94);
BOTW_EXPORT(0x035c6c08, &ksys::evalMappedChannelStepB035c6c08);
BOTW_EXPORT(0x035c6d7c, &ksys::evalMappedChannelStepC035c6d7c);
BOTW_EXPORT(0x037e6980, &ksys::updateComponentStateFlags037e6980);
BOTW_EXPORT(0x0357f7d8, &ksys::createAndLoadNamedResource0357f7d8);
BOTW_EXPORT(0x0379e288, &ksys::tryActivateActorSpecial0379e288);
BOTW_EXPORT(0x0355f8d8, &ksys::allocPooledStreamEntry0355f8d8);
BOTW_EXPORT(0x03639898, &ksys::isHourWithinWindow03639898);
BOTW_EXPORT(0x03823b80, &ksys::createSingletonTracker03823b80);
BOTW_EXPORT(0x035a1750, &ksys::destroySceneSubsystem035a1750);
BOTW_EXPORT(0x034f12a4, &ksys::tryPrepareAudioTargets034f12a4);
BOTW_EXPORT(0x0399b9ec, &ksys::constructSoundParamBlock0399b9ec);
BOTW_EXPORT(0x0351e768, &ksys::resetPrimaryStreamHandle0351e768);
BOTW_EXPORT(0x0379e018, &ksys::canDispatchActorAction0379e018);
BOTW_EXPORT(0x034f42c0, &ksys::getResolvedSoundName034f42c0);
BOTW_EXPORT(0x037a7af8, &ksys::updateActorModelTransform037a7af8);
BOTW_EXPORT(0x0392f104, &ksys::createAnimParameterPair0392f104);
BOTW_EXPORT(0x03536064, &ksys::resetSecondaryStreamHandle03536064);
BOTW_EXPORT(0x03192288, &ksys::isBoundsDegenerateOrZero03192288);
BOTW_EXPORT(0x034de050, &ksys::createProductReporter034de050);
BOTW_EXPORT(0x0382af8c, &ksys::initXlinkAssetBinding0382af8c);
BOTW_EXPORT(0x0338cbb8, &ksys::createGlobalAudioTracker0338cbb8);
BOTW_EXPORT(0x03610afc, &ksys::resolveSlotLabelAndIndex03610afc);
BOTW_EXPORT(0x038995e0, &ksys::constructParamObj038995e0);
BOTW_EXPORT(0x038df608, &ksys::constructSoundEntryNode038df608);
