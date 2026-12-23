#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"
#include "botw/types.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace {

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

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u32 guestAddrOf(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(p);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(p));
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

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
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *p;
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u16>(*reinterpret_cast<const be<u16>*>(p));
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline s16 readS16(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s16>(*reinterpret_cast<const be<s16>*>(p));
#else
    (void)p;
    return 0;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(p));
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(p));
#else
    (void)p;
    return 0;
#endif
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(p));
#else
    (void)p;
    return 0.0f;
#endif
}

[[maybe_unused]] inline u8* readPtr(const u8* p) { return guestPtr(readU32(p)); }

[[maybe_unused]] inline void writeU8(u8* p, u8 val) {
#if BOTW_GUEST_LAYOUT
    *p = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU32(u8* p, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeS32(u8* p, s32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<s32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeF32(u8* p, f32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<f32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writePtr(u8* p, const u8* val) {
#if BOTW_GUEST_LAYOUT
    writeU32(p, botw::host_to_guest(val));
#else
    (void)p;
    (void)val;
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

[[maybe_unused]] inline f64 packedUintToDouble(u32 lowWord) {
    const u64 bits = (0x43300000ull << 32) | static_cast<u64>(lowWord);
    return std::bit_cast<f64>(bits);
}

[[maybe_unused]] inline s32 ppcFctiwz(f64 val) {
    if (std::isnan(val)) {
        return static_cast<s32>(0x80000000u);
    }
    if (val >= 2147483647.0) {
        return 0x7fffffff;
    }
    if (val <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(val);
}

struct GuestSafeString {
    be<u32> cstr;
    be<u32> vtable;
};
BOTW_CHECK_SIZE(GuestSafeString, 0x08);

template <size_t N> struct GuestBufferedSafeString {
    be<u32> cstr;
    be<u32> vtable;
    be<u32> bufferSize;
    std::array<u8, N> buf;
};

template <size_t N>
[[maybe_unused]] inline void initBufferedSafeString(botw::GuestLocal<GuestBufferedSafeString<N>>& s,
                                                    u32 finalVtable) {
    s->cstr = guestAddrOf(s->buf.data());
    s->vtable = 0x10263950u;
    s->bufferSize = static_cast<u32>(N);
    callVoid(0x030b0fbcu, s.ptr());
    s->buf[0] = readGuestU8(0x10263a00u);
    s->vtable = finalVtable;
}

[[maybe_unused]] inline u32 dispatchShopItemChecked(const u8* itemName, u32 optA, u32 optB,
                                                    s32 count, u32 finishFn) {
    u8* mgr = readGuestPtr(0x10469978u);
    if (mgr == nullptr) {
        return 0xffffffffu;
    }

    botw::GuestLocal<std::array<u8, 248>> ctxBuf;
    u8* ctxPtr = ctxBuf.ptr()->data();
    writeU32(ctxPtr + 0x00u, 0xffffffffu);
    callVoid(0x0420cbd8u, ctxPtr + 0x04u, 3u, 0x50u, 0x0306ec04u);
    writeU32(ctxPtr + 0xf4u, 0u);
    callVoid(0x0306da0cu, ctxPtr, itemName, optA, optB);
    callVoid(0x0306c6ecu, ctxPtr);
    callVoid(0x0420cd64u, ctxPtr + 0x04u, 3u, 0x50u, 0x0306ed1cu, 0u, 0u);
    callVoid(finishFn, mgr, itemName, count, 0u);
    return 0u;
}

[[maybe_unused]] inline void spawnActorWithFlagImpl(const u8* actorName, const u8* posVec, u8* mtx,
                                                    u8* outHandle, u8 flag, u32 flagKeyAddr,
                                                    u32 posKeyAddr, bool syncCall) {
    botw::GuestLocal<std::array<u8, 204>> reqBuf;
    u8* req = reqBuf.ptr()->data();
    writeU32(req + 0x00u, 0u);
    writeU32(req + 0xc8u, 0x101afda8u);
    callVoid(0x031f9818u, req + 0x04u);

    botw::GuestLocal<std::array<u8, 4>> flagBuf;
    writeU8(flagBuf.ptr()->data(), flag);
    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = flagKeyAddr;
    keyStr->vtable = 0x10263910u;
    callVoid(0x031f9870u, req + 0x04u, flagBuf.ptr()->data(), keyStr.ptr(), 1u, 3u);

    botw::GuestLocal<GuestSafeString> posKey;
    posKey->cstr = posKeyAddr;
    posKey->vtable = 0x10263910u;
    callVoid(0x031f9870u, req + 0x04u, posVec, posKey.ptr(), 0x30u, 7u);

    u8* actorMgr = readGuestPtr(0x1047c2b8u);
    if (syncCall) {
        callVoid(0x037b5e8cu, actorMgr, actorName, mtx, outHandle, req, 0u, 1u);
    } else {
        callVoid(0x037b5cb8u, actorMgr, actorName, mtx, req, outHandle, 0u);
    }
}

[[maybe_unused]] inline void setUiInputGroupsEnabled(u32 enabled) {
    static constexpr std::array<u32, 5> kInputIds = {1u, 3u, 0u, 4u, 6u};
    u8* inputMgr = readGuestPtr(0x104640d8u);
    for (u32 id : kInputIds) {
        botw::GuestLocal<be<u32>> idArg;
        botw::GuestLocal<be<u32>> modeArg;
        *idArg.ptr() = id;
        *modeArg.ptr() = 2u;
        callVoid(0x02de355cu, inputMgr, idArg.ptr(), enabled, modeArg.ptr());
    }
}

struct AgentDispatchEntry20 {
    u32 createFn;
    u32 fn1;
    u32 fn2;
    u32 fn3;
    u8 flag0;
    u8 flag1;
    u32 typeA;
    u32 typeB;
};

struct AgentDispatchEntry48 {
    u32 fn00;
    u32 fn04;
    u32 fn08;
    u32 fn0c;
    u32 fn10;
    u32 fn14;
    u32 fn18;
    u32 fn1c;
    u32 fn20;
    u32 fn24;
    u32 fn28;
    u8 flag2c;
    u8 flag2d;
    u8 flag2e;
};

[[maybe_unused]] inline void
registerAgent20Single(u8* dispatchTbl, const AgentDispatchEntry20& desc, u32 typeA, u32 typeB) {
    botw::GuestLocal<std::array<u8, 20>> entry;
    u8* data = entry.ptr()->data();
    writeU32(data + 0x00u, desc.createFn);
    writeU32(data + 0x04u, desc.fn1);
    writeU32(data + 0x08u, desc.fn2);
    writeU32(data + 0x0cu, desc.fn3);
    writeU8(data + 0x10u, desc.flag0);
    writeU8(data + 0x11u, desc.flag1);
    callVoid(0x040190f0u, dispatchTbl, data, typeA, typeB);
}

[[maybe_unused]] inline void registerAgent20(u8* dispatchTbl, const AgentDispatchEntry20& desc,
                                             u32 firstA, u32 firstB, u32 secondA, u32 secondB) {
    botw::GuestLocal<std::array<u8, 20>> entry;
    u8* data = entry.ptr()->data();
    writeU32(data + 0x00u, desc.createFn);
    writeU32(data + 0x04u, desc.fn1);
    writeU32(data + 0x08u, desc.fn2);
    writeU32(data + 0x0cu, desc.fn3);
    writeU8(data + 0x10u, desc.flag0);
    writeU8(data + 0x11u, desc.flag1);
    callVoid(0x040190f0u, dispatchTbl, data, firstA, firstB);
    callVoid(0x040190f0u, dispatchTbl, data, secondA, secondB);
}

[[maybe_unused]] inline void fillAgentEntry48(u8* data, const AgentDispatchEntry48& desc) {
    writeU32(data + 0x00u, desc.fn00);
    writeU32(data + 0x04u, desc.fn04);
    writeU32(data + 0x08u, desc.fn08);
    writeU32(data + 0x0cu, desc.fn0c);
    writeU32(data + 0x10u, desc.fn10);
    writeU32(data + 0x14u, desc.fn14);
    writeU32(data + 0x18u, desc.fn18);
    writeU32(data + 0x1cu, desc.fn1c);
    writeU32(data + 0x20u, desc.fn20);
    writeU32(data + 0x24u, desc.fn24);
    writeU32(data + 0x28u, desc.fn28);
    writeU8(data + 0x2cu, desc.flag2c);
    writeU8(data + 0x2du, desc.flag2d);
    writeU8(data + 0x2eu, desc.flag2e);
}

[[maybe_unused]] inline void registerAgent48(u8* dispatchTbl, const AgentDispatchEntry48& desc,
                                             u32 typeA, u32 typeB) {
    botw::GuestLocal<std::array<u8, 48>> entry;
    u8* data = entry.ptr()->data();
    fillAgentEntry48(data, desc);
    callVoid(0x0401a800u, dispatchTbl, data, typeA, typeB);
}

[[maybe_unused]] inline void initCollisionPairStateImpl(const u8* input, u8* scratch, u8* output,
                                                        bool copySecondHeader) {
    u8* dstA = scratch + 0x20u;
    callVoid(0x03f9c4dcu, readPtr(readPtr(input + 0x00u) + 0x08u) + 0x40u, dstA,
             readF32(readPtr(input + 0x0cu) + 0x50u));
    u8* dstB = scratch + 0x60u;
    callVoid(0x03f9c4dcu, readPtr(readPtr(input + 0x04u) + 0x08u) + 0x40u, dstB,
             readF32(readPtr(input + 0x0cu) + 0x50u));

    writePtr(output + 0x00u, scratch);
    writePtr(output + 0x04u, scratch + 0x10u);
    writeU32(output + 0x10u, readU32(input + 0x10u));
    writeU32(output + 0x0cu, readU32(input + 0x0cu));

    const u8* src0 = readPtr(input + 0x00u);
    const u32 hdr0Hi = readU32(src0 + 0x00u);
    const u32 hdr0Lo = readU32(src0 + 0x04u);
    writeU32(scratch + 0x00u, hdr0Hi);
    writeU32(scratch + 0x04u, hdr0Lo);

    if (copySecondHeader) {
        const u8* src1 = readPtr(input + 0x04u);
        const u32 hdr1Hi = readU32(src1 + 0x00u);
        const u32 hdr1Lo = readU32(src1 + 0x04u);
        writeU32(scratch + 0x10u, hdr1Hi);
        writeU32(scratch + 0x14u, hdr1Lo);
    }

    if (scratch != nullptr) {
        writePtr(scratch + 0x08u, dstA);
        writePtr(scratch + 0x0cu, readPtr(input + 0x00u));
    }
    if (guestAddrOf(scratch) + 0x10u != 0u) {
        writePtr(scratch + 0x18u, dstB);
        writePtr(scratch + 0x1cu, readPtr(input + 0x04u));
    }

    callVoid(0x03f9fb38u, output + 0x20u, dstA, dstB);
}

[[maybe_unused]] inline u8* ensureStreamGroupReady(const u8* self, u32 flagOffset, u32 prefixAddr,
                                                   u32 suffixAddr, u32 tagHash, u32 fileAddr,
                                                   u32 lineNum) {
    u8* group = readPtr(self + 0x08u);
    if (readU8(group + flagOffset) == 0u) {
        botw::GuestLocal<std::array<u8, 24>> streamHdr;
        botw::GuestLocal<std::array<u8, 512>> streamBuf;
        callVoid(0x03f7bae0u, streamHdr.ptr()->data(), streamBuf.ptr()->data(), 0x200u);
        u8* stream = callPtr(0x03f94c18u, streamHdr.ptr()->data(), guestPtr(prefixAddr));
        stream = callPtr(0x03f94d34u, stream, readU32(group + 0x1a8u));
        callVoid(0x03f94c18u, stream, guestPtr(suffixAddr));
        const s32 reportRes = static_cast<s32>(
            callU32(0x03f7bebcu, tagHash, streamBuf.ptr()->data(), guestPtr(fileAddr), lineNum));
        if (reportRes != 0) {
#if BOTW_GUEST_LAYOUT
            *botw::guest_to_host<volatile u8>(0u) = 0u;
#endif
        }
        callVoid(0x03f7bc1cu, streamHdr.ptr()->data(), 2u);
        group = readPtr(self + 0x08u);
    }
    return group;
}

} // namespace

namespace uking::ui {

void updateUiSubPaneText_02f08368(u8* self, u8* textHolder) {
    callVoid(0x02f08184u, self, textHolder + 0x18u, 0u);

    botw::GuestLocal<GuestBufferedSafeString<64>> fmtBuf;
    initBufferedSafeString(fmtBuf, 0x102224a8u);
    callVoid(0x030848a8u, textHolder, fmtBuf.ptr());

    botw::GuestLocal<std::array<u8, 8>> textArg;
    callVoid(0x03a38bf4u, textArg.ptr()->data());

    if (readPtr(self + 0xb0u) != nullptr) {
        if (callU32(0x03083708u, fmtBuf.ptr(), textArg.ptr()->data()) != 0u) {
            callVoid(0x03083708u, textHolder + 0x18u, textArg.ptr()->data());
        }
        callVoid(0x03a2b1e0u, readPtr(self + 0xb0u), textArg.ptr()->data(), 0u);
        callVoid(0x03a2b0d4u, readPtr(self + 0xb0u));
    }
}

void initUiPaneBindings_02f3d1c8(u8* self, u8* argObj, u8* layoutMgr, u8 flag) {
    if (layoutMgr != nullptr) {
        writePtr(self + 0x2bcu, callPtr(0x03a2f710u, layoutMgr, guestPtr(0x1022be7cu), 1u));
        u8* paneB = callPtr(0x03a2f710u, layoutMgr, guestPtr(0x1022be84u), 1u);
        writeU8(self + 0x2c5u, flag);
        writePtr(self + 0x2c0u, paneB);

        botw::GuestLocal<GuestSafeString> keyStr;
        keyStr->cstr = 0x1022be8cu;
        keyStr->vtable = 0x10263910u;
        callVoid(0x02f35714u, self, argObj, layoutMgr, keyStr.ptr());

        keyStr->cstr = 0x1022be74u;
        keyStr->vtable = 0x10263910u;
        callVoid(0x02f357acu, self, layoutMgr, keyStr.ptr());
        callVoid(0x02f3d160u, self);
    }
}

u32 getShopItemChecked_0306df08(const u8* itemName, u32 optA, u32 optB, s32 count) {
    return dispatchShopItemChecked(itemName, optA, optB, count, 0x02ebb970u);
}

u32 setShopItemChecked_0306dfe0(const u8* itemName, u32 optA, u32 optB, s32 count) {
    return dispatchShopItemChecked(itemName, optA, optB, count, 0x02eb53e4u);
}

u32 compareUiFormattedLabels_03083d20(const u8* self, u8* outResult) {
    if (self == nullptr) {
        return 3u;
    }

    botw::GuestLocal<GuestBufferedSafeString<256>> labelA;
    initBufferedSafeString(labelA, 0x1025d7d0u);
    callVoid(0x034e6f5cu, self, labelA.ptr());

    botw::GuestLocal<GuestBufferedSafeString<256>> labelB;
    initBufferedSafeString(labelB, 0x1025d7d0u);
    callVoid(0x034e6fc4u, self, labelB.ptr());

    return callU32(0x03082c70u, labelA.ptr(), labelB.ptr(), outResult);
}

u32 checkActorGaugeValue_02b61a68(u8* self, u8* actor) {
    botw::GuestLocal<be<u32>> argBuf;
    *argBuf.ptr() = 3u;
    const u32 queryKey = callU32(0x02b61950u, self, actor);
    if (callU32(0x02b61634u, self, queryKey, argBuf.ptr()) != 0u) {
        writeU32(self + 0x0cu, 1u);
        return 1u;
    }

    u8* sub = readPtr(actor + 0xf4u);
    if (sub == nullptr) {
        writeU32(self + 0x0cu, 0u);
        return 0u;
    }

    writeF32(self + 0x08u, callF32(0x0348d008u, sub));
    callVoid(0x0348cfa4u, sub, readGuestF32(0x101afcb4u));
    writeU32(self + 0x0cu, 2u);
    return 1u;
}

void spawnActorWithFlagA_02b79994(const u8* actorName, const u8* posVec, u8* mtx, u8* outHandle,
                                  u8 flag) {
    spawnActorWithFlagImpl(actorName, posVec, mtx, outHandle, flag, 0x101b06c4u, 0x101b06c0u, true);
}

void syncUiCameraTargetPos_02c46bd0(u8* self) {
    if (callU32(0x03417df8u, self) == 0u) {
        const u8* mat = readPtr(self + 0x78u);
        botw::GuestLocal<std::array<u8, 12>> posVec;
        writeU32(posVec.ptr()->data() + 0u, readU32(mat + 0x204u));
        writeU32(posVec.ptr()->data() + 4u, readU32(mat + 0x214u));
        writeU32(posVec.ptr()->data() + 8u, readU32(mat + 0x224u));
        callVoid(0x03482f88u, readPtr(readGuestPtr(0x1046fe50u) + 0x24u), posVec.ptr()->data());

        u8* target = readPtr(self + 0xe8u);
        if (target != nullptr) {
            const u8* mat2 = readPtr(self + 0x78u);
            const u32 posY = readU32(mat2 + 0x214u);
            const u32 posZ = readU32(mat2 + 0x224u);
            writeU32(target + 0x128u, readU32(mat2 + 0x204u));
            writeU32(target + 0x12cu, posY);
            writeU32(target + 0x130u, posZ);
        }
    }
}

void resetUiManagerState_03049c68(u8* self) {
    callVoid(0x030480c4u, self);
    callVoid(0x030485c0u, self, 0u);
    callVoid(0x03048a00u, self, 0u);
    callVoid(0x03048d74u, self, 0u);
    callVoid(0x03048f90u, self, 0u);
    callVoid(0x03049190u, self);

    u8* uiEventMgr = readGuestPtr(0x10467c34u);
    botw::GuestLocal<be<u32>> cmdA;
    *cmdA.ptr() = 1u;
    callVoid(0x02e34e28u, uiEventMgr, cmdA.ptr(), 0u);

    botw::GuestLocal<be<u32>> cmdB;
    *cmdB.ptr() = 2u;
    callVoid(0x02e34e28u, uiEventMgr, cmdB.ptr(), 0u);

    writeU32(self + 0x40800u, 0u);
    writeU32(self + 0x40804u, 0u);
    writeU32(self + 0x40814u, readU32(self + 0x40814u) & 0xfffffffcu);
    writeU32(self + 0x40808u, 0u);
    writeU32(self + 0x40810u, readU32(self + 0x40810u));
    callVoid(0x03049aacu, self);
}

void spawnActorWithFlagB_02b793f4(const u8* actorName, const u8* posVec, u8* mtx, u8* outHandle,
                                  u8 flag) {
    spawnActorWithFlagImpl(actorName, posVec, mtx, outHandle, flag, 0x101b06a8u, 0x101b06a4u,
                           false);
}

void applyActorMaterialHit_02c1c9f0(u8* self, const u8* hitInfo) {
    u8* hitObj = callPtr(0x037966a8u, hitInfo);
    if (hitObj == nullptr || callU32(0x0344a50cu, hitObj) == 0u) {
        return;
    }

    writeS32(self + 0x1e0u, readS32(self + 0x1e0u) + 1);
    botw::GuestLocal<std::array<u8, 12>> matMaskA;
    botw::GuestLocal<std::array<u8, 12>> matMaskB;
    botw::GuestLocal<std::array<u8, 12>> hitPos;
    callVoid(0x0344a538u, hitObj, hitPos.ptr()->data());
    callVoid(0x0333b900u, matMaskA.ptr()->data(), 0x12u);
    callVoid(0x0333b900u, matMaskB.ptr()->data(), 2u);

    const u32 bodyA = callU32(0x0344a518u, hitObj);
    const u32 bodyB = callU32(0x0344a524u, hitObj);
    callVoid(0x02c15168u, self, bodyA, bodyB, 0u, matMaskB.ptr()->data(), matMaskA.ptr()->data());
    callVoid(0x0333bcecu, matMaskB.ptr()->data(), 2u);
    callVoid(0x0333bcecu, matMaskA.ptr()->data(), 2u);
}

void enableUiInputGroups_02c56f08() { setUiInputGroupsEnabled(1u); }

void disableUiInputGroups_02c56fd8() { setUiInputGroupsEnabled(0u); }

void updateActorBoneMotion_02d4b304(u8* self) {
    u8* ctrl = readPtr(self + 0x394u);
    botw::GuestLocal<std::array<u8, 8>> vecA;
    writeU32(vecA.ptr()->data() + 0u, readGuestU32(0x101e48acu));
    writeU32(vecA.ptr()->data() + 4u, readGuestU32(0x101e48b0u));
    if (callU32(0x03712d8cu, ctrl, 3u, 1u, vecA.ptr()->data()) == 0u) {
        return;
    }

    callVoid(0x0370d910u, readPtr(self + 0x394u), 3u, 1u, 1u);
    botw::GuestLocal<std::array<u8, 8>> vecB;
    writeU32(vecB.ptr()->data() + 0u, readGuestU32(0x101e48acu));
    writeU32(vecB.ptr()->data() + 4u, readGuestU32(0x101e48b0u));
    if (callU32(0x03712d8cu, readPtr(self + 0x394u), 3u, 2u, vecB.ptr()->data()) == 0u) {
        callVoid(0x0370e78cu, readPtr(self + 0x394u), 3u, 0u, readGuestF32(0x101e4b54u));
        callVoid(0x0370e78cu, readPtr(self + 0x394u), 3u, 1u, readGuestF32(0x101e4b5cu));
    }
}

u8* createResourceHelper_030cea58(u8* unused, const u8* argObj, u8* heap) {
    (void)unused;
    u8* mem = callPtr(0x0308e5a0u, 0x8cu, heap, 4u);
    u8* obj = nullptr;
    if (mem != nullptr) {
        obj = callPtr(0x030d3cc4u, mem);
    }

    botw::GuestLocal<GuestBufferedSafeString<1024>> strA;
    initBufferedSafeString(strA, 0x1027c298u);

    botw::GuestLocal<GuestBufferedSafeString<1024>> strB;
    initBufferedSafeString(strB, 0x1027c298u);

    callVoid(0x030ce710u, obj, argObj, heap, strA.ptr(), strB.ptr());
    return obj;
}

void submitUiShapeMarker_02b83600(u8* paramA, u8* paramB, const u8* vecPtr, f32 val) {
    if (readGuestU32(0x10485d38u) == 0u) {
        writeGuestU32(0x10485d38u, 1u);
        writeGuestU32(0x10486b1cu, 0x7fc00000u);
    }

    const u32 nanBits = readGuestU32(0x10486b1cu);
    const u32 defaultFloat = readGuestU32(0x101b0c10u);

    botw::GuestLocal<std::array<u8, 52>> markerBuf;
    u8* p = markerBuf.ptr()->data();
    writeU32(p + 0x00u, nanBits);
    writeU32(p + 0x04u, nanBits);
    writeU32(p + 0x08u, nanBits);
    writeU32(p + 0x0cu, defaultFloat);
    writeU32(p + 0x10u, readU32(vecPtr + 0x00u));
    writeU32(p + 0x14u, readU32(vecPtr + 0x04u));
    writeU32(p + 0x18u, readU32(vecPtr + 0x08u));
    writeU32(p + 0x1cu, readGuestU32(0x10549ddcu));
    writeU32(p + 0x20u, readGuestU32(0x10549de0u));
    writeU32(p + 0x24u, readGuestU32(0x10549de4u));
    writeU32(p + 0x28u, defaultFloat);
    writeF32(p + 0x2cu, val);
    writeU8(p + 0x30u, 0xffu);
    callVoid(0x02b8352cu, paramA, paramB, p);
}

void bindActorActionDelegates_02bc28bc(u8* self, u32 mode) {
    writeU32(self + 0x178u, mode);

    botw::GuestLocal<std::array<u8, 16>> delA;
    u8* a = delA.ptr()->data();
    writeU32(a + 0x00u, 0x101b8174u);
    writePtr(a + 0x04u, self);
    writeU32(a + 0x08u, 0x0000ffffu);
    writeU32(a + 0x0cu, 0x02bc311cu);

    botw::GuestLocal<std::array<u8, 16>> delB;
    u8* b = delB.ptr()->data();
    writeU32(b + 0x00u, 0x101b818cu);
    writePtr(b + 0x04u, self);
    writeU32(b + 0x08u, 0x0000ffffu);
    writeU32(b + 0x0cu, 0x02bc3150u);

    u8* slotA = self + 0x7cu;
    if (mode < 3u) {
        slotA += mode * 8u;
    }
    u8* slotB = self + 0x94u;
    if (mode < 3u) {
        slotB += mode * 8u;
    }
    callVoid(0x02e5871cu, readPtr(self), slotA, slotB, a, b);
}

u32 checkActorVerticalClearance_02d81eec(u8* self) {
    botw::GuestLocal<std::array<u8, 12>> rayStart;
    u8* start = rayStart.ptr()->data();
    writeU32(start + 0x00u, readU32(self + 0x1cfcu));
    writeF32(start + 0x04u, readF32(self + 0x123cu) + readGuestF32(0x101e72dcu));
    writeU32(start + 0x08u, readU32(self + 0x1d04u));

    callVoid(0x037ce3bcu, start, self + 0x16b0u, readGuestF32(0x101e72d4u));

    botw::GuestLocal<be<u32>> hitOut;
    *hitOut.ptr() = 0u;

    botw::GuestLocal<std::array<u8, 12>> rayEnd;
    u8* end = rayEnd.ptr()->data();
    writeU32(end + 0x00u, readU32(start + 0x00u));
    writeF32(end + 0x04u, std::fmaf(readGuestF32(0x101e5fa0u), readGuestF32(0x101e72e0u),
                                    readF32(start + 0x04u)));
    writeU32(end + 0x08u, readU32(start + 0x08u));

    const u32 hit =
        callU32(0x02d81938u, self, start, end, hitOut.ptr(), 0u, 0u, 0u, readGuestF32(0x101e72d8u));
    return hit ^ 1u;
}

u32 unprojectViewportRayDir_02e65ebc(const u8* viewport, const u8* cam, const u8* proj,
                                     const u8* pos, u8* outDir) {
    if (viewport == nullptr || cam == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 24>> rayBuf;
    u8* ray = rayBuf.ptr()->data();
    writeU32(ray + 0x00u, readGuestU32(0x10549dd0u));
    writeU32(ray + 0x04u, readGuestU32(0x10549dd4u));
    writeU32(ray + 0x08u, readGuestU32(0x10549dd8u));
    writeU32(ray + 0x0cu, readGuestU32(0x10549ddcu));
    writeU32(ray + 0x10u, readGuestU32(0x10549de0u));
    writeU32(ray + 0x14u, readGuestU32(0x10549de4u));

    callVoid(0x030c473cu, viewport, ray, pos, proj, cam);

    writeU32(outDir + 0x00u, readU32(ray + 0x0cu));
    writeU32(outDir + 0x04u, readU32(ray + 0x10u));
    writeU32(outDir + 0x08u, readU32(ray + 0x14u));
    return 1u;
}

void setUiIndexedSubPaneText_02fe37f0(u8* self, u32 value) {
    u8* owner = readPtr(self + 0x1df0u);
    if (owner == nullptr) {
        return;
    }

    botw::GuestLocal<GuestBufferedSafeString<8>> numStr;
    initBufferedSafeString(numStr, 0x10249168u);
    callVoid(0x030b0e10u, numStr.ptr(), guestPtr(0x102493e8u), value);

    botw::GuestLocal<GuestSafeString> paneKey;
    paneKey->cstr = 0x102493ecu;
    paneKey->vtable = 0x10263910u;
    callVoid(0x03082e18u, readPtr(owner + 0x0cu), paneKey.ptr(), numStr.ptr());
}

void setUiPaneIconByName_0301c518(u8* self, const u8* nameSafeStr, u8* subArg, u8* iconArg) {
    if (readU8(readPtr(nameSafeStr)) == readGuestU8(0x10263a00u)) {
        callVoid(0x0305d818u, self + 0x1bb0u, 0u);
        callVoid(0x0301c444u, self, subArg);
        return;
    }

    botw::GuestLocal<GuestBufferedSafeString<128>> pathBuf;
    initBufferedSafeString(pathBuf, 0x10252d3cu);
    callVoid(0x03084370u, nameSafeStr, pathBuf.ptr(), iconArg);
    callVoid(0x0305e58cu, self + 0x1bb0u, pathBuf.ptr(), 0u);
    callVoid(0x0301c444u, self, subArg);
}

f32 approxExp2Signed_030ab814(f32 x) {
    const f32 scaled = readGuestF32(0x10261338u) * x;
    const s16 expInt = static_cast<s16>(ppcFctiwz(static_cast<f64>(scaled)));
    const f32 expF = static_cast<f32>(
        packedUintToDouble(static_cast<u32>(static_cast<s32>(expInt)) ^ 0x80000000u) -
        readGuestF64(0x10261340u));

    const f32 step = readGuestF32(0x10261348u);
    const f32 rem = std::fmaf(-expF, step, x) + step;
    const f32 t = rem * readGuestF32(0x1026134cu);

    const u16 idx = static_cast<u16>(ppcFctiwz(static_cast<f64>(t)));
    const f32 idxF =
        static_cast<f32>(packedUintToDouble(static_cast<u32>(idx)) - readGuestF64(0x10261350u));

    const u32 tblAddr = 0x10262780u + (static_cast<u32>(idx) << 3);
    const f32 base = readGuestF32(tblAddr);
    const f32 slope = readGuestF32(tblAddr + 4u);
    const f32 poly = std::fmaf(t - idxF, slope, base);
    const u32 bits =
        (std::bit_cast<u32>(poly) + (static_cast<u32>(static_cast<s32>(expInt)) << 23)) &
        0x7fffffffu;
    return std::bit_cast<f32>(bits);
}

void registerCollisionAgents_0404011c(u8* dispatchTbl) {
    botw::GuestLocal<std::array<u8, 48>> entry;
    u8* data = entry.ptr()->data();
    fillAgentEntry48(data, {0x0403edf8u, 0x0403ecdcu, 0x0403eb98u, 0x0403ec0cu, 0x0403ec4cu,
                            0x0403ec94u, 0u, 0u, 0u, 0x0403ea2cu, 0x0403ee74u, 1u, 1u, 0u});
    callVoid(0x0401a800u, dispatchTbl, data, 1u, 0x17u);

    writeU8(data + 0x2eu, 1u);
    callVoid(0x0401a800u, dispatchTbl, data, 0x17u, 1u);
}

void registerCollisionAgents_040098ec(u8* dispatchTbl) {
    registerAgent20(dispatchTbl,
                    {0x040095c4u, 0x04006a0cu, 0x04006cd4u, 0x0400725cu, 1u, 1u, 0u, 0u}, 0x16u,
                    0x17u, 7u, 0x17u);
    registerAgent20(dispatchTbl,
                    {0x04009774u, 0x040036e8u, 0x040039a0u, 0x04003f0cu, 0u, 1u, 0u, 0u}, 0x17u,
                    0x16u, 0x17u, 7u);
}

void registerCollisionAgents_04043d18(u8* dispatchTbl) {
    registerAgent20(dispatchTbl,
                    {0x040430bcu, 0x0401e84cu, 0x0401ea0cu, 0x0401ed6cu, 1u, 1u, 0u, 0u},
                    0xffffffffu, 0x12u, 0xffffffffu, 6u);
    registerAgent20(dispatchTbl,
                    {0x040439e0u, 0x0404342cu, 0x04043618u, 0x040437f8u, 0u, 1u, 0u, 0u}, 0x12u,
                    0xffffffffu, 6u, 0xffffffffu);
}

void initCollisionPairStateA_03ff4f5c(const u8* input, u8* scratch, u8* output) {
    initCollisionPairStateImpl(input, scratch, output, true);
}

void computeShapeBufferSizes_04083b48(const u8* self, u8* outInfo) {
    const u8* data = readPtr(self + 0x28u);
    writePtr(outInfo + 0x10u, data);
    writeU32(outInfo + 0x14u, static_cast<u32>(readU16(data + 0x02u)));

    const u8* data2 = readPtr(self + 0x28u);
    const u32 count = static_cast<u32>(readU16(data2 + 0x04u));
    const s32 baseSize =
        (static_cast<s32>(count) >> 1) * 0x70 + static_cast<s32>(count & 1u) * 0x30;
    writeU32(outInfo + 0x08u, count + 2u);
    writeU32(outInfo + 0x0cu, count + 3u);
    writeS32(outInfo + 0x00u, baseSize + 0xa0);
    writeS32(outInfo + 0x04u, baseSize + 0x80);

    if (1u < count) {
        writeS32(outInfo + 0x04u, readS32(outInfo + 0x04u) + 0x20);
        writeU32(outInfo + 0x08u, readU32(outInfo + 0x08u) + 1u);
        writeU32(outInfo + 0x0cu, readU32(outInfo + 0x0cu) + 1u);
    }

    const s16 halfBits = readS16(data2 + 0x14u);
    const f32 halfFloat = std::bit_cast<f32>(static_cast<u32>(static_cast<s32>(halfBits)) << 16);
    if (halfFloat != readGuestF32(0x1040a30cu)) {
        writeS32(outInfo + 0x04u, readS32(outInfo + 0x04u) + 0x50);
        writeS32(outInfo + 0x00u, readS32(outInfo + 0x00u) + 0x50);
        writeU32(outInfo + 0x0cu, readU32(outInfo + 0x0cu) + 3u);
        writeU32(outInfo + 0x08u, readU32(outInfo + 0x08u) + 2u);
    }
}

void dispatchConstraintBodies_040c9ad8(u8* unused, u8* argObj, f32 paramVal) {
    (void)unused;
    botw::GuestLocal<std::array<u8, 56>> ctxBuf;
    u8* ctx = ctxBuf.ptr()->data();

    writeF32(ctx + 0x00u, paramVal);
    writeU32(ctx + 0x04u, 2u);
    writeU32(ctx + 0x08u, readU32(argObj + 0x0cu));
    writeU32(ctx + 0x0cu, readU32(argObj + 0x10u));
    writeU32(ctx + 0x10u, readU32(argObj + 0x14u));
    writeU32(ctx + 0x14u, 0u);
    writePtr(ctx + 0x18u, argObj + 0x50u);
    writePtr(ctx + 0x1cu, argObj + 0x18u);
    writeU8(ctx + 0x20u, 0u);
    writeU8(ctx + 0x21u, 0u);
    writeU8(ctx + 0x22u, 0u);
    writePtr(ctx + 0x24u, argObj + 0x04u);
    writePtr(ctx + 0x28u, ctx + 0x00u);
    writePtr(ctx + 0x2cu, argObj + 0x2cu);
    writeU32(ctx + 0x30u, 0u);
    writeU32(ctx + 0x34u, 0u);

    callVoid(0x0409f48cu, readPtr(readPtr(argObj + 0x0cu) + 0x08u), ctx + 0x04u);

    writeU32(ctx + 0x04u, 0u);
    u8* bodyA = readPtr(argObj + 0x0cu);
    if (readS16(bodyA + 0x204u) != 0) {
        callVoid(0x0407583cu, bodyA, ctx + 0x04u);
    }

    writeU32(ctx + 0x04u, 1u);
    u8* bodyB = readPtr(argObj + 0x10u);
    if (readS16(bodyB + 0x204u) != 0) {
        callVoid(0x0407583cu, bodyB, ctx + 0x04u);
    }
}

u8* constructWorkerThread_04213dac(u8* self, u32 priority, u8* heap) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x128u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<GuestSafeString> threadName;
    threadName->cstr = 0x1041846cu;
    threadName->vtable = 0x10263910u;
    callVoid(0x030bbb3cu, self, threadName.ptr(), heap, priority, 0u, 0x7fffffffu, 0x1000u, 0x20u);

    writeU32(self + 0x0cu, 0x10418480u);
    callVoid(0x04215ab0u, self + 0x98u);
    callVoid(0x030de800u, self + 0xb0u);
    callVoid(0x030de800u, self + 0xe4u);
    writeU32(self + 0x120u, 0u);
    writeU32(self + 0x124u, 0u);
    writeU32(self + 0x11cu, 0u);
    writeU32(self + 0x118u, 0u);
    callVoid(0x030de8d4u, self + 0xe4u, 0u);
    callVoid(0x030de8d4u, self + 0xb0u, 0u);
    callVoid(0x030deb24u, self + 0xb0u);
    return self;
}

u8* getStreamGroupElement_03fbc8b0(const u8* self, s32 index) {
    const u8* group = ensureStreamGroupReady(self, 0x1aeu, 0x103fffe0u, 0x10400100u, 0x79f9d886u,
                                             0x103fff70u, 0x166u);
    return readPtr(group + 0x48u) + static_cast<u32>(index) * 0x10u;
}

u8* processCollisionManifold_0403e210(const u8* pairData, u8* bodyInfo, u8* manifold) {
    u8* ptr0 = readPtr(readPtr(pairData + 0x00u));
    u8* ptr1 = readPtr(readPtr(pairData + 0x04u));
    const u8* extra = pairData + 0x20u;
    if (readU8(ptr1 + 0x08u) == 2u) {
        callVoid(0x04116c30u, manifold, ptr0, ptr1, extra);
    } else {
        callVoid(0x041169c8u, manifold, ptr0, ptr1, extra);
    }

    writeU8(bodyInfo + 0x02u, 0u);
    writeU32(manifold + 0x0cu, 0u);
    const u32 byteSize =
        static_cast<u32>(readU8(manifold + 0x0eu)) * 8u +
        (static_cast<u32>(readU8(manifold + 0x0cu)) + static_cast<u32>(readU8(manifold + 0x0du))) *
            2u;
    writeU8(manifold + 0x0bu, static_cast<u8>(readU8(manifold + 0x0bu) & 0xefu));
    return manifold + ((byteSize + 0x1fu) & 0xfffffff0u);
}

void registerCollisionAgents_04059c50(u8* dispatchTbl) {
    registerAgent48(dispatchTbl,
                    {0x04059aacu, 0x04059be0u, 0u, 0x04059a94u, 0x04059a64u, 0x04059a7cu,
                     0x04059bf8u, 0x04059c20u, 0x04059c38u, 0u, 0x04059b90u, 1u, 0u, 0u},
                    0xffffffffu, 0xffffffffu);
}

u32 layoutSkeletonBuffers_03e31978(const u8* slotInfo, const u8* ctx, u8* baseBuf) {
    u8* elem = readPtr(readPtr(ctx + 0x14u) + readU32(slotInfo + 0x10u) * 4u);
    const u8* skel = readPtr(elem + 0x08u);
    const u8* state = callPtr(0x03cea0c8u, elem);
    if (readU8(state + 0x1cu) == 0u || callU32(0x03cea48cu, elem) == 0u) {
        return 0u;
    }

    const u32 count =
        (static_cast<u32>(readU16(skel + 0xe6u)) - static_cast<u32>(readU16(skel + 0xe4u))) &
        0xffffu;
    u32 addr = guestAddrOf(baseBuf);
    writeU32(elem + 0x13cu, addr);
    const u32 sizeA = ((count + 1u) * 0x30u + 0x7fu) & 0xffffff80u;
    addr += sizeA;
    const u32 sizeB = (count + 0x10u) & 0xfffffff0u;
    writeU32(elem + 0x144u, addr);
    addr += sizeB;
    writeU32(elem + 0x148u, addr);
    writeU32(elem + 0x14cu, addr + sizeB);
    return sizeA + sizeB * 3u;
}

void registerCollisionAgents_0403ed1c(u8* dispatchTbl, u32 typeA, u32 typeB) {
    registerAgent48(dispatchTbl,
                    {0x0403e210u, 0x0403ecdcu, 0x0403eb98u, 0x0403ec0cu, 0x0403ec4cu, 0x0403ec94u,
                     0u, 0u, 0u, 0x0403ea2cu, 0x0403e2f4u, 1u, 0u, 0u},
                    typeA, typeB);
}

void registerCollisionAgents_040113fc(u8* dispatchTbl) {
    registerAgent48(dispatchTbl,
                    {0x040108d0u, 0x04011334u, 0x040111e4u, 0x040112b0u, 0x040112f4u, 0x04011330u,
                     0u, 0u, 0u, 0x04010f2cu, 0x0401092cu, 0u, 0u, 0u},
                    4u, 2u);
}

void initCollisionPairStateB_04054128(const u8* input, u8* scratch, u8* output) {
    initCollisionPairStateImpl(input, scratch, output, false);
}

u32 getStreamGroupField4C_03fbc5f8(const u8* self) {
    const u8* group = ensureStreamGroupReady(self, 0x1aeu, 0x103fffe0u, 0x10400100u, 0x79f9d886u,
                                             0x103fff70u, 0x166u);
    return readU32(group + 0x4cu);
}

u8* getStreamGroupPtr140_03fbdc54(const u8* self) {
    u8* group = ensureStreamGroupReady(self, 0x1acu, 0x103ffff8u, 0x10400148u, 0x79f9d887u,
                                       0x103fff8cu, 0x16eu);
    return group + 0x140u;
}

u8* getStreamGroupPtr160_03fbfe00(const u8* self) {
    u8* group = ensureStreamGroupReady(self, 0x1acu, 0x103ffff8u, 0x10400148u, 0x79f9d887u,
                                       0x103fff8cu, 0x16eu);
    return group + 0x160u;
}

u32 getStreamEntryField34_03fbc408(const u8* self, const u8* entry) {
    ensureStreamGroupReady(self, 0x1aeu, 0x103fffe0u, 0x10400100u, 0x79f9d886u, 0x103fff70u,
                           0x166u);
    return readU32(entry + 0x34u);
}

void registerCollisionAgents_03ff70dc(u8* dispatchTbl) {
    registerAgent48(dispatchTbl,
                    {0x03ff6ce8u, 0x03ff704cu, 0x03ff6ef4u, 0x03ff6f88u, 0x03ff7008u, 0x03ff7048u,
                     0u, 0u, 0u, 0u, 0x03ff6d20u, 0u, 0u, 0u},
                    3u, 3u);
}

void registerCollisionAgents_042e2560(u8* dispatchTbl) {
    writeGuestU8(0x105d56ccu, 1u);
    registerAgent20Single(dispatchTbl,
                          {0x042e076cu, 0x042e3ab0u, 0x042e416cu, 0x042e48fcu, 1u, 1u, 0u, 0u},
                          0x1cu, 0x1du);
    registerAgent20Single(dispatchTbl,
                          {0x042e2338u, 0x042e09ccu, 0x042e105cu, 0x042e17d4u, 0u, 1u, 0u, 0u},
                          0x1du, 0x1cu);
}

BOTW_EXPORT(0x02f08368, &uking::ui::updateUiSubPaneText_02f08368);
BOTW_EXPORT(0x02f3d1c8, &uking::ui::initUiPaneBindings_02f3d1c8);
BOTW_EXPORT(0x0306df08, &uking::ui::getShopItemChecked_0306df08);
BOTW_EXPORT(0x0306dfe0, &uking::ui::setShopItemChecked_0306dfe0);
BOTW_EXPORT(0x03083d20, &uking::ui::compareUiFormattedLabels_03083d20);
BOTW_EXPORT(0x02b61a68, &uking::ui::checkActorGaugeValue_02b61a68);
BOTW_EXPORT(0x02b79994, &uking::ui::spawnActorWithFlagA_02b79994);
BOTW_EXPORT(0x02c46bd0, &uking::ui::syncUiCameraTargetPos_02c46bd0);
BOTW_EXPORT(0x03049c68, &uking::ui::resetUiManagerState_03049c68);
BOTW_EXPORT(0x02b793f4, &uking::ui::spawnActorWithFlagB_02b793f4);
BOTW_EXPORT(0x02c1c9f0, &uking::ui::applyActorMaterialHit_02c1c9f0);
BOTW_EXPORT(0x02c56f08, &uking::ui::enableUiInputGroups_02c56f08);
BOTW_EXPORT(0x02c56fd8, &uking::ui::disableUiInputGroups_02c56fd8);
BOTW_EXPORT(0x02d4b304, &uking::ui::updateActorBoneMotion_02d4b304);
BOTW_EXPORT(0x030cea58, &uking::ui::createResourceHelper_030cea58);
BOTW_EXPORT(0x02b83600, &uking::ui::submitUiShapeMarker_02b83600);
BOTW_EXPORT(0x02bc28bc, &uking::ui::bindActorActionDelegates_02bc28bc);
BOTW_EXPORT(0x02d81eec, &uking::ui::checkActorVerticalClearance_02d81eec);
BOTW_EXPORT(0x02e65ebc, &uking::ui::unprojectViewportRayDir_02e65ebc);
BOTW_EXPORT(0x02fe37f0, &uking::ui::setUiIndexedSubPaneText_02fe37f0);
BOTW_EXPORT(0x0301c518, &uking::ui::setUiPaneIconByName_0301c518);
BOTW_EXPORT(0x030ab814, &uking::ui::approxExp2Signed_030ab814);
BOTW_EXPORT(0x0404011c, &uking::ui::registerCollisionAgents_0404011c);
BOTW_EXPORT(0x040098ec, &uking::ui::registerCollisionAgents_040098ec);
BOTW_EXPORT(0x04043d18, &uking::ui::registerCollisionAgents_04043d18);
BOTW_EXPORT(0x03ff4f5c, &uking::ui::initCollisionPairStateA_03ff4f5c);
BOTW_EXPORT(0x04083b48, &uking::ui::computeShapeBufferSizes_04083b48);
BOTW_EXPORT(0x040c9ad8, &uking::ui::dispatchConstraintBodies_040c9ad8);
BOTW_EXPORT(0x04213dac, &uking::ui::constructWorkerThread_04213dac);
BOTW_EXPORT(0x03fbc8b0, &uking::ui::getStreamGroupElement_03fbc8b0);
BOTW_EXPORT(0x0403e210, &uking::ui::processCollisionManifold_0403e210);
BOTW_EXPORT(0x04059c50, &uking::ui::registerCollisionAgents_04059c50);
BOTW_EXPORT(0x03e31978, &uking::ui::layoutSkeletonBuffers_03e31978);
BOTW_EXPORT(0x0403ed1c, &uking::ui::registerCollisionAgents_0403ed1c);
BOTW_EXPORT(0x040113fc, &uking::ui::registerCollisionAgents_040113fc);
BOTW_EXPORT(0x04054128, &uking::ui::initCollisionPairStateB_04054128);
BOTW_EXPORT(0x03fbc5f8, &uking::ui::getStreamGroupField4C_03fbc5f8);
BOTW_EXPORT(0x03fbdc54, &uking::ui::getStreamGroupPtr140_03fbdc54);
BOTW_EXPORT(0x03fbfe00, &uking::ui::getStreamGroupPtr160_03fbfe00);
BOTW_EXPORT(0x03fbc408, &uking::ui::getStreamEntryField34_03fbc408);
BOTW_EXPORT(0x03ff70dc, &uking::ui::registerCollisionAgents_03ff70dc);
BOTW_EXPORT(0x042e2560, &uking::ui::registerCollisionAgents_042e2560);

} // namespace uking::ui
