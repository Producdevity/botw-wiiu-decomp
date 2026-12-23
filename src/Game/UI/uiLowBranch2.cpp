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

[[maybe_unused]] constexpr u32 kCafeOsFsAddClientAddr = 0x04004e78u;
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

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

[[maybe_unused]] inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

[[maybe_unused]] inline u32 guestAddrOf(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(p);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(p));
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
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
#else
    (void)p;
    return 0u;
#endif
}

[[maybe_unused]] inline s32 readS32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(p));
#else
    (void)p;
    return 0;
#endif
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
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
    *reinterpret_cast<botw::be<u16>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeU32(u8* p, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeS32(u8* p, s32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<s32>*>(p) = val;
#else
    (void)p;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeF32(u8* p, f32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<f32>*>(p) = val;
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

struct [[maybe_unused]] GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtable;
};

template <size_t N> struct [[maybe_unused]] GuestBufferedSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtable;
    botw::be<u32> bufferSize;
    std::array<u8, N> buf;
};

template <size_t N>
[[maybe_unused]] inline u8 initBufferedSafeString(botw::GuestLocal<GuestBufferedSafeString<N>>& str,
                                                  u32 customVtable) {
#if BOTW_GUEST_LAYOUT
    str->cstr = botw::host_to_guest(str->buf.data());
#else
    str->cstr = 0u;
#endif
    str->vtable = kBufferedSafeStringVtblAddr;
    str->bufferSize = static_cast<u32>(N);
    callVoid(0x030b0fbcu, str.ptr());
    const u8 emptyCh = readGuestU8(0x10263a00u);
    writeU8(guestPtr(static_cast<u32>(str->cstr)), emptyCh);
    str->vtable = customVtable;
    return emptyCh;
}

[[maybe_unused]] inline s32 ppcFctiwz(f32 val) {
    if (val >= 2147483648.0f) {
        return 0x7fffffff;
    }
    if (val < -2147483648.0f) {
        return static_cast<s32>(0x80000000u);
    }
    if (std::isnan(val)) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] inline f32 s32ToF32ViaBias(s32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) |
                     static_cast<u64>(static_cast<u32>(val) ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - bias);
}

template <u32 VtblInner, u32 VtblMid, u32 VtblOuter>
[[maybe_unused]] inline u8* initStateArgDescriptor(u8* out, u8* val_1, u8* val_2, const u8* pair0,
                                                   const u8* pair1, const u8* pair2,
                                                   const u8* pair3) {
    if (out == nullptr) {
        out = callPtr(0x0308e578u, 0x30u);
        if (out == nullptr) {
            return nullptr;
        }
    }

    const u32 w00 = readU32(pair0 + 0x00u);
    const u32 w04 = readU32(pair0 + 0x04u);
    const u32 w10 = readU32(pair1 + 0x00u);
    const u32 w14 = readU32(pair1 + 0x04u);
    const u32 w20 = readU32(pair2 + 0x00u);
    const u32 w24 = readU32(pair2 + 0x04u);
    const u32 w30 = readU32(pair3 + 0x00u);
    const u32 w34 = readU32(pair3 + 0x04u);

    u8* mid = out;
    if (mid != nullptr) {
        u8* inner = mid;
        if (inner != nullptr) {
            writeU32(inner + 0x08u, VtblInner);
            if (readGuestU32(0x10486770u) == 0u) {
                writeGuestU32(0x10486770u, 1u);
                writeGuestU32(0x10490b54u, 1u);
                writePtr(inner + 0x04u, val_2);
                writeU32(inner + 0x00u, 1u);
            } else {
                const u32 nextId = readGuestU32(0x10490b54u) + 1u;
                writeGuestU32(0x10490b54u, nextId);
                writeU32(inner + 0x00u, nextId);
                writePtr(inner + 0x04u, val_2);
            }
        }
        writeU32(mid + 0x08u, VtblMid);
        writeU32(mid + 0x0cu, w00);
        writeU32(mid + 0x10u, w04);
        writeU32(mid + 0x14u, w10);
        writeU32(mid + 0x18u, w14);
        writeU32(mid + 0x1cu, w20);
        writeU32(mid + 0x20u, w24);
        writeU32(mid + 0x24u, w30);
        writeU32(mid + 0x28u, w34);
    }

    writePtr(out + 0x2cu, val_1);
    writeU32(out + 0x08u, VtblOuter);
    return out;
}

[[maybe_unused]] inline u32 dispatchUiModeCheck(u8* strA, u8* strB, u32 flag, u32 directFnAddr,
                                                u32 dualFnAddr, u32 cstrAddr) {
    u8* mgr = readGuestPtr(0x1046d5b0u);
    if (mgr == nullptr) {
        return 0u;
    }
    if (flag == 0u) {
        return callU32(directFnAddr, mgr, strA, strB);
    }
    botw::GuestLocal<GuestSafeString> tagStr;
    tagStr->cstr = cstrAddr;
    tagStr->vtable = kSafeStringVtblAddr;
    callVoid(0x032002d4u, mgr, 1u, tagStr.ptr());
    writeU32(mgr + 0x730u, readU32(mgr + 0x730u) | 0x800u);
    if (readU8(mgr + 0x706u) != 0u) {
        return 0u;
    }
    const u32 primaryRes = callU32(dualFnAddr, readPtr(readPtr(mgr + 0x6fcu)), strA, strB,
                                   readU8(mgr + 0x704u), 1u, 1u);
    if (primaryRes != 0u && readU8(mgr + 0x705u) != 0u) {
        callVoid(dualFnAddr, readPtr(readPtr(mgr + 0x700u)), strA, strB, readU8(mgr + 0x704u), 1u,
                 1u);
    }
    return primaryRes;
}

[[maybe_unused]] inline void destroyUiTrackedMember(u8* self, u32 checkOff, u32 ptrOff, u32 vtblOff,
                                                    u32 vtblVal) {
    if ((guestAddrOf(self) + checkOff) != 0u) {
        writeU32(self + vtblOff, vtblVal);
        if (callU32(0x0378da88u, self + ptrOff) != 0u) {
            callVoid(0x0378da14u, self + ptrOff);
        }
        callVoid(0x0378da14u, self + ptrOff);
    }
}

[[maybe_unused]] inline void releaseUiPaneTag(u8* pane, u32 tagAddr) {
    u8* mgr = readPtr(pane + 0x10u);
    const u32 nameAddr = readU32(readPtr(pane + 0x14u));
    callVoid(0x03b9f470u, mgr, guestPtr(tagAddr), nameAddr);
    callVoid(0x03ba12a8u, mgr, pane, guestPtr(tagAddr), readU32(readPtr(pane + 0x14u)));
    callVoid(0x03b95c88u, pane);
}

[[maybe_unused]] inline void initGuestHandle(u8* handle) {
    writeU8(handle + 0x00u, 0u);
    writeU32(handle + 0x04u, 0u);
    writeU8(handle + 0x08u, 0u);
}

} // namespace

namespace uking::ui {

void updateQuestCounter_02fcce60(u8* self) {
    if (callU32(0x03089aa8u) != 0u) {
        return;
    }

    const s32 prevTarget = readS32(self + 0x1b6cu);
    botw::GuestLocal<GuestSafeString> str;
    str->cstr = callU32(0x02e1eb84u);
    str->vtable = kSafeStringVtblAddr;
    if (callU32(0x02e1dba4u, self + 0x1b6cu, str.ptr()) != 0u) {
        callVoid(0x02e6c164u, self + 0x1b8cu,
                 static_cast<u32>(readS32(self + 0x1b6cu) - prevTarget));
    }

    callVoid(0x02e6c16cu, self + 0x1b8cu);
    const s32 step =
        static_cast<s32>(callU32(0x03089dfcu, readU32(self + 0x1b68u), readU32(self + 0x1b6cu)));
    const s32 cur = readS32(self + 0x1b68u) + step;
    str->vtable = kSafeStringVtblAddr;
    str->cstr = 0x102446b0u;
    writeS32(self + 0x1b68u, cur);
    callVoid(0x03089e5cu, readPtr(self + 0x18u), str.ptr(), static_cast<u32>(cur),
             readU32(self + 0x1b6cu));

    if (readU32(self + 0x1b68u) == readU32(self + 0x1b6cu)) {
        callVoid(0x02e6bd88u, self + 0x1bb0u);
        if (readS32(self + 0x1b88u) == 1) {
            callVoid(0x03625e5cu, self + 0xd0u, guestPtr(0x105429d4u));
            return;
        }
        callVoid(0x03625e5cu, self + 0xd0u, guestPtr(0x10542974u));
        return;
    }

    botw::GuestLocal<botw::be<u32>> flagVal;
    if (readU8(self + 0x1ba8u) != 0u) {
        *flagVal.ptr() = 0u;
        callVoid(0x02e6bca8u, self + 0x1bb0u, flagVal.ptr());
        return;
    }
    *flagVal.ptr() = 1u;
    callVoid(0x02e6bca8u, self + 0x1bb0u, flagVal.ptr());
}

void bindModeLabel_02fe8b2c(u8* self, u32 unused, u32 mode) {
    (void)unused;
    u8* res = callPtr(0x03a28768u, readPtr(self + 0x1cu));
    if (res == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 8>> outStr;
    callVoid(0x03a38bf4u, outStr.ptr()->data());

    botw::GuestLocal<GuestSafeString> keyStr;
    keyStr->vtable = kSafeStringVtblAddr;
    if (mode == 0u) {
        keyStr->cstr = 0x10249cc0u;
    } else if (mode == 1u) {
        keyStr->cstr = 0x10249cc8u;
    } else if (mode == 2u) {
        keyStr->cstr = 0x10249cd0u;
    } else if (mode == 3u) {
        keyStr->cstr = 0x10249cd8u;
    } else if (mode == 4u) {
        keyStr->cstr = 0x10249ce0u;
    } else {
        return;
    }
    callVoid(0x03082c70u, guestPtr(0x105439d8u), keyStr.ptr(), outStr.ptr()->data());

    botw::GuestLocal<GuestSafeString> paneKey;
    paneKey->cstr = 0x10249ce8u;
    paneKey->vtable = kSafeStringVtblAddr;
    callVoid(0x03082d88u, readPtr(res + 0x0cu), paneKey.ptr(), outStr.ptr()->data());
}

u8* createStateArgDescriptorA_02f5bcb4(u8* out, u8* val_1, u8* val_2, const u8* pair0,
                                       const u8* pair1, const u8* pair2, const u8* pair3) {
    return initStateArgDescriptor<0x1022e5d8u, 0x1022e6d0u, 0x1022e720u>(out, val_1, val_2, pair0,
                                                                         pair1, pair2, pair3);
}

u8* createStateArgDescriptorB_02fa39e4(u8* out, u8* val_1, u8* val_2, const u8* pair0,
                                       const u8* pair1, const u8* pair2, const u8* pair3) {
    return initStateArgDescriptor<0x1023c3f0u, 0x1023c4e8u, 0x1023c538u>(out, val_1, val_2, pair0,
                                                                         pair1, pair2, pair3);
}

u8* createStateArgDescriptorC_03007570(u8* out, u8* val_1, u8* val_2, const u8* pair0,
                                       const u8* pair1, const u8* pair2, const u8* pair3) {
    return initStateArgDescriptor<0x1024dc14u, 0x1024dd0cu, 0x1024dd5cu>(out, val_1, val_2, pair0,
                                                                         pair1, pair2, pair3);
}

u32 dispatchCategoryAction_02b263c8(u8* paramA, u8* paramB, u8* actor, u8* info) {
    const s32 category = static_cast<s32>(callU32(0x02b26218u, info));
    const u32 value = callU32(0x02b26254u, info);
    if (category == 3) {
        return 0u;
    }
    if (category == 0) {
        callVoid(0x02e18cacu, paramA, value, 0u);
        callVoid(0x02e18c94u, paramB, value, 0u);
        if (actor != nullptr) {
            callVoid(0x0249caf4u, actor, value);
        }
    } else if (category == 1) {
        callVoid(0x02e18b8cu, paramA, value, 0u);
        callVoid(0x02e18b74u, paramB, value, 0u);
        if (actor != nullptr) {
            callVoid(0x0249cb94u, actor, value);
        }
    } else {
        if (category != 2) {
            return 0u;
        }
        callVoid(0x02e18c1cu, paramA, value, 0u);
        callVoid(0x02e18c04u, paramB, value, 0u);
        if (actor != nullptr) {
            callVoid(0x0249cb44u, actor, value);
        }
    }
    return 1u;
}

u32 dispatchModeCheckA_02e1c9ac(u8* strA, u8* strB, u32 flag) {
    return dispatchUiModeCheck(strA, strB, flag, 0x0320400cu, 0x03216440u, 0x10212688u);
}

u32 dispatchModeCheckB_02e1cb18(u8* strA, u8* strB, u32 flag) {
    return dispatchUiModeCheck(strA, strB, flag, 0x032002d4u, 0x032163ccu, 0x1021269cu);
}

void triggerModeIconEvent_02b5e1f0(u8* context, u32 mode) {
    u8* obj = callPtr(0x02b5bb34u, context);
    if (obj == nullptr || callU32(0x02b5d8d0u, obj) == 0u) {
        return;
    }

    const u32 tagAddr = (mode == 1u)   ? 0x101afb88u
                        : (mode == 3u) ? 0x101afb90u
                        : (mode == 4u) ? 0x101afb98u
                        : (mode == 5u) ? 0x101afba0u
                                       : 0u;
    if (tagAddr == 0u) {
        return;
    }

    botw::GuestLocal<GuestSafeString> str;
    str->cstr = callU32(0x02b5bb20u, mode);
    str->vtable = kSafeStringVtblAddr;
    callVoid(0x031271f0u, obj + 0xbf0u, str.ptr());
    const u32 token = callU32(0x0378da88u);
    callVoid(0x02b5de5cu, obj, guestPtr(tagAddr), token);
}

void syncOverlayToggleState_02e35804(u8* self) {
    if (callU32(0x02e34de0u) == 0u) {
        return;
    }

    u32 curState = callU32(0x02e35778u);
    writeU8(self + 0x18u, static_cast<u8>(curState));
    if (curState == 0u) {
        if (readU8(self + 0x19u) != 0u) {
            callVoid(0x02e34f4cu);
            if (callU32(0x02e351fcu, guestPtr(0x105296b4u)) == 0u) {
                callVoid(0x02e34f90u);
                botw::GuestLocal<botw::be<u32>> keyA;
                botw::GuestLocal<botw::be<u32>> valA;
                *keyA.ptr() = 1u;
                *valA.ptr() = 8u;
                callVoid(0x02de355cu, readGuestPtr(0x104640d8u), keyA.ptr(), 1u, valA.ptr());

                botw::GuestLocal<botw::be<u32>> keyB;
                botw::GuestLocal<botw::be<u32>> valB;
                *keyB.ptr() = 3u;
                *valB.ptr() = 8u;
                callVoid(0x02de355cu, readGuestPtr(0x104640d8u), keyB.ptr(), 1u, valB.ptr());
            }
            callVoid(0x03a122f0u, readGuestPtr(0x1047e408u), 0u);
            curState = readU8(self + 0x18u);
        }
    } else if (readU8(self + 0x19u) == 0u) {
        callVoid(0x02e357b8u, 1u);
        if (callU32(0x02e351fcu, guestPtr(0x105296b4u)) == 0u) {
            callVoid(0x02e350fcu);
            writeU8(readGuestPtr(0x1047c244u) + 0x113u, 5u);
            botw::GuestLocal<botw::be<u32>> keyA;
            botw::GuestLocal<botw::be<u32>> valA;
            *keyA.ptr() = 1u;
            *valA.ptr() = 8u;
            callVoid(0x02de355cu, readGuestPtr(0x104640d8u), keyA.ptr(), 0u, valA.ptr());

            botw::GuestLocal<botw::be<u32>> keyB;
            botw::GuestLocal<botw::be<u32>> valB;
            *keyB.ptr() = 3u;
            *valB.ptr() = 8u;
            callVoid(0x02de355cu, readGuestPtr(0x104640d8u), keyB.ptr(), 0u, valB.ptr());
        }
        callVoid(0x03a122f0u, readGuestPtr(0x1047e408u), 2u);
        curState = readU8(self + 0x18u);
    }
    writeU8(self + 0x19u, static_cast<u8>(curState));
}

u8* initUiMapMarkerData_02e5f11c(u8* self, u32 headerVal) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x144u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x00u, headerVal);
    callVoid(0x02e53680u, self + 0x04u);
    callVoid(0x02e53680u, self + 0x3cu);
    callVoid(0x02e53680u, self + 0x74u);
    callVoid(0x02e53680u, self + 0xacu);
    const u32 selfAddr = guestAddrOf(self);
    if ((selfAddr + 0xe4u) == 0u) {
        callPtr(0x0308e578u, 0x0cu);
    }

    writeU8(self + 0xf0u, 0u);
    const u32 vecX = readGuestU32(0x10549dd0u);
    const u32 vecY = readGuestU32(0x10549dd4u);
    const u32 vecZ = readGuestU32(0x10549dd8u);
    writeU32(self + 0xf4u, vecX);
    writeU32(self + 0xf8u, vecY);
    writeU32(self + 0xfcu, vecZ);
    writeU32(self + 0x100u, vecX);
    writeU32(self + 0x104u, vecY);
    writeU32(self + 0x108u, vecZ);
    writeU32(self + 0x10cu, vecX);
    writeU32(self + 0x110u, vecY);
    writeU32(self + 0x114u, vecZ);

    const u32 zeroF = readGuestU32(0x1021658cu);
    const u32 oneF = readGuestU32(0x10216590u);
    writeU32(self + 0x118u, zeroF);
    writeU32(self + 0x11cu, zeroF);
    writeU32(self + 0x120u, zeroF);
    writeU32(self + 0x124u, oneF);
    writeU32(self + 0x128u, oneF);
    writeU32(self + 0x12cu, oneF);
    writeU32(self + 0x130u, oneF);
    writeU32(self + 0x134u, 0u);

    u8* flagA = ((selfAddr + 0x138u) != 0u) ? (self + 0x138u) : callPtr(0x0308e578u, 1u);
    if (flagA != nullptr) {
        writeU8(flagA, 0u);
    }
    u8* flagB = ((selfAddr + 0x139u) != 0u) ? (self + 0x139u) : callPtr(0x0308e578u, 1u);
    if (flagB != nullptr) {
        writeU8(flagB, 0u);
    }

    callVoid(0x02e5f0bcu, self + 0x13au);
    writeU8(self + 0x13bu, 0u);
    writeU8(self + 0x13fu, 0u);
    writeU8(self + 0x140u, 0u);
    writeU8(self + 0x13eu, 0u);
    writeU8(self + 0x13du, 0u);
    writeU8(self + 0x13cu, 0u);
    return self;
}

void initFileMountSlots_02c2012c(u8* self) {
    callVoid(kCafeOsFsAddClientAddr, guestPtr(0x10510f08u), 0u);
    callVoid(0x02c200d8u, self);

    const u32 selfAddr = guestAddrOf(self);
    botw::GuestLocal<GuestSafeString> str;
    str->cstr = 0x101c1210u;
    str->vtable = kSafeStringVtblAddr;
    if ((selfAddr + 0x254u) != 0u) {
        u8* slot = self + 0x254u;
        writeU32(slot + 0x00u, 0x101c0f2cu);
        writePtr(slot + 0x04u, self);
        writeU16(slot + 0x08u, 0u);
        writeU16(slot + 0x0au, 0xffffu);
        writeU32(slot + 0x0cu, 0x02c21d24u);
        writeU32(slot + 0x00u, 0x101c0ffcu);
    }
    callVoid(0x030b0cb8u, self + 0x240u, str.ptr());

    str->cstr = 0x101c1210u;
    str->vtable = kSafeStringVtblAddr;
    writeU32(self + 0x248u, 2u);
    if ((selfAddr + 0x298u) != 0u) {
        u8* slot = self + 0x298u;
        writeU32(slot + 0x00u, 0x101c0f2cu);
        writePtr(slot + 0x04u, self);
        writeU16(slot + 0x08u, 0u);
        writeU16(slot + 0x0au, 0xffffu);
        writeU32(slot + 0x0cu, 0x02c21d28u);
        writeU32(slot + 0x00u, 0x101c0ffcu);
    }
    callVoid(0x030b0cb8u, self + 0x284u, str.ptr());
    writeU32(self + 0x28cu, 2u);
    writeU8(self + 0x229u, 1u);
}

void registerHeapNode_030a5c78(u8* self) {
    u8* lockObj = nullptr;
    if ((readU16(self + 0x90u) & 1u) != 0u) {
        lockObj = self + 0x54u;
        callVoid(0x030bb668u, lockObj);
    }

    u8* node = nullptr;
    if (readS32(self + 0x50u) == 1) {
        node = ((guestAddrOf(self) + 0xb8u) != 0u) ? (self + 0xb8u) : nullptr;
    } else {
        node = readPtr(self + 0x1cu);
    }

    if (node != nullptr) {
        writeU32(node + 0x00u, 0u);
        writeU32(node + 0x0cu, 0u);
        writeU16(node + 0x0au, 0u);
        writeU16(node + 0x08u, 0u);
        writeU32(node + 0x04u, 0u);
        writeU16(node + 0x08u, 0xffffu);
        writeS32(node + 0x0cu, readS32(self + 0x20u) - 200);
        callVoid(0x0308e7e8u, self + 0x98u, guestPtr(guestAddrOf(node) + readU32(self + 0xa4u)));
        writeS32(self + 0xa0u, readS32(self + 0xa0u) + 1);
    } else {
        u8* nullBase = guestPtr(0u);
        writeU16(nullBase + 0x08u, 0xffffu);
        writeS32(nullBase + 0x0cu, readS32(self + 0x20u) - 200);
        callVoid(0x0308e7e8u, self + 0x98u, readPtr(self + 0xa4u));
        writeS32(self + 0xa0u, readS32(self + 0xa0u) + 1);
    }

    if (lockObj != nullptr) {
        callVoid(0x030bb69cu, lockObj);
    }
}

void destroyUiScreen_02e263a4(u8* self, u32 deleteFlags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x04u, 0x10212cbcu);
    writeU32(self + 0x08u, 0x10212cd4u);
    callVoid(0x0420cd64u, self + 0xea4u, 0x10u, 0x10u, 0x02e28b04u, 0u, 0u);
    callVoid(0x0420cd64u, self + 0x2fcu, 10u, 0x120u, 0x02e28b68u, 0u, 0u);

    const u32 selfAddr = guestAddrOf(self);
    if ((selfAddr + 0x2c0u) != 0u) {
        callVoid(0x0378da14u, self + 0x2ecu);
        if ((selfAddr + 0x2ccu) != 0u) {
            writeU32(self + 0x2d4u, 0u);
            writeU32(self + 0x2d8u, 0u);
            writeU32(self + 0x2d0u, 0xffffffffu);
            writeU32(self + 0x2ccu, 0xffffffffu);
        }
        callVoid(0x0378da14u, self + 0x2c0u);
    }

    if ((selfAddr + 0x174u) != 0u) {
        if ((selfAddr + 0x198u) != 0u) {
            callVoid(0x0378da14u, self + 0x2b0u);
        }
        if ((selfAddr + 0x180u) != 0u) {
            writeU32(self + 0x188u, 0u);
            writeU32(self + 0x18cu, 0u);
            writeU32(self + 0x184u, 0xffffffffu);
            writeU32(self + 0x180u, 0xffffffffu);
        }
        callVoid(0x0378da14u, self + 0x174u);
    }

    callVoid(0x036267e8u, self + 0x144u, 2u);
    callVoid(0x0378da14u, self + 0x130u);
    writeU32(self + 0x04u, 0x10212994u);
    if ((deleteFlags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void flushUiMapMarkerOverlay_02b31db0(u8* self) {
    if (readU8(self + 0x3cu) == 0u) {
        return;
    }

    u8* paneA = readPtr(self + 0x40u);
    if (paneA != nullptr && readU32(paneA + 0x0cu) == readU32(self + 0x44u)) {
        releaseUiPaneTag(paneA, 0x101acc14u);
    }

    u8* paneB = readPtr(self + 0x48u);
    if (paneB != nullptr && readU32(paneB + 0x0cu) == readU32(self + 0x4cu)) {
        releaseUiPaneTag(paneB, 0x101acc38u);
    }

    const u32 argA = callU32(0x02b31d7cu, self);
    callVoid(0x02b31b74u, self, self + 0x50u, argA);
    const u32 argB = callU32(0x02b31cb0u, readU32(self + 0x60u));
    callVoid(0x0383ec68u, readPtr(self + 0x00u), argB, 0u, 0u);
    writeU8(self + 0x3cu, 0u);
}

void pushActorRingEntry_02c1761c(u8* ring, u8* actor, u32 tag) {
    if (readU32(ring + 0x00u) != tag) {
        writeS32(ring + 0x0cu, 0);
        writeS32(ring + 0x10u, 0);
        writeU32(ring + 0x00u, tag);
    }

    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    u8* handle = handleBuf.ptr()->data();
    initGuestHandle(handle);
    callVoid(0x0312a6e4u, actor, handle);
    const u32 posVal = callU32(0x030e08e8u, handle);
    const u32 weightBits = readGuestU32(0x101c05c4u);

    const s32 cap = readS32(ring + 0x08u);
    s32 size = readS32(ring + 0x10u);
    if (size < cap) {
        s32 slotIdx = readS32(ring + 0x0cu) + size;
        writeS32(ring + 0x10u, size + 1);
        if (slotIdx >= cap) {
            slotIdx -= cap;
        }
        u8* slot = readPtr(ring + 0x04u) + slotIdx * 12;
        writePtr(slot + 0x00u, actor);
        writeU32(slot + 0x04u, posVal);
        writeU32(slot + 0x08u, weightBits);
    } else if (size > 0) {
        const s32 head = readS32(ring + 0x0cu) + 1;
        writeS32(ring + 0x0cu, (head >= cap) ? 0 : head);
        size = readS32(ring + 0x10u) - 1;
        writeS32(ring + 0x10u, size);
        if (size < cap) {
            s32 slotIdx = readS32(ring + 0x0cu) + size;
            writeS32(ring + 0x10u, size + 1);
            if (slotIdx >= cap) {
                slotIdx -= cap;
            }
            u8* slot = readPtr(ring + 0x04u) + slotIdx * 12;
            writePtr(slot + 0x00u, actor);
            writeU32(slot + 0x08u, weightBits);
            writeU32(slot + 0x04u, posVal);
        }
    }

    callVoid(0x031f9d70u, handle, 2u);
}

void startSaveOverlayTask_02c3630c(u8 modeFlag, u32 skipNotify) {
    if (callU32(0x02c340ccu) != 0u) {
        return;
    }

    u8* mgr = readGuestPtr(0x10463ea0u);
    const u32 heapPtr = readU32(mgr + 500u);
    u8* obj = (heapPtr != 0u) ? callPtr(0x0308e5a0u, 0x28u, heapPtr, 4u) : nullptr;
    if (obj == nullptr) {
        u8* nullBase = guestPtr(0u);
        writeU32(nullBase + 0x08u, callU32(0x02c28a88u, readGuestPtr(0x10463ea0u)));
        writeU8(nullBase + 0x18u, modeFlag);
        callVoid(0x02c2289cu, 0u);
    } else {
        callVoid(0x02c4f964u, obj);
        writeU32(obj + 0x04u, 0x101c3b74u);
        u8* inner =
            ((guestAddrOf(obj) + 0x08u) != 0u) ? (obj + 0x08u) : callPtr(0x0308e578u, 0x14u);
        if (inner != nullptr) {
            writeU32(inner + 0x00u, 0u);
            writeU32(inner + 0x08u, 0u);
            writeU32(inner + 0x0cu, 0xffffff9du);
            writeU8(inner + 0x10u, 0u);
            writeU32(inner + 0x04u, 0x101c79bcu);
        }
        writeU8(obj + 0x20u, 0u);
        writeU32(obj + 0x1cu, 0x101c38f8u);
        writeU32(obj + 0x24u, 0x101c3918u);
        writeU32(obj + 0x08u, callU32(0x02c28a88u, readGuestPtr(0x10463ea0u)));
        writeU8(obj + 0x18u, modeFlag);
        callVoid(0x02c2289cu, 0u);
    }

    writeGuestU8(0x10463e6au, 0u);
    if (skipNotify == 0u) {
        botw::GuestLocal<botw::be<u32>> notifyMode;
        *notifyMode.ptr() = 2u;
        callVoid(0x02c26104u, readGuestPtr(0x10463ea0u), notifyMode.ptr());
    }
    callVoid(0x02c340d8u, obj);
}

void dispatchUiTargetInteraction_02b77120(u8* owner, u8* target, u8* param) {
    callVoid(0x02b7661cu, target, param);
    if (target == nullptr) {
        if (owner == nullptr) {
            callVoid(0x02b769c4u, param, 0u);
            return;
        }
    } else {
        if (owner == nullptr) {
            return;
        }
        const u32 targetType = callU32(0x02b62164u, target);
        if ((targetType == 0u || targetType == 1u) && callU32(0x0339aaa8u, owner) != 0u) {
            botw::GuestLocal<std::array<u8, 12>> handleBuf;
            u8* handle = handleBuf.ptr()->data();
            writeU8(handle + 0x00u, 0u);
            writeU32(handle + 0x04u, 0u);
            callVoid(0x031f9dc0u, handle, target);
            writeU8(handle + 0x08u, 0u);
            callVoid(0x0306de24u, handle);
            callVoid(0x031f9d70u, handle, 2u);
            return;
        }
    }

    botw::GuestLocal<std::array<u8, 12>> handleBuf;
    u8* handle = handleBuf.ptr()->data();
    writeU8(handle + 0x00u, 0u);
    writeU32(handle + 0x04u, 0u);
    callVoid(0x031f9dc0u, handle, target);
    writeU8(handle + 0x08u, 0u);
    callVoid(0x02b76c08u, handle, param);
    callVoid(0x031f9d70u, handle, 2u);
}

u32 loadUiCaptureResources_02e8cf8c(u8* self) {
    botw::GuestLocal<std::array<u8, 0x54>> argBuf;
    u8* arg = argBuf.ptr()->data();
    callVoid(0x037e5bfcu, arg);

    botw::GuestLocal<GuestSafeString> pathStr;
    pathStr->cstr = 0x10218aecu;
    pathStr->vtable = kSafeStringVtblAddr;
    callVoid(0x030b0cb8u, arg + 0x08u, pathStr.ptr());

    botw::GuestLocal<botw::be<u32>> optVal;
    *optVal.ptr() = 1u;
    const u32 ok1 = callU32(0x037e6210u, self + 0x28u, guestPtr(0x1052b8c8u), arg, optVal.ptr());
    *optVal.ptr() = 1u;
    const u32 ok2 = callU32(0x037e6210u, self + 0x58u, guestPtr(0x1052b8d0u), arg, optVal.ptr());
    *optVal.ptr() = 1u;
    const u32 ok3 = callU32(0x037e6210u, self + 0x88u, guestPtr(0x1052b8d8u), arg, optVal.ptr());

    if (ok3 == 0u || ok2 == 0u || ok1 == 0u || callU32(0x02e8cdc4u, self) == 0u) {
        callVoid(0x02e8c178u, self);
        callVoid(0x02e8c0fcu, self);
        callVoid(0x037e5be8u, arg, 0u);
        return 0u;
    }

    callVoid(0x037e5be8u, arg, 0u);
    return 1u;
}

u32 getItemShopDisplayValue_02b7688c(u8* itemKey) {
    u8* infoMgr = readGuestPtr(0x1046ca84u);
    if (infoMgr == nullptr) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 8>> entryBuf;
    callVoid(0x0396bd98u, entryBuf.ptr()->data());
    if (callU32(0x0310e564u, infoMgr, entryBuf.ptr()->data(), itemKey, 0u) == 0u) {
        return 0u;
    }

    const s32 baseVal = static_cast<s32>(callU32(0x0310d4c8u, entryBuf.ptr()->data()));
    botw::GuestLocal<botw::be<u32>> tagPtr;
    *tagPtr.ptr() = 0x101b0550u;
    if (callU32(0x0396c384u, entryBuf.ptr()->data(), tagPtr.ptr(), guestPtr(0x101b0548u)) != 0u) {
        botw::GuestLocal<GuestSafeString> tagStr;
        tagStr->cstr = *tagPtr.ptr();
        tagStr->vtable = kSafeStringVtblAddr;
        const s32 idx = static_cast<s32>(callU32(0x0249e30cu, tagStr.ptr()));
        if (idx != -1 && callU32(0x0310e678u, infoMgr, entryBuf.ptr()->data(), 0x2b533845u) == 0u) {
            const s32 mult = static_cast<s32>(callU32(0x024b60f8u));
            return static_cast<u32>(baseVal * mult);
        }
    }
    return static_cast<u32>(baseVal);
}

void updatePauseMenuActorFlag_02ddd344(u8* actor, u32 enableFlag) {
    u8* state = callPtr(0x02dce890u, actor);
    if (readU8(state + 0x0au) == 0u) {
        if (callU32(0x02ddd0b8u, actor) != 0u) {
            writeU8(callPtr(0x02dce890u, actor) + 0x0au, 1u);
            writeU8(readGuestPtr(0x1047b418u) + 0x2fcu, 1u);
            if (enableFlag != 0u) {
                writeU8(callPtr(0x02dce890u, actor) + 0x09u, 1u);
            }
        }
        return;
    }

    if (callU32(0x02ddd0b8u, actor) == 0u) {
        writeU8(callPtr(0x02dce890u, actor) + 0x0au, 0u);
        writeU8(readGuestPtr(0x1047b418u) + 0x2fcu, 0u);
        if (readU8(callPtr(0x02dce890u, actor) + 0x09u) != 0u) {
            botw::GuestLocal<botw::be<u32>> clearVal;
            *clearVal.ptr() = 0u;
            callVoid(0x034ede7cu, readGuestPtr(0x1046ff74u), clearVal.ptr());
        }
        writeU8(callPtr(0x02dce890u, actor) + 0x09u, 0u);
        return;
    }

    if (enableFlag != 0u) {
        writeU8(callPtr(0x02dce890u, actor) + 0x09u, 1u);
    }
}

u32 startUiAudioFadeIn_02e3fa0c(u8* self) {
    u8* soundMgr = readGuestPtr(0x1046d618u);
    u8* bgmMgr = readGuestPtr(0x1046d5b0u);
    if (soundMgr == nullptr || bgmMgr == nullptr || callU32(0x02e3ed9cu, self) == 0u) {
        return 0u;
    }

    if (readU8(soundMgr + 0xaefu) == 0u) {
        u8* flags = readGuestPtr(0x1046ce34u);
        u8* trackName = (flags != nullptr && (readU32(flags + 0x18u) & 1u) != 0u)
                            ? callPtr(0x02e24f80u)
                            : callPtr(0x02e24f74u);
        const u32 hash = callU32(0x030c5d30u, trackName);
        writeU32(bgmMgr + 0x730u, readU32(bgmMgr + 0x730u) | 2u);
        callVoid(0x030b0e10u, bgmMgr + 0x7c8u, guestPtr(0x10214c00u), guestPtr(0x10214c04u));
        writeU32(bgmMgr + 0x814u, hash);
        writeU32(self + 0x28u, 0x18u);
    }

    callVoid(0x02e3cafcu, self, 1u);
    return 1u;
}

void updateShopItemEntry_02ef8564(u8* self, u8* target, u32 mode) {
    const s32 state = readS32(self + 0x0cu);
    if (state == 1) {
        if (readS32(self + 0x00u) == 1 || readU8(readPtr(self + 0x70u) + 0x1au) != 0u) {
            botw::GuestLocal<GuestBufferedSafeString<64>> bufStr;
            initBufferedSafeString(bufStr, 0x1022128cu);
            const u32 argMode = (readS32(self + 0x00u) == 0) ? mode : 3u;
            callVoid(0x02ef83bcu, readPtr(self + 0x70u), argMode, bufStr.ptr());
            callVoid(0x02ef7d40u, self + 0x04u, target, bufStr.ptr());
            writeU32(self + 0x10u, mode);
            return;
        }
    } else {
        if (state == 3) {
            callVoid(0x02ef7be8u, self + 0x04u);
            return;
        }
        if (state != 5) {
            return;
        }
    }
    callVoid(0x02ef7ce8u, self + 0x04u, target);
}

u8* initUiMapDataContainer_02e4df00(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x144cu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x10u, 0u);
    writeU32(self + 0x14u, 0u);
    callVoid(0x04211384u, self + 0x18u, 0xb4u);
    callVoid(0x0420cbd8u, self + 0x18u, 9u, 0x14u, 0x02e531a8u);

    u8* listObj =
        ((guestAddrOf(self) + 0xccu) != 0u) ? (self + 0xccu) : callPtr(0x0308e578u, 0xfacu);
    if (listObj != nullptr) {
        writeU32(listObj + 0x00u, 0u);
        writeU32(listObj + 0x04u, 0u);
        writeU32(listObj + 0x08u, 0u);
        callVoid(0x0308ea24u, listObj, 1000u, listObj + 0x0cu);
    }

    writeU32(self + 0x1078u, 0u);
    callVoid(0x037e5ec0u, self + 0x107cu);
    callVoid(0x04211384u, self + 0x10acu, 0x1b0u);
    callVoid(0x0420cbd8u, self + 0x10acu, 9u, 0x30u, 0x037e5ec0u);

    writeU32(self + 0x125cu, 0u);
    callVoid(0x04211384u, self + 0x1260u, 0x1b0u);
    callVoid(0x0420cbd8u, self + 0x1260u, 9u, 0x30u, 0x037e5ec0u);

    callVoid(0x037e5ec0u, self + 0x1410u);
    writeU32(self + 0x1444u, 0u);
    writeU32(self + 0x1440u, 0u);
    writeU8(self + 0x1448u, 0u);
    return self;
}

void triggerShopPreviewAnim_02d4a908(u8* self) {
    u8* ctrl = readPtr(self + 0x394u);
    writeU32(self + 0x83cu, readU32(self + 0x83cu) | 0x80u);

    callVoid(0x037114d0u, ctrl, 1u);
    u8* slot1 =
        (readU32(ctrl + 0x94u) > 1u) ? (readPtr(ctrl + 0x98u) + 0x34u) : readPtr(ctrl + 0x98u);
    callVoid(0x03718858u, slot1, self + 0x1440u, 3u, 1u);

    slot1 = (readU32(ctrl + 0x94u) > 1u) ? (readPtr(ctrl + 0x98u) + 0x34u) : readPtr(ctrl + 0x98u);
    callVoid(0x03717e4cu, slot1, 0u);

    ctrl = readPtr(self + 0x394u);
    callVoid(0x037114d0u, ctrl, 2u);
    u8* slot2 =
        (readU32(ctrl + 0x94u) > 2u) ? (readPtr(ctrl + 0x98u) + 0x68u) : readPtr(ctrl + 0x98u);
    callVoid(0x03718858u, slot2, self + 0x1440u, 3u, 1u);

    slot2 = (readU32(ctrl + 0x94u) > 2u) ? (readPtr(ctrl + 0x98u) + 0x68u) : readPtr(ctrl + 0x98u);
    callVoid(0x03718858u, slot2, self + 0x1448u, 0u, 1u);

    slot2 = (readU32(ctrl + 0x94u) > 2u) ? (readPtr(ctrl + 0x98u) + 0x68u) : readPtr(ctrl + 0x98u);
    callVoid(0x03718858u, slot2, self + 0x1508u, 3u, 1u);

    slot2 = (readU32(ctrl + 0x94u) > 2u) ? (readPtr(ctrl + 0x98u) + 0x68u) : readPtr(ctrl + 0x98u);
    callVoid(0x03717e4cu, slot2, 0u);
}

void bindListItemSlot_02e6d094(u8* self, u8* item) {
    const s32 idxS = readS32(item + 0x114u);
    const u32 idxU = static_cast<u32>(idxS);
    if (idxS > 0) {
        u8* base = readPtr(self + 0x118u);
        u8* entry = (idxU < readU32(self + 0x114u)) ? (base + idxU * 8u) : base;
        if (readU32(entry) == 0u) {
            return;
        }
    }

    botw::GuestLocal<std::array<u8, 12>> outStr;
    callVoid(0x03a38bf4u, outStr.ptr()->data());
    callVoid(0x03082c70u, self + 0x04u, item + 0x04u, outStr.ptr()->data());

    u8* baseA = readPtr(self + 0x118u);
    u8* entryA = (idxU < readU32(self + 0x114u)) ? (baseA + idxU * 8u) : baseA;
    botw::GuestLocal<GuestSafeString> keyStrA;
    keyStrA->cstr = 0x10217598u;
    keyStrA->vtable = kSafeStringVtblAddr;
    callVoid(0x03082d88u, readPtr(readPtr(entryA) + 0x0cu), keyStrA.ptr(), outStr.ptr()->data());

    u8* baseB = readPtr(self + 0x118u);
    u8* entryB = (idxU < readU32(self + 0x114u)) ? (baseB + idxU * 8u) : baseB;
    botw::GuestLocal<GuestSafeString> keyStrB;
    keyStrB->cstr = 0x1021758cu;
    keyStrB->vtable = kSafeStringVtblAddr;
    callVoid(0x03083e54u, readPtr(readPtr(entryB) + 0x0cu), keyStrB.ptr(), readU32(item + 0x110u));

    u8* baseC = readPtr(self + 0x118u);
    u8* entryC = (idxU < readU32(self + 0x114u)) ? (baseC + idxU * 8u) : baseC;
    writeU32(entryC + 0x04u, readU32(item + 0x00u));
}

void destroyUiPhotoAlbum_02e88ea8(u8* self, u32 deleteFlags) {
    if (self == nullptr) {
        return;
    }

    callVoid(0x02e862a8u, self + 0xb10u, 2u);
    callVoid(0x0420cd64u, self + 0xa28u, 3u, 0x3cu, 0x02e88cd4u, 0u, 0u);
    callVoid(0x030bb614u, self + 0x9ecu, 2u);
    callVoid(0x0420cd64u, self + 0x95cu, 3u, 0x30u, 0x02e88d24u, 0u, 0u);
    callVoid(0x0420cd64u, self + 0xacu, 3u, 0x2d0u, 0x02e88e40u, 0u, 0u);

    destroyUiTrackedMember(self, 0x64u, 0x74u, 0xa8u, 0x102184d8u);
    destroyUiTrackedMember(self, 0x10u, 0x20u, 0x54u, 0x102184d8u);

    if ((deleteFlags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void stepCaptureTransferState_02e8c1e8(u8* self) {
    const s32 state = readS32(self + 0x18u);
    if (state == 1) {
        if (readS32(self + 0xe4u) == 6) {
            if (readU32(self + 0x20u) != 0u && readU32(self + 0x24u) != 0u) {
                writeU8(self + 0x15u, 0u);
                writeU32(self + 0x18u, 2u);
                return;
            }
            const u8 nextRetry = static_cast<u8>(readU8(self + 0x15u) + 1u);
            writeU8(self + 0x15u, nextRetry);
            if (nextRetry < 4u) {
                callVoid(0x02e8c060u, self);
                return;
            }
            writeU32(self + 0x18u, 0u);
            writeU8(self + 0x14u, static_cast<u8>(readU8(self + 0x14u) | 2u));
            return;
        }
    } else if (state == 2 && callU32(0x02e8c064u, self) != 0u) {
        callVoid(0x02e8c0fcu, self);
        callVoid(0x02e8c178u, self);
        writeU32(self + 0x18u, 0u);
    }
}

void startUiDialogTask_02c36454() {
    if (callU32(0x02c340ccu) != 0u) {
        return;
    }

    u8* mgr = readGuestPtr(0x10463ea0u);
    const u32 heapPtr = readU32(mgr + 500u);
    u8* obj = (heapPtr != 0u) ? callPtr(0x0308e5a0u, 0x24u, heapPtr, 4u) : nullptr;
    if (obj == nullptr) {
        writeU32(guestPtr(0u) + 0x08u, callU32(0x02c28a88u, readGuestPtr(0x10463ea0u)));
        callVoid(0x02c2289cu, 0u);
        writeGuestU8(0x10463e6au, 0u);
        callVoid(0x02c340d8u, nullptr);
        return;
    }

    callVoid(0x02c4f964u, obj);
    writeU32(obj + 0x04u, 0x101c3bdcu);
    u8* inner = ((guestAddrOf(obj) + 0x08u) != 0u) ? (obj + 0x08u) : callPtr(0x0308e578u, 0x10u);
    if (inner != nullptr) {
        writeU32(inner + 0x00u, 0u);
        writeU32(inner + 0x08u, 0u);
        writeU32(inner + 0x0cu, 0xffffff9du);
        writeU32(inner + 0x04u, 0x101c7c10u);
    }
    writeU8(obj + 0x1cu, 0u);
    writeU32(obj + 0x18u, 0x101c38f8u);
    writeU32(obj + 0x20u, 0x101c3918u);
    writeU32(obj + 0x08u, callU32(0x02c28a88u, readGuestPtr(0x10463ea0u)));
    callVoid(0x02c2289cu, 0u);
    writeGuestU8(0x10463e6au, 0u);
    callVoid(0x02c340d8u, obj);
}

BOTW_EXPORT(0x02fcce60, &uking::ui::updateQuestCounter_02fcce60);
BOTW_EXPORT(0x02fe8b2c, &uking::ui::bindModeLabel_02fe8b2c);
BOTW_EXPORT(0x02f5bcb4, &uking::ui::createStateArgDescriptorA_02f5bcb4);
BOTW_EXPORT(0x02fa39e4, &uking::ui::createStateArgDescriptorB_02fa39e4);
BOTW_EXPORT(0x03007570, &uking::ui::createStateArgDescriptorC_03007570);
BOTW_EXPORT(0x02b263c8, &uking::ui::dispatchCategoryAction_02b263c8);
BOTW_EXPORT(0x02e1c9ac, &uking::ui::dispatchModeCheckA_02e1c9ac);
BOTW_EXPORT(0x02e1cb18, &uking::ui::dispatchModeCheckB_02e1cb18);
BOTW_EXPORT(0x02b5e1f0, &uking::ui::triggerModeIconEvent_02b5e1f0);
BOTW_EXPORT(0x02e35804, &uking::ui::syncOverlayToggleState_02e35804);
BOTW_EXPORT(0x02e5f11c, &uking::ui::initUiMapMarkerData_02e5f11c);
BOTW_EXPORT(0x02c2012c, &uking::ui::initFileMountSlots_02c2012c);
BOTW_EXPORT(0x030a5c78, &uking::ui::registerHeapNode_030a5c78);
BOTW_EXPORT(0x02e263a4, &uking::ui::destroyUiScreen_02e263a4);
BOTW_EXPORT(0x02b31db0, &uking::ui::flushUiMapMarkerOverlay_02b31db0);
BOTW_EXPORT(0x02c1761c, &uking::ui::pushActorRingEntry_02c1761c);
BOTW_EXPORT(0x02c3630c, &uking::ui::startSaveOverlayTask_02c3630c);
BOTW_EXPORT(0x02b77120, &uking::ui::dispatchUiTargetInteraction_02b77120);
BOTW_EXPORT(0x02e8cf8c, &uking::ui::loadUiCaptureResources_02e8cf8c);
BOTW_EXPORT(0x02b7688c, &uking::ui::getItemShopDisplayValue_02b7688c);
BOTW_EXPORT(0x02ddd344, &uking::ui::updatePauseMenuActorFlag_02ddd344);
BOTW_EXPORT(0x02e3fa0c, &uking::ui::startUiAudioFadeIn_02e3fa0c);
BOTW_EXPORT(0x02ef8564, &uking::ui::updateShopItemEntry_02ef8564);
BOTW_EXPORT(0x02e4df00, &uking::ui::initUiMapDataContainer_02e4df00);
BOTW_EXPORT(0x02d4a908, &uking::ui::triggerShopPreviewAnim_02d4a908);
BOTW_EXPORT(0x02e6d094, &uking::ui::bindListItemSlot_02e6d094);
BOTW_EXPORT(0x02e88ea8, &uking::ui::destroyUiPhotoAlbum_02e88ea8);
BOTW_EXPORT(0x02e8c1e8, &uking::ui::stepCaptureTransferState_02e8c1e8);
BOTW_EXPORT(0x02c36454, &uking::ui::startUiDialogTask_02c36454);

} // namespace uking::ui
