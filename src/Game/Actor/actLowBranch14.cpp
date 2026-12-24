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
[[maybe_unused]] constexpr u32 kEmptyStringAddr = 0x10263a00u;
[[maybe_unused]] constexpr u32 kIdentityMtx34Addr = 0x10549864u;
[[maybe_unused]] constexpr u32 kOSGetCoreIdAddr = 0x04005070u;

struct RttiEntry {
    u32 guardAddr;
    u32 slotAddr;
    u32 vtblAddr;
};

[[maybe_unused]] inline u8 readU8(const u8* ptr) { return *ptr; }

[[maybe_unused]] inline s8 readS8(const u8* ptr) { return static_cast<s8>(*ptr); }

[[maybe_unused]] inline s16 readS16(const u8* ptr) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(ptr));
}

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const botw::gptr<u8>*>(ptr));
}

[[maybe_unused]] inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
    *reinterpret_cast<botw::be<u16>*>(ptr) = val;
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeS32(u8* ptr, s32 val) {
    *reinterpret_cast<botw::be<s32>*>(ptr) = val;
}

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) {
    *reinterpret_cast<botw::be<f32>*>(ptr) = val;
}

[[maybe_unused]] inline void writePtr(u8* ptr, u8* val) {
    *reinterpret_cast<botw::gptr<u8>*>(ptr) = val;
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
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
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

[[maybe_unused]] inline const u8* getRttiSlot(const RttiEntry& entry) {
#if BOTW_GUEST_LAYOUT
    if (readGuestU32(entry.guardAddr) == 0u) {
        writeGuestU32(entry.guardAddr, 1u);
        writeGuestU32(entry.slotAddr, entry.vtblAddr);
    }
    return guestPtr(entry.slotAddr);
#else
    (void)entry;
    static const u8 nativeSlot = 0u;
    return &nativeSlot;
#endif
}

[[maybe_unused]] inline bool checkActorRtti(u8* actor, const RttiEntry& rtti) {
    const u8* rttiSlot = getRttiSlot(rtti);
    return actor != nullptr &&
           callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor, rttiSlot) != 0u;
}

[[maybe_unused]] inline bool checkBaseRtti(u8* obj, u32 vtableOff, const RttiEntry& rtti) {
    const u8* rttiSlot = getRttiSlot(rtti);
    return obj != nullptr &&
           callU32(readU32(readPtr(obj + vtableOff) + 0x0cu), obj, rttiSlot) != 0u;
}

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr + 0x00u, cstrAddr);
    writeU32(ptr + 0x04u, kSafeStringVtable);
}

[[maybe_unused]] inline f32 ppcS32BiasToF32(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | (rawVal ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
}

[[maybe_unused]] inline f64 ppcU32BiasToF64(u32 rawVal) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | rawVal;
    return std::bit_cast<f64>(bits);
}

[[maybe_unused]] inline void initActorBaseLink(u8* linkBuf) {
    writeU8(linkBuf + 0x00u, 0u);
    writeU32(linkBuf + 0x04u, 0u);
    writeU8(linkBuf + 0x08u, 0u);
}

[[maybe_unused]] inline u32 resolveActorBaseLink(u8* linkBuf, const u8* handleSlot,
                                                 const RttiEntry& rtti) {
    initActorBaseLink(linkBuf);
    if (readS32(handleSlot + 0x04u) == -1) {
        callVoid(0x031f9dc0u, linkBuf, 0u);
        return 0u;
    }
    u32 ok = 0u;
    const u32 mgrId = readU32(handleSlot + 0x00u);
    u8* lock = callPtr(0x0378d87cu, mgrId);
    u8* actor =
        callPtr(0x0378d8dcu, mgrId, readU32(handleSlot + 0x04u), readU8(handleSlot + 0x08u));
    if (actor != nullptr) {
        if (!checkActorRtti(actor, rtti)) {
            actor = nullptr;
        }
        ok = callU32(0x031f9dc0u, linkBuf, actor);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
    return ok;
}

[[maybe_unused]] inline void copyPos3(u8* dst, const u8* src) {
    writeU32(dst + 0x00u, readU32(src + 0x00u));
    writeU32(dst + 0x04u, readU32(src + 0x04u));
    writeU32(dst + 0x08u, readU32(src + 0x08u));
}

[[maybe_unused]] inline void copyActorPos(u8* dst, const u8* actor) {
    writeU32(dst + 0x00u, readU32(actor + 0x204u));
    writeU32(dst + 0x04u, readU32(actor + 0x214u));
    writeU32(dst + 0x08u, readU32(actor + 0x224u));
}

[[maybe_unused]] inline u32 queryModelResourceSlot(u8* self, u32 slotIdx, u32 strAddr, u32 mode) {
    botw::GuestLocal<std::array<u8, 20>> queryBuf;
    u8* q = queryBuf.ptr()->data();
    writeU32(q + 0x00u, 0xffffffffu);
    writeU32(q + 0x04u, 0u);
    writeU32(q + 0x08u, 0u);
    writeU32(q + 0x0cu, 0u);
    writeU32(q + 0x10u, strAddr);

    if (mode != 0u) {
        const u32 res = callU32(0x027f2514u, self, slotIdx, q);
        callVoid(0x03180688u, q, 0u);
        return res;
    }

    u8* base = readPtr(self + 0x70u) + 0x1c4u;
    u8* entry = readPtr(slotIdx < 4u ? base + slotIdx * 4u : base);
    if (entry == nullptr) {
        callVoid(0x03180688u, q, 0u);
        return 0u;
    }
    const u32 res = callU32(0x03180344u, entry, q);
    callVoid(0x03180688u, q, 0u);
    return res;
}

[[maybe_unused]] inline void sendPreyChemicalAction(u8* self, u32 actionNameAddr, u32 hasExtra) {
    if (hasExtra == 0u) {
        callVoid(0x037b8284u, self, guestPtr(actionNameAddr), 0u);
        return;
    }
    botw::GuestLocal<std::array<u8, 8>> keyStrBuf;
    botw::GuestLocal<std::array<u8, 0x684>> listBuf;
    u8* keyStr = keyStrBuf.ptr()->data();
    u8* list = listBuf.ptr()->data();

    callVoid(0x0420cbd8u, list, 0x20u, 0x34u, 0x027ed1b0u);
    writeU32(list + 0x680u, 0u);
    writeSafeString(keyStr, 0x1013810cu);
    callVoid(0x030ec860u, list, 0u, keyStr, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(actionNameAddr), list);
    callVoid(0x0420cd64u, list, 0x20u, 0x34u, 0x027ed24cu, 0u, 0u);
}

[[maybe_unused]] inline void sendLinkedTargetMsg(u8* self, u32 msgType, u8* payload,
                                                 u32 useAlternate, u8* posToCopy) {
    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    botw::GuestLocal<std::array<u8, 4>> msgIdBuf;
    u8* link = linkBuf.ptr()->data();
    u8* msgId = msgIdBuf.ptr()->data();

    initActorBaseLink(link);
    u8* actor = readPtr(self);
    const u8* linkSlot = callPtr(readU32(readPtr(actor + 0xe8u) + 0x414u), actor);
    resolveActorBaseLink(link, linkSlot + 0x08u, {0x10485cd8u, 0x10485cdcu, 0x1012ef6cu});
    if (posToCopy != nullptr) {
        copyPos3(self + 0x144u, posToCopy);
    }

    writeU32(msgId, msgType);
    u8* target = callPtr(0x030e0414u, link);
    const u32 targetFn = useAlternate == 0u ? 0x03799f3cu : 0x03799f44u;
    callVoid(targetFn, readPtr(self), target, msgId, payload, 1u);
    callVoid(0x031f9d70u, link, 2u);
}

[[maybe_unused]] inline void dispatchAnimChild(u8* self, u8* actor) {
    u8* sub = readPtr(actor + 0x394u);
    if (sub != nullptr && callU32(0x0370d704u, sub, self + 0x28u) != 0u) {
        callVoid(readU32(readPtr(self + 0x2cu) + 0x1cu), self + 0x28u);
        callVoid(0x037b8798u, self, readPtr(self + 0x28u), 0u, 0u, 0u);
    }
}

[[maybe_unused]] inline u32 randPercent() {
    const u32 r = callU32(0x030c499cu, readGuestPtr(0x1046c948u));
    return static_cast<u32>((static_cast<u64>(r) * 100ull) >> 32u);
}

} // namespace

namespace uking {

void siteBossSpearAttackRootEnter_028d0eac(u8* self) {
    botw::GuestLocal<std::array<u8, 12>> posBuf;
    u8* pos = posBuf.ptr()->data();

    callVoid(readU32(readPtr(self + 0x0cu) + 0x114u), self, pos);
    bool useAlt = false;
    u8* actor = readPtr(self);
    if (!checkActorRtti(actor, {0x10487aa4u, 0x10487aa0u, 0x101592b8u})) {
        callVoid(0x030ea2e0u, self);
        return;
    }

    const u32 near = callU32(0x02b7a89cu, readPtr(self), readGuestF32(0x10159314u));
    u32 flags = readU32(actor + 0xf00u);
    if (near != 0u && ((flags >> 9u) & 1u) != 0u && ((flags >> 0x14u) & 1u) == 0u) {
        writeU32(actor + 0xf00u, flags | 0x100000u);
        callVoid(0x028cfdecu, self, pos);
        return;
    }
    if (((flags >> 0xdu) & 1u) != 0u) {
        callVoid(0x028d073cu, self);
        return;
    }
    if (((flags >> 3u) & 1u) == 0u) {
        if (((flags >> 2u) & 1u) != 0u) {
            writeU32(actor + 0xf00u, flags & 0xfffffffbu);
            useAlt = true;
        } else {
            const u32 seqCheck = callU32(0x030e9a80u, readPtr(readPtr(self) + 0x390u), 0u);
            if (seqCheck != 0u) {
                const s32 cnt = readS32(self + 0x78u) + 1;
                writeS32(self + 0x78u, cnt);
                if (cnt >= 1) {
                    useAlt = true;
                }
            }
        }
    } else {
        writeU32(actor + 0xf00u, flags & 0xfffffff7u);
        if (readGuestU8(0x104633e2u) == 0u || readU8(self + 0x74u) != 0u) {
            writeU8(self + 0x74u, 0u);
            callVoid(0x028cfdecu, self, pos);
            return;
        }
        useAlt = true;
    }

    writeU8(self + 0x73u, useAlt ? 1u : 0u);
    if (!useAlt) {
        callVoid(0x028cfc98u, self, pos);
        const u32 vA = readGuestU32(0x101592c8u);
        const u32 vB = readGuestU32(0x101592e4u);
        writeU32(self + 0xa4u, vA);
        writeU32(self + 0xacu, vB);
        writeU32(self + 0xa8u, vA);
        return;
    }

    writeU8(self + 0x74u, 1u);
    if (callU32(0x028d08e0u, self) != 0u && callU32(0x028d0c2cu, self) == 0u) {
        if (callU32(0x028d0c90u, self) != 0u) {
            callVoid(0x028d0c9cu, self, pos);
            const u32 vA = readGuestU32(0x101592c8u);
            const u32 vB = readGuestU32(0x101592e4u);
            writeU32(self + 0xa8u, vA);
            writeU32(self + 0xacu, vB);
            writeU32(self + 0xa4u, vA);
            return;
        }
        if (callU32(0x028d0d60u, self) == 0u) {
            callVoid(0x028d0dd0u, self, pos);
            const u32 vA = readGuestU32(0x101592c8u);
            const u32 vB = readGuestU32(0x101592e4u);
            writeU32(self + 0xa8u, vA);
            writeU32(self + 0xacu, vB);
            writeU32(self + 0xa4u, vA);
            return;
        }
    }

    callVoid(0x028d0b2cu, self, pos);
    const u32 vA = readGuestU32(0x101592c8u);
    const u32 vB = readGuestU32(0x101592e4u);
    writeU32(self + 0xa8u, vA);
    writeU32(self + 0xacu, vB);
    writeU32(self + 0xa4u, vA);
}

void updateFollowTargetBehavior_027109a8(u8* self) {
    const s32 state = readS32(self + 0xbcu);
    if (state == 0) {
        if (callU32(0x0378db34u, self + 0x8cu) == 0u) {
            if (callU32(0x0270cee0u, self) != 0u) {
                callVoid(0x0270d038u, self);
                return;
            }
        } else {
            u8* target = callPtr(0x0378de50u, self + 0x8cu, 0u, 0u);
            if (!checkActorRtti(target, {0x10485cd8u, 0x10485cdcu, 0x1011adb8u})) {
                target = nullptr;
            }
            if (!checkActorRtti(target, {0x10486440u, 0x104864a4u, 0x1011ade8u})) {
                callVoid(0x030ea2e0u, self);
                return;
            }
            const f32 dist = readGuestF32(0x1011b13cu);
            if (callU32(0x0295545cu, self + 0x8cu, readPtr(self), dist, dist,
                        readGuestF32(0x1011ae3cu)) == 0u) {
                if (callU32(0x0270f99cu, self, self + 0x8cu) != 0u) {
                    callVoid(0x0270fb84u, self);
                    return;
                }
                callVoid(0x0270ce2cu, self);
                return;
            }
            if (callU32(0x0270cee0u, self) != 0u) {
                callVoid(0x0270d038u, self);
                return;
            }
            callVoid(0x0270cf9cu, self);
        }

        if (callU32(0x0270a43cu, self) != 0u) {
            writeS32(self + 0xbcu, 0);
            return;
        }
        if (callU32(0x0270c174u, self) != 0u) {
            writeS32(self + 0xbcu, 1);
            return;
        }
    } else {
        if (state != 1) {
            return;
        }
        if (callU32(0x0270f648u, self, self + 0x98u, 0u) != 0u) {
            callVoid(0x0270f8a4u, self);
            return;
        }
    }
    callVoid(0x0270ce2cu, self);
}

void updateDualBoneAimAngles_02044e94(u8* self) {
    u8* skel = readPtr(self + 0x330u);
    if (skel == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> vecA;
    botw::GuestLocal<std::array<u8, 12>> vecB;
    botw::GuestLocal<std::array<u8, 12>> vecC;
    botw::GuestLocal<std::array<u8, 48>> mtxA;
    botw::GuestLocal<std::array<u8, 12>> vecD;
    botw::GuestLocal<std::array<u8, 12>> vecTmp;
    botw::GuestLocal<std::array<u8, 48>> mtxB;

    u8* a = vecA.ptr()->data();
    u8* b = vecB.ptr()->data();
    u8* c = vecC.ptr()->data();
    u8* d = vecD.ptr()->data();
    u8* mA = mtxA.ptr()->data();

    writeU32(a + 0x00u, readGuestU32(0x10549dd0u));
    writeU32(a + 0x04u, readGuestU32(0x10549dd4u));
    writeU32(a + 0x08u, readGuestU32(0x10549dd8u));

    const u32 zeroBits = readGuestU32(0x100085c0u);
    writeU32(b + 0x00u, readU32(self + 0xf1cu));
    writeU32(b + 0x04u, zeroBits);
    writeU32(b + 0x08u, zeroBits);

    writeU32(c + 0x00u, readU32(self + 0xf20u));
    writeU32(c + 0x04u, zeroBits);
    writeU32(c + 0x08u, readGuestU32(0x100087a0u));

    writeU32(d + 0x00u, readGuestU32(0x10549e00u));
    writeU32(d + 0x04u, readGuestU32(0x10549e04u));
    writeU32(d + 0x08u, readGuestU32(0x10549e08u));

    const s16 boneIdxA = readS16(self + 0xfa4u);
    const s16 subA = readS16(self + 0xfa6u);
    if (boneIdxA != -1 && subA != -1) {
        const u32 idx = static_cast<u32>(static_cast<s32>(boneIdxA));
        u8* slot = nullptr;
        if (idx < readU32(skel + 0x1cu)) {
            slot = readPtr(readPtr(skel + 0x24u) + idx * 4u);
        }
        u8* obj = readPtr(slot);
        callVoid(readU32(readPtr(obj + 0x74u) + 0x64u), obj, mA, d);
        writeU32(a + 0x00u, readU32(mA + 0x0cu));
        writeU32(a + 0x04u, readU32(mA + 0x1cu));
        writeU32(a + 0x08u, readU32(mA + 0x2cu));

        const s32 state = readS32(self + 0xe9cu);
        if (state == 0xd || state == 0xc) {
            u8* mB = mtxB.ptr()->data();
            u8* tmp = vecTmp.ptr()->data();
            callVoid(0x020225b4u, mB, b);
            callVoid(0x03c6fe90u, mB, mA, mA);
            callVoid(0x020227f0u, tmp, mA);
            writeU32(b + 0x00u, readU32(tmp + 0x00u));
            callVoid(0x03986004u, skel, self + 0xfa4u, mA);
        } else {
            callVoid(0x02000afcu, mA, b, a);
            callVoid(0x03986004u, skel, self + 0xfa4u, mA);
        }
    }

    const s16 boneIdxB = readS16(self + 0xfc4u);
    const s16 subB = readS16(self + 0xfc6u);
    if (boneIdxB != -1 && subB != -1) {
        const u32 idx = static_cast<u32>(static_cast<s32>(boneIdxB));
        u8* slot = nullptr;
        if (idx < readU32(skel + 0x1cu)) {
            slot = readPtr(readPtr(skel + 0x24u) + idx * 4u);
        }
        u8* obj = readPtr(slot);
        callVoid(readU32(readPtr(obj + 0x74u) + 0x64u), obj, mA, d);
        writeU32(a + 0x00u, readU32(mA + 0x0cu));
        writeU32(a + 0x04u, readU32(mA + 0x1cu));
        writeU32(a + 0x08u, readU32(mA + 0x2cu));
        callVoid(0x02000afcu, mA, c, a);
        callVoid(0x03986004u, skel, self + 0xfc4u, mA);
    }

    const f32 angle = callF32(0x0204ee68u, readF32(b));
    callVoid(0x0370e50cu, readPtr(self + 0x394u), 1u, 0u, angle / readGuestF32(0x100085d8u));
}

u32 checkActorLinkArmedState_027f8da8(u8* self, u8* linkRef) {
    (void)self;
    if (!checkBaseRtti(linkRef, 0x00u, {0x104865b4u, 0x10486c48u, 0x10138cc8u})) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    initActorBaseLink(link);

    if (readS32(linkRef + 0x08u) == -1) {
        callVoid(0x031f9dc0u, link, 0u);
        callVoid(0x031f9d70u, link, 2u);
        return 0u;
    }

    const u32 ok =
        resolveActorBaseLink(link, linkRef + 0x04u, {0x10485cd8u, 0x10485cdcu, 0x10138c50u});
    if (ok != 0u) {
        bool valid = true;
        if (callU32(0x030e44e4u, link, 0x1bu) == 0u && callU32(0x030e44e4u, link, 0x1au) == 0u) {
            valid = false;
        }
        u32 result = 0u;
        if (valid && callU32(0x03394164u, link) != 0u) {
            result = 1u;
        }
        callVoid(0x031f9d70u, link, 2u);
        return result;
    }

    callVoid(0x031f9d70u, link, 2u);
    return 0u;
}

void forkStalEnemyGrabOwnPartEnter_022209c0(u8* self) {
    writeU8(self + 0x24u, 0u);
    writeU8(self + 0x25u, 0u);
    writeU8(self + 0x0bu, static_cast<u8>(readU8(self + 0x0bu) | 4u));

    if (callU32(0x02b5bb34u, readPtr(self)) == 0u) {
        callVoid(0x030ea2e0u, self);
    }

    u8* actor = readPtr(self);
    if (callU32(0x0378af4cu, actor) != 0u) {
        return;
    }

    u8* linkSlot = callPtr(0x02b5bcc8u, actor, readU32(readPtr(self + 0x20u)));
    u8* partActor = callPtr(0x0378de50u, linkSlot, 0u, 0u);
    const RttiEntry actorRtti{0x10485cd8u, 0x10485cdcu, 0x10059aa8u};
    if (!checkActorRtti(partActor, actorRtti)) {
        partActor = nullptr;
    }

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    initActorBaseLink(link);
    if (callU32(0x0378da88u, linkSlot) != 0u) {
        if (readS32(linkSlot + 0x04u) == -1) {
            callVoid(0x031f9dc0u, link, 0u);
            callVoid(0x031f9d70u, link, 2u);
            return;
        }
        const u32 ok = resolveActorBaseLink(link, linkSlot, actorRtti);
        if (ok != 0u && partActor != nullptr) {
            if (callU32(0x030e0f04u, link) != 0u) {
                callVoid(0x030e5958u, link, actor, 0u);
                callVoid(0x029517e8u, actor, partActor, 0u);
                callVoid(0x02951a88u, partActor);
                callVoid(0x031f9d70u, link, 2u);
                return;
            }
            callVoid(0x030ea2e0u, self);
        }
    }
    callVoid(0x031f9d70u, link, 2u);
}

u32 forkASTrgTurnGroundInit_021f42b4(u8* self, u8* heap) {
    u8* slot = readPtr(self + 0x28u);
    writePtr(self + 0x2cu, nullptr);
    const RttiEntry turnRtti{0x10487b54u, 0x10488774u, 0x1004ebe8u};

    u8* node = nullptr;
    if (slot != nullptr) {
        u8* existing = readPtr(slot);
        if (existing == nullptr) {
            u8* alloc = callPtr(0x0308e5a0u, 0x84u, heap, 4u);
            if (alloc != nullptr) {
                u8* inner = alloc + 4u;
                writeU32(alloc + 0x00u, 0x1004eb98u);
                if (inner != nullptr || (inner = callPtr(0x0308e578u, 0x7cu)) != nullptr) {
                    callVoid(0x0312496cu, inner);
                    u8* flagPtr = inner + 0x74u;
                    writeU8(flagPtr, 0u);
                    writeU32(inner + 0x78u, 0u);
                }
                writeU32(alloc + 0x80u, 1u);
                writeU32(alloc + 0x00u, 0x1004ebc8u);
                writePtr(slot, alloc);
                writePtr(self + 0x2cu, slot);
                node = readPtr(slot);
            } else {
                node = readPtr(readPtr(self + 0x2cu));
            }
        } else {
            if (!checkBaseRtti(existing, 0x00u, turnRtti)) {
                existing = nullptr;
            }
            if (existing != nullptr) {
                writeS32(existing + 0x80u, readS32(existing + 0x80u) + 1);
                writePtr(self + 0x2cu, slot);
                node = readPtr(slot);
            } else {
                node = readPtr(readPtr(self + 0x2cu));
            }
        }
    } else {
        node = readPtr(nullptr);
    }

    if (!checkBaseRtti(node, 0x00u, turnRtti)) {
        node = nullptr;
    }
    if (node != nullptr) {
        u8* inner = node + 4u;
        if ((readU8(inner + 0x74u) & 1u) == 0u) {
            botw::GuestLocal<std::array<u8, 8>> keyStrBuf;
            writeSafeString(keyStrBuf.ptr()->data(), 0x1004ec00u);
            callVoid(0x03124a4cu, inner, keyStrBuf.ptr()->data());
            callVoid(0x03c6fe5cu, guestPtr(kIdentityMtx34Addr), inner + 0x38u);
            writeU32(inner + 0x78u, 0u);
            writeU8(inner + 0x74u, static_cast<u8>(readU8(inner + 0x74u) | 1u));
        }
    }
    return 1u;
}

void getActorLinkTargetPos_0292595c(u8* self, u8* outPos) {
    u8* actor = readPtr(self);
    if (!checkActorRtti(actor, {0x104867bcu, 0x104867b8u, 0x1016714cu})) {
        const u32 fallback = readGuestU32(0x1016715cu);
        writeU32(outPos + 0x00u, fallback);
        writeU32(outPos + 0x04u, fallback);
        writeU32(outPos + 0x08u, fallback);
        return;
    }

    if (callU32(0x0378da88u, actor + 0x998u) == 0u) {
        writeU32(outPos + 0x00u, readU32(actor + 0x9b0u));
        writeU32(outPos + 0x04u, readU32(actor + 0x9c0u));
        writeU32(outPos + 0x08u, readU32(actor + 0x9d0u));
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    resolveActorBaseLink(link, actor + 0x998u, {0x10485cd8u, 0x10485cdcu, 0x1016711cu});

    const u8* mtx = callPtr(0x030e3a9cu, link);
    writeU32(outPos + 0x00u, readU32(mtx + 0x0cu));
    writeU32(outPos + 0x04u, readU32(mtx + 0x1cu));
    writeU32(outPos + 0x08u, readU32(mtx + 0x2cu));
    callVoid(0x031f9d70u, link, 2u);
}

u32 selectTargetBehaviorState_027f41b0(u8* self) {
    if (callU32(readU32(readPtr(self + 0x0cu) + 0x34u), self) == 0u) {
        if (((readU32(readPtr(self) + 0x364u) >> 0x1bu) & 1u) != 0u) {
            return 0u;
        }
        return callU32(0x027f36fcu, self);
    }

    if (readU8(self + 0x1c0u) != 0u && callU32(0x027f1224u, self) != 0u &&
        callU32(readU32(readPtr(self + 0x0cu) + 0x134u), self) != 0u) {
        return callU32(0x027f3804u, self);
    }

    if (callU32(0x027f3bf4u, self) != 0u) {
        return callU32(0x027f3e20u, self);
    }

    if (callU32(0x027f3f30u, self, self + 0x74u) == 0u) {
        if (readPtr(self + 0x88u) != nullptr) {
            return callU32(0x027f4084u, self);
        }
    } else {
        botw::GuestLocal<std::array<u8, 8>> keyA;
        botw::GuestLocal<std::array<u8, 8>> keyB;
        bool active = true;
        writeSafeString(keyA.ptr()->data(), 0x10138e90u);
        if (callU32(0x037b82e8u, self, keyA.ptr()->data()) == 0u || readU8(self + 0x115u) == 0u) {
            writeSafeString(keyB.ptr()->data(), 0x10138e88u);
            if (callU32(0x037b82e8u, self, keyB.ptr()->data()) == 0u) {
                active = false;
            }
        }
        if (!active) {
            return callU32(0x027f36fcu, self);
        }
    }

    return callU32(0x027f1e6cu, self);
}

void releaseInactiveLinkedActor_023af16c(u8* self) {
    if (readU8(readPtr(self + 0x20u)) != 0u) {
        u8* actor = readPtr(self);
        u8* linkSlot = nullptr;
        if (checkActorRtti(actor, {0x104864c8u, 0x104864ccu, 0x1009d854u})) {
            linkSlot = actor + 0x7fcu;
        } else {
            linkSlot = readPtr(self) + 0x4b4u;
        }
        if (linkSlot == nullptr) {
            callVoid(0x0378a374u, readPtr(self), 0u);
            return;
        }
        if (callU32(0x0378db34u, linkSlot) != 0u) {
            botw::GuestLocal<std::array<u8, 12>> linkBuf;
            u8* link = linkBuf.ptr()->data();
            resolveActorBaseLink(link, linkSlot, {0x10485cd8u, 0x10485cdcu, 0x1009d834u});
            if (callU32(0x030e1054u, link) == 0u) {
                callVoid(0x0378a24cu, readPtr(self), 0u);
                callVoid(0x031f9d70u, link, 2u);
                return;
            }
            callVoid(0x031f9d70u, link, 2u);
        }
    }
    callVoid(0x0378a374u, readPtr(self), 0u);
}

void triggerNamedLinkEvent_02648e0c(u8* self) {
    u8* actor = readPtr(self);
    if (!checkActorRtti(actor, {0x104867bcu, 0x104867b8u, 0x100ff060u})) {
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    initActorBaseLink(link);

    const u8* linkSlot = callPtr(0x031271f0u, actor + 0xbf0u, self + 0x44u);
    resolveActorBaseLink(link, linkSlot, {0x10485cd8u, 0x10485cdcu, 0x100ff020u});

    if (readPtr(link + 0x04u) != nullptr && callU32(0x030e0facu, link) != 0u) {
        if (readU8(readPtr(self + 0x38u)) != 0u) {
            botw::GuestLocal<std::array<u8, 4>> msgIdBuf;
            writeU32(msgIdBuf.ptr()->data(), 0x800005cu);
            u8* target = callPtr(0x030e0414u, link);
            callVoid(0x030e9a28u, self, target, msgIdBuf.ptr()->data(), 0u);
            callVoid(0x031f9d70u, link, 2u);
            return;
        }
        callVoid(0x030e0bd0u, link, 0u);
    }
    callVoid(0x031f9d70u, link, 2u);
}

void dgnObjDlcCogWheel2Calc_025600c0(u8* self) {
    u8* mgr = readGuestPtr(0x10463748u);
    u8* actor = nullptr;
    if (mgr != nullptr && (actor = readPtr(self)) != nullptr) {
        u8* found = callPtr(0x02a19644u, mgr, actor);
        const u32 hasFlag = callU32(0x0339a0e0u, actor);
        bool checkStop = false;
        if (hasFlag == 0u) {
            if (found == nullptr) {
                checkStop = true;
            }
        } else {
            const u32 active = callU32(0x0339a0d0u, actor);
            if (found == nullptr) {
                if (active != 0u) {
                    callVoid(readU32(readPtr(self + 0x0cu) + 0x114u), self);
                }
                checkStop = true;
            } else if (active == 0u) {
                callVoid(readU32(readPtr(self + 0x0cu) + 0x11cu), self);
            }
        }

        if (checkStop) {
            botw::GuestLocal<std::array<u8, 8>> keyBuf;
            writeSafeString(keyBuf.ptr()->data(), 0x100dfa94u);
            if (callU32(0x037b82e8u, self, keyBuf.ptr()->data()) != 0u) {
                callVoid(0x037b8284u, self, guestPtr(0x100dfa8cu), 0u);
            }
            callVoid(0x02560000u, self);
            return;
        }

        botw::GuestLocal<std::array<u8, 8>> keyBuf;
        writeSafeString(keyBuf.ptr()->data(), 0x100dfa8cu);
        if (callU32(0x037b82e8u, self, keyBuf.ptr()->data()) != 0u &&
            ((readU32(mgr + 0xa7cu) >> 3u) & 1u) != 0u) {
            botw::GuestLocal<std::array<u8, 8>> argStrBuf;
            botw::GuestLocal<std::array<u8, 0x684>> listBuf;
            u8* list = listBuf.ptr()->data();
            callVoid(0x0420cbd8u, list, 0x20u, 0x34u, 0x025608ccu);
            writeU32(list + 0x680u, 0u);
            writeSafeString(argStrBuf.ptr()->data(), 0x100dfa9cu);
            callVoid(0x030ec860u, list, found, argStrBuf.ptr()->data(), 0xffffffffu);
            callVoid(0x037b8284u, self, guestPtr(0x100dfa94u), list);
            callVoid(0x0420cd64u, list, 0x20u, 0x34u, 0x02560968u, 0u, 0u);
            callVoid(0x02560000u, self);
            return;
        }
    }
    callVoid(0x02560000u, self);
}

u32 checkNamedLinkActive_02648ae4(u8* self) {
    u8* actor = readPtr(self);
    if (!checkActorRtti(actor, {0x104867bcu, 0x104867b8u, 0x100ff060u})) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    initActorBaseLink(link);

    const u8* linkSlot = callPtr(0x031271f0u, actor + 0xbf0u, self + 0x44u);
    resolveActorBaseLink(link, linkSlot, {0x10485cd8u, 0x10485cdcu, 0x100ff020u});

    if (readPtr(link + 0x04u) != nullptr && callU32(0x030e0f04u, link) != 0u) {
        callVoid(0x031f9d70u, link, 2u);
        return 1u;
    }
    callVoid(0x031f9d70u, link, 2u);
    return 0u;
}

void getNamedLinkTargetPos_02928aa4(u8* self, u8* outPos) {
    u8* actor = readPtr(self);
    if (!checkActorRtti(actor, {0x104867bcu, 0x104867b8u, 0x10167c18u})) {
        return;
    }

    const u8* linkSlot = callPtr(0x031271f0u, actor + 0xbf0u, self + 0x24u);
    if (callU32(0x0378db34u, linkSlot) == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    resolveActorBaseLink(link, linkSlot, {0x10485cd8u, 0x10485cdcu, 0x10167be8u});

    const u8* mtx = callPtr(0x030e3a9cu, link);
    writeU32(outPos + 0x00u, readU32(mtx + 0x0cu));
    writeU32(outPos + 0x04u, readU32(mtx + 0x1cu));
    writeU32(outPos + 0x08u, readU32(mtx + 0x2cu));
    callVoid(0x031f9d70u, link, 2u);
}

void updateLinkedFollowTarget_02949fc0(u8* self) {
    if (callU32(0x0378da88u, self + 0x74u) != 0u) {
        u8* target = callPtr(0x0378de50u, self + 0x74u, 0u, 0u);
        if (!checkActorRtti(target, {0x10485cd8u, 0x10485cdcu, 0x1016cac8u})) {
            target = nullptr;
        }
        if (checkActorRtti(target, {0x10486440u, 0x104864a4u, 0x1016caf8u})) {
            const f32 dist = readGuestF32(0x1016cc98u);
            if (callU32(0x0295545cu, self + 0x74u, readPtr(self), dist, dist,
                        readGuestF32(0x1016cb4cu)) != 0u) {
                callVoid(0x02947f80u, self);
                return;
            }
            if (callU32(0x02949994u, self, self + 0x74u) == 0u) {
                callVoid(0x02948214u, self);
                return;
            }
            callVoid(0x02949188u, self);
            return;
        }
    }
    callVoid(0x030ea2e0u, self);
}

void resolveIndexedNamedLink_02241854(u8* self, u32 index, u8* outLink) {
    u8* actor = readPtr(self);
    if (!checkActorRtti(actor, {0x104867bcu, 0x104867b8u, 0x1005fa44u})) {
        return;
    }

    botw::GuestLocal<std::array<u8, 76>> nameBuf;
    u8* name = nameBuf.ptr()->data();
    callVoid(0x02242708u, name, guestPtr(0x1005fb8cu), index);
    u8* slot = callPtr(0x031271f0u, actor + 0xbf0u, name);
    if (callU32(0x0378da88u, slot) == 0u) {
        return;
    }

    const u8* linkSlot = callPtr(0x031271f0u, actor + 0xbf0u, name);
    const RttiEntry actorRtti{0x10485cd8u, 0x10485cdcu, 0x1005f9f4u};
    if (readS32(linkSlot + 0x04u) == -1) {
        callVoid(0x031f9dc0u, outLink, 0u);
        return;
    }

    const u32 mgrId = readU32(linkSlot + 0x00u);
    u8* lock = callPtr(0x0378d87cu, mgrId);
    u8* target = callPtr(0x0378d8dcu, mgrId, readU32(linkSlot + 0x04u), readU8(linkSlot + 0x08u));
    if (target != nullptr) {
        if (!checkActorRtti(target, actorRtti)) {
            target = nullptr;
        }
        callVoid(0x031f9dc0u, outLink, target);
    }
    if (lock != nullptr) {
        callVoid(0x030bb69cu, lock);
    }
}

u32 checkSiteBossLineOfSight_028a6a4c(u8* self) {
    u8* actor = readPtr(self);
    if (actor == nullptr) {
        return 0u;
    }

    u8* sightChecker = callPtr(0x0294e940u, actor);
    const f32 range = callF32(readU32(readPtr(self + 0x0cu) + 0x114u), self);

    botw::GuestLocal<std::array<u8, 12>> posBuf;
    botw::GuestLocal<std::array<u8, 12>> dirBuf;
    copyActorPos(posBuf.ptr()->data(), actor);

    const u32 dirX = readU32(actor + 0x200u);
    const u32 dirY = readU32(actor + 0x210u);
    const u32 dirZ = readU32(actor + 0x220u);
    u8* dir = dirBuf.ptr()->data();
    writeU32(dir + 0x00u, dirX);
    writeU32(dir + 0x04u, dirY);
    writeU32(dir + 0x08u, dirZ);

    const f32 f2 = readF32(readPtr(self + 0x4cu));
    const f32 f3 = readF32(readPtr(self + 0x50u));
    const f32 f4 = readGuestF32(0x101541bcu);
    const f32 f5 = readGuestF32(0x101541c0u);
    const f32 f6 = readGuestF32(0x101541c4u);

    if (callU32(0x02b66938u, sightChecker, posBuf.ptr()->data(), dir, range, f2, f3, f4, f5, f6) !=
        0u) {
        u8* checkedActor = readPtr(self);
        if (!checkActorRtti(checkedActor, {0x104867bcu, 0x104867b8u, 0x10154184u})) {
            return 0u;
        }
        const s32 mode = readS32(checkedActor + 0x8b0u);
        if (mode == 2 || mode == 5) {
            return 1u;
        }
    }
    return 0u;
}

u32 checkLinkedActorReady_0249f46c(u8* self) {
    if (callU32(readU32(readPtr(self + 0xe8u) + 0x6dcu), self) == 0u) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 12>> linkBuf;
    u8* link = linkBuf.ptr()->data();
    resolveActorBaseLink(link, self + 0x610u, {0x10485cd8u, 0x10485cdcu, 0x100c4bf8u});

    const s32 cur = callS32(0x030e7854u, link);
    const s32 target = callS32(0x030e7914u, link);
    const bool ready = cur >= target;
    callVoid(0x031f9d70u, link, 2u);
    return ready ? 1u : 0u;
}

u8* getActorParentOrOwner_02af42ec(u8* actor) {
    const RttiEntry actorRtti{0x10485cd8u, 0x10485cdcu, 0x101a8f60u};
    if (((readU32(actor + 0x364u) >> 30u) & 1u) == 0u) {
        if (callU32(0x0378da88u, actor + 0x718u) == 0u) {
            return callPtr(0x03798774u, actor);
        }
        u8* target = callPtr(0x0378de50u, actor + 0x718u, 0u, 0u);
        if (checkActorRtti(target, actorRtti)) {
            return target;
        }
        return nullptr;
    }

    u8* owner = callPtr(0x0378af6cu, actor);
    if (checkActorRtti(owner, actorRtti)) {
        return owner;
    }
    return nullptr;
}

void applyActorColorParams_02523fa8(u8* self, u8* colorA, u8* colorB) {
    const u32 valA = readU32(colorA);
    const u32 valB = readU32(colorB);
    u8* actor = readPtr(self);

    if (!checkActorRtti(actor, {0x10486440u, 0x104864a4u, 0x100d66a0u})) {
        return;
    }
    if (callU32(readU32(readPtr(actor + 0xe8u) + 0x6acu), actor) != 0u) {
        return;
    }

    actor = readPtr(self);
    u8* model = readPtr(actor + 0xf4u);
    if (model != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> paramBuf;
        u8* p = paramBuf.ptr()->data();
        writeU32(p + 0x00u, valA);
        writeU32(p + 0x04u, 0xfu);
        callVoid(0x03487618u, model, p, p + 0x04u);
        actor = readPtr(self);
    }

    u8* matMgr = readPtr(actor + 0x3a0u);
    if (matMgr != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> keyStrBuf;
        writeSafeString(keyStrBuf.ptr()->data(), 0x100d66b0u);
        u8* matSet = callPtr(0x034bcbbcu, matMgr, keyStrBuf.ptr()->data());
        if (matSet != nullptr) {
            u8* target = readS32(matSet + 0x0cu) != 0 ? readPtr(readPtr(matSet + 0x14u)) : nullptr;
            if (target != nullptr) {
                botw::GuestLocal<std::array<u8, 8>> paramBuf;
                u8* p = paramBuf.ptr()->data();
                writeU32(p + 0x00u, valB);
                writeU32(p + 0x04u, 0xfu);
                callVoid(0x03487618u, target, p, p + 0x04u);
            }
        }
    }
}

} // namespace uking

BOTW_EXPORT(0x028d0eac, &uking::siteBossSpearAttackRootEnter_028d0eac);
BOTW_EXPORT(0x027109a8, &uking::updateFollowTargetBehavior_027109a8);
BOTW_EXPORT(0x02044e94, &uking::updateDualBoneAimAngles_02044e94);
BOTW_EXPORT(0x027f8da8, &uking::checkActorLinkArmedState_027f8da8);
BOTW_EXPORT(0x022209c0, &uking::forkStalEnemyGrabOwnPartEnter_022209c0);
BOTW_EXPORT(0x021f42b4, &uking::forkASTrgTurnGroundInit_021f42b4);
BOTW_EXPORT(0x0292595c, &uking::getActorLinkTargetPos_0292595c);
BOTW_EXPORT(0x027f41b0, &uking::selectTargetBehaviorState_027f41b0);
BOTW_EXPORT(0x023af16c, &uking::releaseInactiveLinkedActor_023af16c);
BOTW_EXPORT(0x02648e0c, &uking::triggerNamedLinkEvent_02648e0c);
BOTW_EXPORT(0x025600c0, &uking::dgnObjDlcCogWheel2Calc_025600c0);
BOTW_EXPORT(0x02648ae4, &uking::checkNamedLinkActive_02648ae4);
BOTW_EXPORT(0x02928aa4, &uking::getNamedLinkTargetPos_02928aa4);
BOTW_EXPORT(0x02949fc0, &uking::updateLinkedFollowTarget_02949fc0);
BOTW_EXPORT(0x02241854, &uking::resolveIndexedNamedLink_02241854);
BOTW_EXPORT(0x028a6a4c, &uking::checkSiteBossLineOfSight_028a6a4c);
BOTW_EXPORT(0x0249f46c, &uking::checkLinkedActorReady_0249f46c);
BOTW_EXPORT(0x02af42ec, &uking::getActorParentOrOwner_02af42ec);
BOTW_EXPORT(0x02523fa8, &uking::applyActorColorParams_02523fa8);
