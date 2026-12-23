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
[[maybe_unused]] constexpr u32 kFixedSafeStringVtable = 0x10263950u;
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

[[maybe_unused]] inline s16 readS16(const u8* ptr) {
    return static_cast<s16>(*reinterpret_cast<const be<s16>*>(ptr));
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

[[maybe_unused]] inline void copyVec3(u8* dst, const u8* src) {
    writeU32(dst + 0x00u, readU32(src + 0x00u));
    writeU32(dst + 0x04u, readU32(src + 0x04u));
    writeU32(dst + 0x08u, readU32(src + 0x08u));
}

[[maybe_unused]] inline void copyGuestVec3(u8* dst, u32 srcAddr) {
    writeU32(dst + 0x00u, readGuestU32(srcAddr + 0x00u));
    writeU32(dst + 0x04u, readGuestU32(srcAddr + 0x04u));
    writeU32(dst + 0x08u, readGuestU32(srcAddr + 0x08u));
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

[[maybe_unused]] inline void sendPairedStringMsg(u8* self, u32 ctorAddr, u32 dtorAddr, u32 strAAddr,
                                                 u32 strBAddr, u32 msgAddr) {
    botw::GuestLocal<std::array<u8, 0x694>> localBuf;
    u8* buf = localBuf.ptr()->data();
    u8* strA = buf + 0x00u;
    u8* strB = buf + 0x08u;
    u8* arr = buf + 0x10u;

    callVoid(0x0420cbd8u, arr, 0x20u, 0x34u, ctorAddr);
    writeU32(buf + 0x690u, 0u);
    writeSafeString(strA, strAAddr);
    writeSafeString(strB, strBAddr);
    callVoid(readGuestU32(0x1026392cu), strA);
    callVoid(0x030ec604u, arr, readPtr(strA), strB, 0u, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(msgAddr), arr);
    callVoid(0x0420cd64u, arr, 0x20u, 0x34u, dtorAddr, 0u, 0u);
}

[[maybe_unused]] inline void sendSelfStringMsg(u8* self, u32 strAddr, u32 vtableOffset,
                                               u32 ctorAddr, u32 dtorAddr) {
    botw::GuestLocal<std::array<u8, 0x68c>> localBuf;
    u8* buf = localBuf.ptr()->data();
    u8* str = buf + 0x00u;
    u8* arr = buf + 0x08u;

    callVoid(0x0420cbd8u, arr, 0x20u, 0x34u, ctorAddr);
    writeU32(buf + 0x688u, 0u);
    writeSafeString(str, strAddr);
    callVoid(0x030ec7dcu, arr, readPtr(self + 0x2cu), str, 0xffffffffu);
    u8* msgName = callPtr(readU32(readPtr(self + 0x0cu) + vtableOffset), self);
    callVoid(0x037b8284u, self, msgName, arr);
    callVoid(0x0420cd64u, arr, 0x20u, 0x34u, dtorAddr, 0u, 0u);
}

[[maybe_unused]] inline u32 queryEntryWithInfo(u8* self, u8* strObj, u32 queryFnAddr) {
    u8* mgr = readGuestPtr(0x1046ca84u);
    if (mgr != nullptr) {
        botw::GuestLocal<std::array<u8, 8>> keyBuf;
        callVoid(0x0396bd98u, keyBuf.ptr()->data());
        callVoid(readU32(readPtr(strObj + 0x04u) + 0x1cu), strObj);
        if (callU32(0x0310e564u, mgr, keyBuf.ptr()->data(), readPtr(strObj), 1u) != 0u) {
            botw::GuestLocal<std::array<u8, 0x34>> infoBuf;
            u8* info = infoBuf.ptr()->data();
            const u32 initFloat = readGuestU32(0x100c4f94u);
            writeU32(info + 0x00u, 0u);
            writeU32(info + 0x04u, 0u);
            writeU32(info + 0x08u, 0u);
            writeU32(info + 0x0cu, 0u);
            *(info + 0x10u) = 0u;
            writeU32(info + 0x14u, 0u);
            writeU32(info + 0x18u, 0u);
            writeU32(info + 0x1cu, initFloat);
            writeU32(info + 0x20u, initFloat);
            *(info + 0x24u) = 0u;
            *(info + 0x25u) = 0u;
            writeU32(info + 0x28u, initFloat);
            writeU32(info + 0x2cu, initFloat);
            *(info + 0x30u) = 0u;
            *(info + 0x31u) = 0u;
            if (callU32(queryFnAddr, info, strObj) != 0u &&
                callU32(0x0249d5b4u, info, 1u, strObj) != 0u) {
                return callU32(0x0249d6ccu, self, info);
            }
        }
    }
    return 0u;
}

[[maybe_unused]] inline void updateActorGauge(u8* self, u32 ptrOffset, u32 tagStrAddr,
                                              u32 biasDoubleAddr, u32 zAddr) {
    u8* actor = readPtr(self);
    if (readGuestU32(0x104867bcu) == 0u) {
        writeGuestU32(0x104867bcu, 1u);
        writeGuestU32(0x104867b8u, tagStrAddr);
    }
    if (actor != nullptr && callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor) != 0u &&
        actor != nullptr) {
        const u32 rawVal = callU32(0x02001e54u, actor + 0xa84u, readF32(readPtr(self + ptrOffset)));
        const f32 val = ppcS32BiasToF32(rawVal, biasDoubleAddr);
        writeF32(actor + 0x9f4u, val);
        writeF32(actor + 0x9f8u, val);
        writeU32(actor + 0x9fcu, readGuestU32(zAddr));
    }
}

[[maybe_unused]] inline u8* getLinkedActorIfAlive(u8* self, u32 handleOffset, u32 nameAddr) {
    if (callU32(0x0378da88u, self + handleOffset) == 0u) {
        return callPtr(0x02af8660u, self);
    }
    u8* actor = callPtr(0x0378de50u, self + handleOffset, 0u, 0u);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, nameAddr);
    }
    if (actor == nullptr || callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor) == 0u) {
        return nullptr;
    }
    return actor;
}

} // namespace

namespace uking {

void applyAttack022e6250(u8* self) {
    u8* actor = readPtr(self);
    u8* atkMgr = callPtr(0x02c199c0u, actor);
    u8* vtable = readPtr(self + 0x0cu);
    s32 power = callS32(0x02b71800u, actor);
    if (power < 1) {
        power = 1;
    }
    const u8* paramPack = readPtr(readPtr(actor + 0x39cu) + 0x78u);
    const u8* entries = readPtr(paramPack + 0x244u);
    if (readU32(paramPack + 0x240u) > 8u) {
        entries += 8u * 4u;
    }
    const u8* entry = readPtr(entries);
    const u32 atkType = callU32(readU32(vtable + 0x104u), self);
    callVoid(0x02c14f90u, atkMgr, atkType, 0x4001u, static_cast<u32>(power), readU32(entry + 0x3cu),
             0u, 1u, 0xffffffffu, readGuestF32(0x10079ef0u), 0u, 1u, 0xffffffffu);

    botw::GuestLocal<std::array<u8, 8>> strBuf;
    writeSafeString(strBuf.ptr()->data(), readGuestU32(0x10463098u));
    callVoid(0x02c19ac4u, actor, strBuf.ptr()->data(), actor + 0x1f8u);
}

void updateBoneTransform020148dc(u8* self, u8* holder) {
    botw::GuestLocal<std::array<u8, 12>> vecBuf;
    botw::GuestLocal<std::array<u8, 52>> matBuf;
    copyGuestVec3(vecBuf.ptr()->data(), 0x10549e00u);

    const s32 boneIdx = readS16(self + 0x18u);
    u8* entry = nullptr;
    if (static_cast<u32>(boneIdx) < readU32(holder + 0x1cu)) {
        entry = readPtr(readPtr(holder + 0x24u) + static_cast<u32>(boneIdx) * 4u);
    }
    u8* bone = readPtr(entry);
    callVoid(readU32(readPtr(bone + 0x74u) + 0x64u), bone, matBuf.ptr()->data(),
             vecBuf.ptr()->data(), static_cast<u32>(readS16(self + 0x1au)));
    if (*(self + 0xb0u) == 0u) {
        callVoid(0x03c6fe5cu, self + 0xb4u, matBuf.ptr()->data());
    }
    callVoid(0x020147c0u, self + 0xe4u, self + 0xe4u, matBuf.ptr()->data(), readF32(self + 0x114u));
    callVoid(0x03985fc0u, holder, self + 0x18u, self + 0xe4u, vecBuf.ptr()->data());
    callVoid(0x02b1d43cu, self, holder);
}

void enterTimerAction029dabbc(u8* self) {
    callVoid(0x02b565d0u, self + 0x28u, readPtr(self), static_cast<u32>(*(readPtr(self + 0x1cu))));

    botw::GuestLocal<std::array<u8, 0x4c>> strBuf;
    u8* buf = strBuf.ptr()->data();
    *(self + 0xd4u) = *(readPtr(self + 0x18u));
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, kFixedSafeStringVtable);
    writeU32(buf + 0x08u, 0x40u);
    callVoid(0x030b0fbcu, buf);
    *(readPtr(buf + 0x00u)) = readGuestU8(0x10263a00u);
    writeU32(buf + 0x04u, 0x10182588u);
    callVoid(readU32(readPtr(self + 0x10u) + 0x74u), self, buf);

    const f32 duration = ppcS32BiasToF32(readU32(readPtr(self + 0x14u)), 0x101825c0u);
    callVoid(0x02b56960u, self + 0x28u, buf, duration);
}

void appendSuffixAndDispatch02a16560(u8* self, u8* strObj, u32 tagId, u32 flags) {
    botw::GuestLocal<std::array<u8, 0x4c>> bufLocal;
    botw::GuestLocal<std::array<u8, 8>> outStrLocal;
    u8* buf = bufLocal.ptr()->data();

    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, 0u);
    writeU32(buf + 0x08u, 0x40u);
    *(buf + 0x0cu) = readGuestU8(0x10263a00u);
    callVoid(readU32(readPtr(strObj + 0x04u) + 0x1cu), strObj);
    callVoid(0x030b19b4u, buf, readPtr(strObj), 0xffffffffu);
    callVoid(0x030b1ee0u, buf, guestPtr(0x10187480u), 0xffffffffu);

    u8* outStr = outStrLocal.ptr()->data();
    writePtr(outStr + 0x00u, readPtr(buf + 0x00u));
    writeU32(outStr + 0x04u, kSafeStringVtable);
    callVoid(0x02a15e44u, self, 3u, outStr, tagId, flags);
}

void enterChemicalAttack02140484(u8* self) {
    callVoid(0x0213ee8cu, self);
    const u8* actor = readPtr(self);
    writeU32(self + 0x5cu, readU32(actor + 0x204u));
    writeU32(self + 0x60u, readU32(actor + 0x214u));
    writeU32(self + 0x64u, readU32(actor + 0x224u));
    writeU32(self + 0x68u, readGuestU32(0x1002b818u));

    if (readS32(readPtr(self + 0x58u)) < 0) {
        *(self + 0x78u) = 0u;
    } else {
        const f32 val = callF32(readU32(readPtr(self + 0x0cu) + 0x144u), self);
        writeF32(self + 0x6cu, val);
        *(self + 0x78u) = 1u;
        writeF32(self + 0x70u, val);
        writeU32(self + 0x74u, readGuestU32(0x1002b81cu));
    }
}

void calcSwitchWindHit02917610(u8* self) {
    u8* actor = readPtr(self);
    const u8* fPtr = readPtr(self + 0x20u);
    *(self + 0x28u) = 0u;
    *(self + 0x29u) = 0u;

    u8* mgr = readGuestPtr(0x1047c258u);
    const u32 coreId = callU32(kOSGetCoreIdAddr);
    const u32 idx = readGuestU32(0x1054aba0u + coreId * 4u);
    u8* slot = mgr + 0xc0u;
    if (idx < 3u) {
        slot += idx * 4u;
    }
    const u32 hitRes = callU32(0x02034490u, self + 0x24u, readF32(fPtr), readF32(readPtr(slot)));
    *(self + 0x28u) = static_cast<u8>(hitRes);

    u8* sub = callPtr(readU32(readPtr(actor + 0xe8u) + 0x30cu), actor);
    if (sub != nullptr) {
        *(self + 0x29u) = static_cast<u8>((readU16(sub + 0x84u) >> 13u) & 1u);
    }
    callVoid(0x029129e8u, self);
}

void dispatchParam02af421c(u8* self, u32 param1, u32 param2, u32 param3, u32 param4, u32 param5) {
    u8* target = readPtr(self + 0x70cu);
    if (target == nullptr) {
        callVoid(0x03799680u, self, param1, param2, 0u, 0u, param4, 0xffffffffu, param3, param5);
        return;
    }
    botw::GuestLocal<std::array<u8, 30>> localBuf;
    u8* buf = localBuf.ptr()->data();
    u8* posBuf = buf + 0x00u;
    u8* rotBuf = buf + 0x0cu;
    callVoid(0x02af4190u, posBuf, param1, param2, 0u, 0u, 0u);
    callVoid(readU32(readPtr(target) + 0x0cu), target, posBuf);
    callVoid(0x03799680u, self, posBuf, rotBuf, static_cast<u32>(*(buf + 0x1cu)),
             static_cast<u32>(*(buf + 0x1du)), param4, 0xffffffffu, param3, param5);
}

void sendMessage027ad098(u8* self) {
    sendPairedStringMsg(self, 0x027b0760u, 0x027b07fcu, 0x1012fb60u, 0x1012fb68u, 0x1012fb70u);
}

void sendMessage027cdb60(u8* self) {
    sendPairedStringMsg(self, 0x027d01e4u, 0x027d0280u, 0x10132d14u, 0x10132d1cu, 0x10132d24u);
}

void sendMessage027d3f90(u8* self) {
    sendPairedStringMsg(self, 0x027d5fe8u, 0x027d6084u, 0x1013356cu, 0x10133574u, 0x1013357cu);
}

void sendMessage028bcf4c(u8* self) {
    sendPairedStringMsg(self, 0x028bdf64u, 0x028be000u, 0x10156ebcu, 0x10156ed4u, 0x10156eacu);
}

void enterState026848c8(u8* self) {
    const f32 val = ppcS32BiasToF32(readU32(readPtr(self + 0x168u)), 0x10108c08u);
    writeF32(self + 0x1a0u, val);
    writeF32(self + 0x1a4u, val);
    writeU32(self + 0x1a8u, readGuestU32(0x10108c04u));

    callVoid(readU32(readPtr(self + 0x0cu) + 0x174u), self, self + 0x194u);
    if (callU32(0x02683440u, self) == 0u) {
        callVoid(0x02684820u, self);
        return;
    }
    const f32 spd = callF32(0x02950a18u, readPtr(self));
    writeF32(self + 0x1acu, spd);
    callVoid(0x026833d8u, self);
    callVoid(0x026a5538u, self);
}

void sendMessage0281c67c(u8* self) {
    botw::GuestLocal<std::array<u8, 0x698>> localBuf;
    u8* buf = localBuf.ptr()->data();
    u8* str = buf + 0x00u;
    u8* valBuf = buf + 0x08u;
    u8* arr = buf + 0x14u;

    callVoid(0x0420cbd8u, arr, 0x20u, 0x34u, 0x0281cc1cu);
    writeU32(buf + 0x694u, 0u);
    callVoid(readU32(readPtr(self + 0x0cu) + 0x134u), self, valBuf);
    writeSafeString(str, 0x1013e114u);
    callVoid(0x030ec7dcu, arr, valBuf, str, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x1013e10cu), arr);
    callVoid(0x0420cd64u, arr, 0x20u, 0x34u, 0x0281ccb8u, 0u, 0u);
}

void setFormatMessage02014034(u8* self, u8* target) {
    (void)self;
    if (target == nullptr) {
        return;
    }
    botw::GuestLocal<std::array<u8, 0xa8>> localBuf;
    u8* buf = localBuf.ptr()->data();
    u8* msgHeader = buf + 0x00u;
    u8* msgStr = buf + 0x04u;
    u8* fmtArgStr = buf + 0x10u;
    u8* formatted = buf + 0x18u;

    writeSafeString(fmtArgStr, 0x100036ccu);
    callVoid(readGuestU32(0x1026392cu), fmtArgStr);
    callVoid(0x02016d50u, formatted, guestPtr(0x100036b8u), readPtr(fmtArgStr));

    *(msgHeader + 0x00u) = 1u;
    writeSafeString(msgStr, 0x10263a00u);
    writeU32(msgStr + 0x08u, 0u);
    callVoid(0x030b0cb8u, msgStr, formatted);
    writeU32(msgStr + 0x08u, 0u);
    *(msgHeader + 0x00u) = 1u;
    callVoid(0x034f2998u, target, msgHeader);
}

void sendMessage0254dc74(u8* self) {
    sendSelfStringMsg(self, 0x100dc9b8u, 0x11cu, 0x0254e354u, 0x0254e3f0u);
}

void sendMessage0254dd2c(u8* self) {
    sendSelfStringMsg(self, 0x100dc9c4u, 0x114u, 0x0254e354u, 0x0254e3f0u);
}

u32 queryNav02654f08(u8* self, u8* outPos) {
    u8* actor = readPtr(self);
    u8* nav = callPtr(readU32(readPtr(actor + 0xe8u) + 0x16cu), actor);
    if (nav == nullptr) {
        return 0u;
    }
    const f32 dist = callF32(0x02654b98u, self);
    botw::GuestLocal<std::array<u8, 12>> navPosBuf;
    u8* navPos = navPosBuf.ptr()->data();
    callVoid(0x034677b0u, nav, navPos, outPos, readPtr(self + 0x3cu), dist);
    const u32 result = callU32(0x03473414u, navPos);
    callVoid(0x0347339cu, navPos, 2u);
    return result;
}

u32 calcDist027803c0(u8* self, u8* outDist) {
    u8* actor = readPtr(self);
    u8* nav = callPtr(readU32(readPtr(actor + 0xe8u) + 0x16cu), actor);
    if (nav == nullptr) {
        return 0u;
    }
    const f32 base = callF32(0x02b6bce4u, actor, readU32(readPtr(self + 0x238u)));
    const f32 prod = readF32(nav + 0x25cu) * readF32(nav + 0x260u);
    const f32 selected = ((prod - base) >= 0.0f) ? prod : base;
    writeF32(outDist, selected + readF32(readPtr(self + 0x23cu)));
    return 1u;
}

void sendMessageWithPos02590db4(u8* self) {
    updateActorGauge(self, 0x24u, 0x100e7b00u, 0x100e7ba0u, 0x100e7ba8u);

    const u8* vecPtr = readPtr(self + 0x28u);
    botw::GuestLocal<std::array<u8, 0x6a0>> localBuf;
    u8* buf = localBuf.ptr()->data();
    u8* str = buf + 0x00u;
    u8* vec = buf + 0x08u;
    u8* arr = buf + 0x14u;

    copyVec3(vec, vecPtr);
    callVoid(0x0420cbd8u, arr, 0x20u, 0x34u, 0x0259134cu);
    writeU32(buf + 0x698u, 0u);
    writeSafeString(str, 0x100e7bb4u);
    callVoid(0x030ec7dcu, arr, vec, str, 0xffffffffu);
    callVoid(0x037b8284u, self, guestPtr(0x100e7bacu), arr);
    callVoid(0x0420cd64u, arr, 0x20u, 0x34u, 0x025913e8u, 0u, 0u);
}

void sendPlayerAndTargetPos0281c74c(u8* self) {
    u8* target = readPtr(readPtr(self + 0x20u));
    if (readGuestU32(0x10486fbcu) == 0u) {
        writeGuestU32(0x10486fbcu, 1u);
        writeGuestU32(0x1048712cu, 0x1013e068u);
    }
    if (target != nullptr && callU32(readU32(readPtr(target) + 0x0cu), target) != 0u &&
        target != nullptr) {
        botw::GuestLocal<std::array<u8, 0x69c>> localBuf;
        u8* buf = localBuf.ptr()->data();
        u8* str = buf + 0x00u;
        u8* vec = buf + 0x08u;
        u8* arr = buf + 0x14u;

        callVoid(0x0420cbd8u, arr, 0x20u, 0x34u, 0x0281cc1cu);
        writeU32(buf + 0x694u, 0u);
        copyGuestVec3(vec, 0x10549dd0u);
        u8* actor = readPtr(self);
        const u32 idx = callU32(0x02b482e0u, target, actor);
        callVoid(0x02b48f70u, target, vec, idx);
        writeSafeString(str, 0x1013e138u);
        u8* playerPos = callPtr(0x02b62a40u);
        callVoid(0x030ec7dcu, arr, playerPos, str, 0xffffffffu);
        writeSafeString(str, 0x1013e144u);
        callVoid(0x030ec7dcu, arr, vec, str, 0xffffffffu);
        callVoid(0x037b8284u, self, guestPtr(0x1013e154u), arr);
        callVoid(0x0420cd64u, arr, 0x20u, 0x34u, 0x0281ccb8u, 0u, 0u);
    }
}

void playExpr029e1ea0(u8* self, u8* target, u8* outStr, u32 mode, u32 subFlags) {
    const u8 nul = readGuestU8(0x10263a00u);
    if (*readPtr(self + 0x18u) != nul) {
        botw::GuestLocal<std::array<u8, 0xe0>> localBuf;
        u8* buf = localBuf.ptr()->data();
        u8* nameBuf = buf + 0x00u;
        u8* fixedStr = buf + 0x20u;
        u8* scratchA = buf + 0xacu;
        u8* scratchB = buf + 0xc0u;

        writePtr(fixedStr + 0x00u, fixedStr + 0x0cu);
        writeU32(fixedStr + 0x04u, kFixedSafeStringVtable);
        writeU32(fixedStr + 0x08u, 0x80u);
        callVoid(0x030b0fbcu, fixedStr);
        *(readPtr(fixedStr + 0x00u)) = nul;
        writeU32(fixedStr + 0x04u, 0x10183d80u);
        callVoid(readU32(readPtr(self + 0x1cu) + 0x1cu), self + 0x18u);

        u8* suffix = readPtr(self + 0x18u);
        u8* tmpA = callPtr(0x030afd4cu, scratchA, fixedStr);
        u8* tmpB = callPtr(0x030afc14u, tmpA, guestPtr(0x10183e24u));
        u8* expr = callPtr(0x030afc14u, tmpB, suffix);
        if (callU32(0x030af5b4u, expr, nameBuf) != 0u) {
            u8* strPtr = (*nameBuf != 0u) ? nameBuf : nullptr;
            callVoid(0x030b0814u, outStr, strPtr, readU32(expr + 0x04u));
        }
        callVoid(0x030af868u, expr);
        callVoid(0x030af204u, scratchB, 0u);
        if (callU32(0x0370d704u, target, fixedStr) != 0u) {
            callVoid(0x0370dcf8u, target, fixedStr, mode, subFlags, 1u, readGuestF32(0x10183e20u));
            return;
        }
    }
    callVoid(0x0370dcf8u, target, outStr, mode, subFlags, 1u, readGuestF32(0x10183e20u));
}

void updateGuardianBattle026815c0(u8* self) {
    botw::GuestLocal<std::array<u8, 12>> localArgs;
    u8* buf = localArgs.ptr()->data();
    u8* outA = buf + 0x00u;
    u8* outB = buf + 0x04u;
    u8* outC = buf + 0x08u;
    writeU32(outC, 0xffffffffu);
    callVoid(0x02b32b50u, readPtr(self), outB, outA, outC);

    if (*readPtr(self + 0x84u) == 0u) {
        if (callU32(0x0267f888u, self, readU32(outB)) == 0u) {
            if (callU32(0x0267f888u, self, readU32(outA)) == 0u) {
                callVoid(0x02596b9cu, self);
                callVoid(readU32(readPtr(self + 0x0cu) + 0x12cu), self);
                return;
            }
            *(self + 0xa5u) = 0u;
            callVoid(0x0267e3d4u, self);
            callVoid(0x0267e42cu, self, readU32(readPtr(self + 0x6cu)));
            callVoid(0x0267e42cu, self, readU32(readPtr(self + 0x70u)));
            callVoid(0x0267e42cu, self, readU32(readPtr(self + 0x74u)));
            callVoid(0x02680294u, self, readU32(outB), readU32(outA), readU32(outC), 1u);
            if (*(self + 0xa5u) == 0u) {
                callVoid(0x02680720u, self, readU32(outA));
                return;
            }
            callVoid(0x02680664u, self, readU32(outA));
            return;
        }
        *(self + 0xa5u) = 0u;
    }
    callVoid(0x0259766cu, self);
}

u32 tryStartAction027f6cf4(u8* self) {
    if (*(self + 0x218u) != 0u) {
        return 0u;
    }
    const u8* sub = callPtr(0x027f6b70u, self, 1u);
    if (sub == nullptr) {
        return 0u;
    }
    botw::GuestLocal<std::array<u8, 28>> queryBuf;
    u8* buf = queryBuf.ptr()->data();
    const u32 defaultFloat = readGuestU32(0x10138d58u);
    writeU32(buf + 0x00u, 0x10138cd8u);
    writeU32(buf + 0x04u, defaultFloat);
    writeU32(buf + 0x08u, defaultFloat);
    writeU32(buf + 0x0cu, defaultFloat);
    writeU32(buf + 0x10u, defaultFloat);
    writeU32(buf + 0x14u, defaultFloat);
    writeU32(buf + 0x18u, defaultFloat);

    u8* target = readPtr(readPtr(self + 0x70u) + 0x1c8u);
    if (target != nullptr) {
        callVoid(readU32(readPtr(target + 0x38u) + 0x24u), target, buf);
    }
    const f32 scaled = readF32(buf + 0x04u) * readGuestF32(0x1013917cu);
    if (!(readF32(sub + 0x9cu) > scaled)) {
        writeU32(self + 0x74u, readU32(sub + 0x58u));
        const u32 valA = readGuestU32(0x10138d74u);
        writeU32(self + 0x78u, readU32(sub + 0x68u));
        const u32 valB = readGuestU32(0x10138d78u);
        const u32 valC = readU32(sub + 0x78u);
        writeU32(self + 0x88u, 0u);
        writeU32(self + 0xe0u, valB);
        writeU32(self + 0x90u, 0u);
        writeU32(self + 0x8cu, 8u);
        writeU32(self + 0xd8u, valA);
        writeU32(self + 0x7cu, valC);
        writeU32(self + 0xdcu, valA);
        writeU32(self + 0x84u, 3u);
        writeU32(self + 0x94u, 0u);
        return 1u;
    }
    return 0u;
}

u32 queryActorEntry0249da5c(u8* self, u8* strObj) {
    return queryEntryWithInfo(self, strObj, 0x0249ce18u);
}

u32 queryActorEntry0249dcb8(u8* self, u8* strObj) {
    return queryEntryWithInfo(self, strObj, 0x0249d3b4u);
}

void getModelCenter024a02b8(u8* self, u8* outPos) {
    u8* model = readPtr(self + 0xf4u);
    if (readGuestU32(0x10486ce0u) == 0u) {
        writeGuestU32(0x10486ce0u, 1u);
        writeGuestU32(0x10486cdcu, 0x100c4d28u);
    }
    if (model == nullptr || callU32(readU32(readPtr(model + 0x0cu) + 0x14u), model) == 0u ||
        model == nullptr) {
        botw::GuestLocal<std::array<u8, 24>> boxBuf;
        u8* box = boxBuf.ptr()->data();
        const u32 minVal = readGuestU32(0x100c4ff4u);
        const u32 maxVal = readGuestU32(0x100c4ff8u);
        writeU32(box + 0x00u, minVal);
        writeU32(box + 0x04u, minVal);
        writeU32(box + 0x08u, minVal);
        writeU32(box + 0x0cu, maxVal);
        writeU32(box + 0x10u, maxVal);
        writeU32(box + 0x14u, maxVal);
        callVoid(0x0348c6c4u, model, box);

        const f32 half = readGuestF32(0x100c4ffcu);
        const f32 x = (readF32(box + 0x00u) + readF32(box + 0x0cu)) * half;
        const f32 y = (readF32(box + 0x04u) + readF32(box + 0x10u)) * half;
        writeF32(outPos + 0x04u, y);
        writeF32(outPos + 0x00u, x);
        writeU32(outPos + 0x08u, readU32(box + 0x14u));
    } else {
        botw::GuestLocal<std::array<u8, 24>> posLocal;
        u8* tmpA = posLocal.ptr()->data();
        u8* tmpB = tmpA + 0x0cu;
        callVoid(0x03491488u, model, tmpA, tmpB);
        writeU32(outPos + 0x08u, readU32(tmpB + 0x08u));
        writeU32(outPos + 0x04u, readU32(tmpB + 0x04u));
        writeU32(outPos + 0x00u, readU32(tmpB + 0x00u));
    }
}

void updateStateFlag023b5cc8(u8* self) {
    if (*readPtr(self + 0x10u) != readGuestU8(0x10263a00u)) {
        callVoid(readU32(readPtr(self + 0x14u) + 0x1cu), self + 0x10u);
        callVoid(0x037946f0u, self, readPtr(self + 0x10u), 0u, 0u, 0u, readGuestF32(0x1009e8b8u));
    }
    const u32 mode = readU32(readPtr(self + 0x18u));
    if (mode == 0u) {
        copyGuestVec3(self + 0x20u, 0x10549ddcu);
        *(self + 0x0bu) = static_cast<u8>(*(self + 0x0bu) | 4u);
    } else if (mode == 1u) {
        copyGuestVec3(self + 0x20u, 0x10549de8u);
        *(self + 0x0bu) = static_cast<u8>(*(self + 0x0bu) | 4u);
    } else if (mode == 2u) {
        copyGuestVec3(self + 0x20u, 0x10549df4u);
        *(self + 0x0bu) = static_cast<u8>(*(self + 0x0bu) | 4u);
    } else {
        *(self + 0x0bu) = static_cast<u8>(*(self + 0x0bu) | 4u);
    }
}

u32 setupHandleAndCall0200322c(u8* self, u8* nameStr, u32 optionVal) {
    u8* sub = readPtr(self + 0x3a0u);
    if (sub != nullptr) {
        callVoid(0x034bf948u, sub);
    }
    if (callU32(0x020031b0u, self) != 0u) {
        botw::GuestLocal<std::array<u8, 20>> localBuf;
        u8* buf = localBuf.ptr()->data();
        u8* vec = buf + 0x00u;
        u8* str = buf + 0x0cu;
        writeSafeString(str, 0x10001274u);
        u8* handle = callPtr(0x03be3d94u, str, nameStr);
        writePtr(self + 0x878u, handle);
        if (handle != nullptr) {
            *(handle + 0x68u) = static_cast<u8>(*(handle + 0x68u) & 0xfeu);
            u8* cur = readPtr(self + 0x878u);
            *(cur + 0x68u) = static_cast<u8>(*(cur + 0x68u) & 0xfdu);
            writeU32(vec + 0x00u, readU32(self + 0x204u));
            writeU32(vec + 0x04u, readU32(self + 0x214u));
            writeU32(vec + 0x08u, readU32(self + 0x224u));
            callVoid(0x03be18b8u, readPtr(self + 0x878u), vec);
        }
    }
    u32 result = 0u;
    if (callU32(readU32(readPtr(self + 0xe8u) + 0x4ecu), self, nameStr) != 0u) {
        result = callU32(0x02af49f4u, self, nameStr, optionVal);
    }
    return result;
}

void updateTimerAction021c9c90(u8* self) {
    u8* mgr = readGuestPtr(0x1047c258u);
    const u8* fPtr = readPtr(self + 0x10u);
    const u32 coreId = callU32(0x020077c4u);
    const u32 idx = readGuestU32(0x1054aba0u + coreId * 4u);
    u8* slot = mgr + 0xc0u;
    if (idx < 3u) {
        slot += idx * 4u;
    }
    const u32 hit = callU32(0x02034490u, self + 0x1cu, readF32(fPtr), readF32(readPtr(slot)));
    if (callU32(0x021c9bf8u, self) == 0u) {
        if (static_cast<u8>(hit) != 0u) {
            callVoid(0x030ea2e0u, self);
        }
        return;
    }
    if (*readPtr(self + 0x14u) != readGuestU8(0x10263a00u)) {
        callVoid(readU32(readPtr(self + 0x18u) + 0x1cu), self + 0x14u);
        callVoid(0x0383e968u, readPtr(self), readPtr(self + 0x14u), 2u, 0u);
    }
    callVoid(0x030ea2ccu, self);
}

void setupAttackBody02846dbc(u8* self) {
    u8* actor = readPtr(self);
    u8* keyObj = callPtr(0x02c1960cu);
    callVoid(readU32(readPtr(keyObj + 0x04u) + 0x1cu), keyObj);
    u8* body = callPtr(0x037a7f44u, actor, readPtr(keyObj), guestPtr(0x10144310u));
    if (body != nullptr) {
        if (callU32(0x03485c18u, body) == 0u) {
            callVoid(0x03486cd4u, body, actor + 0x1f8u, 1u);
        }
        u8* atkMgr = callPtr(0x02c199c0u, actor);
        const u8* paramPack = readPtr(readPtr(actor + 0x39cu) + 0x78u);
        const u8* entriesA = readPtr(paramPack + 0x244u);
        if (readU32(paramPack + 0x240u) > 8u) {
            entriesA += 8u * 4u;
        }
        const u8* entriesB = readPtr(paramPack + 0x244u);
        if (readU32(paramPack + 0x240u) > 8u) {
            entriesB += 8u * 4u;
        }
        callVoid(0x02c14f90u, atkMgr, 1u, 0xcu, readU32(readPtr(entriesA) + 0x2cu),
                 readU32(readPtr(entriesB) + 0x3cu), 0u, 1u, 0xffffffffu, readGuestF32(0x101442c0u),
                 0u, 1u, 0xffffffffu);
        callVoid(0x02c199ecu, body, 0u);
    }
}

s32 processEntry029f2324(u8* self, u8* ctx) {
    if (readS16(self + 0x02u) >= 0) {
        writeU16(self + 0x06u, 0u);
        writePtr(self + 0x7238u, self + 0x7100u);
        u8* entry = self + 0x5cu;
        *(self + 0x0bu) = 0xffu;
        const s32 idx = readS16(self + 0x02u);
        if (static_cast<u32>(idx) < 0x100u) {
            entry += idx * 0x70;
        }
        if (*readPtr(entry) != readGuestU8(0x10263a00u)) {
            callVoid(0x030b0cb8u, self + 0x705cu, guestPtr(0x10549fecu));
            botw::GuestLocal<std::array<u8, 4>> outFlag;
            writeU16(outFlag.ptr()->data(), 0u);
            callVoid(readU32(readPtr(entry + 0x04u) + 0x1cu), entry);
            callVoid(0x029f9550u, ctx, self, readPtr(entry), outFlag.ptr()->data());
            if (*(self + 0x09u) != 0u) {
                *(self + 0x09u) = 0u;
                return readS16(self + 0x02u);
            }
        }
    }
    return -1;
}

u32 resetActorAndFlags02af740c(u8* self) {
    u8* actor = readPtr(self + 0x04u);
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, 0x101a8f60u);
        }
        if (callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor) != 0u && actor != nullptr) {
            botw::GuestLocal<std::array<u8, 8>> strBuf;
            writeSafeString(strBuf.ptr()->data(), 0x101a9194u);
            callVoid(0x030e3a98u, self, 1u, strBuf.ptr()->data());
            writeSafeString(strBuf.ptr()->data(), 0x101a9194u);
            callVoid(0x030e3a98u, self, 2u, strBuf.ptr()->data());
            return callU32(0x02c1b6c0u, actor, 0u);
        }
    }
    return 0u;
}

void enterFireBurn021d0b50(u8* self) {
    callVoid(0x021d05e0u, self);
    callVoid(0x021d0b00u, self, 0u);
    u8* actor = readPtr(self);
    u8* model = readPtr(actor + 0xf4u);
    u8* keyObj = callPtr(0x033a4318u);
    callVoid(readU32(readPtr(keyObj + 0x04u) + 0x1cu), keyObj);
    u8* body = callPtr(0x037a7f44u, actor, readPtr(keyObj), guestPtr(0x10046380u));
    u8* sub = readPtr(readPtr(self) + 0x3a0u);

    botw::GuestLocal<std::array<u8, 8>> flagBuf;
    u8* flagA = flagBuf.ptr()->data() + 0x00u;
    u8* flagB = flagBuf.ptr()->data() + 0x04u;
    writeU32(flagA, 1u);
    u8* res = callPtr(0x037fffe4u, readGuestPtr(0x1047c3d8u), 0u, flagA);
    if (sub != nullptr) {
        callVoid(0x034c44a4u, sub, res);
    }
    if (readU32(actor + 0x4fcu) != 0u && model != nullptr) {
        callVoid(0x03489294u, model, 1u);
    }
    if (body != nullptr) {
        callVoid(0x03487920u, body);
        writeU32(flagB, 1u);
        callVoid(0x0348792cu, body, flagB);
    }
}

void destroyObj02a2206c(u8* self, u32 deleteFlags) {
    if (self != nullptr) {
        u8* sub = readPtr(self + 0xd0u);
        writeU32(self + 0x04u, 0x10187bbcu);
        writeU32(self + 0x08u, 0x10187bd4u);
        writeU32(self + 0x1cu, 0u);
        writeU32(self + 0x00u, 0x10187ba4u);
        if (sub != nullptr) {
            callVoid(readU32(readPtr(sub + 0x0cu) + 0x0cu), sub, 3u);
            writeU32(self + 0xd0u, 0u);
        }
        u8* other = readPtr(self + 0xd4u);
        if (other != nullptr) {
            callVoid(0x034c9878u, other);
            writeU32(self + 0xd4u, 0u);
        }
        callVoid(0x0378da14u, self + 0xecu);
        callVoid(0x0378c734u, self + 0xe4u);
        callVoid(0x036267e8u, self + 0x58u, 2u);
        callVoid(0x0420cd64u, self + 0x34u, 3u, 0xcu, 0x02a25ed4u, 0u, 0u);
        writeU32(self + 0x04u, 0x10187a3cu);
        if ((deleteFlags & 1u) != 0u) {
            callVoid(0x0308e6d0u, self);
        }
    }
}

u32 checkParam024a1430(u8* self) {
    if (callU32(readU32(readPtr(self + 0xe8u) + 0x4ecu), self) == 0u ||
        callU32(0x024a1208u, self) != 0u) {
        return 1u;
    }
    botw::GuestLocal<std::array<u8, 0x4c>> strBuf;
    u8* buf = strBuf.ptr()->data();
    writePtr(buf + 0x00u, buf + 0x0cu);
    writeU32(buf + 0x04u, kFixedSafeStringVtable);
    writeU32(buf + 0x08u, 0x40u);
    callVoid(0x030b0fbcu, buf);
    *(readPtr(buf + 0x00u)) = readGuestU8(0x10263a00u);
    writeU32(buf + 0x04u, 0x100c4ae0u);
    if (callU32(0x024a1274u, self, buf) == 0u) {
        return 0u;
    }
    const u32 len = callU32(0x03072d38u, buf);
    return ((-len) & ~len) >> 31u;
}

u32 handleMessage024c5910(u8* self, u32 sender, s32 msgId) {
    if (callU32(0x025a0e1cu, self, sender, static_cast<u32>(msgId)) != 0u) {
        return 1u;
    }
    botw::GuestLocal<std::array<u8, 8>> strBuf;
    writeSafeString(strBuf.ptr()->data(), 0x100c823cu);
    if (callU32(0x037b82e8u, self, strBuf.ptr()->data()) != 0u && msgId == 0x14) {
        callVoid(readU32(readPtr(self + 0x0cu) + 0x13cu), self, 0u);
        return 1u;
    }
    return 0u;
}

void destroyObj029e5514(u8* self, u32 deleteFlags) {
    if (self != nullptr) {
        writeU32(self + 0x00u, 0x10184cb0u);
        writeU32(self + 0x04u, 0x10184cc8u);
        writeU32(self + 0x08u, 0x10184ce0u);
        callVoid(0x03425450u, readGuestPtr(0x1046f5e8u), guestPtr(0x104fbc50u));

        u8* sub = readPtr(self + 0xccu);
        if (sub != nullptr) {
            callVoid(readU32(readPtr(sub + 0x0cu) + 0x0cu), sub, 3u);
            writeU32(self + 0xccu, 0u);
        }
        u8* other = readPtr(self + 0xd0u);
        if (other != nullptr) {
            callVoid(0x034c9878u, other);
            writeU32(self + 0xd0u, 0u);
        }
        callVoid(0x030bb614u, self + 0x88u, 2u);
        callVoid(0x036267e8u, self + 0x1cu, 2u);
        writeU32(self + 0x04u, 0x101848e0u);
        if ((deleteFlags & 1u) != 0u) {
            callVoid(0x0308e6d0u, self);
        }
    }
}

u32 checkRange02afe89c(u8* self, u32 targetPos, u32 flags) {
    u8* actor = readPtr(self + 0x04u);
    if (actor != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, 0x101a9df8u);
        }
        if (callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor) != 0u && actor != nullptr) {
            return callS32(0x02afe550u, self, targetPos, flags) > 0x1b ? 1u : 0u;
        }
    }
    return 0u;
}

void updateFlag027fce20(u8* self) {
    u8* actor = readPtr(self);
    u8* sub = callPtr(readU32(readPtr(actor + 0xe8u) + 0x324u), actor);
    botw::GuestLocal<std::array<u8, 16>> strBuf;
    u8* strCheck = strBuf.ptr()->data() + 0x00u;
    u8* strArg = strBuf.ptr()->data() + 0x08u;

    if (sub != nullptr) {
        bool valid = false;
        writeSafeString(strCheck, 0x10139a04u);
        if (callU32(0x037b82e8u, self, strCheck) == 0u && callU32(0x032c6494u, sub) == 0u) {
            valid = true;
        }
        if (valid) {
            writeSafeString(strArg, 0x10139a0cu);
            callVoid(0x0339bd18u, actor, strArg);
            return;
        }
    }
    writeSafeString(strArg, 0x10139a0cu);
    callVoid(0x0339bd38u, actor, strArg);
}

void updateScopedActor029568d0(u8* scopedHandle, u32 modeVal, u32 posPtr, u32 rotPtr, u32 velPtr,
                               u32 angVelPtr) {
    u8* actor = callPtr(0x0378c87cu, scopedHandle);
    if (readGuestU32(0x10485cd8u) == 0u) {
        writeGuestU32(0x10485cd8u, 1u);
        writeGuestU32(0x10485cdcu, 0x1016d4b4u);
    }
    if (actor != nullptr && callU32(readU32(readPtr(actor + 0xe8u) + 0x0cu), actor) != 0u &&
        actor != nullptr) {
        callVoid(0x037989d8u, actor, posPtr, rotPtr, 0u);
        callVoid(0x03798b60u, actor, velPtr, angVelPtr);
        callVoid(0x03798bc8u, actor, 2u);
        callVoid(0x02951d5cu, actor, modeVal);
    }
    callVoid(0x0378c980u, scopedHandle);
}

u32 tryProcessEntry029f1da0(u8* self, u8* ctx) {
    if (*(self + 0x706bu) == 0u || *(readPtr(ctx + 0x08u) + 0x99u) != 1u) {
        *(self + 0x0bu) = 0xffu;
        *(self + 0x10u) = 0xffu;
        writeU16(self + 0x0eu, 0xffffu);
        const s16 prev = readS16(self);
        callVoid(readU32(readPtr(ctx + 0x04u) + 0x1cu), ctx);
        callVoid(0x029f9550u, readPtr(ctx + 0x08u), self, readPtr(ctx + 0x00u), ctx + 0x0eu);
        if (prev != readS16(self)) {
            *(ctx + 0x0du) = static_cast<u8>(*(ctx + 0x0du) + 1u);
            return 1u;
        }
    }
    return 0u;
}

u8* getLinkedActor02002bd0(u8* self) { return getLinkedActorIfAlive(self, 0x850u, 0x100011c0u); }

u8* getLinkedActor02004f70(u8* self) { return getLinkedActorIfAlive(self, 0x7ccu, 0x10001a9cu); }

void triggerEffect02368e84(u8* self) {
    if (*(self + 0xacu) == 0u) {
        if (*readPtr(self + 0x14u) != readGuestU8(0x10263a00u)) {
            callVoid(readU32(readPtr(self + 0x18u) + 0x1cu), self + 0x14u);
            callVoid(0x0383e968u, readPtr(self), readPtr(self + 0x14u), 1u, 0u);
            u8* mgr = readGuestPtr(0x1046dd70u);
            if (mgr != nullptr && readPtr(mgr + 0x54u) != nullptr) {
                u8* actor = readPtr(self);
                botw::GuestLocal<std::array<u8, 12>> posBuf;
                u8* pos = posBuf.ptr()->data();
                writeU32(pos + 0x00u, readU32(actor + 0x204u));
                writeU32(pos + 0x04u, readU32(actor + 0x214u));
                writeU32(pos + 0x08u, readU32(actor + 0x224u));
                callVoid(0x03376c94u, readPtr(mgr + 0x54u), actor, pos);
            }
        }
        *(self + 0xacu) = 1u;
    }
}

void updateGauge0276da6c(u8* self) {
    updateActorGauge(self, 0x38u, 0x10129800u, 0x10129818u, 0x10129814u);
}

u32 onMessage02901f08(u8* self, u8* msg) {
    const u8* info = callPtr(readU32(readPtr(msg) + 0x24u), msg);
    if (readU32(info) == 0x03000003u) {
        botw::GuestLocal<std::array<u8, 16>> strBuf;
        u8* strA = strBuf.ptr()->data() + 0x00u;
        u8* strB = strBuf.ptr()->data() + 0x08u;

        bool matched = true;
        writeSafeString(strA, 0x1015fb10u);
        if (callU32(0x037b82e8u, self, strA) == 0u) {
            writeSafeString(strB, 0x1015fb20u);
            if (callU32(0x037b82e8u, self, strB) == 0u) {
                matched = false;
            }
        }
        if (matched) {
            *(self + 0x3cu) = 0u;
        }
    }
    return 0u;
}

void updateGauge0290a7a0(u8* self) {
    updateActorGauge(self, 0x28u, 0x10161618u, 0x10161628u, 0x10161630u);
}

void clearAction028216d4(u8* self) {
    const u32 mode = readU32(self + 0x80u);
    if (mode == 3u) {
        *(self + 0xe4u) = static_cast<u8>(*(self + 0xe4u) | 8u);
    } else if (mode == 5u) {
        *(self + 0xe4u) = static_cast<u8>(*(self + 0xe4u) | 0x10u | 0x20u);
    } else if (mode == 6u) {
        *(self + 0xe4u) = static_cast<u8>(*(self + 0xe4u) | 0x20u);
    }
    *(self + 0x70u) = 0u;
    callVoid(0x0378da14u, self + 0x54u);
    callVoid(readU32(readPtr(self + 0x74u) + 0x1cu), self + 0x54u);
}

u32 forwardIfAlive0294dc14(u8* self, u32 msgA, u32 msgB, u32 msgC, u32 msgD, u32 msgE, u32 msgF) {
    if (readGuestU32(0x10486330u) == 0u) {
        writeGuestU32(0x10486330u, 1u);
        writeGuestU32(0x10486334u, 0x1016d5acu);
    }
    if (self == nullptr || callU32(readU32(readPtr(self + 0xe8u) + 0x0cu), self) == 0u ||
        self == nullptr) {
        return 0u;
    }
    return callU32(0x02008274u, self, msgA, msgB, msgC, msgD, msgE, msgF);
}

} // namespace uking

BOTW_EXPORT(0x022e6250, &uking::applyAttack022e6250);
BOTW_EXPORT(0x020148dc, &uking::updateBoneTransform020148dc);
BOTW_EXPORT(0x029dabbc, &uking::enterTimerAction029dabbc);
BOTW_EXPORT(0x02a16560, &uking::appendSuffixAndDispatch02a16560);
BOTW_EXPORT(0x02140484, &uking::enterChemicalAttack02140484);
BOTW_EXPORT(0x02917610, &uking::calcSwitchWindHit02917610);
BOTW_EXPORT(0x02af421c, &uking::dispatchParam02af421c);
BOTW_EXPORT(0x027ad098, &uking::sendMessage027ad098);
BOTW_EXPORT(0x027cdb60, &uking::sendMessage027cdb60);
BOTW_EXPORT(0x027d3f90, &uking::sendMessage027d3f90);
BOTW_EXPORT(0x028bcf4c, &uking::sendMessage028bcf4c);
BOTW_EXPORT(0x026848c8, &uking::enterState026848c8);
BOTW_EXPORT(0x0281c67c, &uking::sendMessage0281c67c);
BOTW_EXPORT(0x02014034, &uking::setFormatMessage02014034);
BOTW_EXPORT(0x0254dc74, &uking::sendMessage0254dc74);
BOTW_EXPORT(0x0254dd2c, &uking::sendMessage0254dd2c);
BOTW_EXPORT(0x02654f08, &uking::queryNav02654f08);
BOTW_EXPORT(0x027803c0, &uking::calcDist027803c0);
BOTW_EXPORT(0x02590db4, &uking::sendMessageWithPos02590db4);
BOTW_EXPORT(0x0281c74c, &uking::sendPlayerAndTargetPos0281c74c);
BOTW_EXPORT(0x029e1ea0, &uking::playExpr029e1ea0);
BOTW_EXPORT(0x026815c0, &uking::updateGuardianBattle026815c0);
BOTW_EXPORT(0x027f6cf4, &uking::tryStartAction027f6cf4);
BOTW_EXPORT(0x0249da5c, &uking::queryActorEntry0249da5c);
BOTW_EXPORT(0x0249dcb8, &uking::queryActorEntry0249dcb8);
BOTW_EXPORT(0x024a02b8, &uking::getModelCenter024a02b8);
BOTW_EXPORT(0x023b5cc8, &uking::updateStateFlag023b5cc8);
BOTW_EXPORT(0x0200322c, &uking::setupHandleAndCall0200322c);
BOTW_EXPORT(0x021c9c90, &uking::updateTimerAction021c9c90);
BOTW_EXPORT(0x02846dbc, &uking::setupAttackBody02846dbc);
BOTW_EXPORT(0x029f2324, &uking::processEntry029f2324);
BOTW_EXPORT(0x02af740c, &uking::resetActorAndFlags02af740c);
BOTW_EXPORT(0x021d0b50, &uking::enterFireBurn021d0b50);
BOTW_EXPORT(0x02a2206c, &uking::destroyObj02a2206c);
BOTW_EXPORT(0x024a1430, &uking::checkParam024a1430);
BOTW_EXPORT(0x024c5910, &uking::handleMessage024c5910);
BOTW_EXPORT(0x029e5514, &uking::destroyObj029e5514);
BOTW_EXPORT(0x02afe89c, &uking::checkRange02afe89c);
BOTW_EXPORT(0x027fce20, &uking::updateFlag027fce20);
BOTW_EXPORT(0x029568d0, &uking::updateScopedActor029568d0);
BOTW_EXPORT(0x029f1da0, &uking::tryProcessEntry029f1da0);
BOTW_EXPORT(0x02002bd0, &uking::getLinkedActor02002bd0);
BOTW_EXPORT(0x02004f70, &uking::getLinkedActor02004f70);
BOTW_EXPORT(0x02368e84, &uking::triggerEffect02368e84);
BOTW_EXPORT(0x0276da6c, &uking::updateGauge0276da6c);
BOTW_EXPORT(0x02901f08, &uking::onMessage02901f08);
BOTW_EXPORT(0x0290a7a0, &uking::updateGauge0290a7a0);
BOTW_EXPORT(0x028216d4, &uking::clearAction028216d4);
BOTW_EXPORT(0x0294dc14, &uking::forwardIfAlive0294dc14);
