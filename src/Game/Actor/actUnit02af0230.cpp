#include <array>
#include <bit>
#include <cstdint>

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_actUnit02af0230 {

constexpr u32 kConstOneAddr = 0x101a8910u;
constexpr u32 kConstZeroAddr = 0x101a8914u;

constexpr u32 kVecZeroAddr = 0x10549dd0u;
constexpr u32 kVecDefaultDirAddr = 0x10549df4u;

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kMsgSlotBaseVtable = 0x101a87d0u;
constexpr u32 kSubHandlerBaseVtable = 0x101a8800u;

struct SafeStringGuest {
    botw::be<u32> cstr;
    botw::be<u32> vtable;
};

inline u8* addGuestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline void writeGuestU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeGuestU16(u8* ptr, u16 val) { reinterpret_cast<botw::be<u16>*>(ptr)->set(val); }

inline u32 readGuestU32(const u8* ptr) {
    return reinterpret_cast<const botw::be<u32>*>(ptr)->get();
}

inline u32 readGuestU32(u32 addr) { return botw::guest_to_host<const botw::be<u32>>(addr)->get(); }

inline void writeGuestU32(u8* ptr, u32 val) { reinterpret_cast<botw::be<u32>*>(ptr)->set(val); }

inline void writeGuestS32(u8* ptr, s32 val) { reinterpret_cast<botw::be<s32>*>(ptr)->set(val); }

inline void writeGuestF32(u8* ptr, f32 val) { reinterpret_cast<botw::be<f32>*>(ptr)->set(val); }

inline u8* readGuestPtr(const u8* ptr) { return botw::guest_to_host<u8>(readGuestU32(ptr)); }

inline void copyVec3WordsFromAddr(u8* dst, u32 srcAddr) {
    const u8* src = botw::guest_to_host<const u8>(srcAddr);
    writeGuestU32(addGuestOffset(dst, 0u), readGuestU32(src));
    writeGuestU32(addGuestOffset(dst, 4u), readGuestU32(src + 4u));
    writeGuestU32(addGuestOffset(dst, 8u), readGuestU32(src + 8u));
}

inline void acquireGuestSpinLock(u8* lockAddr) {
    auto* atomicWord = reinterpret_cast<u32*>(lockAddr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = 0u;
    while (!__atomic_compare_exchange_n(atomicWord, &expected, kBeOne, false, __ATOMIC_ACQUIRE,
                                        __ATOMIC_RELAXED)) {
        expected = 0u;
    }
}

inline void releaseGuestSpinLock(u8* lockAddr) {
    auto* atomicWord = reinterpret_cast<u32*>(lockAddr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = kBeOne;
    while (!__atomic_compare_exchange_n(atomicWord, &expected, 0u, false, __ATOMIC_RELEASE,
                                        __ATOMIC_RELAXED)) {
        expected = kBeOne;
    }
}

inline void initMsgSlot(u8* slot, u32 actorAddr, u32 msgId, u32 derivedVtable) {
    writeGuestU32(addGuestOffset(slot, 0x00u), actorAddr + 0x3d4u);
    writeGuestU32(addGuestOffset(slot, 0x04u), msgId);
    writeGuestU8(addGuestOffset(slot, 0x08u), 0u);
    writeGuestU32(addGuestOffset(slot, 0x0cu), kMsgSlotBaseVtable);
    writeGuestU32(addGuestOffset(slot, 0x0cu), derivedVtable);
}

inline void initSubHandler(u8* sub, u32 derivedVtable) {
    writeGuestU32(addGuestOffset(sub, 0x20u), kSubHandlerBaseVtable);
    botw::abi::call<void>(0x0378dca0u, sub);
    writeGuestU32(addGuestOffset(sub, 0x14u), 0u);
    writeGuestU32(addGuestOffset(sub, 0x18u), 0u);
    writeGuestU32(addGuestOffset(sub, 0x10u), 0xffffffffu);
    writeGuestU32(addGuestOffset(sub, 0x0cu), 0xffffffffu);
    writeGuestU8(addGuestOffset(sub, 0x1cu), 0u);
    writeGuestU32(addGuestOffset(sub, 0x20u), derivedVtable);
}

inline void assureSafeStringTerminated(u8* strObj) {
    const u32 vtbl = readGuestU32(addGuestOffset(strObj, 0x04u));
    const u32 fnAddr = readGuestU32(vtbl + 0x1cu);
    botw::abi::call<void>(fnAddr, strObj);
}

inline bool safeStringEqualsConst(u8* lhs, u32 constStrAddr) {
    botw::GuestLocal<SafeStringGuest> rhs;
    rhs.ptr()->cstr.set(constStrAddr);
    rhs.ptr()->vtable.set(kSafeStringVtable);

    assureSafeStringTerminated(lhs);
    assureSafeStringTerminated(lhs);
    const u32 lhsCstr = readGuestU32(lhs);
    assureSafeStringTerminated(reinterpret_cast<u8*>(rhs.ptr()));
    const u32 rhsCstr = rhs.ptr()->cstr.get();
    if (lhsCstr == rhsCstr)
        return true;

    const u8 nullChar = readGuestU8(kNullCharAddr);
    const u8* lhsBytes = botw::guest_to_host<const u8>(readGuestU32(lhs));
    const u8* rhsBytes = botw::guest_to_host<const u8>(rhs.ptr()->cstr.get());
    for (u32 i = 0u; i < 0x80001u; ++i) {
        if (lhsBytes[i] != rhsBytes[i])
            return false;
        if (lhsBytes[i] == nullChar)
            return true;
    }
    return false;
}

} // namespace detail_actUnit02af0230
#endif

u8* constructDamageReceiver_02ae51cc(u8* self, u8* actor) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actUnit02af0230;

    if (self == nullptr) {
        self = botw::abi::call<u8*>(0x0308e578u, 412u);
        if (self == nullptr)
            return nullptr;
    }

    botw::abi::call<void>(0x02af9174u, self, actor);

    const u32 zeroBits = readGuestU32(kConstZeroAddr);
    const u32 oneBits = readGuestU32(kConstOneAddr);
    const u32 actorAddr = botw::host_to_guest(actor);

    writeGuestU32(addGuestOffset(self, 0x5cu), zeroBits);
    writeGuestU32(addGuestOffset(self, 0x64u), oneBits);
    writeGuestU32(addGuestOffset(self, 0x20u), 0x101a8a6cu);
    writeGuestU32(addGuestOffset(self, 0x4cu), 0u);
    writeGuestU32(addGuestOffset(self, 0x58u), oneBits);
    writeGuestU32(addGuestOffset(self, 0x54u), 0u);
    writeGuestU32(addGuestOffset(self, 0x1cu), 0x101a8aacu);
    writeGuestU32(addGuestOffset(self, 0x60u), 0u);
    writeGuestU32(addGuestOffset(self, 0x50u), 0xffffffffu);
    writeGuestU32(addGuestOffset(self, 0x6cu), 0xffffffffu);
    writeGuestU32(addGuestOffset(self, 0x68u), readGuestU32(addGuestOffset(actor, 0x214u)));
    writeGuestU32(addGuestOffset(self, 0x70u), 0u);

    writeGuestU32(addGuestOffset(self, 0x74u), zeroBits);
    writeGuestU32(addGuestOffset(self, 0x78u), zeroBits);
    writeGuestU32(addGuestOffset(self, 0x7cu), zeroBits);
    copyVec3WordsFromAddr(addGuestOffset(self, 0x80u), kVecDefaultDirAddr);
    copyVec3WordsFromAddr(addGuestOffset(self, 0x8cu), kVecDefaultDirAddr);

    writeGuestU32(addGuestOffset(self, 0x98u), zeroBits);
    writeGuestU32(addGuestOffset(self, 0x9cu), zeroBits);
    writeGuestU32(addGuestOffset(self, 0xa0u), zeroBits);
    copyVec3WordsFromAddr(addGuestOffset(self, 0xa4u), kVecZeroAddr);
    copyVec3WordsFromAddr(addGuestOffset(self, 0xb0u), kVecZeroAddr);

    initMsgSlot(addGuestOffset(self, 0xbcu), actorAddr, 0x0800003eu, 0x101a8820u);
    initSubHandler(addGuestOffset(self, 0xccu), 0x101ad738u);
    initMsgSlot(addGuestOffset(self, 0xf0u), actorAddr, 0x0800003fu, 0x101a87e8u);
    initSubHandler(addGuestOffset(self, 0x100u), 0x101ad760u);

    u8* lockSlot = addGuestOffset(self, 0x124u);
    initMsgSlot(lockSlot, actorAddr, 0x0800006eu, 0x101a8848u);
    botw::abi::call<void>(0x0378dca0u, addGuestOffset(lockSlot, 0x10u));
    u8* spinLockAddr = addGuestOffset(lockSlot, 0x1cu);
    writeGuestU32(spinLockAddr, 0u);
    acquireGuestSpinLock(spinLockAddr);
    botw::abi::call<void>(0x0378dce8u, addGuestOffset(lockSlot, 0x10u), actor, 0u);
    botw::abi::call<void>(0x04005140u);
    releaseGuestSpinLock(spinLockAddr);

    u8* extraSub = addGuestOffset(self, 0x144u);
    initSubHandler(extraSub, 0x101a8878u);
    botw::abi::call<void>(0x0378dca0u, addGuestOffset(extraSub, 0x24u));
    writeGuestU32(addGuestOffset(extraSub, 0x30u), 0u);

    initMsgSlot(addGuestOffset(self, 0x178u), actorAddr, 0x080000b5u, 0x101a8860u);

    writeGuestU16(addGuestOffset(self, 0x188u), 0u);
    writeGuestU16(addGuestOffset(self, 0x18au), 0u);
    writeGuestU16(addGuestOffset(self, 0x18cu), 0u);
    writeGuestU16(addGuestOffset(self, 0x18eu), 9u);
    writeGuestU8(addGuestOffset(self, 0x190u), 0u);
    writeGuestU8(addGuestOffset(self, 0x191u), 0u);
    writeGuestU32(addGuestOffset(self, 0x198u), zeroBits);
    writeGuestU32(addGuestOffset(self, 0x194u), 0u);

    return self;
#else
    (void)actor;
    return self;
#endif
}

u32 lookupChemicalReaction_02aea04c(u8* outScale, u8* outType, u8* actor, u8* keyA, u8* keyB) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_actUnit02af0230;

    u8* paramHolder = readGuestPtr(addGuestOffset(actor, 0x39cu));
    if (paramHolder == nullptr)
        return 0u;
    u8* paramObj = readGuestPtr(addGuestOffset(paramHolder, 0x90u));
    if (paramObj == nullptr)
        return 0u;

    if (safeStringEqualsConst(keyB, 0x101a89a8u)) {
        const f32 scale = botw::abi::call<f32>(0x035e54acu, paramObj, keyA);
        writeGuestF32(outScale, scale);
        writeGuestS32(outType, 27);
        return 1u;
    }

    u8* valStr = botw::abi::call<u8*>(0x035e5550u, paramObj, keyA, keyB);
    const f32 scale = botw::abi::call<f32>(0x035e54acu, paramObj, keyA);
    writeGuestF32(outScale, scale);

    struct ReactionEntry {
        u32 nameAddr;
        s32 typeId;
    };
    constexpr std::array<ReactionEntry, 8> kTable = {{
        {0x101a8960u, 30},
        {0x101a89c0u, 22},
        {0x101a8968u, 21},
        {0x101a8978u, 17},
        {0x101a89d0u, 15},
        {0x101a8988u, 5},
        {0x101a89b4u, 2},
        {0x101a8998u, 1},
    }};

    for (const auto& entry : kTable) {
        if (safeStringEqualsConst(valStr, entry.nameAddr)) {
            writeGuestS32(outType, entry.typeId);
            return 1u;
        }
    }

    writeGuestS32(outType, -1);
    return 1u;
#else
    (void)outScale;
    (void)outType;
    (void)actor;
    (void)keyA;
    (void)keyB;
    return 0u;
#endif
}

} // namespace uking

BOTW_EXPORT(0x02ae51cc, &uking::constructDamageReceiver_02ae51cc);
BOTW_EXPORT(0x02aea04c, &uking::lookupChemicalReaction_02aea04c);
