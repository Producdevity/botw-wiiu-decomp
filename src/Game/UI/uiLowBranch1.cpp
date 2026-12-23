#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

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

[[maybe_unused]] inline void writeU32(u8* p, u32 val) {
#if BOTW_GUEST_LAYOUT
    *reinterpret_cast<be<u32>*>(p) = val;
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

template <typename... Args> [[maybe_unused]] inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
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

template <size_t N> struct GuestBufferedSafeString {
    be<u32> cstr;
    be<u32> vtable;
    be<u32> bufferSize;
    std::array<u8, N> buf;
};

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

[[maybe_unused]] inline u32 computeOctantAngle(f32 vx, f32 vz, f32 zero) {
    if (vz == zero && vx == zero) {
        return 0u;
    }
    if (vz < zero) {
        if (vx < zero) {
            if (vz < vx) {
                return 0xc0000000u - callU32(0x030ab9a0u, vz / vx);
            }
            return callU32(0x030ab9a0u, vx / vz) + 0x80000000u;
        }
        if (-vz < vx) {
            return callU32(0x030ab9a0u, -(vz / vx)) + 0x40000000u;
        }
        return 0x80000000u - callU32(0x030ab9a0u, -(vx / vz));
    }
    if (vx < zero) {
        if (vz < -vx) {
            return callU32(0x030ab9a0u, -(vz / vx)) + 0xc0000000u;
        }
        return 0u - callU32(0x030ab9a0u, -(vx / vz));
    }
    if (vz < vx) {
        return 0x40000000u - callU32(0x030ab9a0u, vz / vx);
    }
    return callU32(0x030ab9a0u, vx / vz);
}

[[maybe_unused]] inline void releaseUiTrackedNode(u8* self, u32 ptrOff, u32 genOff, u32 tagAddr,
                                                  u32 closeFlag) {
    u8* node = readPtr(self + ptrOff);
    if (node != nullptr && readU32(node + 0x0cu) == readU32(self + genOff)) {
        u8* mgr = readPtr(node + 0x10u);
        u32 nameAddr = readU32(readPtr(node + 0x14u));
        callVoid(0x03b9f470u, mgr, guestPtr(tagAddr), nameAddr);
        node = readPtr(self + ptrOff);
        nameAddr = readU32(readPtr(node + 0x14u));
        callVoid(0x03ba12a8u, mgr, node, guestPtr(tagAddr), nameAddr);
        callVoid(0x03b95ad8u, readPtr(self + ptrOff), closeFlag);
    }
}

[[maybe_unused]] inline void initHandleAndLookupActor(u8* handleBuf, s32 slotIdx, u8* ownerPtr,
                                                      u8 subFlag, u32 typeInfoNameAddr) {
    writeU8(handleBuf + 0u, 0u);
    writeU32(handleBuf + 4u, 0u);
    writeU8(handleBuf + 8u, 0u);
    if (slotIdx == -1) {
        callVoid(0x031f9dc0u, handleBuf, 0u);
        return;
    }

    u8* lockObj = callPtr(0x0378d87cu, ownerPtr);
    u8* target = callPtr(0x0378d8dcu, ownerPtr, static_cast<u32>(slotIdx), subFlag);
    if (target != nullptr) {
        if (readGuestU32(0x10485cd8u) == 0u) {
            writeGuestU32(0x10485cd8u, 1u);
            writeGuestU32(0x10485cdcu, typeInfoNameAddr);
        }
        if (callU32(readGuestU32(readU32(target + 0xe8u) + 0x0cu), target, guestPtr(0x10485cdcu)) ==
            0u) {
            target = nullptr;
        }
        callVoid(0x031f9dc0u, handleBuf, target);
    }
    if (lockObj != nullptr) {
        callVoid(0x030bb69cu, lockObj);
    }
}

[[maybe_unused]] inline void assignVector3(u8* dst, const u8* src) {
    writeU32(dst + 0u, readU32(src + 0u));
    writeU32(dst + 4u, readU32(src + 4u));
    writeU32(dst + 8u, readU32(src + 8u));
}

[[maybe_unused]] inline void finishUiActionNode(u8* screen, u8* node, u32 ctrlSlotOff) {
    u8* ctrl = readPtr(screen + 0x2160u);
    callVoid(readGuestU32(readU32(ctrl + 0x14u) + ctrlSlotOff), ctrl);
    callVoid(0x02f66c18u, screen, node);
    callVoid(0x02eaa1f8u, readGuestPtr(0x104698f8u));
    callVoid(0x02eaa5b8u, readGuestPtr(0x104698f8u), 2u);
}

} // namespace

namespace uking::ui {

void initUiSettingsFlags(u8* self, u32 forceReset) {
    if (readU8(self + 0x18acu) != 0u && forceReset == 0u) {
        return;
    }

    writeU8(self + 0x18acu, 1u);

    struct SettingQuery {
        u32 fnAddr;
        u32 dstOff;
        bool isByte;
    };
    static constexpr std::array<SettingQuery, 31> kQueries = {{
        {0x02e176e4u, 0x18adu, true},  {0x02e177b4u, 0x18afu, true},  {0x02e17794u, 0x18b0u, true},
        {0x02e1acecu, 0x18b1u, true},  {0x02e199a4u, 0x18b2u, true},  {0x02e1acccu, 0x18b4u, false},
        {0x02e19054u, 0x18b8u, true},  {0x02e1a230u, 0x18b9u, true},  {0x02e16498u, 0x18bau, true},
        {0x02e19ab4u, 0x18bbu, true},  {0x02e1ad0cu, 0x18bcu, false}, {0x02e1ae0cu, 0x18c0u, false},
        {0x02e1a570u, 0x18c4u, false}, {0x02e1ad2cu, 0x18c8u, false}, {0x02e1a430u, 0x18d0u, false},
        {0x02e19464u, 0x18d4u, true},  {0x02e1ad4cu, 0x18ccu, false}, {0x02e1a5b0u, 0x18d8u, false},
        {0x02e1a5f0u, 0x18dcu, false}, {0x02e1a590u, 0x18e0u, false}, {0x02e1a5d0u, 0x18e4u, false},
        {0x02e1a310u, 0x190cu, false}, {0x02e1a370u, 0x1910u, false}, {0x02e1a330u, 0x1914u, false},
        {0x02e1a350u, 0x1918u, false}, {0x02e1a3f0u, 0x191cu, false}, {0x02e1a3d0u, 0x1920u, false},
        {0x02e1a2d0u, 0x1924u, true},  {0x02e1a2f0u, 0x1925u, true},  {0x02e1a390u, 0x1928u, false},
        {0x02e1a3b0u, 0x192cu, false},
    }};

    for (const auto& q : kQueries) {
        const u32 val = callU32(q.fnAddr, 0u);
        if (q.isByte) {
            writeU8(self + q.dstOff, static_cast<u8>(val));
        } else {
            writeU32(self + q.dstOff, val);
        }
    }

    u8* configMgr = readGuestPtr(0x1046d5b0u);
    if (configMgr == nullptr) {
        return;
    }

    struct ConfigField {
        u32 keyAddr;
        u32 dstOff;
    };
    static constexpr std::array<ConfigField, 9> kConfigFields = {{
        {0x102149acu, 0x18e8u},
        {0x10214918u, 0x18ecu},
        {0x10214950u, 0x18f0u},
        {0x102149c8u, 0x18f4u},
        {0x102149e8u, 0x18f8u},
        {0x10214930u, 0x18fcu},
        {0x1021496cu, 0x1900u},
        {0x10214a0cu, 0x1904u},
        {0x10214990u, 0x1908u},
    }};

    for (const auto& field : kConfigFields) {
        botw::GuestLocal<be<u32>> outVal;
        *outVal.ptr() = 0u;
        botw::GuestLocal<GuestSafeString> keyStr;
        keyStr->cstr = field.keyAddr;
        keyStr->vtable = 0x10263910u;

        u8* table = readPtr(readPtr(configMgr + 0x710u));
        const u8 flag = readU8(configMgr + 0x714u);
        if (callU32(0x0320fadc, table, outVal.ptr(), keyStr.ptr(), flag, 1u) != 0u) {
            writeU32(self + field.dstOff, static_cast<u32>(*outVal.ptr()));
        }
    }
}

void finalizeUiActorHandles(u8* self, u8* targetRef) {
    releaseUiTrackedNode(self, 0x1cu, 0x20u, 0x101ab4b8u, 0xffffffffu);
    releaseUiTrackedNode(self, 0x14u, 0x18u, 0x101ab4b8u, 0xffffffffu);
    releaseUiTrackedNode(self, 0x24u, 0x28u, 0x101ab4b8u, 0xffffffffu);

    callVoid(readGuestU32(readU32(self + 0x08u) + 0x1cu), self + 0x04u);
    callVoid(0x0359baa8u, readPtr(self + 0x00u), readPtr(self + 0x04u), 0u);

    releaseUiTrackedNode(self, 0x2cu, 0x30u, 0x101ab4d0u, 0u);
    releaseUiTrackedNode(self, 0x34u, 0x38u, 0x101ab4d0u, 0u);

    writeU32(self + 0x84u, readGuestU32(0x101ab4e8u));
    callVoid(readGuestU32(readU32(targetRef + 0x04u) + 0x1cu), targetRef);

    const u64 lookupRes = callU64(0x031abb78u, readPtr(self + 0x00u), readPtr(targetRef + 0x00u));
    const u32 defaultVal = readGuestU32(0x101ab4b4u);
    const u32 nodeAddr = static_cast<u32>(lookupRes >> 32);
    const u32 gen = static_cast<u32>(lookupRes & 0xffffffffu);
    if (nodeAddr != 0u) {
        u8* node = guestPtr(nodeAddr);
        if (readU32(node + 0x0cu) == gen) {
            writeU32(node + 0x64u, readU32(self + 0x88u));
            writeU32(node + 0x68u, readU32(self + 0x8cu));
            writeU32(node + 0x6cu, readU32(self + 0x90u));
            writeU32(node + 0x70u, defaultVal);
            writeU32(node + 0x74u, defaultVal);
            writeU32(node + 0x138u, readU32(node + 0x138u) | 4u);
            writeU32(node + 0x78u, defaultVal);
        }
    }
}

void updateUiRideMountState(u8* self) {
    callVoid(0x0378da14u, self + 0xc0u);
    const u32 ownerHandle = callU32(0x031f6990u, readPtr(self));
    callVoid(0x0378dc60u, self + 0xc0u, ownerHandle);

    botw::GuestLocal<GuestSafeString> keyA;
    botw::GuestLocal<GuestSafeString> keyB;
    keyA->cstr = 0x101b5ed0u;
    keyA->vtable = 0x10263910u;
    keyB->cstr = 0x101b5ec4u;
    keyB->vtable = 0x10263910u;
    if (callU32(0x031cb08cu, readGuestPtr(0x1046d3acu), keyA.ptr(), keyB.ptr()) != 0u) {
        botw::GuestLocal<GuestSafeString> keyC;
        botw::GuestLocal<GuestSafeString> keyD;
        keyC->cstr = 0x101b5edcu;
        keyC->vtable = 0x10263910u;
        keyD->cstr = 0x101b5ee8u;
        keyD->vtable = 0x10263910u;
        const u32 mountRef =
            callU32(0x031ca5b0u, readGuestPtr(0x1046d3acu), keyC.ptr(), keyD.ptr());
        if (mountRef != 0u) {
            callVoid(0x0378dc60u, self + 0xc0u, mountRef);
        }
    }

    if (callU32(0x0378da88u, self + 0xc0u) == 0u) {
        return;
    }

    writeU32(self + 0xd4u, 0u);
    botw::GuestLocal<GuestSafeString> queryKey;
    queryKey->cstr = 0x101b5ec0u;
    queryKey->vtable = 0x10263910u;
    if (callU32(0x0339a6f8u, self + 0xc0u, queryKey.ptr(), self + 0xccu, self + 0xd4u) != 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> handle;
    initHandleAndLookupActor(handle.ptr()->data(), readS32(self + 0xc4u), readPtr(self + 0xc0u),
                             readU8(self + 0xc8u), 0x101b5c70u);

    botw::GuestLocal<GuestBufferedSafeString<64>> bufA;
    initBufferedSafeString(bufA, 0x101b5bc0u);

    botw::GuestLocal<GuestBufferedSafeString<64>> bufB;
    initBufferedSafeString(bufB, 0x101b5bc0u);

    callVoid(0x033a01acu, handle.ptr()->data(), bufA.ptr(), bufB.ptr());

    botw::GuestLocal<GuestBufferedSafeString<128>> bufC;
    initBufferedSafeString(bufC, 0x101b5c38u);

    const u8 emptyChar = readGuestU8(0x10263a00u);
    if (readU8(readPtr(self + 0xccu)) != emptyChar) {
        callVoid(readGuestU32(readU32(self + 0xd0u) + 0x1cu), self + 0xccu);
        callVoid(0x030b0f34u, bufC.ptr(), guestPtr(0x101b5ef4u), readPtr(self + 0xccu));
    }

    callVoid(0x031f9d70u, handle.ptr()->data(), 2u);
}

void playerWakeBoardEnter(u8* self) {
    u8* player = readPtr(self);
    const u32 savedFlagsA = readU32(player + 0x8dcu);
    const u32 savedFlagsB = readU32(player + 0x8e0u);

    callVoid(0x02c64378u, self);

    if (((savedFlagsA >> 17) & 1u) != 0u) {
        player = readPtr(self);
        writeU32(player + 0x8dcu, readU32(player + 0x8dcu) | 0x00020000u);
    }
    if (((savedFlagsB >> 23) & 1u) != 0u) {
        player = readPtr(self);
        writeU32(player + 0x8e0u, readU32(player + 0x8e0u) | 0x00800000u);
    }

    player = readPtr(self);
    writeU32(player + 0x8e4u, readU32(player + 0x8e4u) | 0x80000000u);

    botw::GuestLocal<std::array<be<u32>, 2>> animArgs;
    animArgs->at(0) = readGuestU32(0x101dc4f8u);
    animArgs->at(1) = readGuestU32(0x101dc4fcu);
    if ((callU32(0x03712d8cu, readPtr(readPtr(self) + 0x394u), 1u, 1u, animArgs.ptr()->data()) &
         0xffu) == 1u) {
        callVoid(0x02d4b3d4u, readPtr(self), 1u);
    }

    if (callU32(0x0378af4cu, readPtr(self)) == 0u) {
        botw::GuestLocal<std::array<u8, 12>> handle;
        player = readPtr(self);
        initHandleAndLookupActor(handle.ptr()->data(), readS32(player + 0x235cu),
                                 readPtr(player + 0x2358u), readU8(player + 0x2360u), 0x101dc540u);
        callVoid(0x030e5958u, handle.ptr()->data(), readPtr(self), 0u);
        player = readPtr(self);
        writePtr(readPtr(readPtr(player + 0x1328u) + 0x70u) + 0x04u, player);
        callVoid(0x031f9d70u, handle.ptr()->data(), 2u);
    }

    u8* equip = callPtr(0x037966a8u, readPtr(self));
    if (equip != nullptr) {
        botw::GuestLocal<std::array<u8, 52>> stateBuf;
        callVoid(0x0344e6a0u, equip, stateBuf.ptr()->data());
        callVoid(0x0344ae90u, equip, guestPtr(0x10549dd0u));
        callVoid(0x0344afc8u, equip, guestPtr(0x10549dd0u));
    }

    const u32 defaultSpeed = readGuestU32(0x101dc75cu);
    player = readPtr(self);
    writeU32(player + 0x1ae4u, defaultSpeed);
    writeU32(player + 0x1ae8u, defaultSpeed);
    writeU8(readPtr(self) + 0x12a8u, 0u);
    writeU8(self + 0x14u, 0u);

    u8* state = callPtr(readGuestU32(readU32(readPtr(self) + 0xe8u) + 0x83cu), readPtr(self));
    u8* subState = readPtr(state + 0x70u);
    if (subState != nullptr && (readU16(subState + 0x44u) & 1u) == 0u) {
        callVoid(0x02d4ad40u, readPtr(self), guestPtr(0x101dc764u), 1u, readGuestF32(0x101dc760u));
    }

    callVoid(0x02d97c40u, readPtr(self), 0u, 0u);
}

u32 dispatchUiFlagTag(u8* flagsPtr, u8* visitor) {
    struct BitTag {
        u32 bitIndex;
        u32 strAddr;
    };
    static constexpr std::array<BitTag, 10> kTags = {{
        {0u, 0x101b04b0u},
        {1u, 0x101b04f0u},
        {2u, 0x101b04b8u},
        {3u, 0x101b04c0u},
        {4u, 0x101b04c8u},
        {13u, 0x101b04d0u},
        {5u, 0x101b04fcu},
        {12u, 0x101b04a8u},
        {15u, 0x101b04d8u},
        {16u, 0x101b04e4u},
    }};

    const u32 flags = readU32(flagsPtr);
    for (const auto& tag : kTags) {
        if (((flags >> tag.bitIndex) & 1u) != 0u) {
            botw::GuestLocal<GuestSafeString> tagStr;
            tagStr->cstr = tag.strAddr;
            tagStr->vtable = 0x10263910u;
            callVoid(readGuestU32(readU32(visitor + 4u) + 0x14u), visitor, tagStr.ptr());
            return 1u;
        }
    }
    return 0u;
}

u32 applyUiActorCaptionTags(u8* sourceObj, u8* paramCtx) {
    u8* uiGlobal = readGuestPtr(0x10463708u);
    if (uiGlobal == nullptr) {
        return 0u;
    }

    if (callU32(0x02a155e0u, uiGlobal) == 0u) {
        return 1u;
    }

    u8* worldMgr = readGuestPtr(0x10463f38u);
    if (worldMgr == nullptr) {
        return 0u;
    }

    u8* target = callPtr(0x02d497c4u, worldMgr);
    if (target == nullptr) {
        return 0u;
    }

    static constexpr std::array<u32, 6> kKeyAddrs = {
        0x101ebcf0u, 0x101ebcfcu, 0x101ebd08u, 0x101ebcdcu, 0x101ebce0u, 0x101ebce8u,
    };

    botw::GuestLocal<std::array<GuestSafeString, 6>> tagStrings;
    for (size_t i = 0; i < kKeyAddrs.size(); ++i) {
        botw::GuestLocal<GuestSafeString> keyStr;
        keyStr->cstr = kKeyAddrs[i];
        keyStr->vtable = 0x10263910u;
        tagStrings->at(i).cstr = callU32(0x02dc726cu, sourceObj, paramCtx, keyStr.ptr());
        tagStrings->at(i).vtable = 0x10263910u;
    }

    const u8 emptyChar = readGuestU8(0x10263a00u);
    for (size_t i = 0; i < kKeyAddrs.size(); ++i) {
        if (readU8(guestPtr(static_cast<u32>(tagStrings->at(i).cstr))) != emptyChar) {
            callVoid(readGuestU32(readU32(target + 0xe8u) + 0x854u), target, &tagStrings->at(i),
                     0xffffffffu);
        }
    }

    return 0u;
}

void setUiDialogLabels(u8* screen, u8* label0, u8* label1, u8* label2, u8* label3, u8* label4) {
    botw::GuestLocal<std::array<u8, 76>> keyBuf0;
    botw::GuestLocal<std::array<u8, 76>> keyBuf1;
    botw::GuestLocal<std::array<u8, 76>> keyBuf2;
    botw::GuestLocal<std::array<u8, 76>> keyBuf3;
    botw::GuestLocal<std::array<u8, 80>> keyBuf4;

    callVoid(0x02f3c118u, keyBuf0.ptr()->data(), guestPtr(0x1022b424u), label0);
    callVoid(0x02f3c118u, keyBuf1.ptr()->data(), guestPtr(0x1022b424u), label1);
    callVoid(0x02f3c118u, keyBuf2.ptr()->data(), guestPtr(0x1022b424u), label2);
    callVoid(0x02f3c118u, keyBuf3.ptr()->data(), guestPtr(0x1022b424u), label3);
    callVoid(0x02f3c118u, keyBuf4.ptr()->data(), guestPtr(0x1022b424u), label4);

    botw::GuestLocal<std::array<u8, 8>> msgBuf0;
    botw::GuestLocal<std::array<u8, 8>> msgBuf1;
    botw::GuestLocal<std::array<u8, 8>> msgBuf2;
    botw::GuestLocal<std::array<u8, 8>> msgBuf3;
    botw::GuestLocal<std::array<u8, 8>> msgBuf4;

    callVoid(0x03a38bf4u, msgBuf0.ptr()->data());
    callVoid(0x03a38bf4u, msgBuf1.ptr()->data());
    callVoid(0x03a38bf4u, msgBuf2.ptr()->data());
    callVoid(0x03a38bf4u, msgBuf3.ptr()->data());
    callVoid(0x03a38bf4u, msgBuf4.ptr()->data());

    u8* msgMgr = guestPtr(0x10531490u);
    callVoid(0x03082c70u, msgMgr, keyBuf0.ptr()->data(), msgBuf0.ptr()->data());
    callVoid(0x03082c70u, msgMgr, keyBuf1.ptr()->data(), msgBuf1.ptr()->data());
    callVoid(0x03082c70u, msgMgr, keyBuf2.ptr()->data(), msgBuf2.ptr()->data());
    callVoid(0x03082c70u, msgMgr, keyBuf3.ptr()->data(), msgBuf3.ptr()->data());
    callVoid(0x03082c70u, msgMgr, keyBuf4.ptr()->data(), msgBuf4.ptr()->data());

    if (readPtr(screen + 0x1b70u) != nullptr) {
        botw::GuestLocal<GuestSafeString> paneName;
        paneName->cstr = 0x1022b42cu;
        paneName->vtable = 0x10263910u;
        callVoid(0x03082d88u, readPtr(screen + 0x1b70u), paneName.ptr(), msgBuf0.ptr()->data());
        paneName->cstr = 0x1022b438u;
        paneName->vtable = 0x10263910u;
        callVoid(0x03082d88u, readPtr(screen + 0x1b70u), paneName.ptr(), msgBuf1.ptr()->data());
    }

    if (readPtr(screen + 0x1b78u) != nullptr) {
        botw::GuestLocal<GuestSafeString> paneName;
        paneName->cstr = 0x1022b444u;
        paneName->vtable = 0x10263910u;
        callVoid(0x03082d88u, readPtr(screen + 0x1b78u), paneName.ptr(), msgBuf2.ptr()->data());
    }
    if (readPtr(screen + 0x1b7cu) != nullptr) {
        botw::GuestLocal<GuestSafeString> paneName;
        paneName->cstr = 0x1022b444u;
        paneName->vtable = 0x10263910u;
        callVoid(0x03082d88u, readPtr(screen + 0x1b7cu), paneName.ptr(), msgBuf3.ptr()->data());
    }
    if (readPtr(screen + 0x1b80u) != nullptr) {
        botw::GuestLocal<GuestSafeString> paneName;
        paneName->cstr = 0x1022b444u;
        paneName->vtable = 0x10263910u;
        callVoid(0x03082d88u, readPtr(screen + 0x1b80u), paneName.ptr(), msgBuf4.ptr()->data());
    }

    struct CtrlToggle {
        u32 offset;
        u32 state;
    };
    static constexpr std::array<CtrlToggle, 4> kToggles = {{
        {0x1b84u, 0u},
        {0x1b88u, 0u},
        {0x1b8cu, 1u},
        {0x1b90u, 1u},
    }};
    for (const auto& toggle : kToggles) {
        u8* ctrl = readPtr(screen + toggle.offset);
        if (ctrl != nullptr) {
            callVoid(readGuestU32(readU32(ctrl + 0x10u) + 0x64u), ctrl, toggle.state);
        }
    }
}

void initUiControllerLayout(u8* self) {
    writeU32(self + 0x228u, readGuestU32(0x1046c86cu) + 0x24u);
    writeU32(self + 0x44u, callU32(0x03c916acu, readU32(self + 0x224u)));
    writeU8(self + 0x1fcu, 0u);
    writeU32(self + 0x1f8u, 2u);
    writeU32(self + 0x170u, 0xffffffffu);
    writeU8(self + 0x174u, 1u);
    writeU8(self + 0x180u, 0u);

    const s32 mode = static_cast<s32>(callU32(0x030adc50u));
    const u32 subMode = callU32(0x030adca0u);

    auto writeLayoutIds = [&](u32 val15c, u32 val16c) {
        writeU32(self + 0x48u, 0u);
        writeU32(self + 0x164u, 0u);
        writeU32(self + 0x15cu, val15c);
        writeU32(self + 0x16cu, val16c);
        writeU32(self + 0x184u, 0xadu);
    };

    if (mode == 0) {
        writeU32(self + 0x220u, 0u);
        writeLayoutIds(0u, 0xdu);
        writeU32(self + 0x170u, 1u);
        writeU32(self + 0x168u, 0x2001u);
        return;
    }

    if (mode == 2) {
        writeU32(self + 0x220u, 2u);
        writeU32(self + 0x168u, 0x13e0u);
        if (subMode == 2u) {
            writeLayoutIds(5u, 9u);
        } else if (subMode == 3u) {
            writeLayoutIds(2u, 6u);
        } else if (subMode == 4u) {
            writeLayoutIds(3u, 7u);
        } else if (subMode == 5u) {
            writeLayoutIds(4u, 8u);
        } else if (subMode == 8u) {
            writeLayoutIds(10u, 0xcu);
        } else {
            writeLayoutIds(1u, 5u);
        }
        return;
    }

    writeU32(self + 0x220u, 1u);
    writeU32(self + 0x168u, 0x0eu);
    if (subMode == 2u) {
        writeLayoutIds(5u, 3u);
    } else if (subMode == 3u) {
        writeLayoutIds(2u, 2u);
    } else {
        writeLayoutIds(1u, 1u);
    }
}

void updateUiSaveDataLog(u8* self) {
    callVoid(0x02bfde24u, self);
    const u32 prevState = readU32(self + 0x38u);
    callVoid(0x02bfdeecu, self);

    const u32 curCounter = readU8(self + 0x3eu);
    const bool stateChanged = (readU32(self + 0x38u) != prevState);

    bool proceed = false;
    if (curCounter == 0u) {
        writeU8(self + 0x3eu, static_cast<u8>(curCounter + 1u));
        proceed = (callU32(0x02bfddfcu, self + 0x3cu, 1u) != 0u) || stateChanged;
    } else if (callU32(0x02bfddfcu, self + 0x3cu, 1u) == 0u) {
        proceed = stateChanged;
    } else if (curCounter < 0xffu) {
        writeU8(self + 0x3eu, static_cast<u8>(curCounter + 1u));
        proceed = (callU32(0x02bfddfcu, self + 0x3cu, 1u) != 0u) || stateChanged;
    } else {
        proceed = true;
    }

    if (proceed) {
        const u32 state = readU32(self + 0x38u);
        if (state == 0u || state == 1u) {
            botw::GuestLocal<std::array<u8, 1668>> logBuf;
            callVoid(0x0420cbd8u, logBuf.ptr()->data(), 0x20u, 0x34u, guestPtr(0x02bfe52cu));
            writeU32(logBuf.ptr()->data() + 0x680u, 0u);

            botw::GuestLocal<GuestSafeString> keyStr;
            keyStr->cstr = 0x101bdff0u;
            keyStr->vtable = 0x10263910u;
            callVoid(readGuestU32(readU32(self + 0x0cu) + 0x16cu), self);
            callVoid(0x030ec75cu, logBuf.ptr()->data(), keyStr.ptr(), 0xffffffffu);

            if (state == 1u) {
                keyStr->cstr = 0x101bdfc0u;
                keyStr->vtable = 0x10263910u;
                callVoid(readGuestU32(readU32(self + 0x0cu) + 0x17cu), self);
                callVoid(0x030ec75cu, logBuf.ptr()->data(), keyStr.ptr(), 0xffffffffu);
            }

            keyStr->cstr = 0x101bdfd8u;
            keyStr->vtable = 0x10263910u;
            const u32 entryVal = callU32(0x02bfdfa8u, self);
            callVoid(0x030ec860u, logBuf.ptr()->data(), entryVal, keyStr.ptr(), 0xffffffffu);

            const u32 applyVtableOff = (state == 0u) ? 0x19cu : 0x1a4u;
            const u32 logTagAddr = (state == 0u) ? 0x101bdfe4u : 0x101bdfc8u;
            callVoid(readGuestU32(readU32(self + 0x0cu) + applyVtableOff), self,
                     logBuf.ptr()->data());
            callVoid(0x037b8284u, self, guestPtr(logTagAddr), logBuf.ptr()->data());
            callVoid(0x0420cd64u, logBuf.ptr()->data(), 0x20u, 0x34u, guestPtr(0x02bfe5c8u), 0u,
                     0u);
        }
        callVoid(0x02bfe014u, self + 0x3cu, 1u);
    }

    callVoid(0x02bfe0ccu, self);
}

void updateUiItemDetailLabels(u8* screen, u8* item, u32 hideDetails) {
    if (readPtr(screen + 0x1b84u) == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 8>> msgBuf;
    callVoid(0x03a38bf4u, msgBuf.ptr()->data());

    u32 itemFlag = callU32(0x0307a970u, item);
    if (callU32(0x02f7f03cu) != 0u && readGuestU8(0x1053f759u) != 0u) {
        itemFlag = 1u;
    }

    botw::GuestLocal<GuestBufferedSafeString<64>> titleKeyBuf;
    initBufferedSafeString(titleKeyBuf, 0x10233284u);

    if (callU32(0x02f7f6c8u, item) == 0u) {
        callVoid(0x0307a9bcu, item, itemFlag, titleKeyBuf.ptr());
    } else {
        callVoid(0x0307b278u, itemFlag, titleKeyBuf.ptr());
    }
    callVoid(0x030833c0u, titleKeyBuf.ptr(), msgBuf.ptr()->data());

    botw::GuestLocal<GuestSafeString> paneKey;
    paneKey->cstr = 0x10233638u;
    paneKey->vtable = 0x10263910u;
    callVoid(0x03082d88u, readPtr(screen + 0x1b84u), paneKey.ptr(), msgBuf.ptr()->data());

    botw::GuestLocal<GuestBufferedSafeString<256>> descKeyBuf;
    initBufferedSafeString(descKeyBuf, 0x102332ecu);

    botw::GuestLocal<GuestBufferedSafeString<256>> subKeyBuf;
    initBufferedSafeString(subKeyBuf, 0x102332ecu);

    botw::GuestLocal<GuestBufferedSafeString<256>> footerKeyBuf;
    initBufferedSafeString(footerKeyBuf, 0x102332ecu);

    callVoid(0x02f7f6e8u, item, (itemFlag == 1u) ? 1u : 0u, descKeyBuf.ptr());
    callVoid(0x03082c70u, guestPtr(0x1053f53cu), descKeyBuf.ptr(), msgBuf.ptr()->data());

    paneKey->cstr = 0x10233648u;
    paneKey->vtable = 0x10263910u;
    callVoid(0x03082d88u, readPtr(screen + 0x1b84u), paneKey.ptr(), msgBuf.ptr()->data());

    callVoid(0x03082c70u, guestPtr(0x1053f53cu), subKeyBuf.ptr(), msgBuf.ptr()->data());

    for (const u32 paneOff : {0x1b90u, 0x1b94u}) {
        u8* subPane = readPtr(screen + paneOff);
        if (subPane != nullptr) {
            callVoid(0x03a2b1e0u, subPane, msgBuf.ptr()->data(), 0u);
            callVoid(0x03a2b0d4u, readPtr(screen + paneOff));
            if (hideDetails == 0u) {
                callVoid(0x03a2b0ecu, readPtr(screen + paneOff));
            }
        }
    }

    callVoid(0x03082c70u, guestPtr(0x1053f53cu), footerKeyBuf.ptr(), msgBuf.ptr()->data());

    paneKey->cstr = 0x1023365cu;
    paneKey->vtable = 0x10263910u;
    callVoid(0x03082d88u, readPtr(screen + 0x1b84u), paneKey.ptr(), msgBuf.ptr()->data());
}

void destroyPlayerInstance(u8* self, u32 deleteFlags) {
    if (self == nullptr) {
        return;
    }

    writeU32(self + 0x0000u, 0x101e5facu);
    writeU32(self + 0x00ecu, 0x101e5fd4u);
    writeU32(self + 0x00f0u, 0x101e5fbcu);
    writeU32(self + 0x0838u, 0x101e6c1cu);

    const u32 selfAddr = guestAddrOf(self);
    if ((selfAddr + 0x24acu) != 0u) {
        callVoid(0x039883bcu, self + 0x24c4u, 2u);
    }
    if ((selfAddr + 0x2438u) != 0u) {
        callVoid(0x039883bcu, self + 0x2450u, 2u);
    }
    callVoid(0x0378da14u, self + 0x241cu);

    if ((selfAddr + 0x23d4u) != 0u) {
        callVoid(0x0378da14u, self + 0x23f8u);
        if ((selfAddr + 0x23e0u) != 0u) {
            writeU32(self + 0x23e8u, 0u);
            writeU32(self + 0x23ecu, 0u);
            writeU32(self + 0x23e4u, 0xffffffffu);
            writeU32(self + 0x23e0u, 0xffffffffu);
        }
        callVoid(0x0378da14u, self + 0x23d4u);
    }

    if ((selfAddr + 0x23b8u) != 0u) {
        writeU32(self + 0x23c0u, 0u);
        writeU32(self + 0x23c4u, 0u);
        writeU32(self + 0x23bcu, 0xffffffffu);
        writeU32(self + 0x23b8u, 0xffffffffu);
    }

    callVoid(0x0378da14u, self + 0x23acu);
    callVoid(0x0378da14u, self + 0x23a0u);
    callVoid(0x0420cd64u, self + 0x234cu, 7u, 0x0cu, 0x02d784d0u, 0u, 0u);
    callVoid(0x0378da14u, self + 0x2340u);

    if ((selfAddr + 0x232cu) != 0u) {
        u8* subObj = readPtr(self + 0x2334u);
        writeU32(self + 0x233cu, 0x101e4e18u);
        if (subObj != nullptr) {
            callVoid(readGuestU32(readU32(subObj + 0x1cu) + 0x64u), subObj, self + 0x232cu);
        }
    }

    callVoid(0x0378da14u, self + 0x2304u);

    if ((selfAddr + 0x2188u) != 0u) {
        callVoid(0x031cf8d0u, self + 0x2198u, 2u);
        callVoid(0x0378da14u, self + 0x218cu);
    }

    callVoid(0x02db0618u, self + 0x2180u, 2u);
    callVoid(0x02db0810u, self + 0x2178u, 2u);
    callVoid(0x02d46e84u, self + 0x1f74u, 2u);
    callVoid(0x0378da14u, self + 0x1f68u);
    callVoid(0x02d43678u, self + 0x1e7cu, 2u);
    callVoid(0x0328d938u, self + 0x1d94u, 2u);
    callVoid(0x0378da14u, self + 0x1ce4u);
    callVoid(0x030bb614u, self + 0x1c6cu, 2u);
    callVoid(0x030bb614u, self + 0x1c24u, 2u);
    callVoid(0x030bb614u, self + 0x1bdcu, 2u);

    if ((selfAddr + 0x13b4u) != 0u) {
        writeU32(self + 0x1438u, 0x101e4f48u);
        callVoid(0x03177798u, self + 0x13b4u);
        callVoid(0x03176280u, self + 0x13c4u, 2u);
    }

    if ((selfAddr + 0x132cu) != 0u) {
        writeU32(self + 0x13b0u, 0x101e4f48u);
        callVoid(0x03177798u, self + 0x132cu);
        callVoid(0x03176280u, self + 0x133cu, 2u);
    }

    callVoid(0x02d32c20u, self, 0u);
    if ((deleteFlags & 1u) != 0u) {
        callVoid(0x0308e6d0u, self);
    }
}

void dispatchUiSystemEvent(u8* eventNameStr, u8* context) {
    const u32 state = callU32(0x02b621e4u);
    if (state != 0u) {
        if (state == 1u) {
            if (callU32(0x033949bcu, eventNameStr, 0xa9b3597du) != 0u) {
                callVoid(readGuestU32(readU32(eventNameStr + 4u) + 0x1cu), eventNameStr);
                callVoid(0x0310da00u, readGuestPtr(0x1046ca84u), readPtr(eventNameStr));
                callVoid(0x02b76570u);
                callVoid(0x032bc730u, readGuestPtr(0x1046d6c0u), eventNameStr);
                return;
            }
            if (callU32(0x033949bcu, eventNameStr, 0xf7ec3c3au) != 0u) {
                u8* mgr = callPtr(0x02c4fe90u);
                callVoid(0x02e1c708u, mgr, 1u, 0u);
                callVoid(0x032bc730u, readGuestPtr(0x1046d6c0u), eventNameStr);
                return;
            }
            u8* cfgMgr = readGuestPtr(0x1046d5b0u);
            if (cfgMgr != nullptr) {
                callVoid(0x032002d4u, cfgMgr, 1u, eventNameStr);
            }
        }
        callVoid(0x032bc730u, readGuestPtr(0x1046d6c0u), eventNameStr);
        return;
    }

    if (callU32(0x033949bcu, eventNameStr, 0xf9c66decu) != 0u ||
        callU32(0x033949bcu, eventNameStr, 0xf321a28cu) != 0u) {
        callVoid(0x02b766d4u, eventNameStr);
        callVoid(0x032bc730u, readGuestPtr(0x1046d6c0u), eventNameStr);
        return;
    }

    if (callU32(0x033949bcu, eventNameStr, 0x19f6c13au) != 0u) {
        callVoid(0x02b765b8u);
        callVoid(0x032bc730u, readGuestPtr(0x1046d6c0u), eventNameStr);
        return;
    }

    if (callU32(0x0339757cu, eventNameStr) == 0u) {
        const u32 modeFlag = (callU32(0x033949bcu, eventNameStr, 0x216a3a63u) == 0u) ? 1u : 0u;
        callVoid(0x02eb53e4u, readGuestPtr(0x10469978u), eventNameStr, modeFlag, 0u);
        callVoid(0x032bc730u, readGuestPtr(0x1046d6c0u), eventNameStr);
        return;
    }

    callVoid(readGuestU32(readU32(eventNameStr + 4u) + 0x1cu), eventNameStr);
    u8* nameCstr = readPtr(eventNameStr);
    u32 contextVal = 0u;
    if (context != nullptr) {
        contextVal = callU32(0x0249c7a8u, context);
    }
    const u32 baseVal = callU32(0x02b7688cu, nameCstr);
    callVoid(0x02eb53e4u, readGuestPtr(0x10469978u), eventNameStr, baseVal + contextVal, context);
    callVoid(0x032bc730u, readGuestPtr(0x1046d6c0u), eventNameStr);
}

BOTW_EXPORT(0x02e3cafc, &initUiSettingsFlags);
BOTW_EXPORT(0x02b12fe8, &finalizeUiActorHandles);
BOTW_EXPORT(0x02bab130, &updateUiRideMountState);
BOTW_EXPORT(0x02cf0d00, &playerWakeBoardEnter);
BOTW_EXPORT(0x02b7272c, &dispatchUiFlagTag);
BOTW_EXPORT(0x02dc8580, &applyUiActorCaptionTags);
BOTW_EXPORT(0x02f3b0e0, &setUiDialogLabels);
BOTW_EXPORT(0x02ec8ae8, &initUiControllerLayout);
BOTW_EXPORT(0x02bfe140, &updateUiSaveDataLog);
BOTW_EXPORT(0x02f80958, &updateUiItemDetailLabels);
BOTW_EXPORT(0x02d57ed8, &destroyPlayerInstance);
BOTW_EXPORT(0x02b769c4, &dispatchUiSystemEvent);

} // namespace uking::ui
