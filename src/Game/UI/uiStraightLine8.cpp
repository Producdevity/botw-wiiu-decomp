#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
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
    return *botw::guest_to_host<be<u32>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<f32>>(addr);
#else
    (void)addr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline f64 readGuestF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<f64>>(addr);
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

[[maybe_unused]] inline u8 readU8(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *p;
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline s16 readS16(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *reinterpret_cast<const be<s16>*>(p);
#else
    (void)p;
    return 0;
#endif
}

[[maybe_unused]] inline u16 readU16(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *reinterpret_cast<const be<u16>*>(p);
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *reinterpret_cast<const be<u32>*>(p);
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *reinterpret_cast<const be<s32>*>(p);
#else
    (void)p;
    return 0;
#endif
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return *reinterpret_cast<const be<f32>*>(p);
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

[[maybe_unused]] inline void writeU16(u8* p, u16 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u16>*>(p) = val;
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

struct GuestWrappedBufferedString128 {
    be<u8> flag;
    std::array<u8, 3> pad1;
    GuestBufferedSafeString<128> str;
};
BOTW_CHECK_OFFSET(GuestWrappedBufferedString128, str, 0x04);

struct GuestVector3f {
    be<f32> x;
    be<f32> y;
    be<f32> z;
};
BOTW_CHECK_SIZE(GuestVector3f, 0x0c);

struct GuestLayoutLoadFlags {
    be<u8> flag0;
    be<u8> flag1;
};
BOTW_CHECK_SIZE(GuestLayoutLoadFlags, 0x02);

template <size_t N>
[[maybe_unused]] inline void
initBufferedSafeString(botw::GuestLocal<GuestBufferedSafeString<N>>& str, u32 customVtable) {
#if BOTW_GUEST_LAYOUT
    str->cstr = botw::host_to_guest(str->buf.data());
#else
    str->cstr = 0u;
#endif
    str->vtable = 0x10263950u;
    str->bufferSize = static_cast<u32>(N);
    callVoid(0x030b0fbcu, str.ptr());
    writeU8(guestPtr(static_cast<u32>(str->cstr)), readGuestU8(0x10263a00u));
    str->vtable = customVtable;
}

[[maybe_unused]] inline f64 packedUintToDouble(u32 val) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | static_cast<u64>(val);
    return std::bit_cast<f64>(bits);
}

[[maybe_unused]] inline void loadUiScreenLayout(u8* screen, u8* nameStr, u8* argObj, u32 vtableAddr,
                                                u32 getterFnAddr) {
    botw::GuestLocal<std::array<be<u32>, 4>> handler;
    callVoid(0x02f878ccu, handler.ptr()->data(), readPtr(screen + 0x1cu), screen + 0x20u,
             screen + 0x2cu);
    (*handler.ptr())[0] = vtableAddr;

    botw::GuestLocal<GuestSafeString> layoutName;
    layoutName->cstr = callU32(readGuestU32(readU32(screen + 0x0cu) + 0x84u), screen);
    layoutName->vtable = 0x10263910u;

    u8* foundInfo = callPtr(0x03a37ec0u, readGuestPtr(0x1047e628u), layoutName.ptr());
    botw::GuestLocal<std::array<u8, 16>> resHandle;
    callVoid(0x03a3b2f4u, resHandle.ptr()->data(), foundInfo, readPtr(screen + 0x40u));

    callVoid(readGuestU32(readU32(nameStr + 4u) + 0x1cu), nameStr);

    botw::GuestLocal<GuestLayoutLoadFlags> flags;
    flags->flag0 = 1u;
    flags->flag1 = 0u;

    callVoid(0x03c543b8u, readPtr(screen + 0x18u), readPtr(nameStr), argObj, handler.ptr()->data(),
             resHandle.ptr()->data(), flags.ptr());

    u8* layoutObj = callPtr(getterFnAddr, handler.ptr()->data());
    callVoid(0x03607a34u, screen, layoutObj);
    callVoid(0x02f87950u, handler.ptr()->data(), 0u);
}

} // namespace

namespace uking::ui {

void updateUiResultCountDisplay(u8* screen, u32 categoryIndex, u32 count) {
    botw::GuestLocal<GuestBufferedSafeString<256>> labelBuf;
    initBufferedSafeString(labelBuf, 0x102563d4u);

    if (categoryIndex < 7u) {
        callVoid(0x030b0e10u, labelBuf.ptr(), readGuestPtr(0x10256540u + categoryIndex * 4u));
    }

    botw::GuestLocal<std::array<u8, 8>> textBuf;
    callVoid(0x03a38bf4u, textBuf.ptr()->data());

    botw::GuestLocal<GuestSafeString> msgKey;
    msgKey->cstr = 0x10256568u;
    msgKey->vtable = 0x10263910u;
    callVoid(0x03082c70u, msgKey.ptr(), labelBuf.ptr(), textBuf.ptr()->data());

    msgKey->cstr = 0x1025655cu;
    msgKey->vtable = 0x10263910u;
    callVoid(0x03082d88u, readPtr(screen + 0x18u), msgKey.ptr(), textBuf.ptr()->data());

    u8* countPane = readPtr(screen + 0x1b6cu);
    if (countPane != nullptr) {
        const f64 dblVal = packedUintToDouble(count ^ 0x80000000u) - readGuestF64(0x10256538u);
        callVoid(readGuestU32(readU32(countPane + 0x14u) + 0xbcu), countPane,
                 static_cast<f32>(dblVal));
    }

    callVoid(readGuestU32(readU32(screen + 0x0cu) + 0x2cu), screen, 2u);

    u8* subPane = readPtr(screen + 0x1b68u);
    if (subPane != nullptr) {
        callVoid(readGuestU32(readU32(subPane + 0x14u) + 0xccu), subPane);
    }
}

void setUiAmiiboScreenMode(u8* screen, u32 mode, u8* argObj) {
    writeU32(screen + 0x1b6cu, mode);
    u8* mgr = readGuestPtr(0x10469a78u);
    if (mgr == nullptr) {
        return;
    }

    callVoid(0x02ec8d78u, mgr);

    botw::GuestLocal<GuestSafeString> textKey;
    textKey->cstr = 0x1023db74u;
    textKey->vtable = 0x10263910u;
    callVoid(0x03082e18u, readPtr(screen + 0x18u), textKey.ptr(), guestPtr(0x10549fecu));

    botw::GuestLocal<be<u32>> soundParamA;
    *soundParamA.ptr() = 2u;
    botw::GuestLocal<be<u32>> soundParamB;
    *soundParamB.ptr() = 5u;
    callVoid(0x02de355cu, readGuestPtr(0x104640d8u), soundParamA.ptr(), 0u, soundParamB.ptr());

    if (mode == 0u) {
        callVoid(0x02ec9984u, mgr, 0u, argObj);
        callVoid(readGuestU32(readU32(screen + 0x0cu) + 0x2cu), screen, 1u);
    } else if (mode == 1u) {
        callVoid(0x02ec9984u, mgr, 1u, argObj);
        callVoid(readGuestU32(readU32(screen + 0x0cu) + 0x2cu), screen, 1u);
    }
}

void updateUiBoneHitPosition(u8* self, u8* targetArg, u8* boneName) {
    u8* model = callPtr(0x03798d08u, readPtr(self));
    const s32 boneIdx = static_cast<s32>(callU32(0x03812870u, model, boneName));
    if (boneIdx < 0) {
        return;
    }

    botw::GuestLocal<GuestVector3f> hitPos;
    hitPos->x = readGuestF32(0x10549de8u);
    hitPos->y = readGuestF32(0x10549decu);
    hitPos->z = readGuestF32(0x10549df0u);

    u8* curModel = callPtr(0x03798d08u, readPtr(self));
    u8* boneArr = readPtr(curModel + 0x18u);
    if (static_cast<u32>(boneIdx) < readU32(curModel + 0x14u)) {
        boneArr += static_cast<u32>(boneIdx) * 4u;
    }

    botw::GuestLocal<std::array<u8, 48>> boneMtx;
    callVoid(0x03488a30u, readPtr(boneArr), boneMtx.ptr()->data());

    const f32 bx = readF32(boneMtx.ptr()->data() + 0x0cu);
    const f32 by = readF32(boneMtx.ptr()->data() + 0x1cu);
    const f32 bz = readF32(boneMtx.ptr()->data() + 0x2cu);

    botw::GuestLocal<GuestVector3f> startPos;
    startPos->x = bx;
    startPos->y = by;
    startPos->z = bz;

    botw::GuestLocal<GuestVector3f> endPos;
    endPos->x = bx;
    endPos->y = by - readGuestF32(0x101ab0b8u);
    endPos->z = bz;

    botw::GuestLocal<GuestVector3f> outNormal;
    if (callU32(0x02b678a8u, readGuestF32(0x101aafe8u), startPos.ptr(), endPos.ptr(),
                outNormal.ptr(), hitPos.ptr(), 0u) == 0u) {
        hitPos->x = readGuestF32(0x10549de8u);
        hitPos->y = readGuestF32(0x10549decu);
        hitPos->z = readGuestF32(0x10549df0u);
    }

    callVoid(0x02b0cc74u, self, targetArg, static_cast<u32>(boneIdx), hitPos.ptr());
}

void cleanupUiSessionState(u8* self) {
    u8* mgr = readGuestPtr(0x1047c33cu);

    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = 0x101c5d68u;
    keyStr->vtable = 0x10263910u;

    botw::GuestLocal<std::array<be<u32>, 2>> pmfA;
    (*pmfA.ptr())[0] = readGuestU32(0x101c58f4u);
    (*pmfA.ptr())[1] = readGuestU32(0x101c58f8u);
    botw::GuestLocal<std::array<u8, 16>> delegateA;
    callVoid(0x02c4ed14u, delegateA.ptr()->data(), mgr + 0xd0u, pmfA.ptr()->data());

    botw::GuestLocal<std::array<be<u32>, 2>> pmfB;
    (*pmfB.ptr())[0] = readGuestU32(0x101c58ecu);
    (*pmfB.ptr())[1] = readGuestU32(0x101c58f0u);
    botw::GuestLocal<std::array<u8, 16>> delegateB;
    callVoid(0x02c4ec6cu, delegateB.ptr()->data(), mgr + 0xd0u, pmfB.ptr()->data());

    u8* node = callPtr(0x02c4dd38u, mgr + 0xd0u, readPtr(mgr + 0xd0u), keyStr.ptr());
    if (node != nullptr) {
        callVoid(readGuestU32(readU32(delegateA.ptr()->data()) + 0x0cu), delegateA.ptr()->data(),
                 readPtr(node + 0x18u), 0u);
        u8* nextRoot = callPtr(0x02c4e0c4u, mgr + 0xd0u, readPtr(mgr + 0xd0u), keyStr.ptr());
        writePtr(mgr + 0xd0u, nextRoot);
        if (nextRoot != nullptr) {
            writeU32(nextRoot + 8u, 1u);
        }
    }

    callVoid(0x037d1a48u);
    callVoid(0x037d396cu);
    callVoid(0x02e2b8dcu);
    callVoid(0x02dac124u, readGuestPtr(0x10463fe8u));
    callVoid(0x02daa4d0u);
    callVoid(0x02dac834u);

    u8* subObj = readPtr(self + 0x130u);
    if (subObj != nullptr) {
        callVoid(readGuestU32(readU32(subObj + 0x130u) + 0x1cu), subObj, 3u);
        writeU32(self + 0x130u, 0u);
    }

    callVoid(0x02e57c44u);
    callVoid(0x02e54518u);
    callVoid(0x034145d8u);
}

void initUiShopEntryItem(u8* self, u8* parent, u8* nameArg, u8* itemPtr) {
    writePtr(self + 0x3cu, parent);
    if (parent == nullptr) {
        return;
    }

    callVoid(0x02e818f4u, self + 0x40u, nameArg);
    callVoid(0x02e81c6cu, self);

    u8* curParent = readPtr(self + 0x3cu);
    botw::GuestLocal<be<u32>> listVal;
    *listVal.ptr() = readU32(curParent + 0x24u);
    callVoid(0x03c0e660u, curParent + 0x20u, listVal.ptr(), itemPtr);

    curParent = readPtr(self + 0x3cu);
    const s32 count = readS32(curParent + 0x1f8u);
    const s32 cap = readS32(curParent + 0x1fcu);
    if (count < cap) {
        writePtr(readPtr(curParent + 0x200u) + static_cast<u32>(count) * 4u, itemPtr);
        writeS32(curParent + 0x1f8u, count + 1);
    }

    if (readU8(readPtr(self + 0x40u)) == readGuestU8(0x10263a00u)) {
        u8* defaultName = callPtr(0x03009ed8u, readPtr(self + 0x3cu), self);
        callVoid(0x030b0e10u, self + 0x40u, guestPtr(0x10217cdcu), defaultName);
    }

    callVoid(readGuestU32(readGuestU32(0x1052b01cu) + 0x1cu), guestPtr(0x1052b018u));
    u8* prefixCStr = readGuestPtr(0x1052b018u);
    callVoid(readGuestU32(readU32(self + 0x44u) + 0x1cu), self + 0x40u);
    callVoid(0x030b0e10u, self + 0x2c0u, guestPtr(0x10217cd4u), prefixCStr, readPtr(self + 0x40u));
    callVoid(readGuestU32(readU32(self + 0x2c4u) + 0x1cu), self + 0x2c0u);
    writeU32(self + 8u, readU32(self + 0x2c0u));
}

u32 hasShopItemDescription(u8* itemInfo) {
    const s32 kind = static_cast<s32>(callU32(0x02b26218u, itemInfo));
    const s32 itemIdx = static_cast<s32>(callU32(0x02b26254u, itemInfo));
    botw::GuestLocal<be<s32>> foundIdx;
    *foundIdx.ptr() = -1;
    if (kind == 3) {
        return 0u;
    }

    botw::GuestLocal<GuestBufferedSafeString<64>> prefixBuf;
    initBufferedSafeString(prefixBuf, 0x101ac0e4u);
    callVoid(0x02b25ed4u, prefixBuf.ptr(), kind);

    botw::GuestLocal<GuestBufferedSafeString<64>> keyBuf;
    initBufferedSafeString(keyBuf, 0x101ac0e4u);
    callVoid(0x02b26158u, keyBuf.ptr(), prefixBuf.ptr());

    u8* mgr = readGuestPtr(0x1046d5b0u);
    if (mgr != nullptr) {
        callVoid(0x03210630u, readPtr(readPtr(mgr + 0x70cu)), foundIdx.ptr(), keyBuf.ptr());
    }

    if (static_cast<s32>(*foundIdx.ptr()) < itemIdx) {
        return 0u;
    }

    botw::GuestLocal<be<u32>> outCStr;
    *outCStr.ptr() = 0u;
    callVoid(0x02e1d794u, outCStr.ptr(), keyBuf.ptr(), itemIdx);
    return (readU8(guestPtr(static_cast<u32>(*outCStr.ptr()))) != readGuestU8(0x10263a00u)) ? 1u
                                                                                            : 0u;
}

void destroyUiControllerScreen(u8* self, u32 deleteFlags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x000u, 0x101bf9fcu);
    writeU32(self + 0x0f0u, 0x101bfa0cu);
    writeU32(self + 0x0ecu, 0x101bfa24u);
    writeU32(self + 0x53cu, 0x101bff74u);
    callVoid(0x0420cd64u, self + 0xd48u, 3u, 0x0cu, 0x02c0d2b8u, 0u, 0u);

    if ((guestAddrOf(self) + 0x550u) != 0u) {
        callVoid(0x0420cd64u, self + 0xc7cu, 2u, 0x0cu, 0x02c0d2b8u, 0u, 0u);
        callVoid(0x0420cd64u, self + 0xa9cu, 3u, 0x5cu, 0x02c0d31cu, 0u, 0u);
        static constexpr std::array<u32, 8> kMemberOffsets = {
            0xa90u, 0x780u, 0x774u, 0x768u, 0x75cu, 0x750u, 0x744u, 0x738u,
        };
        for (const u32 off : kMemberOffsets) {
            callVoid(0x0378da14u, self + off);
        }
    }

    callVoid(0x0378da14u, self + 0x544u);
    callVoid(0x03796418u, self, 0u);
    if ((deleteFlags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void updateUiMapPinState(u8* screen) {
    writeU32(screen + 0x1c00u, 0u);
    if (readGuestU32(0x10544988u) != 0u) {
        writeF32(screen + 0x1c3cu, readGuestF32(0x1024df08u));
        callVoid(0x03002304u, screen, 5u);
        return;
    }

    if (readS32(screen + 0x1be0u) == 3) {
        if (callU32(0x02e46488u, screen + 0x1bf8u, readU32(screen + 0x1bd4u),
                    readU32(screen + 0x1bd8u)) == 0u) {
            callVoid(0x02e4600cu, screen + 0x1bccu, 1u);
            callVoid(0x02e1acbcu, readPtr(screen + 0x1c0cu), 0u);

            botw::GuestLocal<GuestSafeString> str;
            str->cstr = 0x1024df7cu;
            str->vtable = 0x10263910u;
            callVoid(0x030b0cb8u, screen + 0x1c34u, str.ptr());
            callVoid(0x03625e5cu, screen + 0xd0u, guestPtr(0x10545190u));
        }
    } else {
        callVoid(0x02e4600cu, screen + 0x1bccu, 1u);
        callVoid(0x02e1acbcu, readPtr(screen + 0x1be4u), 0u);

        botw::GuestLocal<GuestSafeString> str;
        str->cstr = 0x1024df7cu;
        str->vtable = 0x10263910u;
        callVoid(0x030b0cb8u, screen + 0x1c34u, str.ptr());
        callVoid(0x03625e5cu, screen + 0xd0u, guestPtr(0x10545190u));
    }
}

u32 setUiMaterialParam(u8* self, u8* keyStr, u8* valueArg) {
    u8* node = readPtr(self + 0x330u);
    u8* targetPtr = (readU32(node + 0x1cu) != 0u) ? readPtr(readPtr(node + 0x24u)) : nullptr;
    u8* matObj = readPtr(targetPtr);
    if (matObj == nullptr) {
        return 0u;
    }

    botw::GuestLocal<GuestBufferedSafeString<64>> nameBuf;
    initBufferedSafeString(nameBuf, 0x101af9f4u);

    callVoid(readGuestU32(readU32(keyStr + 4u) + 0x1cu), keyStr);
    callVoid(0x030b0e10u, nameBuf.ptr(), guestPtr(0x101afaf0u), readPtr(keyStr));

    const s32 idx = static_cast<s32>(
        callU32(readGuestU32(readU32(matObj + 0x74u) + 0xc4u), matObj, nameBuf.ptr()));
    if (idx >= 0) {
        callVoid(readGuestU32(readU32(matObj + 0x74u) + 0x1b4u), matObj, static_cast<u32>(idx),
                 valueArg);
        return 1u;
    }
    return 0u;
}

void commitUiBufferChanges(u8* self) {
    u8 flags = readU8(self + 0x4du);
    if ((flags & 0x10u) != 0u) {
        writeU8(self + 0x4du, flags & 0xefu);
        callVoid(0x02e89ce0u, self);
        flags = readU8(self + 0x4du);
    }

    const u32 pendingA = readU32(self + 0x44u);
    writeU8(self + 0x4du, flags | 2u);
    const u32 pendingB = readU32(self + 0x48u);
    u16 status = readU16(self + 0x24u);

    if (pendingA == 0u) {
        writeU32(self + 0x3cu, readU32(self + 0x3cu) + pendingB);
        writeU32(self + 0x40u, readU32(self + 0x40u) + pendingB);
        writeU32(self + 0x48u, 0u);
        writeU32(self + 0x44u, 0u);
        writeU8(self + 0x4du, (flags & 0xfeu) | 2u);
    } else {
        writeU8(self + 0x4du, flags | 3u);
        writeU32(self + 0x44u, 0u);
        writeU32(self + 0x40u, readU32(self + 0x40u) + pendingB);
        writeU32(self + 0x38u, readU32(self + 0x38u) + pendingA);
        writeU32(self + 0x3cu, readU32(self + 0x3cu) + pendingB);
        writeU32(self + 0x48u, 0u);
    }

    status &= 0xfe7fu;
    writeU16(self + 0x24u, status);
    const u32 totalSize = readU32(self + 0x38u);
    if (totalSize > 4u) {
        writeU16(self + 0x24u, status & 0xfe7eu);
    }

    botw::GuestLocal<GuestSafeString> tagStr;
    tagStr->cstr = callU32(0x02e1eb78u);
    tagStr->vtable = 0x10263910u;
    callVoid(0x02e1c9acu, totalSize - readU32(self + 0x40u), tagStr.ptr(), 0u);
}

void updateUiSceneLayers(u8* self) {
    callVoid(0x02b8f6a0u, self);
    callVoid(0x02b8f6a4u, self);

    u8* obj = callPtr(0x02c0378cu, self + 0x10u);
    if (obj == nullptr || (guestAddrOf(obj) + 0x550u) == 0u ||
        callU32(0x02c0f15cu, obj + 0xcb8u, 0x80000u) == 0u) {
        callVoid(readGuestU32(readU32(self + 0x0cu) + 0x114u), self);
        callVoid(readGuestU32(readU32(self + 0x0cu) + 0x144u), self);
        callVoid(readGuestU32(readU32(self + 0x0cu) + 0x14cu), self);
        return;
    }

    botw::GuestLocal<std::array<std::array<u8, 56>, 6>> entries;
    for (size_t i = 0; i < entries->size(); ++i) {
        callVoid(0x02e53680u, (*entries.ptr())[i].data());
    }
    callVoid(0x02b8f6e4u, self, entries.ptr()->data());
    callVoid(readGuestU32(readU32(self + 0x0cu) + 0x114u), self);
    callVoid(0x02b8f9bcu, self, entries.ptr()->data());
    callVoid(readGuestU32(readU32(self + 0x0cu) + 0x144u), self);
    callVoid(readGuestU32(readU32(self + 0x0cu) + 0x14cu), self);
}

void resetUiGlobalOverlays() {
    callVoid(0x02e2a248u, readGuestPtr(0x10467be0u), 0u);

    u8* eventMgr = readGuestPtr(0x1046d3acu);
    if (eventMgr != nullptr) {
        writeU32(eventMgr + 0x1752cu, readU32(eventMgr + 0x1752cu) & 0xfffffffdu);
    }

    botw::GuestLocal<be<u32>> zeroArg;
    *zeroArg.ptr() = 0u;
    callVoid(0x0383cea8u, readGuestPtr(0x1047c6e0u), zeroArg.ptr());

    callVoid(0x03786f18u, readGuestPtr(0x1047c210u), 0u);
    callVoid(0x03786f24u, readGuestPtr(0x1047c210u), 1u);
    writeU8(readGuestPtr(0x1047b444u) + 0x6b4u, 0u);
    callVoid(0x031755a4u, readGuestPtr(0x1046ce48u), 0u);
    callVoid(0x03179ea4u, readGuestPtr(0x1046ce60u), 0u);
    callVoid(0x037ffec0u, readGuestPtr(0x1047c3d8u), 0u, 0u);
    callVoid(0x0378f1c0u, readGuestPtr(0x1047c244u), 0x7fu);
    callVoid(0x0378f1d0u, readGuestPtr(0x1047c244u));

    u8* pauseObj = readGuestPtr(0x1047bf14u);
    if (pauseObj != nullptr && (readU32(pauseObj + 0x944u) & 2u) != 0u) {
        callVoid(0x036f4f2cu, pauseObj, 0u);
    }

    u8* hudTarget = readPtr(readGuestPtr(0x1046f428u) + 0x1f0u);
    writeU32(hudTarget + 4u, readU32(hudTarget + 4u) & 0xfffffffeu);
}

void updateUiAlbumIcon(u8* self, s32 iconIdx) {
    if (iconIdx < 23 && callU32(0x02f0d8f4u, self, iconIdx) != 0u) {
        if (readS32(self + 0x240u) != iconIdx) {
            botw::GuestLocal<GuestBufferedSafeString<128>> nameBuf;
            initBufferedSafeString(nameBuf, 0x102233fcu);
            callVoid(0x02f0f52cu, iconIdx, nameBuf.ptr());

            botw::GuestLocal<GuestBufferedSafeString<128>> pathBuf;
            initBufferedSafeString(pathBuf, 0x102233fcu);

            callVoid(readGuestU32(static_cast<u32>(nameBuf->vtable) + 0x1cu), nameBuf.ptr());
            callVoid(0x030b0e10u, pathBuf.ptr(), guestPtr(0x1022404cu),
                     guestPtr(static_cast<u32>(nameBuf->cstr)));
            callVoid(0x0305e58cu, self + 0xfcu, pathBuf.ptr(), 0u);
            writeS32(self + 0x240u, iconIdx);
        }
    } else {
        callVoid(0x0305d818u, self + 0xfcu, 0u);
        writeU32(self + 0x240u, 0xffffffffu);
    }
}

void updateUiSlotHighlight(u8* screen, u32 slotIdx, u32 enable) {
    u8* pane = callPtr(0x02fed7b8u, screen, slotIdx);
    if (pane == nullptr) {
        return;
    }

    const u32 shift = slotIdx & 0x3fu;
    const u8 bit = (shift < 8u) ? static_cast<u8>(1u << shift) : 0u;

    if (enable != 0u) {
        if (readF32(pane + 0x2cu) == readGuestF32(0x1024adccu)) {
            callVoid(readGuestU32(readU32(pane + 0x14u) + 0xb4u), readGuestF32(0x1024add8u), pane,
                     0u);
            writeU8(screen + 0x1dc9u, readU8(screen + 0x1dc9u) & static_cast<u8>(~bit));
        } else {
            writeU8(screen + 0x1dc9u, readU8(screen + 0x1dc9u) | bit);
        }
    } else {
        callVoid(readGuestU32(readU32(pane + 0x14u) + 0xb4u), readGuestF32(0x1024ae10u), pane, 0u);
        writeU8(screen + 0x1dc9u, readU8(screen + 0x1dc9u) & static_cast<u8>(~bit));
    }
}

void initUiSaveSubPanes(u8* self, u8* argObj) {
    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->cstr = 0x10231560u;
    keyStr->vtable = 0x10263910u;
    callVoid(0x02f35714u, self + 0x30u, argObj, readPtr(self), keyStr.ptr());

    keyStr->cstr = 0x10231540u;
    keyStr->vtable = 0x10263910u;
    callVoid(0x02f357acu, self + 0x30u, readPtr(self), keyStr.ptr());

    callVoid(0x02f70348u, self + 0x30u);

    u8* rootPane = readPtr(self);
    if (rootPane == nullptr) {
        return;
    }

    writePtr(self + 0x2ecu, callPtr(0x03a2f710u, rootPane, guestPtr(0x10231550u), 0u));
    writePtr(self + 0x2f0u, callPtr(0x03a2f710u, readPtr(self), guestPtr(0x10231548u), 0u));

    u8* paneA = callPtr(0x03a2f710u, readPtr(self), guestPtr(0x10231558u), 0u);
    writePtr(self + 0x2f4u, paneA);
    if (paneA != nullptr) {
        callVoid(readGuestU32(readU32(paneA + 0x14u) + 0xd4u), paneA);
    }

    u8* paneB = callPtr(0x03a2f710u, readPtr(self), guestPtr(0x1023154cu), 0u);
    writePtr(self + 0x2f8u, paneB);
    if (paneB != nullptr) {
        callVoid(readGuestU32(readU32(paneB + 0x14u) + 0xccu), paneB);
    }
}

void updateUiQuestTitleWindow(u8* screen, u8* argObj) {
    callVoid(0x02fe3d80u, screen, 7u);
    callVoid(0x02e6d924u, screen + 0x1df8u, argObj);

    u8* subWin = readPtr(screen + 0x1f24u);
    if (subWin == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 8>> textBuf;
    callVoid(0x03a38bf4u, textBuf.ptr()->data());

    const u32 idxA = readGuestU32(0x10543874u);
    u8* entryA = readGuestPtr(0x10543878u) + ((idxA > 6u) ? 0x48u : 0u);
    callVoid(0x03082c70u, guestPtr(0x10543854u), entryA + 4u, textBuf.ptr()->data());

    botw::GuestLocal<GuestSafeString> paneKey;
    paneKey->cstr = 0x10249434u;
    paneKey->vtable = 0x10263910u;
    callVoid(0x03082d88u, readPtr(subWin + 0x0cu), paneKey.ptr(), textBuf.ptr()->data());

    paneKey->cstr = 0x10249428u;
    paneKey->vtable = 0x10263910u;
    const u32 idxB = readGuestU32(0x10543874u);
    u8* entryB = readGuestPtr(0x10543878u) + ((idxB > 6u) ? 0x48u : 0u);
    callVoid(0x03083e54u, readPtr(subWin + 0x0cu), paneKey.ptr(), readPtr(entryB));

    callVoid(readGuestU32(readU32(subWin + 0x10u) + 0x2cu), subWin, 1u);
    callVoid(0x03a3fd18u, screen);
}

u32 handleUiMessageType9(u8* self, u8* msg) {
    if (callU32(0x02b343fcu, self, msg) != 0u) {
        return 1u;
    }

    u8* typePtr = callPtr(readGuestU32(readU32(msg) + 0x24u), msg);
    if (readU32(typePtr) == 0x08000009u) {
        u8* sender = callPtr(readGuestU32(readU32(msg) + 0x2cu), msg);
        callVoid(0x0378dc60u, self, sender);
        writeU8(self + 0x1cu, 1u);

        u8* dataPtr = callPtr(readGuestU32(readU32(msg) + 0x14u), msg);
        writeU32(self + 0x0cu, readU32(dataPtr + 0x00u));
        writeU32(self + 0x10u, readU32(dataPtr + 0x04u));
        writeU32(self + 0x14u, readU32(dataPtr + 0x08u));
        writeU32(self + 0x18u, readU32(dataPtr + 0x0cu));
        return 1u;
    }
    return 0u;
}

void setUiShopItemCategory(u8* screen, s32 category) {
    if (readS32(screen + 0x1bd4u) != category) {
        if (category == -1) {
            callVoid(0x0305d818u, screen + 0x1d3cu, 0u);
            u8* preview = callPtr(0x02fc8534u, screen, 0xffffffffu);
            callVoid(0x02f27ba0u, screen + 0x1b7cu, preview);
            writeU32(screen + 0x1bd4u, 0xffffffffu);
            return;
        }

        botw::GuestLocal<GuestWrappedBufferedString128> wrapped;
        wrapped->flag = 0u;
#if BOTW_GUEST_LAYOUT
        wrapped->str.cstr = botw::host_to_guest(wrapped->str.buf.data());
#else
        wrapped->str.cstr = 0u;
#endif
        wrapped->str.vtable = 0x10263950u;
        wrapped->str.bufferSize = 128u;
        callVoid(0x030b0fbcu, &wrapped->str);
        writeU8(guestPtr(static_cast<u32>(wrapped->str.cstr)), readGuestU8(0x10263a00u));
        wrapped->str.vtable = 0x10243a7cu;

        botw::GuestLocal<std::array<u8, 8>> tempA;
        botw::GuestLocal<std::array<u8, 8>> tempB;
        callVoid(0x03a38bf4u, tempA.ptr()->data());
        callVoid(0x03a38bf4u, tempB.ptr()->data());
        callVoid(0x0307a924u, category, wrapped.ptr(), 0xffffffffu);
        callVoid(0x0308a370u);
        callVoid(0x0305e58cu, screen + 0x1d3cu, &wrapped->str, 0u);
        callVoid(0x0308a37cu);
    }

    u8* preview = callPtr(0x02fc8534u, screen, category);
    callVoid(0x02f27ba0u, screen + 0x1b7cu, preview);
    writeS32(screen + 0x1bd4u, category);
}

void setUiCaptionLabelByState(u8* screen, s32 state) {
    botw::GuestLocal<std::array<u8, 8>> textBuf;
    callVoid(0x03a38bf4u, textBuf.ptr()->data());

    u32 msgIdAddr = 0x10249cacu;
    if (state == 0) {
        msgIdAddr = 0x10249c9cu;
    } else if (state == 2) {
        msgIdAddr = 0x10249ca4u;
    }

    botw::GuestLocal<GuestSafeString> msgKey;
    msgKey->cstr = msgIdAddr;
    msgKey->vtable = 0x10263910u;
    callVoid(0x03082c70u, guestPtr(0x105439d8u), msgKey.ptr(), textBuf.ptr()->data());

    botw::GuestLocal<GuestSafeString> paneKey;
    paneKey->cstr = 0x10249cb4u;
    paneKey->vtable = 0x10263910u;
    callVoid(0x03082d88u, readPtr(screen + 0x18u), paneKey.ptr(), textBuf.ptr()->data());
}

void updateUiMapScreenInputMode(u8* screen, s32 mode) {
    callVoid(0x030bb668u, screen + 0x1be0u);
    if (mode == 3) {
        writeU32(screen + 0x1b70u, callU32(0x02ffeff8u, screen));
        callVoid(0x03625e5cu, screen + 0xd0u, guestPtr(0x105448dcu));
    } else {
        u8* curState = callPtr(0x03625f14u, screen + 0xd0u);
        const u32 curRtti = callU32(readGuestU32(readU32(curState + 8u) + 0x14u), curState);
        const u32 rttiA =
            callU32(readGuestU32(readGuestU32(0x105448b4u) + 0x14u), guestPtr(0x105448acu));
        if (curRtti != rttiA) {
            const u32 curRtti2 = callU32(readGuestU32(readU32(curState + 8u) + 0x14u), curState);
            const u32 rttiB =
                callU32(readGuestU32(readGuestU32(0x105448e4u) + 0x14u), guestPtr(0x105448dcu));
            if (curRtti2 != rttiB) {
                callVoid(0x03625e5cu, screen + 0xd0u, guestPtr(0x105448acu));
            }
        }
    }
    callVoid(0x030bb69cu, screen + 0x1be0u);
}

void updateUiCameraProjectionParams(u8* self) {
    callVoid(0x02e58adcu, readF32(readPtr(self + 0x178u)), readF32(readPtr(self + 0x17cu)),
             self + 0x1e0u, self + 0x1e4u);
    writeF32(self + 0x1e8u, callF32(0x02b93924u, readF32(readPtr(self + 0x180u)), self));
    writeF32(self + 0x1ecu, callF32(0x02b93924u, readF32(readPtr(self + 0x184u)), self));
    writeF32(self + 0x1f0u, callF32(0x02e58b1cu, readF32(readPtr(self + 0x1a0u))));
    writeF32(self + 0x1f4u, callF32(0x02e58b1cu, readF32(readPtr(self + 0x1a4u))));
    writeF32(self + 0x1f8u, callF32(0x02b93924u, readF32(readPtr(self + 0x1a8u)), self));
    writeF32(self + 0x1fcu, callF32(0x02b93924u, readF32(readPtr(self + 0x1acu)), self));
    writeF32(self + 0x200u, callF32(0x02b93924u, readF32(readPtr(self + 0x1c4u)), self));
    writeF32(self + 0x204u, callF32(0x02b93924u, readF32(readPtr(self + 0x1c8u)), self));
    writeF32(self + 0x208u, callF32(0x02e58b34u, readF32(readPtr(self + 0x1d4u))));

    u32 tailVal = 0u;
    if (callU32(0x02b93964u, self) != 0u) {
        tailVal = readU32(readPtr(self + 0x1d8u));
    }
    writeU32(self + 0x20cu, tailVal);
}

void invokeVector3Delegate(u8* outVec, u8* delegatePtr) {
    u8* obj = readPtr(delegatePtr + 4u);
    const s16 idx = readS16(delegatePtr + 0x0au);

    botw::GuestLocal<std::array<be<u32>, 3>> result;
    if (obj == nullptr || idx == 0) {
        callVoid(0x04211384u, result.ptr()->data(), 0x0cu);
    } else {
        const s32 adjOffset = static_cast<s32>(readS16(delegatePtr + 8u));
        u8* adjObj = obj + adjOffset;
        if (idx < 0) {
            callVoid(readU32(delegatePtr + 0x0cu), result.ptr()->data(), adjObj);
        } else {
            const s32 vtblOffset = static_cast<s32>(readS16(delegatePtr + 0x0eu));
            u8* vtbl = readPtr(adjObj + vtblOffset);
            callVoid(readU32(vtbl + static_cast<u32>(idx) * 8u + 4u), result.ptr()->data(), adjObj);
        }
    }

    writeU32(outVec + 0u, static_cast<u32>((*result.ptr())[0]));
    writeU32(outVec + 4u, static_cast<u32>((*result.ptr())[1]));
    writeU32(outVec + 8u, static_cast<u32>((*result.ptr())[2]));
}

void registerActorLinkBySuffix(u8* self, u8* suffixName) {
    u8* owner = readPtr(self + 4u);
    u8* mgr = callPtr(readGuestU32(readU32(owner + 0xe8u) + 0x32cu), owner);
    if (mgr == nullptr) {
        return;
    }

    botw::GuestLocal<GuestBufferedSafeString<64>> nameBuf;
    initBufferedSafeString(nameBuf, 0x101ac87cu);

    botw::GuestLocal<std::array<u8, 20>> pathBuf;
    u8* strObj = callPtr(0x030afd4cu, pathBuf.ptr()->data(), nameBuf.ptr());
    u8* splitObj = callPtr(0x030afc14u, strObj, guestPtr(0x101ac9ccu));

    botw::GuestLocal<std::array<u8, 4>> suffixHolder;
    writePtr(suffixHolder.ptr()->data(), suffixName);

    botw::GuestLocal<std::array<u8, 32>> prefixStr;
    if (callU32(0x030af5b4u, splitObj, prefixStr.ptr()->data()) != 0u) {
        u8* prefixArg = (readU8(prefixStr.ptr()->data()) == 0u) ? nullptr : prefixStr.ptr()->data();
        callVoid(0x030b06f8u, suffixHolder.ptr()->data(), prefixArg, readPtr(splitObj + 4u));
    }
    callVoid(0x030af868u, splitObj);

    botw::GuestLocal<std::array<u8, 16>> tempObj;
    callVoid(0x030af204u, tempObj.ptr()->data(), 0u);
    callVoid(0x031271a8u, mgr, nameBuf.ptr());
}

void loadUiScreenLayoutA(u8* screen, u8* nameStr, u8* argObj) {
    loadUiScreenLayout(screen, nameStr, argObj, 0x1022cbe0u, 0x02f45200u);
}

void loadUiScreenLayoutB(u8* screen, u8* nameStr, u8* argObj) {
    loadUiScreenLayout(screen, nameStr, argObj, 0x1022d8d4u, 0x02f4ca08u);
}

void loadUiScreenLayoutC(u8* screen, u8* nameStr, u8* argObj) {
    loadUiScreenLayout(screen, nameStr, argObj, 0x1022e1f4u, 0x02f500f4u);
}

void loadUiScreenLayoutD(u8* screen, u8* nameStr, u8* argObj) {
    loadUiScreenLayout(screen, nameStr, argObj, 0x1022f2a8u, 0x02f5cc74u);
}

u32 setUiFormattedCaptionIfFound(u8* screen, u8* argStr) {
    botw::GuestLocal<std::array<u8, 8>> textBuf;
    callVoid(0x03a38bf4u, textBuf.ptr()->data());
    if (callU32(0x030833c0u, argStr, textBuf.ptr()->data()) != 0u) {
        return 0u;
    }

    botw::GuestLocal<GuestSafeString> paneKey;
    paneKey->cstr = 0x1023679cu;
    paneKey->vtable = 0x10263910u;
    if (callU32(0x03082d88u, readPtr(screen + 0x18u), paneKey.ptr(), textBuf.ptr()->data()) == 0u) {
        return 0u;
    }

    callVoid(readGuestU32(readU32(argStr + 4u) + 0x1cu), argStr);

    botw::GuestLocal<std::array<u8, 80>> formattedStr;
    callVoid(0x02f8cf4cu, formattedStr.ptr()->data(), guestPtr(0x102367a8u), readPtr(argStr));

    botw::GuestLocal<GuestSafeString> msgKey;
    msgKey->cstr = 0x102367b4u;
    msgKey->vtable = 0x10263910u;
    callVoid(0x03082c70u, msgKey.ptr(), formattedStr.ptr()->data(), textBuf.ptr()->data());

    msgKey->cstr = 0x102367d0u;
    msgKey->vtable = 0x10263910u;
    callVoid(0x03082d88u, readPtr(screen + 0x18u), msgKey.ptr(), textBuf.ptr()->data());
    return 1u;
}

void loadUiScreenLayoutE(u8* screen, u8* nameStr, u8* argObj) {
    loadUiScreenLayout(screen, nameStr, argObj, 0x10240c8cu, 0x02faf3a4u);
}

void loadUiScreenLayoutF(u8* screen, u8* nameStr, u8* argObj) {
    loadUiScreenLayout(screen, nameStr, argObj, 0x10242978u, 0x02fbb228u);
}

BOTW_EXPORT(0x03030af4, &updateUiResultCountDisplay);
BOTW_EXPORT(0x02fa5860, &setUiAmiiboScreenMode);
BOTW_EXPORT(0x02b0cdfc, &updateUiBoneHitPosition);
BOTW_EXPORT(0x02c48f64, &cleanupUiSessionState);
BOTW_EXPORT(0x02e81f80, &initUiShopEntryItem);
BOTW_EXPORT(0x02b26288, &hasShopItemDescription);
BOTW_EXPORT(0x02c03ecc, &destroyUiControllerScreen);
BOTW_EXPORT(0x030040d4, &updateUiMapPinState);
BOTW_EXPORT(0x02b5bfbc, &setUiMaterialParam);
BOTW_EXPORT(0x02e8b4d4, &commitUiBufferChanges);
BOTW_EXPORT(0x02b8fc94, &updateUiSceneLayers);
BOTW_EXPORT(0x02e34f90, &resetUiGlobalOverlays);
BOTW_EXPORT(0x02f0f6c8, &updateUiAlbumIcon);
BOTW_EXPORT(0x02fed884, &updateUiSlotHighlight);
BOTW_EXPORT(0x02f70380, &initUiSaveSubPanes);
BOTW_EXPORT(0x02fe3fe4, &updateUiQuestTitleWindow);
BOTW_EXPORT(0x02b3637c, &handleUiMessageType9);
BOTW_EXPORT(0x02fc85a4, &setUiShopItemCategory);
BOTW_EXPORT(0x02fe8a1c, &setUiCaptionLabelByState);
BOTW_EXPORT(0x02fff358, &updateUiMapScreenInputMode);
BOTW_EXPORT(0x02b93984, &updateUiCameraProjectionParams);
BOTW_EXPORT(0x02c21d80, &invokeVector3Delegate);
BOTW_EXPORT(0x02b30628, &registerActorLinkBySuffix);
BOTW_EXPORT(0x02f482d8, &loadUiScreenLayoutA);
BOTW_EXPORT(0x02f4df58, &loadUiScreenLayoutB);
BOTW_EXPORT(0x02f53b2c, &loadUiScreenLayoutC);
BOTW_EXPORT(0x02f5d9cc, &loadUiScreenLayoutD);
BOTW_EXPORT(0x02f8c984, &setUiFormattedCaptionIfFound);
BOTW_EXPORT(0x02fb05c8, &loadUiScreenLayoutE);
BOTW_EXPORT(0x02fbd700, &loadUiScreenLayoutF);

} // namespace uking::ui
