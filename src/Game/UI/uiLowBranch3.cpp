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

[[maybe_unused]] constexpr u32 kCafeOsCoreIdAddr = 0x04005070u;
[[maybe_unused]] constexpr u32 kCafeOsGetTimeAddr = 0x040050a8u;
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

[[maybe_unused]] inline void writeGuestPtr(u32 addr, const u8* val) {
#if BOTW_GUEST_LAYOUT
    writeGuestU32(addr, botw::host_to_guest(val));
#else
    (void)addr;
    (void)val;
#endif
}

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

[[maybe_unused]] inline void writeU64(u8* p, u64 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<botw::be<u64>*>(p) = val;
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
    if (val < -2147483648.0f || std::isnan(val)) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] inline u8* resolveLayoutSlotEntry(u8* mgr, u32 idx) {
    u8* entry = readPtr(mgr + 0x98u);
    if (idx < readU32(mgr + 0x94u)) {
        entry += idx * 0x34u;
    }
    return entry;
}

[[maybe_unused]] inline void resetHandleEntry(u8* base, u32 dtorOffset, u32 blockOffset) {
    callVoid(0x0378da14u, base + dtorOffset);
    if (guestAddrOf(base) + blockOffset + 0x0cu != 0u) {
        writeU32(base + blockOffset + 0x18u, 0u);
        writeU32(base + blockOffset + 0x1cu, 0u);
        writeU32(base + blockOffset + 0x14u, 0xffffffffu);
        writeU32(base + blockOffset + 0x10u, 0xffffffffu);
    }
    callVoid(0x0378da14u, base + blockOffset);
}

[[maybe_unused]] inline bool checkRttiEntry(u32 addr, u32 guardAddr, u32 slotAddr, u32 strAddr) {
    if (readGuestU32(guardAddr) == 0u) {
        writeGuestU32(guardAddr, 1u);
        writeGuestU32(slotAddr, strAddr);
    }
    return addr == slotAddr;
}

[[maybe_unused]] inline void updateGaugeRatioImpl(u8* self, u32 ptrAOff, u32 ptrBOff, u32 outOff,
                                                  u32 zeroOff, u32 defOff) {
    botw::GuestLocal<std::array<u8, 0x10u>> actorBuf;
    u8* buf = actorBuf.ptr()->data();
    writeU8(buf + 0x08u, 0u);
    writeU8(buf + 0x00u, 0u);
    writeU32(buf + 0x04u, 0u);
    callVoid(0x02e5b7d8u, buf);
    if (readS32(buf + 0x04u) != 0) {
        u8* sub = callPtr(0x030e4334u, buf);
        if (callS32(0x037d1604u, sub) == 0) {
            const f32 valA = readF32(readPtr(self + ptrAOff));
            const f32 valB = readF32(readPtr(self + ptrBOff));
            if (valA == valB) {
                writeU32(self + outOff, readGuestU32(zeroOff));
            } else {
                botw::GuestLocal<botw::be<f32>> minVal;
                botw::GuestLocal<botw::be<f32>> maxVal;
                const f32 defVal = readGuestF32(defOff);
                *minVal = defVal;
                *maxVal = defVal;
                callVoid(0x02e58a94u, valA, valB, minVal.ptr(), maxVal.ptr());
                const f32 speed = callF32(0x03c6fcf0u, sub);
                const f32 minF = static_cast<f32>(*minVal);
                const f32 maxF = static_cast<f32>(*maxVal);
                if (speed < minF) {
                    writeF32(self + outOff, (minF - minF) / (maxF - minF));
                } else {
                    const f32 clamped = (speed > maxF) ? maxF : speed;
                    writeF32(self + outOff, (clamped - minF) / (maxF - minF));
                }
            }
        }
    }
    callVoid(0x031f9d70u, buf, 2u);
}

[[maybe_unused]] inline void initQuadRangeBlock(u8* block) {
    if (block != nullptr) {
        writeU32(block + 0x08u, 0u);
        writeU32(block + 0x0cu, 0u);
        writeU32(block + 0x04u, 0xffffffffu);
        writeU32(block + 0x00u, 0xffffffffu);
    }
}

} // namespace

namespace uking::ui {

void applyLayoutHeaderLabels_02b314ec(u8* self) {
    u8* mgr = readPtr(readPtr(self) + 0x394u);
    if (mgr == nullptr || readU8(self + 0x10u) == 0u) {
        return;
    }

    const u32 idx = readU32(self + 0x0cu);
    callVoid(0x037114d0u, mgr, idx);

    botw::GuestLocal<GuestSafeString> labelStr;
    labelStr->cstr = 0x101acbe0u;
    labelStr->vtable = kSafeStringVtblAddr;

    botw::GuestLocal<botw::be<u32>> resolvedA;
    botw::GuestLocal<botw::be<u32>> resolvedB;
    const u32 valA = callU32(0x03985f28u, readPtr(mgr + 0x04u), labelStr.ptr());
    *resolvedA = valA;
    callVoid(0x03718858u, resolveLayoutSlotEntry(mgr, idx), resolvedA.ptr(), 3u, 1u);

    const u32 valB = callU32(0x03985f28u, readPtr(mgr + 0x04u), self + 0x04u);
    *resolvedB = valB;
    callVoid(0x03718858u, resolveLayoutSlotEntry(mgr, idx), resolvedB.ptr(), 0u, 1u);
    callVoid(0x03717e4cu, resolveLayoutSlotEntry(mgr, idx), 0u);
}

u8* getInputModeLabel_02b4166c(s32 index) {
    if (readGuestU32(0x1050b4e4u) == 0u) {
        writeGuestU32(0x1050b4e4u, 1u);
        writeGuestU32(0x1050b34cu, kSafeStringVtblAddr);
        writeGuestU32(0x1050b348u, 0x101ae1d4u);
        writeGuestU32(0x1050b354u, kSafeStringVtblAddr);
        writeGuestU32(0x1050b350u, 0x101ae1d8u);
        writeGuestU32(0x1050b35cu, kSafeStringVtblAddr);
        writeGuestU32(0x1050b358u, 0x101ae1d0u);
        writeGuestU32(0x1050b364u, kSafeStringVtblAddr);
        writeGuestU32(0x1050b360u, 0x101ae1e0u);
        callVoid(0x0420ce6cu, guestPtr(0x10463cb0u));
    }
    return guestPtr(0x1050b348u + static_cast<u32>(index) * 8u);
}

void enterShopSubScreen_02ddaf30(u8* self) {
    callVoid(0x02dd1954u, self, 1u);
    if (readS32(readPtr(self) + 0x18cu) != 3) {
        callVoid(0x031d6374u, readPtr(self));
        writeU32(self + 0x14u, readU32(self + 0x14u) | 0x80u);
        u8* mgr = readGuestPtr(0x104698f8u);
        if ((readU32(readPtr(self) + 0x27cu) & 0x2000000u) != 0u) {
            if (callS32(0x0383f634u, mgr + 0x350u) != 0) {
                u8* req = readPtr(mgr + 0x350u);
                if (req != nullptr && readU32(req + 0x0cu) == readU32(mgr + 0x354u)) {
                    u8* logger = readPtr(req + 0x10u);
                    callVoid(0x03b9f470u, logger, guestPtr(0x101ecc04u),
                             readU32(readPtr(req + 0x14u)));
                    u8* curReq = readPtr(mgr + 0x350u);
                    callVoid(0x03ba12a8u, logger, curReq, guestPtr(0x101ecc04u),
                             readU32(readPtr(curReq + 0x14u)));
                    callVoid(0x03b95524u, readPtr(mgr + 0x350u));
                }
                writeU32(self + 0x14u, readU32(self + 0x14u) | 0x10000u);
                writeU8(readGuestPtr(0x104698f8u) + 0x37cu, 1u);
            }
        }
    }
    callVoid(0x02dd3468u, self);
    callVoid(0x02dd3f64u, self);
}

void updatePauseTabArrows_02f894fc(u8* self, u32 mode) {
    u8* paneA = readPtr(self + 0x1e4cu);
    if (paneA == nullptr || readPtr(self + 0x1e50u) == nullptr ||
        readPtr(self + 0x1e54u) == nullptr) {
        return;
    }

    if (mode == 1u) {
        if (readS32(self + 0x1d4cu) < 1) {
            callVoid(0x03a31b10u, paneA, 0u, 1u);
            callVoid(0x03a31898u, readPtr(self + 0x1e50u), 0u, 0u, 1u);
        } else {
            callVoid(0x03a31898u, paneA, 0u, 0u, 1u);
            callVoid(0x03a31898u, readPtr(self + 0x1e50u), 0u, 0u, 1u);
        }
        writeU8(readPtr(self + 0x1e54u) + 0xa9u, 1u);
    } else if (mode == 2u) {
        callVoid(0x03a31b10u, paneA, 0u, 1u);
        callVoid(0x03a31898u, readPtr(self + 0x1e50u), 0u, 0u, 1u);
        writeU8(readPtr(self + 0x1e54u) + 0xa9u, 1u);
    } else {
        callVoid(0x03a31b10u, paneA, 0u, 1u);
        callVoid(0x03a31b10u, readPtr(self + 0x1e50u), 0u, 1u);
        writeU8(readPtr(self + 0x1e54u) + 0xa9u, 1u);
    }
}

u8* initUiMapAnimData_02e75bec(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x48u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x04u, 0u);
    writeU32(self + 0x00u, 0u);
    writeU32(self + 0x08u, 0u);

    writeU32(self + 0x0cu, readGuestU32(0x1052b028u));
    writeU32(self + 0x10u, readGuestU32(0x1052b02cu));
    writeU32(self + 0x14u, readGuestU32(0x10549dc8u));
    writeU32(self + 0x18u, readGuestU32(0x10549dccu));
    writeU32(self + 0x1cu, readGuestU32(0x10549db0u));
    writeU32(self + 0x20u, readGuestU32(0x10549db4u));

    if (guestAddrOf(self) + 0x24u == 0u) {
        callVoid(0x0308e578u, 8u);
    }

    writeU32(self + 0x2cu, readGuestU32(0x10549db0u));
    writeU32(self + 0x30u, readGuestU32(0x10549db4u));
    writeU32(self + 0x34u, readGuestU32(0x10549db0u));
    writeU32(self + 0x38u, readGuestU32(0x10549db4u));
    writeU32(self + 0x3cu, readGuestU32(0x10549db0u));
    const u32 defaultY = readGuestU32(0x10549db4u);
    writeU8(self + 0x44u, 0u);
    writeU32(self + 0x40u, defaultY);
    return self;
}

void updateAmiiboLoadState_02f21698(u8* self) {
    if (callS32(0x02eab1d4u, readGuestPtr(0x10469900u), 0u) != 0) {
        if (callS32(0x02eab38cu, readGuestPtr(0x10469900u)) != 0) {
            u8* animCtrl = readPtr(self + 0xecu);
            if (animCtrl != nullptr) {
                const u32 step = callU32(0x03c457dcu, animCtrl);
                if (readF32(animCtrl + 0x0cu) == static_cast<f32>(step)) {
                    callVoid(0x02eab354u, readGuestPtr(0x10469900u));
                    callVoid(0x02ead6c4u, readGuestPtr(0x10469900u));
                    return;
                }
            }
            callVoid(0x02ead6c4u, readGuestPtr(0x10469900u));
            return;
        }
        if (callS32(0x02f21520u, self) != 0) {
            callVoid(0x02eab37cu, readGuestPtr(0x10469900u));
            if (callS32(0x02f21564u, self) == 0) {
                if (callS32(0x02eab0a8u, readGuestPtr(0x10469900u)) == 0) {
                    writeU32(self + 0xecu, readU32(self + 0xe8u));
                } else {
                    writeU32(self + 0xecu, readU32(self + 0xe4u));
                }
            }
        }
    }
    callVoid(0x02f215c0u, self);
    callVoid(0x02ead6c4u, readGuestPtr(0x10469900u));
}

void updateSaveLoadBanner_0300341c(u8* self) {
    botw::GuestLocal<botw::be<u32>> status;
    *status = 0u;
    if (callS32(0x03002674u, self, status.ptr()) != 0) {
        return;
    }

    if ((readU8(readPtr(self + 0x1b70u) + 0x33u) & 2u) == 0u) {
        if ((readU8(self + 0x1ba0u) & 1u) == 0u) {
            return;
        }
    } else {
        callVoid(0x02ec9984u, readGuestPtr(0x10469a78u), 2u, 1u);
        writeU8(self + 0x1ba0u, static_cast<u8>(readU8(self + 0x1ba0u) | 1u));
    }

    callVoid(0x02ec9124u, readGuestPtr(0x10469a78u));
    if (callS32(0x02ec99e0u, readGuestPtr(0x10469a78u)) == 0) {
        if (callS32(0x02ec9a38u, readGuestPtr(0x10469a78u)) != 0) {
            callVoid(0x03625e5cu, self + 0xd0u, guestPtr(0x105451c0u));
        }
    } else {
        callVoid(0x03625e5cu, self + 0xd0u, guestPtr(0x10544ef0u));
    }
}

void registerUiAttackSensor_02b541ac(u8* self, s32 mode, u32 flag) {
    u8* atkMgr = callPtr(0x02c199c0u, self);
    if (atkMgr == nullptr) {
        return;
    }

    u32 extraParam = 0xffffffffu;
    u32 atkAttr = 0x9014u;
    if (mode != 0) {
        atkAttr = 0x901cu;
        extraParam = 5u;
    }

    u8* actorSub = readPtr(readPtr(self + 0x39cu) + 0x78u);
    u8* entriesA = readPtr(actorSub + 0x244u);
    if (readU32(actorSub + 0x240u) > 8u) {
        entriesA += 0x20u;
    }
    u8* entriesB = readPtr(actorSub + 0x244u);
    u8* actorSubB = readPtr(readPtr(self + 0x39cu) + 0x78u);
    if (readU32(actorSub + 0x240u) > 8u) {
        entriesB += 0x20u;
    }
    u8* entriesC = readPtr(actorSubB + 0x244u);
    if (readU32(actorSubB + 0x240u) > 8u) {
        entriesC += 0x20u;
    }

    callVoid(0x02c14f90u, atkMgr, 0x2000u, atkAttr, readU32(readPtr(entriesA) + 0x2cu),
             readU32(readPtr(entriesB) + 0x4cu), 0u, readU32(readPtr(entriesC) + 0x6cu), extraParam,
             0u, flag, 0xffffffffu, readGuestF32(0x101af3dcu));
    writeU32(atkMgr + 0x18u, readU32(atkMgr + 0x18u) | 0x18u);
}

void startAlbumCaptureRequest_02e3eab4(u8* self) {
    u8* saveMgr = readGuestPtr(0x1046d618u);
    u8* uiCtrl = readGuestPtr(0x1046d5b0u);
    if (saveMgr == nullptr || uiCtrl == nullptr) {
        return;
    }

    callVoid(0x0325022cu, saveMgr);
    if (callS32(0x03251690u, saveMgr) == 0) {
        return;
    }

    u8* padMgr = readGuestPtr(0x1046ce34u);
    u8* nameCstr = (padMgr != nullptr && (readU32(padMgr + 0x18u) & 1u) != 0u)
                       ? callPtr(0x02e24f80u)
                       : callPtr(0x02e24f74u);
    const u32 hash = callU32(0x030c5d30u, nameCstr);
    writeU32(uiCtrl + 0x730u, readU32(uiCtrl + 0x730u) | 2u);
    callVoid(0x030b0e10u, uiCtrl + 0x7c8u, guestPtr(0x10214b7cu), guestPtr(0x10214b80u));
    writeU32(uiCtrl + 0x814u, hash);
    writeU32(self + 0x28u, 0x26u);
}

void destroyUiListPane_02bc3308(u8* self, u32 deleteFlags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x14u, 0x101b83c4u);
    callVoid(0x0420cd64u, self + 0xc4u, 3u, 0x0cu, 0x02bc32b8u, 0u, 0u);
    callVoid(0x0420cd64u, self + 0x94u, 3u, 0x08u, 0x02bc32a4u, 0u, 0u);
    callVoid(0x0420cd64u, self + 0x7cu, 3u, 0x08u, 0x02bc32a4u, 0u, 0u);
    writeU32(self + 0x14u, 0x101b2958u);
    callVoid(0x030eb73cu, self + 0x04u, 2u);

    if ((deleteFlags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void createUiSingletonBox_02e2b7d4(u8* heap) {
    if (readGuestU32(0x10467be8u) != 0u) {
        return;
    }

    u8* obj = callPtr(0x0308e5b4u, 0x34u, heap, 4u);
    if (obj == nullptr) {
        writeGuestU32(0x10467becu, 0u);
        writeGuestU32(0x10467be8u, 0u);
        return;
    }

    callVoid(0x030a59d4u, obj, heap, 3u);
    writeU32(obj + 0x0cu, 0x10212fbcu);
    writeGuestPtr(0x10467becu, obj);
    writeU32(obj + 0x30u, 0x10212facu);
    initQuadRangeBlock((guestAddrOf(obj) + 0x10u != 0u) ? (obj + 0x10u)
                                                        : callPtr(0x0308e578u, 0x10u));
    initQuadRangeBlock((guestAddrOf(obj) + 0x20u != 0u) ? (obj + 0x20u)
                                                        : callPtr(0x0308e578u, 0x10u));
    writeGuestPtr(0x10467be8u, obj);
}

void updateLoadScreenProgress_02f4d618(u8* self, s32 allowReset) {
    if (callS32(0x02e90380u, readGuestPtr(0x104698d0u), readU32(self + 0x1cecu)) == 0) {
        callVoid(0x02f4ce4cu, self, 1u);
        return;
    }

    const u32 stage = readU32(self + 0x1cecu);
    if (stage == 0u) {
        callVoid(0x02f4ce4cu, self, 4u);
        return;
    }
    if (stage == 1u) {
        const s32 ready = callS32(0x02f59308u);
        callVoid(0x02f4ce4cu, self, (ready != 0) ? 3u : 2u);
        if (callS32(0x02f4d48cu, self, ready) != 0) {
            callVoid(0x02f4d5d8u, self);
        }
    } else if (allowReset != 0) {
        callVoid(0x02f4ce4cu, self, 0u);
    }
}

void bindPauseInputTarget_03040280(s32 enable) {
    u8* uiCtrl = readGuestPtr(0x1046d5b0u);
    u8* padMgr = readGuestPtr(0x1046ce34u);
    if (enable != 0) {
        if (readU8(padMgr + 0x60u) != 0u) {
            u8* prevTarget = readPtr(padMgr + 0x44u);
            if (prevTarget != nullptr) {
                writeU32(padMgr + 0x44u, 0u);
                callVoid(0x0308e808u, padMgr + 0x38u);
                writeS32(prevTarget + 0x08u, readS32(prevTarget + 0x08u) - 1);
            }
            writeU8(padMgr + 0x60u, 0u);
        }
        u8* prevTarget = readPtr(padMgr + 0x44u);
        if (prevTarget != nullptr) {
            writeU32(padMgr + 0x44u, 0u);
            callVoid(0x0308e808u, padMgr + 0x38u);
            writeS32(prevTarget + 0x08u, readS32(prevTarget + 0x08u) - 1);
        }
        writeGuestPtr(guestAddrOf(padMgr) + 0x44u, uiCtrl + 0x754u);
        callVoid(0x0308e7e8u, uiCtrl + 0x754u, padMgr + 0x38u);
        writeS32(uiCtrl + 0x75cu, readS32(uiCtrl + 0x75cu) + 1);
        writeU8(padMgr + 0x60u, 1u);
    }

    u8* screen = readGuestPtr(0x10467c80u);
    if (screen != nullptr) {
        callVoid(0x02e3c99cu, screen, 0u);
        writeU16(screen + 0x1970u, static_cast<u16>(readU16(screen + 0x1970u) & 0xffdfu));
        callVoid(0x02e3c940u, screen);
    }
}

void formatButtonPromptText_0305999c(u8* self, u8* outStr, u32 argA, u32 argB) {
    const u32 mask = callU32(0x03059804u, self, argA, argB);
    const u32 activeMask = callU32(0x02ea7b90u, readGuestPtr(0x104698f8u));
    const u32 matched = mask & activeMask;
    if (matched == mask) {
        callVoid(0x030b0e10u, outStr, guestPtr(0x1025aa30u));
        if (matched == 0u) {
            return;
        }
    } else {
        if (matched == 0u) {
            callVoid(0x030b0e10u, outStr, guestPtr(0x1025aa31u), 0u);
            return;
        }
        callVoid(0x030b0e10u, outStr, guestPtr(0x1025aa28u), matched);
    }

    if ((callU32(0x03059864u, self, argA, argB) & activeMask) != 0u) {
        const u32 suffixArg = callU32(0x030598c0u, self, argA, argB);
        if (suffixArg != 0u) {
            callVoid(0x030b0f34u, outStr, guestPtr(0x1025aa2cu), suffixArg);
        }
    }
}

u32 closeMapSubPanel_02fc9848(u8* self, u32 index) {
    u8* slot = self + 0x1c78u;
    if (index < 0x14u) {
        slot += index * 4u;
    }
    u8* panel = readPtr(slot);
    if (panel == nullptr) {
        return 0u;
    }

    u8* owner = readPtr(self + 0x1b74u);
    if (readS32(panel + 0x08u) == 2) {
        if (owner != nullptr) {
            callVoid(0x02ebc8d0u, owner, panel);
        }
        callVoid(0x02fc828cu, self);
        return 0u;
    }

    if (owner != nullptr) {
        callVoid(0x02ebc8d0u, owner, panel);
        if (readS32(panel + 0x08u) == 1) {
            callVoid(0x02fc8020u, self);
            callVoid(0x02fc828cu, self);
        }
    }

    botw::GuestLocal<GuestSafeString> msg;
    msg->cstr = 0x10243d1cu;
    msg->vtable = kSafeStringVtblAddr;
    callVoid(0x03088aacu, panel, msg.ptr());
    return 1u;
}

void advanceUiAnimTimer_02e65740(u8* self, u8* param2, s32 mode) {
    if (self == nullptr) {
        return;
    }

    s32 ok = 0;
    botw::GuestLocal<botw::be<f32>> nextVal;
    *nextVal = readGuestF32(0x10216590u);
    if (mode == 1 || mode == 2) {
        botw::GuestLocal<std::array<u8, 0x10u>> handleBuf;
        u8* raw = handleBuf.ptr()->data();
        writeU8(raw + 0x00u, 0u);
        writeU8(raw + 0x08u, 0u);
        writeU32(raw + 0x04u, 0u);
        callVoid(0x02e5688cu, raw);
        const bool hasHandle = readS32(raw + 0x04u) != 0;
        if (hasHandle) {
            ok = callS32(0x02e5b500u, self, nextVal.ptr());
        }
        callVoid(0x031f9d70u, raw, 2u);
        if (!hasHandle) {
            ok = callS32(0x02e5b500u, self, nextVal.ptr());
        }
    } else {
        ok = callS32(0x02e5b500u, self, nextVal.ptr());
    }

    if (ok != 0) {
        const f32 base = readGuestF32(0x1021659cu);
        const f32 scale = callF32(0x02e53de4u, param2, base);
        const f32 candidate = static_cast<f32>(*nextVal) + (scale + readGuestF32(0x102165a0u));
        const f32 current = readF32(self + 0x04u);
        const f32 chosen = ((candidate - current) >= 0.0f) ? candidate : current;
        writeF32(self + 0x04u, chosen);
    }
}

void updateUiScrollPageCount_02e779c8(u8* self) {
    u8* mgr = readPtr(self);
    if (mgr == nullptr) {
        return;
    }

    const s32 mode = readS32(mgr + 0x8cu);
    const f32 factor = readGuestF32(0x10217bacu);
    const f32 zero = readGuestF32(0x10217bc0u);
    if (mode == 0) {
        const f32 pageSize = readF32(self + 0x2c4u);
        const f32 offset = std::fabs(readF32(self + 0x304u));
        const f32 pagesF = std::fmaf(pageSize, factor, offset) / pageSize;
        s32 pages = ppcFctiwz(pagesF);
        if (static_cast<f32>(pages) != pagesF && pagesF < zero) {
            pages -= 1;
        }
        writeS32(self + 0x30cu, pages);
    } else if (mode == 1) {
        const f32 pageSize = readF32(self + 0x2c8u);
        const f32 offset = std::fabs(readF32(self + 0x308u));
        const f32 pagesF = std::fmaf(pageSize, factor, offset) / pageSize;
        s32 pages = ppcFctiwz(pagesF);
        if (static_cast<f32>(pages) != pagesF && pagesF < zero) {
            pages -= 1;
        }
        writeS32(self + 0x30cu, pages);
    }
}

s32 compareUiShopEntries_02ec0c44(u8* entryA, u8* entryB, u32 key) {
    const s32 catA = callS32(0x02ec0bc0u, entryA, key);
    const s32 catB = callS32(0x02ec0bc0u, entryB, key);
    if (catB < catA) {
        return -1;
    }
    if (catB > catA) {
        return 1;
    }

    u8* nameA = (readS32(entryA + 0x08u) < 4) ? readPtr(entryA + 0x6cu) : nullptr;
    const s32 sortA = callS32(0x02eb7e24u, nameA);
    u8* nameB = (readS32(entryB + 0x08u) < 4) ? readPtr(entryB + 0x6cu) : nullptr;
    const s32 sortB = callS32(0x02eb7e24u, nameB);
    if (sortA > sortB) {
        return 1;
    }
    if (sortA < sortB) {
        return -1;
    }
    return callS32(0x02ec08acu, entryA, entryB);
}

bool isActorInfoRtti_02bf2ac8(u8* self, const u8* rtti) {
    (void)self;
    const u32 addr = guestAddrOf(rtti);
    if (checkRttiEntry(addr, 0x1048fc90u, 0x104905f4u, 0x101bc3f8u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x1048fbdcu, 0x10490534u, 0x101bc3e8u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x10485ed4u, 0x10486d3cu, 0x101bc3d8u)) {
        return true;
    }
    return checkRttiEntry(addr, 0x10485ed0u, 0x10486d38u, 0x101bc3c8u);
}

bool isSlotWidgetRtti_02d45fe0(u8* self, const u8* rtti) {
    (void)self;
    const u32 addr = guestAddrOf(rtti);
    if (checkRttiEntry(addr, 0x10490214u, 0x10490518u, 0x101e3f38u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x10486254u, 0x10486510u, 0x101e3f28u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x1048624cu, 0x104864acu, 0x101e3f18u)) {
        return true;
    }
    return checkRttiEntry(addr, 0x1048623cu, 0x104864a8u, 0x101e3ed0u);
}

bool isShopDialogRtti_02db5758(u8* self, const u8* rtti) {
    (void)self;
    const u32 addr = guestAddrOf(rtti);
    if (checkRttiEntry(addr, 0x10491378u, 0x1049137cu, 0x101e9e20u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x10485f00u, 0x10491374u, 0x101e9c00u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x10485ef8u, 0x10491370u, 0x101e9be0u)) {
        return true;
    }
    return checkRttiEntry(addr, 0x10485ef4u, 0x10491324u, 0x101e9a00u);
}

bool isShopListRtti_02dbe890(u8* self, const u8* rtti) {
    (void)self;
    const u32 addr = guestAddrOf(rtti);
    if (checkRttiEntry(addr, 0x10491394u, 0x10491398u, 0x101ea8e4u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x10485f00u, 0x10491374u, 0x101ea8c4u)) {
        return true;
    }
    if (checkRttiEntry(addr, 0x10485ef8u, 0x10491370u, 0x101ea8a4u)) {
        return true;
    }
    return checkRttiEntry(addr, 0x10485ef4u, 0x10491324u, 0x101ea7c4u);
}

s32 tryOpenAlbumCapture_02e3ffdc(u8* self) {
    if (callS32(0x02e3c4e8u) == 0) {
        return 0;
    }
    if (callS32(0x02e3ffc0u, self) != 0) {
        return 1;
    }
    const s32 ready = callS32(0x02e3fc60u, self);
    u8* saveMgr = readGuestPtr(0x1046d618u);
    if (ready != 0 && saveMgr != nullptr) {
        writeU32(saveMgr + 0xa80u, 0u);
        u8* captureParam = callPtr(0x02e3feecu, self);
        const s32 opened = callS32(0x0324fc84u, saveMgr, 0u, captureParam, 0u, 0u);
        if (opened != 0) {
            writeU32(self + 0x1cu, 0u);
            writeU32(self + 0x28u, 5u);
            writeU8(self + 0x24u, static_cast<u8>(readU8(self + 0x24u) & 0xfdu));
        }
        return opened;
    }
    return 0;
}

void updateUiCursorAnim_02ed6ba0(u8* self) {
    if (readS32(self + 0x04u) != 0) {
        callVoid(0x02ed68f8u, self, 1u);
        u8* state = readPtr(self + 0x08u);
        if (state != nullptr && (readU32(state + 0x2cu) & 1u) != 0u) {
            callVoid(0x02ed6b24u, self);
        }
        return;
    }

    u8* pane = readPtr(self);
    if (pane == nullptr) {
        return;
    }

    u8* state = readPtr(self + 0x08u);
    if (state == nullptr || (readU32(state + 0x2cu) & 1u) == 0u) {
        callVoid(0x03a31b10u, pane, 0u, 1u);
        return;
    }

    callVoid(0x03a31898u, pane, 0u, 1u, 1u);
    u8* curState = readPtr(self + 0x08u);
    if ((readU32(curState + 0x2cu) & 0x100u) != 0u) {
        u8* inner = readPtr(readPtr(self) + 0x0cu);
        writeU8(inner + 0x44u, static_cast<u8>(readU8(inner + 0x44u) & 0xfeu));
        u8* updatedState = readPtr(self + 0x08u);
        writeU32(updatedState + 0x2cu, readU32(updatedState + 0x2cu) & ~0x100u);
    }
}

void updateActorGaugeVisible_02bd5cc0(u8* self, s32 forceVisible) {
    writeU8(self + 0x140u, 0u);
    botw::GuestLocal<std::array<botw::be<f32>, 2>> stick;
    (*stick)[0] = readGuestF32(0x10549db0u);
    (*stick)[1] = readGuestF32(0x10549db4u);
    callVoid(0x02e58d1cu, stick.ptr()->data());
    const f32 zero = readGuestF32(0x101ba5e8u);
    if (static_cast<f32>((*stick)[0]) != zero || static_cast<f32>((*stick)[1]) != zero) {
        writeU8(self + 0x13eu, 1u);
        callVoid(0x02b8fde0u, self);
        return;
    }

    u8* mgr = readGuestPtr(0x1046ce48u);
    if (mgr != nullptr && callS32(0x03173c10u, mgr) != 0) {
        writeU8(self + 0x13eu, 0u);
        writeU8(self + 0x140u, 1u);
    } else if (forceVisible != 0) {
        writeU8(self + 0x140u, 1u);
    }
}

u8* initUiScreenControl_02c02b88(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x578u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x03795650u, self, arg);
    writeU32(self + 0x0e8u, 0x101bef50u);
    writeU32(self + 0x0f0u, 0x101bf400u);
    writeU32(self + 0x53cu, 0u);
    writeU32(self + 0x0ecu, 0x101bf418u);
    writeU32(self + 0x000u, 0x101bf3f0u);

    for (const u32 offset : {0x540u, 0x55cu}) {
        u8* block =
            (guestAddrOf(self) + offset != 0u) ? (self + offset) : callPtr(0x0308e578u, 0x1cu);
        if (block != nullptr) {
            writeU32(block + 0x00u, 0u);
            writeU32(block + 0x08u, 0u);
            writeU32(block + 0x04u, 0u);
            writeU32(block + 0x10u, 0u);
            writeU32(block + 0x0cu, 0u);
            writeU32(block + 0x18u, 0u);
            writeU32(block + 0x14u, 0u);
        }
    }
    return self;
}

void handleSystemNoticeFinish_02f1e658(u8* self, u32 noticeId) {
    const s32 state = readS32(self + 0x8cu);
    if (state == 2 || state == 4 || state == 6) {
        return;
    }

    const u32 activeId = callU32(0x02ece5acu, self + 0xc4u);
    if (noticeId == activeId) {
        botw::GuestLocal<GuestBufferedSafeString<0x40>> message;
        const u8 emptyCh = initBufferedSafeString(message, 0x10225e94u);
        callVoid(0x02ea38e4u, readGuestPtr(0x104698f8u), message.ptr());
        if (readU8(guestPtr(static_cast<u32>(message->cstr))) != emptyCh) {
            callVoid(0x02f1da10u, self);
            return;
        }
    } else if (noticeId == readU32(self + 0xd4u)) {
        callVoid(0x02f1da10u, self);
        return;
    }
    callVoid(0x02f1e5f8u, self);
}

u32 hasActiveUiControlAnim_02c07238(u8* self) {
    botw::GuestLocal<botw::be<s32>> active;
    for (const u32 offset : {0x550u, 0x588u, 0x5c0u, 0x5f8u, 0x630u}) {
        *active = 0;
        callVoid(0x02e541e8u, self + offset, active.ptr());
        if (static_cast<s32>(*active) != 0) {
            return 1u;
        }
    }
    return (callU32(0x0203d564u, self + 0x1f8u) & 0xffu) != 0u ? 1u : 0u;
}

u8* initUiTextFadeControl_030460a0(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x38u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self + 0x30u, 0x10259a04u);
    writeU8(self + 0x00u, 0u);
    writeU32(self + 0x04u, 0u);
    writeU8(self + 0x01u, 0u);
    writeU8(self + 0x02u, 2u);
    writeU32(self + 0x14u, 0xf0u);
    writeF32(self + 0x08u, readGuestF32(0x102599e8u));
    writeU32(self + 0x10u, 0u);
    writeU64(self + 0x18u, callU64(kCafeOsGetTimeAddr));

    u8* color = (guestAddrOf(self) + 0x20u != 0u) ? (self + 0x20u) : callPtr(0x0308e578u, 0x10u);
    if (color != nullptr) {
        const f32 colorA = readGuestF32(0x102599ecu);
        const f32 colorB = readGuestF32(0x102599f0u);
        writeF32(color + 0x00u, colorA);
        writeF32(color + 0x08u, colorB);
        writeF32(color + 0x04u, colorA);
        writeF32(color + 0x0cu, colorB);
    }

    writeU8(self + 0x00u, static_cast<u8>(readU8(self + 0x00u) | 2u));
    return self;
}

BOTW_EXPORT(0x02b314ec, &uking::ui::applyLayoutHeaderLabels_02b314ec);
BOTW_EXPORT(0x02b4166c, &uking::ui::getInputModeLabel_02b4166c);
BOTW_EXPORT(0x02ddaf30, &uking::ui::enterShopSubScreen_02ddaf30);
BOTW_EXPORT(0x02f894fc, &uking::ui::updatePauseTabArrows_02f894fc);
BOTW_EXPORT(0x02e75bec, &uking::ui::initUiMapAnimData_02e75bec);
BOTW_EXPORT(0x02f21698, &uking::ui::updateAmiiboLoadState_02f21698);
BOTW_EXPORT(0x0300341c, &uking::ui::updateSaveLoadBanner_0300341c);
BOTW_EXPORT(0x02b541ac, &uking::ui::registerUiAttackSensor_02b541ac);
BOTW_EXPORT(0x02e3eab4, &uking::ui::startAlbumCaptureRequest_02e3eab4);
BOTW_EXPORT(0x02bc3308, &uking::ui::destroyUiListPane_02bc3308);
BOTW_EXPORT(0x02e2b7d4, &uking::ui::createUiSingletonBox_02e2b7d4);
BOTW_EXPORT(0x02f4d618, &uking::ui::updateLoadScreenProgress_02f4d618);
BOTW_EXPORT(0x03040280, &uking::ui::bindPauseInputTarget_03040280);
BOTW_EXPORT(0x0305999c, &uking::ui::formatButtonPromptText_0305999c);
BOTW_EXPORT(0x02fc9848, &uking::ui::closeMapSubPanel_02fc9848);
BOTW_EXPORT(0x02e65740, &uking::ui::advanceUiAnimTimer_02e65740);
BOTW_EXPORT(0x02e779c8, &uking::ui::updateUiScrollPageCount_02e779c8);
BOTW_EXPORT(0x02ec0c44, &uking::ui::compareUiShopEntries_02ec0c44);
BOTW_EXPORT(0x02bf2ac8, &uking::ui::isActorInfoRtti_02bf2ac8);
BOTW_EXPORT(0x02d45fe0, &uking::ui::isSlotWidgetRtti_02d45fe0);
BOTW_EXPORT(0x02db5758, &uking::ui::isShopDialogRtti_02db5758);
BOTW_EXPORT(0x02dbe890, &uking::ui::isShopListRtti_02dbe890);
BOTW_EXPORT(0x02e3ffdc, &uking::ui::tryOpenAlbumCapture_02e3ffdc);
BOTW_EXPORT(0x02ed6ba0, &uking::ui::updateUiCursorAnim_02ed6ba0);
BOTW_EXPORT(0x02bd5cc0, &uking::ui::updateActorGaugeVisible_02bd5cc0);
BOTW_EXPORT(0x02c02b88, &uking::ui::initUiScreenControl_02c02b88);
BOTW_EXPORT(0x02f1e658, &uking::ui::handleSystemNoticeFinish_02f1e658);
BOTW_EXPORT(0x02c07238, &uking::ui::hasActiveUiControlAnim_02c07238);
BOTW_EXPORT(0x030460a0, &uking::ui::initUiTextFadeControl_030460a0);

} // namespace uking::ui
