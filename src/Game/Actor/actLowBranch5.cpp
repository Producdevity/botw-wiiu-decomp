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

struct RttiEntry {
    u32 guardAddr;
    u32 slotAddr;
    u32 vtblAddr;
};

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
[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}
[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return static_cast<u8*>(*reinterpret_cast<const botw::gptr<u8>*>(p));
}

[[maybe_unused]] inline void writeU8(u8* p, u8 val) { *p = val; }
[[maybe_unused]] inline void writeU16(u8* p, u16 val) {
    *reinterpret_cast<botw::be<u16>*>(p) = val;
}
[[maybe_unused]] inline void writeU32(u8* p, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(p) = val;
}
[[maybe_unused]] inline void writeS32(u8* p, s32 val) {
    *reinterpret_cast<botw::be<s32>*>(p) = val;
}
[[maybe_unused]] inline void writeF32(u8* p, f32 val) {
    *reinterpret_cast<botw::be<f32>*>(p) = val;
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

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr, cstrAddr);
    writeU32(ptr + 4u, kSafeStringVtable);
}

[[maybe_unused]] inline void copyVec3(u8* dst, const u8* src) {
    writeU32(dst + 0x00u, readU32(src + 0x00u));
    writeU32(dst + 0x04u, readU32(src + 0x04u));
    writeU32(dst + 0x08u, readU32(src + 0x08u));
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

[[maybe_unused]] inline const u8* getRttiSlot(const RttiEntry& entry) {
#if BOTW_GUEST_LAYOUT
    if (readGuestU32(entry.guardAddr) == 0u) {
        writeGuestU32(entry.guardAddr, 1u);
        writeGuestU32(entry.slotAddr, entry.vtblAddr);
    }
    return guestPtr(entry.slotAddr);
#else
    (void)entry;
    static u8 nativeSlot = 0u;
    return &nativeSlot;
#endif
}

template <std::size_t N>
[[maybe_unused]] inline bool checkRttiList(const u8* typeInfo,
                                           const std::array<RttiEntry, N>& entries) {
    for (const auto& entry : entries) {
        if (typeInfo == getRttiSlot(entry)) {
            return true;
        }
    }
    return false;
}

[[maybe_unused]] inline void releaseTrackedHandle(u8* handleSlot, u32 tagAddr, bool withSentinel) {
    u8* handle = readPtr(handleSlot);
    if (handle != nullptr && readU32(handle + 0x0cu) == readU32(handleSlot + 0x04u)) {
        u8* owner = readPtr(handle + 0x10u);
        callVoid(0x03b9f470u, owner, guestPtr(tagAddr), readU32(readPtr(handle + 0x14u)));
        u8* cur = readPtr(handleSlot);
        callVoid(0x03ba12a8u, owner, cur, guestPtr(tagAddr), readU32(readPtr(cur + 0x14u)));
        if (withSentinel) {
            callVoid(0x03b95ad8u, readPtr(handleSlot), 0xffffffffu);
        } else {
            callVoid(0x03b95524u, readPtr(handleSlot));
        }
    }
}

[[maybe_unused]] inline void resetHandleSlotRange(u8* slotBase) {
    writeU32(slotBase + 0x14u, 0u);
    writeU32(slotBase + 0x18u, 0u);
    writeU32(slotBase + 0x10u, 0xffffffffu);
    writeU32(slotBase + 0x0cu, 0xffffffffu);
    callVoid(0x0378da14u, slotBase);
}

[[maybe_unused]] inline void updateActionState(u8* self, u32 modeOffset, u32 endModeOffset,
                                               bool readArgs, u32 globalStrAddr) {
    const u32 mode = readU32(readPtr(self + modeOffset));
    if (mode == 2u) {
        botw::GuestLocal<std::array<u8, 8u>> strBuf;
        writeU32(strBuf.ptr()->data() + 0x00u, readGuestU32(globalStrAddr + 0x00u));
        writeU32(strBuf.ptr()->data() + 0x04u, readGuestU32(globalStrAddr + 0x04u));
        const u32 argA = readArgs ? readU32(readPtr(self + 0x1cu)) : 0u;
        const u32 argB = readArgs ? readU32(readPtr(self + 0x18u)) : 0u;
        if (callU32(0x03712d8cu, readPtr(readPtr(self) + 0x394u), argA, argB,
                    strBuf.ptr()->data()) != 0u) {
            writeU8(self + 0x0bu, readU8(self + 0x0bu) | 4u);
        } else {
            writeU8(self + 0x0bu, readU8(self + 0x0bu) & 0xfbu);
        }
    } else if (mode == 3u) {
        const u32 argA = readArgs ? readU32(readPtr(self + 0x1cu)) : 0u;
        const u32 argB = readArgs ? readU32(readPtr(self + 0x18u)) : 0u;
        if (callU32(0x029534d8u, readPtr(self), 0x16u, 0u, argA, argB) == 0u) {
            writeU8(self + 0x0bu, readU8(self + 0x0bu) | 4u);
        } else {
            writeU8(self + 0x0bu, readU8(self + 0x0bu) & 0xfbu);
        }
    }

    const u32 endArgA = readArgs ? readU32(readPtr(self + 0x1cu)) : 0u;
    const u32 endArgB = readArgs ? readU32(readPtr(self + 0x18u)) : 0u;
    if (callU32(0x03794838u, self, endArgA, endArgB) != 0u) {
        const u32 endMode = readU32(readPtr(self + endModeOffset));
        if (endMode == 1u) {
            callVoid(0x030ea2ccu, self);
        } else if (endMode == 2u) {
            writeU8(self + 0x0bu, readU8(self + 0x0bu) | 4u);
        }
    }
}

[[maybe_unused]] inline void setChannelFlags(u8* self, bool enable) {
    const u8 expectedState = enable ? 0u : 1u;
    if ((readU8(self + 0x2cu) == 0u) != (expectedState == 0u)) {
        return;
    }

    u8* mgr = readGuestPtr(0x10463578u);
    if (mgr != nullptr) {
        struct ChannelSlot {
            u32 offset;
            u32 channel;
        };
        static constexpr std::array<ChannelSlot, 7> kChannels = {{
            {0x10u, 1u},
            {0x14u, 4u},
            {0x18u, 0u},
            {0x1cu, 3u},
            {0x20u, 2u},
            {0x24u, 5u},
            {0x28u, 6u},
        }};
        const u32 flagVal = enable ? 1u : 0u;
        for (const auto& entry : kChannels) {
            if (readU8(readPtr(self + entry.offset)) != 0u) {
                callVoid(0x02a00c60u, mgr, entry.channel, flagVal);
            }
        }
    }
    writeU8(self + 0x2cu, enable ? 1u : 0u);
}

[[maybe_unused]] inline void submitMotionParams(u8* self, u8* mgr) {
    botw::GuestLocal<std::array<u8, 8u>> vec2Buf;
    callVoid(0x02e2a240u, mgr, readF32(readPtr(self + 0x10u)));
    callVoid(0x02e2a1b8u, mgr, self + 0x68u, readF32(readPtr(self + 0x1cu)));
    writeU32(vec2Buf.ptr()->data() + 0x00u, readU32(readPtr(self + 0x20u)));
    writeU32(vec2Buf.ptr()->data() + 0x04u, readU32(readPtr(self + 0x24u)));
    callVoid(0x02e2a224u, mgr, vec2Buf.ptr()->data());
    callVoid(0x02e2a258u, mgr, readF32(readPtr(self + 0x28u)));
}

} // namespace

namespace uking {

void releaseThreeHandles_02aff848(u8* unused, u8* target) {
    (void)unused;
    releaseTrackedHandle(target + 0x128u, 0x101a9fa8u, false);
    releaseTrackedHandle(target + 0x130u, 0x101a9fa8u, false);
    releaseTrackedHandle(target + 0x138u, 0x101a9fa8u, false);
}

void updateActionState_022e9fa8(u8* self) {
    updateActionState(self, 0x18u, 0x14u, false, 0x1007a930u);
}

void updateActorEquipFlags_020053f0(u8* self) {
    callVoid(0x02af53d8u, self);
    u16 stateFlags = readU16(self + 0x90cu) & 0xfffcu;
    writeU16(self + 0x90cu, stateFlags);

    u8* holder = readPtr(readPtr(self + 0x39cu) + 0x68u);
    if (holder != nullptr) {
        if (callU32(0x0371b140u, holder, 0x19f6c13au) == 0u) {
            u8* mgr = readPtr(readPtr(self + 0x39cu) + 0x78u);
            u8* arr = readPtr(mgr + 0x244u);
            if (readU32(mgr + 0x240u) > 0x22u) {
                arr += 0x22u * 4u;
            }
            if (readU8(readPtr(arr) + 0x2cu) != 0u) {
                u8* target = readPtr(self + 0x3a0u);
                if (target != nullptr && callU32(0x0378da88u, self + 0x7d8u) != 0u) {
                    const u32 slot0 = callU32(0x02b74860u, self + 0x7d8u, 0u);
                    callVoid(0x034c44a4u, target, slot0);
                    const u32 slot1 = callU32(0x02b74860u, self + 0x7d8u, 1u);
                    callVoid(0x034c44a4u, target, slot1);
                }
            }
        } else if (callU32(0x0371b140u, holder, 0x19f6c13au) != 0u) {
            callVoid(0x03799d28u, self);
        }
        stateFlags = readU16(self + 0x90cu);
    }

    if (((stateFlags >> 2u) & 1u) == 0u && callU32(0x02005110u, self) != 0u) {
        callVoid(0x032c316cu, readGuestPtr(0x1046d6e0u) + 0x1b4u, self, 1u);
        writeU16(self + 0x90cu, readU16(self + 0x90cu) | 4u);
    }
}

void destroyObj_02a3eeac(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x00u, 0x10189634u);
    callVoid(0x0378da14u, self + 0x14u);
    writeU32(self + 0x48u, readGuestU32(0x105039a0u));
    writeU32(self + 0x4cu, readGuestU32(0x105039a4u));
    writeU32(self + 0x50u, readGuestU32(0x105039a8u));
    writeU32(self + 0x54u, readGuestU32(0x105039acu));
    if (readU32(self + 0x20u) != 0u || readU8(self + 0x24u) != 0u) {
        callVoid(0x0378c734u, self + 0x20u);
    }

    u8* subB = self + 0x5cu;
    writeU32(self + 0x58u, 0u);
    if (readU8(self + 0x94u) != 0u) {
        callVoid(0x03205fbcu, readGuestPtr(0x1046d5b0u), subB);
    }

    writeU32(subB + 0x0cu, 0x101892e8u);
    if (readU8(subB + 0x38u) != 0u) {
        u8* ref = readPtr(subB + 0x1cu);
        if (ref != nullptr) {
            writeU32(subB + 0x1cu, 0u);
            callVoid(0x0308e808u, subB + 0x10u);
            writeS32(ref + 0x08u, readS32(ref + 0x08u) - 1);
        }
        writeU8(subB + 0x38u, 0u);
    }
    callVoid(0x030a5ab4u, subB, 0u);

    u8* subA = self + 0x48u;
    writeU32(subA + 0x08u, 0u);
    writeU32(subA + 0x0cu, 0u);
    writeU32(subA + 0x04u, 0xffffffffu);
    writeU32(subA + 0x00u, 0xffffffffu);
    callVoid(0x0378c734u, self + 0x20u);
    callVoid(0x0378da14u, self + 0x14u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

bool checkDerivedRuntimeTypeInfo_02002664(const u8* self, const u8* typeInfo) {
    (void)self;
    static constexpr std::array<RttiEntry, 5> kEntries = {{
        {0x10486470u, 0x10486474u, 0x10000c04u},
        {0x10486468u, 0x1048646cu, 0x10000bf4u},
        {0x10485ce0u, 0x10485ce4u, 0x10000be4u},
        {0x10485cd8u, 0x10485cdcu, 0x10000bd4u},
        {0x10485cd0u, 0x10485cd4u, 0x10000bc4u},
    }};
    return checkRttiList(typeInfo, kEntries);
}

bool checkDerivedRuntimeTypeInfo_02004958(const u8* self, const u8* typeInfo) {
    (void)self;
    static constexpr std::array<RttiEntry, 5> kEntries = {{
        {0x104864c0u, 0x104864c4u, 0x10001870u},
        {0x104864b4u, 0x104864b8u, 0x10001860u},
        {0x1048643cu, 0x104864b0u, 0x10001850u},
        {0x1048624cu, 0x104864acu, 0x10001830u},
        {0x1048623cu, 0x104864a8u, 0x10001810u},
    }};
    return checkRttiList(typeInfo, kEntries);
}

bool checkDerivedRuntimeTypeInfo_0200be8c(const u8* self, const u8* typeInfo) {
    (void)self;
    static constexpr std::array<RttiEntry, 5> kEntries = {{
        {0x10486784u, 0x10486788u, 0x10002924u},
        {0x1048678cu, 0x10486790u, 0x100028d4u},
        {0x10485ce0u, 0x10485ce4u, 0x100028c4u},
        {0x10485cd8u, 0x10485cdcu, 0x100028b4u},
        {0x10485cd0u, 0x10485cd4u, 0x1000283cu},
    }};
    return checkRttiList(typeInfo, kEntries);
}

bool checkDerivedRuntimeTypeInfo_020223a8(const u8* self, const u8* typeInfo) {
    (void)self;
    static constexpr std::array<RttiEntry, 5> kEntries = {{
        {0x104867bcu, 0x104867b8u, 0x10003f64u},
        {0x10486330u, 0x10486334u, 0x10003f34u},
        {0x10485ce0u, 0x10485ce4u, 0x10003ed4u},
        {0x10485cd8u, 0x10485cdcu, 0x10003eb4u},
        {0x10485cd0u, 0x10485cd4u, 0x10003dc4u},
    }};
    return checkRttiList(typeInfo, kEntries);
}

bool checkDerivedRuntimeTypeInfo_020e0fec(const u8* self, const u8* typeInfo) {
    (void)self;
    static constexpr std::array<RttiEntry, 5> kEntries = {{
        {0x104872bcu, 0x104872c0u, 0x1001c730u},
        {0x104872b4u, 0x104872b8u, 0x1001c720u},
        {0x10487130u, 0x10487158u, 0x1001c710u},
        {0x10485ed4u, 0x10486d3cu, 0x1001c700u},
        {0x10485ed0u, 0x10486d38u, 0x1001c6f0u},
    }};
    return checkRttiList(typeInfo, kEntries);
}

bool checkDerivedRuntimeTypeInfo_0210e068(const u8* self, const u8* typeInfo) {
    (void)self;
    static constexpr std::array<RttiEntry, 5> kEntries = {{
        {0x10487904u, 0x10487908u, 0x1002382cu},
        {0x104877b0u, 0x104877acu, 0x1002381cu},
        {0x104877a0u, 0x1048779cu, 0x1002380cu},
        {0x10485ed4u, 0x10486d3cu, 0x100237fcu},
        {0x10485ed0u, 0x10486d38u, 0x100237ecu},
    }};
    return checkRttiList(typeInfo, kEntries);
}

bool checkDerivedRuntimeTypeInfo_02119394(const u8* self, const u8* typeInfo) {
    (void)self;
    static constexpr std::array<RttiEntry, 5> kEntries = {{
        {0x10487a38u, 0x10487a3cu, 0x100261ccu},
        {0x10487a28u, 0x10487a2cu, 0x100261bcu},
        {0x10487130u, 0x10487158u, 0x100261acu},
        {0x10485ed4u, 0x10486d3cu, 0x1002619cu},
        {0x10485ed0u, 0x10486d38u, 0x1002618cu},
    }};
    return checkRttiList(typeInfo, kEntries);
}

bool checkDerivedRuntimeTypeInfo_0225d3c8(const u8* self, const u8* typeInfo) {
    (void)self;
    static constexpr std::array<RttiEntry, 5> kEntries = {{
        {0x10489108u, 0x1048910cu, 0x10064620u},
        {0x10487160u, 0x1048715cu, 0x10064610u},
        {0x10487130u, 0x10487158u, 0x10064600u},
        {0x10485ed4u, 0x10486d3cu, 0x100645f0u},
        {0x10485ed0u, 0x10486d38u, 0x100645e0u},
    }};
    return checkRttiList(typeInfo, kEntries);
}

bool checkDerivedRuntimeTypeInfo_022c4540(const u8* self, const u8* typeInfo) {
    (void)self;
    static constexpr std::array<RttiEntry, 5> kEntries = {{
        {0x10489820u, 0x1048981cu, 0x100750dcu},
        {0x10487520u, 0x10487524u, 0x100750ccu},
        {0x10487130u, 0x10487158u, 0x100750bcu},
        {0x10485ed4u, 0x10486d3cu, 0x100750acu},
        {0x10485ed0u, 0x10486d38u, 0x1007509cu},
    }};
    return checkRttiList(typeInfo, kEntries);
}

bool checkDerivedRuntimeTypeInfo_0230b548(const u8* self, const u8* typeInfo) {
    (void)self;
    static constexpr std::array<RttiEntry, 5> kEntries = {{
        {0x10487580u, 0x10487584u, 0x10081440u},
        {0x10487578u, 0x1048757cu, 0x10081430u},
        {0x10487130u, 0x10487158u, 0x10081420u},
        {0x10485ed4u, 0x10486d3cu, 0x10081410u},
        {0x10485ed0u, 0x10486d38u, 0x10081400u},
    }};
    return checkRttiList(typeInfo, kEntries);
}

bool checkDerivedRuntimeTypeInfo_023434ec(const u8* self, const u8* typeInfo) {
    (void)self;
    static constexpr std::array<RttiEntry, 5> kEntries = {{
        {0x10489f6cu, 0x10489f70u, 0x1008a200u},
        {0x10489f5cu, 0x10489f60u, 0x1008a1f0u},
        {0x10487c80u, 0x10487c84u, 0x1008a1e0u},
        {0x10485ed4u, 0x10486d3cu, 0x1008a1d0u},
        {0x10485ed0u, 0x10486d38u, 0x1008a1c0u},
    }};
    return checkRttiList(typeInfo, kEntries);
}

bool checkDerivedRuntimeTypeInfo_024023a8(const u8* self, const u8* typeInfo) {
    (void)self;
    static constexpr std::array<RttiEntry, 5> kEntries = {{
        {0x10487744u, 0x10487748u, 0x100aa880u},
        {0x10487388u, 0x10487384u, 0x100aa870u},
        {0x10487130u, 0x10487158u, 0x100aa860u},
        {0x10485ed4u, 0x10486d3cu, 0x100aa850u},
        {0x10485ed0u, 0x10486d38u, 0x100aa840u},
    }};
    return checkRttiList(typeInfo, kEntries);
}

bool checkDerivedRuntimeTypeInfo_0247a7d0(const u8* self, const u8* typeInfo) {
    (void)self;
    static constexpr std::array<RttiEntry, 5> kEntries = {{
        {0x1048797cu, 0x10488f7cu, 0x100bfeb4u},
        {0x10486468u, 0x1048646cu, 0x100bfea4u},
        {0x10485ce0u, 0x10485ce4u, 0x100bfe94u},
        {0x10485cd8u, 0x10485cdcu, 0x100bfe84u},
        {0x10485cd0u, 0x10485cd4u, 0x100bfe64u},
    }};
    return checkRttiList(typeInfo, kEntries);
}

bool checkDerivedRuntimeTypeInfo_02499f08(const u8* self, const u8* typeInfo) {
    (void)self;
    static constexpr std::array<RttiEntry, 5> kEntries = {{
        {0x1048b0e4u, 0x1048b0e8u, 0x100c391cu},
        {0x104870dcu, 0x1048b0e0u, 0x100c390cu},
        {0x104870d8u, 0x1048b0dcu, 0x100c38fcu},
        {0x10485cd8u, 0x10485cdcu, 0x100c38ecu},
        {0x10485cd0u, 0x10485cd4u, 0x100c38dcu},
    }};
    return checkRttiList(typeInfo, kEntries);
}

bool checkDerivedRuntimeTypeInfo_0249a44c(const u8* self, const u8* typeInfo) {
    (void)self;
    static constexpr std::array<RttiEntry, 5> kEntries = {{
        {0x1048b0f4u, 0x1048b0f8u, 0x100c3e68u},
        {0x1048b0ecu, 0x1048b0f0u, 0x100c3e58u},
        {0x104870d8u, 0x1048b0dcu, 0x100c3e48u},
        {0x10485cd8u, 0x10485cdcu, 0x100c3e38u},
        {0x10485cd0u, 0x10485cd4u, 0x100c3e28u},
    }};
    return checkRttiList(typeInfo, kEntries);
}

bool checkDerivedRuntimeTypeInfo_0249b130(const u8* self, const u8* typeInfo) {
    (void)self;
    static constexpr std::array<RttiEntry, 5> kEntries = {{
        {0x1048b11cu, 0x1048b120u, 0x100c44a8u},
        {0x104870dcu, 0x1048b0e0u, 0x100c4498u},
        {0x104870d8u, 0x1048b0dcu, 0x100c4488u},
        {0x10485cd8u, 0x10485cdcu, 0x100c4478u},
        {0x10485cd0u, 0x10485cd4u, 0x100c4400u},
    }};
    return checkRttiList(typeInfo, kEntries);
}

bool checkDerivedRuntimeTypeInfo_025d0414(const u8* self, const u8* typeInfo) {
    (void)self;
    static constexpr std::array<RttiEntry, 5> kEntries = {{
        {0x1048bdb4u, 0x1048bdb8u, 0x100eea80u},
        {0x1048bdacu, 0x1048bdb0u, 0x100eea70u},
        {0x1048bda4u, 0x1048bda8u, 0x100eea60u},
        {0x10485ed8u, 0x10486e88u, 0x100eea50u},
        {0x10485ed0u, 0x10486d38u, 0x100eea40u},
    }};
    return checkRttiList(typeInfo, kEntries);
}

bool checkDerivedRuntimeTypeInfo_026747f4(const u8* self, const u8* typeInfo) {
    (void)self;
    static constexpr std::array<RttiEntry, 5> kEntries = {{
        {0x1048b4a0u, 0x1048b4a4u, 0x10105fa8u},
        {0x1048b498u, 0x1048b49cu, 0x10105f98u},
        {0x1048b490u, 0x1048b494u, 0x10105f78u},
        {0x10485ed8u, 0x10486e88u, 0x10105f68u},
        {0x10485ed0u, 0x10486d38u, 0x10105f58u},
    }};
    return checkRttiList(typeInfo, kEntries);
}

void syncEffectHandle_0281ef20(u8* self) {
    if (callU32(0x037966a8u, readPtr(self)) != 0u && callU32(0x0344a464u) == 3u) {
        u8* handle = readPtr(self + 0x254u);
        if (handle == nullptr || readU32(handle + 0x0cu) != readU32(self + 0x258u)) {
            u8* subA = readPtr(readPtr(self) + 0x398u);
            if (subA != nullptr) {
                u8* subB = readPtr(subA + 0x44u);
                if (subB != nullptr) {
                    const u64 pair = callU64(0x03b91130u, subB, guestPtr(0x1013e94cu));
                    writeU32(self + 0x254u, static_cast<u32>(pair >> 32u));
                    writeU32(self + 0x258u, static_cast<u32>(pair & 0xffffffffu));
                }
            }
        }
    } else {
        releaseTrackedHandle(self + 0x254u, 0x1013e8e4u, true);
    }
}

void enableChannelFlags_0235dca8(u8* self) { setChannelFlags(self, true); }

void disableChannelFlags_0235dddc(u8* self) { setChannelFlags(self, false); }

f32 calcStateScale_0249fdf0(const u8* self, u32 mode) {
    if (callU32(0x033b1408u) == 0u) {
        u8* mgr = readGuestPtr(0x1046d6d8u);
        if (mgr != nullptr) {
            u8* table = readPtr(mgr + 0x14u);
            if (table != nullptr) {
                const f32 factor =
                    (mode != 0u) ? readGuestF32(0x100c4f94u) : readF32(self + 0x998u);
                const u32 idx = readU32(self + 0x938u);
                if (idx == 0u) {
                    return readF32(table + 0xecu) * factor;
                }
                if (idx == 1u) {
                    return readF32(table + 0xfcu) * factor;
                }
                if (idx == 2u) {
                    return readF32(table + 0x10cu) * factor;
                }
                if (mode != 0u) {
                    u8* paramMgr = readPtr(readPtr(self + 0x39cu) + 0x78u);
                    u8* arr = readPtr(paramMgr + 0x244u);
                    if (readU32(paramMgr + 0x240u) > 8u) {
                        arr += 8u * 4u;
                    }
                    return readF32(readPtr(arr) + 0x5cu);
                }
            }
        }
    }
    return callF32(0x0249fd34u, self);
}

void updateGlobalFlagState_029e6fe4(u8* self) {
    const u8 flags = readU8(self + 0xc8u);
    u8* globalObj = readGuestPtr(0x1046f5e8u);
    if (((flags >> 2u) & 1u) == 0u || (flags & 1u) == 0u) {
        if (callU32(0x03425458u, globalObj) == 0u) {
            if (callU32(0x034253b4u, globalObj) == 0u) {
                writeU8(self + 0xc8u, readU8(self + 0xc8u) & 0xcfu);
                return;
            }
            if (((readU8(self + 0xc8u) >> 5u) & 1u) != 1u ||
                callU32(0x034253ecu, globalObj) == 0u) {
                callVoid(0x03425090u, globalObj);
                writeU8(self + 0xc8u, readU8(self + 0xc8u) | 0x20u);
            }
        }
    } else {
        if (callU32(0x034253b4u, globalObj) != 0u) {
            writeU8(self + 0xc8u, readU8(self + 0xc8u) & 0xcfu);
            return;
        }
        if (((readU8(self + 0xc8u) >> 4u) & 1u) != 1u || callU32(0x034253ecu, globalObj) == 0u) {
            callVoid(0x03424d34u, globalObj);
            writeU8(self + 0xc8u, readU8(self + 0xc8u) | 0x10u);
        }
    }
}

void enterEnemyWaitView_025ae688(u8* self, u8* arg) {
    callVoid(0x025afff4u, self + 0x3cu);
    callVoid(0x0378dc60u, self + 0x294u, readPtr(self + 0x20u));
    if (callU32(0x0378c7b0u, self + 0x2c0u) != 0u) {
        callVoid(0x0378c840u, self + 0x2c0u);
    }

    const bool hasEmptyName = readU8(readPtr(self + 0x28u)) == readGuestU8(kEmptyStringAddr);
    const bool noTarget = readU32(self + 0x2c0u) == 0u && readU8(self + 0x2c4u) == 0u &&
                          callU32(0x0378c788u, self + 0x2c0u) == 0u;
    const bool fallbackEnter = (hasEmptyName || noTarget) &&
                               ((readU32(self + 0x2c0u) == 0u && readU8(self + 0x2c4u) == 0u &&
                                 callU32(0x0378c788u, self + 0x2c0u) == 0u) ||
                                callU32(0x025ff30cu, self) == 0u);

    if (fallbackEnter) {
        writeU8(self + 0x2b8u, readU8(self + 0x2b8u) & 0xdfu);
        callVoid(0x025fef10u, self, arg);
    } else {
        writeU8(self + 0x2b8u, readU8(self + 0x2b8u) | 0x20u);
        callVoid(0x025ae5d0u, self);
    }
}

u8* constructObj_02438ec0(u8* self, u8* arg) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0xccu);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x0379468cu, self, arg);
    writeU32(self + 0x0cu, 0x100b4e14u);

    u8* subA = self + 0x10u;
    writeU32(subA + 0x08u, 0u);
    writeU32(subA + 0x00u, 0u);
    writeU32(subA + 0x04u, 0u);
    writeSafeString(subA + 0x0cu, kEmptyStringAddr);
    writeU32(subA + 0x14u, 0u);

    writeU32(self + 0x64u, readGuestU32(0x100b4da8u));
    callVoid(0x02b849d4u, self + 0x68u);
    return self;
}

void updateSlotHandles_0217725c(u8* self) {
    const u32 actorKey = callU32(0x0217645cu, self);
    u8* slotMgr = callPtr(0x03596a28u, readPtr(readGuestPtr(0x1047c390u) + 0x50u), actorKey);
    if (slotMgr == nullptr) {
        return;
    }

    releaseTrackedHandle(readPtr(self + 0x64u), 0x10036188u, true);

    botw::GuestLocal<std::array<u8, 16u>> workBuf;
    u8* tempHandle = workBuf.ptr()->data() + 0x00u;
    u8* keyStr = workBuf.ptr()->data() + 0x08u;
    writeU32(tempHandle + 0x00u, 0u);
    writeU32(tempHandle + 0x04u, 0u);

    if (readU8(self + 0x6cu) == 0u) {
        writeSafeString(keyStr, 0x10036304u);
        callVoid(0x03595f64u, slotMgr, keyStr, tempHandle);
        writeSafeString(keyStr, 0x100362ecu);
        callVoid(0x03595f64u, slotMgr, keyStr, readPtr(self + 0x64u));
    } else {
        writeSafeString(keyStr, 0x100362d4u);
        callVoid(0x03595f64u, slotMgr, keyStr, tempHandle);
        writeSafeString(keyStr, 0x100362f8u);
        callVoid(0x03595f64u, slotMgr, keyStr, readPtr(self + 0x64u));
    }

    u8* tempPtr = readPtr(tempHandle);
    if (tempPtr == nullptr || readU32(tempPtr + 0x0cu) != readU32(tempHandle + 0x04u)) {
        writeSafeString(keyStr, 0x100362dcu);
        callVoid(0x03595f64u, slotMgr, keyStr, tempHandle);
    }

    u8* outSlot = readPtr(self + 0x64u);
    u8* outPtr = readPtr(outSlot);
    if (outPtr == nullptr || readU32(outPtr + 0x0cu) != readU32(outSlot + 0x04u)) {
        writeSafeString(keyStr, 0x100362e4u);
        callVoid(0x03595f64u, slotMgr, keyStr, outSlot);
    }
}

void destroyObj_02af3f8c(u8* self, u32 flags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x00u, 0x101a91a8u);
    writeU32(self + 0xf0u, 0x101a91b8u);
    writeU32(self + 0xecu, 0x101a91d0u);

    resetHandleSlotRange(self + 0x7a0u);
    resetHandleSlotRange(self + 0x77cu);
    resetHandleSlotRange(self + 0x758u);
    callVoid(0x0378da14u, self + 0x748u);
    resetHandleSlotRange(self + 0x724u);
    callVoid(0x0378da14u, self + 0x718u);

    callVoid(0x030bb614u, self + 0x6b0u, 2u);
    callVoid(0x0378da14u, self + 0x6a4u);
    callVoid(0x030bb614u, self + 0x668u, 2u);
    callVoid(0x030bb614u, self + 0x600u, 2u);
    callVoid(0x030bb614u, self + 0x558u, 2u);
    callVoid(0x03796418u, self, 0u);
    if ((flags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

bool checkDerivedRuntimeTypeInfo_02017410(const u8* self, const u8* typeInfo) {
    (void)self;
    static constexpr std::array<RttiEntry, 6> kEntries = {{
        {0x104867c4u, 0x104867c0u, 0x10003070u},
        {0x104867bcu, 0x104867b8u, 0x10003060u},
        {0x10486330u, 0x10486334u, 0x10003050u},
        {0x10485ce0u, 0x10485ce4u, 0x10003040u},
        {0x10485cd8u, 0x10485cdcu, 0x10003030u},
        {0x10485cd0u, 0x10485cd4u, 0x10002e80u},
    }};
    return checkRttiList(typeInfo, kEntries);
}

} // namespace uking

BOTW_EXPORT(0x02aff848, &uking::releaseThreeHandles_02aff848);
BOTW_EXPORT(0x020053f0, &uking::updateActorEquipFlags_020053f0);
BOTW_EXPORT(0x02a3eeac, &uking::destroyObj_02a3eeac);
BOTW_EXPORT(0x02002664, &uking::checkDerivedRuntimeTypeInfo_02002664);
BOTW_EXPORT(0x02004958, &uking::checkDerivedRuntimeTypeInfo_02004958);
BOTW_EXPORT(0x0200be8c, &uking::checkDerivedRuntimeTypeInfo_0200be8c);
BOTW_EXPORT(0x020223a8, &uking::checkDerivedRuntimeTypeInfo_020223a8);
BOTW_EXPORT(0x020e0fec, &uking::checkDerivedRuntimeTypeInfo_020e0fec);
BOTW_EXPORT(0x0210e068, &uking::checkDerivedRuntimeTypeInfo_0210e068);
BOTW_EXPORT(0x02119394, &uking::checkDerivedRuntimeTypeInfo_02119394);
BOTW_EXPORT(0x0225d3c8, &uking::checkDerivedRuntimeTypeInfo_0225d3c8);
BOTW_EXPORT(0x022c4540, &uking::checkDerivedRuntimeTypeInfo_022c4540);
BOTW_EXPORT(0x022e9fa8, &uking::updateActionState_022e9fa8);
BOTW_EXPORT(0x0230b548, &uking::checkDerivedRuntimeTypeInfo_0230b548);
BOTW_EXPORT(0x023434ec, &uking::checkDerivedRuntimeTypeInfo_023434ec);
BOTW_EXPORT(0x024023a8, &uking::checkDerivedRuntimeTypeInfo_024023a8);
BOTW_EXPORT(0x0247a7d0, &uking::checkDerivedRuntimeTypeInfo_0247a7d0);
BOTW_EXPORT(0x02499f08, &uking::checkDerivedRuntimeTypeInfo_02499f08);
BOTW_EXPORT(0x0249a44c, &uking::checkDerivedRuntimeTypeInfo_0249a44c);
BOTW_EXPORT(0x0249b130, &uking::checkDerivedRuntimeTypeInfo_0249b130);
BOTW_EXPORT(0x025d0414, &uking::checkDerivedRuntimeTypeInfo_025d0414);
BOTW_EXPORT(0x026747f4, &uking::checkDerivedRuntimeTypeInfo_026747f4);
BOTW_EXPORT(0x0281ef20, &uking::syncEffectHandle_0281ef20);
BOTW_EXPORT(0x0235dca8, &uking::enableChannelFlags_0235dca8);
BOTW_EXPORT(0x0235dddc, &uking::disableChannelFlags_0235dddc);
BOTW_EXPORT(0x0249fdf0, &uking::calcStateScale_0249fdf0);
BOTW_EXPORT(0x029e6fe4, &uking::updateGlobalFlagState_029e6fe4);
BOTW_EXPORT(0x025ae688, &uking::enterEnemyWaitView_025ae688);
BOTW_EXPORT(0x02438ec0, &uking::constructObj_02438ec0);
BOTW_EXPORT(0x0217725c, &uking::updateSlotHandles_0217725c);
BOTW_EXPORT(0x02af3f8c, &uking::destroyObj_02af3f8c);
BOTW_EXPORT(0x02017410, &uking::checkDerivedRuntimeTypeInfo_02017410);
