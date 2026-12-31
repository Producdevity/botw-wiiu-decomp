#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cstdint>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_ksysUnit0357ada4 {

constexpr u32 kFnHeapAlloc = 0x0308e5a0u;
constexpr u32 kFnCreateExpHeap = 0x030a5fa0u;
constexpr u32 kFnGetCurrentHeap = 0x030aa1acu;
constexpr u32 kFnBufferedAssureTerm = 0x030b0fbcu;
constexpr u32 kFnCtorReactionSlot = 0x03576fa4u;
constexpr u32 kFnInitSlotSimple = 0x035771c0u;
constexpr u32 kFnInitSlotExtra = 0x03577334u;
constexpr u32 kFnCreateReactionEntry = 0x03577a88u;
constexpr u32 kFnAddReactionSubEntry = 0x03577c8cu;
constexpr u32 kFnInitFloatTriple = 0x0357dc60u;
constexpr u32 kFnInitFloatTripleFlag = 0x0357dcecu;
constexpr u32 kFnCtorExtraParam = 0x0357dd94u;
constexpr u32 kFnInitFixedString64 = 0x0357de34u;
constexpr u32 kFnGetSlotByIndex = 0x0357e16cu;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;
constexpr u32 kFnRegisterAtexit = 0x0420ce6cu;

constexpr u32 kVtableSafeString = 0x10263910u;
constexpr u32 kVtableBufferedSafeString = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kVtableFixedSafeString64Init = 0x102e43b8u;
constexpr u32 kVtableFixedSafeString64Final = 0x102e43e8u;
constexpr u32 kHeapMgrInstanceAddr = 0x1046c8b0u;
constexpr u32 kPoolNameAddr = 0x102e4a14u;
constexpr u32 kAtexitBaseAddr = 0x10470698u;

constexpr s32 kReactionSlotStride = 0xa0;

inline u8* offsetPtr(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readGlobalU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline u32 readGlobalU32(u32 addr) { return readU32(botw::guest_to_host<const u8>(addr)); }

inline f32 readGlobalF32(u32 addr) { return std::bit_cast<f32>(readGlobalU32(addr)); }

inline u8* readGuestPtr(const u8* ptr) { return botw::guest_to_host<u8>(readU32(ptr)); }

inline u8* readGlobalPtr(u32 addr) { return botw::guest_to_host<u8>(readGlobalU32(addr)); }

inline void writeGuestPtr(u8* ptr, const u8* target) { writeU32(ptr, botw::host_to_guest(target)); }

inline u8* getReactionSlot(u8* self, u32 index) {
    if (index == 0u)
        return readGuestPtr(offsetPtr(self, 8));
    const u32 count = readU32(offsetPtr(self, 4));
    u8* base = readGuestPtr(offsetPtr(self, 8));
    if (index < count)
        return offsetPtr(base, static_cast<s32>(index * static_cast<u32>(kReactionSlotStride)));
    return base;
}

inline void initExtraParamRecord(u32 addr, u8 b0, u8 b1, u8 b2, u32 f4Addr, u32 f8Addr) {
    u8* dst = botw::guest_to_host<u8>(addr);
    writeU8(dst, b0);
    writeU8(offsetPtr(dst, 1), b1);
    writeU8(offsetPtr(dst, 2), b2);
    writeU32(offsetPtr(dst, 4), readGlobalU32(f4Addr));
    writeU32(offsetPtr(dst, 8), readGlobalU32(f8Addr));
}

struct StaticSlotEntry {
    u8 slot;
    u32 dataAddr;
};

struct StaticExtraSlotEntry {
    u8 slot;
    u32 dataAddr;
    u32 extraAddr;
};

struct DynSubSpec {
    u32 nameAddr;
    u8 countVal;
    u8 depOffset;
    u8 depCount;
    u32 f1Addr;
    u32 f2Addr;
    u32 f3Addr;
};

struct DynEntrySpec {
    u32 nameAddr;
    u8 flag;
    u32 f1Addr;
    u32 f2Addr;
    u32 f3Addr;
    u8 subOffset;
    u8 subCount;
    u8 slot;
    u8 useSlotFn;
    u8 extraMode;
    u8 extraB0;
    u8 extraB1;
    u8 extraB2;
    u32 extraF4Addr;
    u32 extraF8Addr;
};

struct StaticParamEntry {
    u32 dstAddr;
    u32 srcStrAddr;
    u8 inlineStr;
    u8 initMode;
    u8 flagVal;
    u32 f1Addr;
    u32 f2Addr;
    u32 f3Addr;
};

constexpr std::array<StaticSlotEntry, 27> kStaticSimpleEntries = {{
    {0u, 0x10470accu},  {1u, 0x10470b90u},  {2u, 0x10470c54u},  {3u, 0x10470d18u},
    {4u, 0x10470ddcu},  {5u, 0x10470ea0u},  {9u, 0x10470f64u},  {10u, 0x10471028u},
    {11u, 0x104710ecu}, {12u, 0x104711b0u}, {14u, 0x10471274u}, {15u, 0x10471338u},
    {16u, 0x104713fcu}, {17u, 0x104714c0u}, {18u, 0x10471584u}, {19u, 0x10471648u},
    {21u, 0x1047170cu}, {22u, 0x104717d0u}, {23u, 0x10471894u}, {24u, 0x10471958u},
    {25u, 0x10471a1cu}, {30u, 0x10471ae0u}, {31u, 0x10471ba4u}, {32u, 0x10471c68u},
    {33u, 0x10471d2cu}, {34u, 0x10471df0u}, {35u, 0x10471eb4u},
}};

constexpr std::array<StaticExtraSlotEntry, 4> kStaticExtraEntries = {{
    {37u, 0x10471f78u, 0x105574ccu},
    {38u, 0x1047203cu, 0x10557534u},
    {46u, 0x10472100u, 0x105577c4u},
    {47u, 0x104721c4u, 0x10557a54u},
}};

constexpr std::array<u32, 33> kDynDepNameAddrs = {
    0x102e4a44u, 0x102e4a60u, 0x102e4a44u, 0x102e4a44u, 0x102e4aa8u, 0x102e4964u, 0x102e4ac8u,
    0x102e4978u, 0x102e4890u, 0x102e4870u, 0x102e48a0u, 0x102e48a0u, 0x102e4af4u, 0x102e48a0u,
    0x102e4b08u, 0x102e4af4u, 0x102e48a0u, 0x102e4b08u, 0x102e4aa8u, 0x102e49d0u, 0x102e49bcu,
    0x102e48a0u, 0x102e4a60u, 0x102e4a60u, 0x102e4a60u, 0x102e48b8u, 0x102e48a0u, 0x102e49fcu,
    0x102e49bcu, 0x102e48a0u, 0x102e4920u, 0x102e49bcu, 0x102e48a0u,
};

constexpr std::array<DynSubSpec, 49> kDynSubSpecs = {{
    {0x102e4958u, 1u, 0u, 0u, 0x102e4818u, 0x102e481cu, 0x102e4820u},
    {0x102e4a44u, 1u, 0u, 0u, 0x102e4800u, 0x102e481cu, 0x102e4820u},
    {0x102e4a54u, 1u, 0u, 1u, 0x102e4818u, 0x102e481cu, 0x102e4820u},
    {0x102e4930u, 1u, 1u, 1u, 0x102e4818u, 0x102e481cu, 0x102e4820u},
    {0x102e4a70u, 1u, 2u, 0u, 0x102e4818u, 0x102e481cu, 0x102e4820u},
    {0x102e4958u, 1u, 2u, 0u, 0x102e4824u, 0x102e4828u, 0x102e4828u},
    {0x102e4a44u, 1u, 2u, 0u, 0x102e4800u, 0x102e4828u, 0x102e4828u},
    {0x102e4a54u, 1u, 2u, 1u, 0x102e4824u, 0x102e4828u, 0x102e4828u},
    {0x102e4a7cu, 1u, 3u, 0u, 0x102e4824u, 0x102e4828u, 0x102e4828u},
    {0x102e4958u, 1u, 3u, 0u, 0x102e482cu, 0x102e4828u, 0x102e4828u},
    {0x102e4a44u, 1u, 3u, 0u, 0x102e4800u, 0x102e4828u, 0x102e4828u},
    {0x102e4a54u, 1u, 3u, 1u, 0x102e482cu, 0x102e4828u, 0x102e4828u},
    {0x102e4a7cu, 1u, 4u, 0u, 0x102e482cu, 0x102e4828u, 0x102e4828u},
    {0x102e4880u, 1u, 4u, 1u, 0x102e4800u, 0x102e4830u, 0x102e4830u},
    {0x102e4890u, 1u, 5u, 0u, 0x102e4800u, 0x102e4834u, 0x102e4830u},
    {0x102e4870u, 1u, 5u, 0u, 0x102e4800u, 0x102e4834u, 0x102e4830u},
    {0x102e4898u, 1u, 5u, 5u, 0x102e4800u, 0x102e4834u, 0x102e4834u},
    {0x102e48a0u, 2u, 10u, 0u, 0x102e4800u, 0x102e4838u, 0x102e4838u},
    {0x102e4888u, 1u, 10u, 1u, 0x102e4800u, 0x102e4838u, 0x102e4838u},
    {0x102e48a0u, 2u, 11u, 0u, 0x102e4800u, 0x102e4804u, 0x102e4804u},
    {0x102e4888u, 1u, 11u, 1u, 0x102e4800u, 0x102e4804u, 0x102e4804u},
    {0x102e48a0u, 2u, 12u, 1u, 0x102e4800u, 0x102e4804u, 0x102e4804u},
    {0x102e4888u, 1u, 13u, 2u, 0x102e4800u, 0x102e4804u, 0x102e4804u},
    {0x102e48a0u, 2u, 15u, 1u, 0x102e4800u, 0x102e4804u, 0x102e4804u},
    {0x102e4888u, 1u, 16u, 3u, 0x102e4800u, 0x102e4804u, 0x102e4804u},
    {0x102e4884u, 1u, 19u, 0u, 0x102e4818u, 0x102e4800u, 0x102e4830u},
    {0x102e49bcu, 1u, 19u, 0u, 0x102e4818u, 0x102e4800u, 0x102e4830u},
    {0x102e48a0u, 1u, 19u, 0u, 0x102e4818u, 0x102e4800u, 0x102e4830u},
    {0x102e4888u, 1u, 19u, 3u, 0x102e4830u, 0x102e4800u, 0x102e4830u},
    {0x102e4884u, 1u, 22u, 0u, 0x102e4818u, 0x102e4844u, 0x102e4830u},
    {0x102e4b18u, 0u, 22u, 0u, 0x102e4848u, 0x102e4844u, 0x102e484cu},
    {0x102e4880u, 0u, 22u, 1u, 0x102e4848u, 0x102e4844u, 0x102e484cu},
    {0x102e4880u, 3u, 23u, 1u, 0x102e4830u, 0x102e485cu, 0x102e4860u},
    {0x102e4880u, 1u, 24u, 1u, 0x102e4830u, 0x102e4844u, 0x102e4864u},
    {0x102e4b48u, 1u, 25u, 0u, 0x102e4868u, 0x102e4854u, 0x102e4804u},
    {0x102e4b54u, 1u, 25u, 0u, 0x102e486cu, 0x102e4854u, 0x102e486cu},
    {0x102e48b0u, 1u, 25u, 0u, 0x102e486cu, 0x102e4854u, 0x102e486cu},
    {0x102e4878u, 1u, 25u, 0u, 0x102e486cu, 0x102e4854u, 0x102e486cu},
    {0x102e4a54u, 1u, 25u, 1u, 0x102e482cu, 0x102e4854u, 0x102e4804u},
    {0x102e4884u, 1u, 26u, 0u, 0x102e4830u, 0x102e483cu, 0x102e4804u},
    {0x102e4888u, 1u, 26u, 1u, 0x102e4830u, 0x102e483cu, 0x102e4804u},
    {0x102e4884u, 1u, 27u, 0u, 0x102e4818u, 0x102e4800u, 0x102e4804u},
    {0x102e49bcu, 1u, 27u, 0u, 0x102e4818u, 0x102e4800u, 0x102e4804u},
    {0x102e48a0u, 1u, 27u, 0u, 0x102e4818u, 0x102e4800u, 0x102e4804u},
    {0x102e4888u, 1u, 27u, 3u, 0x102e4830u, 0x102e4800u, 0x102e4804u},
    {0x102e4884u, 1u, 30u, 0u, 0x102e4818u, 0x102e4800u, 0x102e4830u},
    {0x102e49bcu, 1u, 30u, 0u, 0x102e4818u, 0x102e4800u, 0x102e4830u},
    {0x102e48a0u, 1u, 30u, 0u, 0x102e4818u, 0x102e4800u, 0x102e4830u},
    {0x102e4888u, 1u, 30u, 3u, 0x102e4830u, 0x102e4800u, 0x102e4830u},
}};

constexpr std::array<DynEntrySpec, 17> kDynEntrySpecs = {{
    {0x102e4a28u, 1u, 0x102e4800u, 0x102e4800u, 0x102e4800u, 0u, 5u, 6u, 0u, 0u, 0u, 0u, 0u, 0u,
     0u},
    {0x102e48c0u, 1u, 0x102e4800u, 0x102e4800u, 0x102e4800u, 5u, 4u, 7u, 0u, 0u, 0u, 0u, 0u, 0u,
     0u},
    {0x102e4a8cu, 1u, 0x102e4800u, 0x102e4800u, 0x102e4800u, 9u, 4u, 8u, 0u, 0u, 0u, 0u, 0u, 0u,
     0u},
    {0x102e48d0u, 1u, 0x102e4800u, 0x102e4800u, 0x102e4800u, 13u, 1u, 13u, 0u, 0u, 0u, 0u, 0u, 0u,
     0u},
    {0x102e4ab4u, 0u, 0x102e4800u, 0x102e4830u, 0x102e4800u, 14u, 3u, 20u, 0u, 0u, 0u, 0u, 0u, 0u,
     0u},
    {0x102e4984u, 1u, 0x102e4800u, 0x102e4800u, 0x102e4800u, 17u, 2u, 26u, 0u, 0u, 0u, 0u, 0u, 0u,
     0u},
    {0x102e4adcu, 1u, 0x102e4800u, 0x102e4800u, 0x102e4800u, 19u, 2u, 27u, 0u, 0u, 0u, 0u, 0u, 0u,
     0u},
    {0x102e48f8u, 1u, 0x102e4800u, 0x102e4800u, 0x102e4800u, 21u, 2u, 28u, 0u, 0u, 0u, 0u, 0u, 0u,
     0u},
    {0x102e499cu, 1u, 0x102e4800u, 0x102e4800u, 0x102e4800u, 23u, 2u, 29u, 0u, 0u, 0u, 0u, 0u, 0u,
     0u},
    {0x102e48a8u, 1u, 0x102e4800u, 0x102e4800u, 0x102e483cu, 25u, 4u, 36u, 0u, 1u, 1u, 1u, 0u,
     0x102e4818u, 0x102e483cu},
    {0x102e493cu, 1u, 0x102e4800u, 0x102e4800u, 0x102e4840u, 29u, 3u, 39u, 0u, 1u, 1u, 1u, 0u,
     0x102e4850u, 0x102e4800u},
    {0x102e49e4u, 1u, 0x102e4800u, 0x102e4854u, 0x102e4858u, 32u, 1u, 40u, 0u, 1u, 1u, 1u, 0u,
     0x102e484cu, 0x102e4800u},
    {0x102e4b28u, 1u, 0x102e4800u, 0x102e4854u, 0x102e4850u, 33u, 1u, 41u, 1u, 2u, 1u, 1u, 0u,
     0x102e484cu, 0x102e4800u},
    {0x102e4910u, 1u, 0x102e4800u, 0x102e4800u, 0x102e4860u, 34u, 5u, 42u, 1u, 1u, 1u, 0u, 0u,
     0x102e4804u, 0x102e4800u},
    {0x102e4b60u, 1u, 0x102e4800u, 0x102e4800u, 0x102e481cu, 39u, 2u, 43u, 0u, 1u, 0u, 0u, 0u,
     0x102e4804u, 0x102e4800u},
    {0x102e4b74u, 1u, 0x102e4800u, 0x102e4800u, 0x102e483cu, 41u, 4u, 44u, 0u, 1u, 1u, 1u, 0u,
     0x102e4848u, 0x102e4854u},
    {0x102e4b88u, 1u, 0x102e4800u, 0x102e4800u, 0x102e483cu, 45u, 4u, 45u, 0u, 1u, 1u, 1u, 0u,
     0x102e4818u, 0x102e483cu},
}};

constexpr std::array<StaticParamEntry, 89> kStaticParamEntries = {{
    {0x10556558u, 0x102e4bd0u, 1u, 1u, 1u, 0x102e4830u, 0x102e483cu, 0x102e4854u},
    {0x10470accu, 0x102e4d8cu, 1u, 0u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x105565b4u, 0x102e4bd4u, 1u, 1u, 1u, 0x102e4830u, 0x102e483cu, 0x102e4854u},
    {0x10556610u, 0x102e4da0u, 1u, 1u, 1u, 0x102e4800u, 0x102e483cu, 0x102e4854u},
    {0x10470b90u, 0x102e4c98u, 1u, 0u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x1055666cu, 0x102e4bd0u, 1u, 1u, 1u, 0x102e486cu, 0x102e4830u, 0x102e4830u},
    {0x105566c8u, 0x102e4bd4u, 1u, 1u, 1u, 0x102e4830u, 0x102e4830u, 0x102e4830u},
    {0x10470c54u, 0x102e4cacu, 1u, 0u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x10556724u, 0x102e4dacu, 1u, 1u, 0u, 0x102e4858u, 0x102e4bb4u, 0x102e4804u},
    {0x10556780u, 0x102e4bc8u, 1u, 1u, 0u, 0x102e4858u, 0x102e4bb4u, 0x102e4804u},
    {0x10470d18u, 0x102e4db8u, 1u, 0u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x105567dcu, 0x102e4bd0u, 1u, 1u, 1u, 0x102e4858u, 0x102e483cu, 0x102e482cu},
    {0x10556838u, 0x102e4bd4u, 1u, 1u, 1u, 0x102e4800u, 0x102e4858u, 0x102e482cu},
    {0x10556894u, 0x102e4dc8u, 1u, 1u, 1u, 0x102e4800u, 0x102e4858u, 0x102e482cu},
    {0x105568f0u, 0x102e4c38u, 1u, 1u, 1u, 0x102e4800u, 0x102e4858u, 0x102e482cu},
    {0x10470ddcu, 0x102e4c44u, 1u, 2u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x1055694cu, 0x102e4bd0u, 0u, 3u, 1u, 0x102e4858u, 0x102e483cu, 0x102e482cu},
    {0x105569a8u, 0x102e4bd4u, 0u, 3u, 1u, 0x102e4800u, 0x102e4858u, 0x102e482cu},
    {0x10470ea0u, 0x102e4ddcu, 0u, 2u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x10556a04u, 0x102e4dfcu, 0u, 3u, 1u, 0x102e4800u, 0x102e4828u, 0x102e4bb8u},
    {0x10470f64u, 0x102e4e0cu, 0u, 2u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x10556a60u, 0x102e4bd0u, 0u, 3u, 0u, 0x102e4818u, 0x102e4830u, 0x102e4850u},
    {0x10556abcu, 0x102e4be0u, 0u, 3u, 0u, 0x102e4850u, 0x102e483cu, 0x102e4858u},
    {0x10471028u, 0x102e4cb8u, 0u, 2u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x10556b18u, 0x102e4bd0u, 0u, 3u, 0u, 0x102e4818u, 0x102e4830u, 0x102e4850u},
    {0x10556b74u, 0x102e4be0u, 0u, 3u, 0u, 0x102e482cu, 0x102e483cu, 0x102e4858u},
    {0x104710ecu, 0x102e4e2cu, 0u, 2u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x10556bd0u, 0x102e4e54u, 0u, 3u, 1u, 0x102e482cu, 0x102e4838u, 0x102e4838u},
    {0x104711b0u, 0x102e4e64u, 0u, 2u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x10556c2cu, 0x102e4bd8u, 0u, 3u, 1u, 0x102e4800u, 0x102e4854u, 0x102e4830u},
    {0x10556c88u, 0x102e4e78u, 0u, 3u, 1u, 0x102e4800u, 0x102e4854u, 0x102e4830u},
    {0x10471274u, 0x102e4cdcu, 0u, 2u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x10556ce4u, 0x102e4bd0u, 0u, 3u, 1u, 0x102e482cu, 0x102e4bbcu, 0x102e484cu},
    {0x10556d40u, 0x102e4be0u, 0u, 3u, 1u, 0x102e4830u, 0x102e4bbcu, 0x102e484cu},
    {0x10471338u, 0x102e4cf4u, 0u, 2u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x10556d9cu, 0x102e4bd0u, 0u, 3u, 1u, 0x102e482cu, 0x102e4bbcu, 0x102e484cu},
    {0x10556df8u, 0x102e4be0u, 0u, 3u, 1u, 0x102e4830u, 0x102e4bbcu, 0x102e484cu},
    {0x104713fcu, 0x102e4bf8u, 0u, 2u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x10556e54u, 0x102e4be0u, 0u, 3u, 1u, 0x102e4800u, 0x102e4830u, 0x102e4804u},
    {0x104714c0u, 0x102e4c08u, 0u, 2u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x10556eb0u, 0x102e4be0u, 0u, 1u, 1u, 0x102e4800u, 0x102e4804u, 0x102e4834u},
    {0x10471584u, 0x102e4c18u, 0u, 0u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x10556f0cu, 0x102e4be0u, 0u, 1u, 1u, 0x102e4800u, 0x102e4838u, 0x102e4838u},
    {0x10471648u, 0x102e4c28u, 0u, 0u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x10556f68u, 0x102e4be0u, 0u, 1u, 1u, 0x102e4800u, 0x102e4800u, 0x102e4838u},
    {0x1047170cu, 0x102e4e84u, 1u, 0u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x10556fc4u, 0x102e4be8u, 0u, 1u, 1u, 0x102e4800u, 0x102e4800u, 0x102e4830u},
    {0x104717d0u, 0x102e4ea4u, 0u, 0u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x10557020u, 0x102e4bd0u, 0u, 1u, 1u, 0x102e482cu, 0x102e4804u, 0x102e4834u},
    {0x10471894u, 0x102e4d00u, 0u, 0u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x1055707cu, 0x102e4bd0u, 1u, 1u, 1u, 0x102e4800u, 0x102e4834u, 0x102e4838u},
    {0x10471958u, 0x102e4c60u, 0u, 0u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x105570d8u, 0x102e4bd4u, 0u, 1u, 1u, 0x102e4830u, 0x102e4804u, 0x102e4834u},
    {0x10557134u, 0x102e4eb8u, 0u, 1u, 1u, 0x102e4830u, 0x102e4804u, 0x102e4834u},
    {0x10471a1cu, 0x102e4d10u, 0u, 0u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x10557190u, 0x102e4be0u, 1u, 1u, 1u, 0x102e4800u, 0x102e483cu, 0x102e4804u},
    {0x10471ae0u, 0x102e4d20u, 0u, 0u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x105571ecu, 0x102e4be0u, 0u, 1u, 1u, 0x102e4800u, 0x102e4800u, 0x102e4804u},
    {0x10471ba4u, 0x102e4d34u, 0u, 0u, 0u, 0x102e4800u, 0x102e4838u, 0x102e4800u},
    {0x10557248u, 0x102e4be0u, 1u, 1u, 1u, 0x102e4800u, 0x102e4bb4u, 0x102e4838u},
    {0x10471c68u, 0x102e4d48u, 0u, 0u, 0u, 0x102e4834u, 0x102e4800u, 0x102e4800u},
    {0x105572a4u, 0x102e4be8u, 0u, 1u, 1u, 0x102e4800u, 0x102e4804u, 0x102e4804u},
    {0x10471d2cu, 0x102e4ec4u, 0u, 0u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x10557300u, 0x102e4ee0u, 0u, 1u, 1u, 0x102e4800u, 0x102e4804u, 0x102e4800u},
    {0x1055735cu, 0x102e4d6cu, 1u, 1u, 1u, 0x102e4800u, 0x102e4804u, 0x102e4800u},
    {0x10471df0u, 0x102e4c74u, 0u, 0u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x105573b8u, 0x102e4be8u, 0u, 1u, 1u, 0x102e4800u, 0x102e4838u, 0x102e4804u},
    {0x10471eb4u, 0x102e4eecu, 0u, 0u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x10557414u, 0x102e4bdcu, 0u, 1u, 1u, 0x102e4800u, 0x102e4854u, 0x102e4804u},
    {0x10557470u, 0x102e4bd4u, 1u, 1u, 1u, 0x102e4800u, 0x102e4854u, 0x102e4804u},
    {0x10471f78u, 0x102e4f00u, 0u, 0u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x105574d8u, 0x102e4d78u, 0u, 1u, 1u, 0x102e4804u, 0x102e483cu, 0x102e4804u},
    {0x1047203cu, 0x102e4f10u, 0u, 0u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x10557540u, 0x102e4bd0u, 0u, 1u, 1u, 0x102e4bc0u, 0x102e4800u, 0x102e483cu},
    {0x1055759cu, 0x102e4bd8u, 0u, 1u, 1u, 0x102e4bc4u, 0x102e4800u, 0x102e483cu},
    {0x105575f8u, 0x102e4bdcu, 1u, 1u, 1u, 0x102e4bc4u, 0x102e4800u, 0x102e483cu},
    {0x10557654u, 0x102e4eb8u, 0u, 1u, 1u, 0x102e4bc4u, 0x102e4800u, 0x102e483cu},
    {0x105576b0u, 0x102e4bf0u, 0u, 1u, 1u, 0x102e4bc4u, 0x102e4800u, 0x102e483cu},
    {0x1055770cu, 0x102e4bd4u, 0u, 1u, 1u, 0x102e4bc4u, 0x102e4800u, 0x102e483cu},
    {0x10557768u, 0x102e4e78u, 0u, 1u, 1u, 0x102e4bc4u, 0x102e4800u, 0x102e483cu},
    {0x10472100u, 0x102e4f28u, 1u, 0u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
    {0x105577d0u, 0x102e4bd0u, 0u, 1u, 1u, 0x102e4bc0u, 0x102e4800u, 0x102e483cu},
    {0x1055782cu, 0x102e4bd8u, 0u, 1u, 1u, 0x102e4bc4u, 0x102e4800u, 0x102e483cu},
    {0x10557888u, 0x102e4bdcu, 0u, 1u, 1u, 0x102e4bc4u, 0x102e4800u, 0x102e483cu},
    {0x105578e4u, 0x102e4eb8u, 0u, 1u, 1u, 0x102e4bc4u, 0x102e4800u, 0x102e483cu},
    {0x10557940u, 0x102e4bf0u, 1u, 1u, 1u, 0x102e4bc4u, 0x102e4800u, 0x102e483cu},
    {0x1055799cu, 0x102e4bd4u, 0u, 1u, 1u, 0x102e4bc4u, 0x102e4800u, 0x102e483cu},
    {0x105579f8u, 0x102e4e78u, 0u, 1u, 1u, 0x102e4bc4u, 0x102e4800u, 0x102e483cu},
    {0x104721c4u, 0x102e4f3cu, 0u, 0u, 0u, 0x102e4800u, 0x102e4800u, 0x102e4800u},
}};

} // namespace detail_ksysUnit0357ada4
#endif

void initReactionTable(u8* self, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit0357ada4;

    u8* allocHeap = heap;
    if (allocHeap == nullptr)
        allocHeap = botw::abi::call<u8*>(kFnGetCurrentHeap, readGlobalPtr(kHeapMgrInstanceAddr));
    u8* heapVtbl = readGuestPtr(offsetPtr(allocHeap, 0xc));
    u8* buf = botw::abi::call<u8*>(readU32(offsetPtr(heapVtbl, 0x34)), allocHeap, 8000u, 4u);
    if (buf != nullptr) {
        for (u32 i = 0u; i < 50u; ++i) {
            u8* elem = offsetPtr(buf, static_cast<s32>(i * static_cast<u32>(kReactionSlotStride)));
            if (elem != nullptr)
                botw::abi::call<void>(kFnCtorReactionSlot, elem);
        }
        writeGuestPtr(offsetPtr(self, 8), buf);
        writeU32(offsetPtr(self, 4), 50u);
    }

    for (const StaticSlotEntry& item : kStaticSimpleEntries) {
        u8* slot = getReactionSlot(self, static_cast<u32>(item.slot));
        botw::abi::call<void>(kFnInitSlotSimple, slot, heap,
                              botw::guest_to_host<u8>(item.dataAddr));
    }

    for (const StaticExtraSlotEntry& item : kStaticExtraEntries) {
        u8* slot = getReactionSlot(self, static_cast<u32>(item.slot));
        botw::abi::call<void>(kFnInitSlotExtra, slot, heap, botw::guest_to_host<u8>(item.dataAddr),
                              botw::guest_to_host<u8>(item.extraAddr));
    }

    botw::GuestLocal<std::array<botw::be<u32>, 2>> nameStr;
    botw::GuestLocal<botw::be<u32>> subCountLocal;
    botw::GuestLocal<std::array<botw::be<u32>, 5>> depPtrs;

    for (const DynEntrySpec& spec : kDynEntrySpecs) {
        (*nameStr)[0] = spec.nameAddr;
        (*nameStr)[1] = kVtableSafeString;
        u8* entry = botw::abi::call<u8*>(kFnCreateReactionEntry, self, heap, nameStr.ptr(),
                                         static_cast<u32>(spec.flag), readGlobalF32(spec.f1Addr),
                                         readGlobalF32(spec.f2Addr), readGlobalF32(spec.f3Addr));

        for (u32 s = 0u; s < static_cast<u32>(spec.subCount); ++s) {
            const DynSubSpec& sub = kDynSubSpecs[static_cast<u32>(spec.subOffset) + s];
            (*nameStr)[0] = sub.nameAddr;
            (*nameStr)[1] = kVtableSafeString;
            *subCountLocal = static_cast<u32>(sub.countVal);
            botw::be<u32>* depArg = nullptr;
            if (sub.depCount != 0u) {
                for (u32 d = 0u; d < static_cast<u32>(sub.depCount); ++d)
                    (*depPtrs)[d] = kDynDepNameAddrs[static_cast<u32>(sub.depOffset) + d];
                depArg = depPtrs.ptr()->data();
            }
            botw::abi::call<void>(kFnAddReactionSubEntry, self, heap, entry, nameStr.ptr(),
                                  subCountLocal.ptr(), static_cast<u32>(sub.depCount), depArg,
                                  readGlobalF32(sub.f1Addr), readGlobalF32(sub.f2Addr),
                                  readGlobalF32(sub.f3Addr));
        }

        if (spec.extraMode == 0u) {
            u8* slot = getReactionSlot(self, static_cast<u32>(spec.slot));
            botw::abi::call<void>(kFnInitSlotSimple, slot, heap, entry);
        } else {
            u8* extra = botw::abi::call<u8*>(kFnHeapAlloc, 12u, heap, 4u);
            if (extra != nullptr) {
                if (spec.extraMode == 2u) {
                    extra = botw::abi::call<u8*>(
                        kFnCtorExtraParam, extra, static_cast<u32>(spec.extraB0),
                        static_cast<u32>(spec.extraB1), static_cast<u32>(spec.extraB2),
                        readGlobalF32(spec.extraF4Addr), readGlobalF32(spec.extraF8Addr));
                } else {
                    writeU8(extra, spec.extraB0);
                    writeU8(offsetPtr(extra, 1), spec.extraB1);
                    writeU8(offsetPtr(extra, 2), spec.extraB2);
                    writeU32(offsetPtr(extra, 4), readGlobalU32(spec.extraF4Addr));
                    writeU32(offsetPtr(extra, 8), readGlobalU32(spec.extraF8Addr));
                }
            }
            u8* slot = (spec.useSlotFn != 0u)
                           ? botw::abi::call<u8*>(kFnGetSlotByIndex, offsetPtr(self, 4),
                                                  static_cast<u32>(spec.slot))
                           : getReactionSlot(self, static_cast<u32>(spec.slot));
            botw::abi::call<void>(kFnInitSlotExtra, slot, heap, entry, extra);
        }
    }

    (*nameStr)[0] = kPoolNameAddr;
    (*nameStr)[1] = kVtableSafeString;
    u8* pool = botw::abi::call<u8*>(kFnCreateExpHeap, 0x1000u, nameStr.ptr(), heap, 4u, 1u, 0u);
    writeGuestPtr(offsetPtr(self, 0xc), pool);
#else
    (void)self;
    (void)heap;
#endif
}

void initReactionParamStatics() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit0357ada4;

    writeU32(botw::guest_to_host<u8>(0x10556548u), 0u);
    writeU32(botw::guest_to_host<u8>(0x1055654cu), readGlobalU32(0x102e4bacu));
    writeU32(botw::guest_to_host<u8>(0x10556550u), readGlobalU32(0x102e4bb0u));
    writeU32(botw::guest_to_host<u8>(0x10556554u), 0x008004efu);

    botw::GuestLocal<std::array<botw::be<u32>, 2>> srcStr;
    botw::GuestLocal<botw::be<u32>> flagLocal;

    for (u32 i = 0u; i < kStaticParamEntries.size(); ++i) {
        if (i == 71u)
            initExtraParamRecord(0x105574ccu, 1u, 1u, 1u, 0x102e4804u, 0x102e4830u);
        else if (i == 73u)
            initExtraParamRecord(0x10557534u, 0u, 0u, 0u, 0x102e4800u, 0x102e4800u);
        else if (i == 81u)
            initExtraParamRecord(0x105577c4u, 1u, 1u, 0u, 0x102e4858u, 0x102e483cu);

        const StaticParamEntry& entry = kStaticParamEntries[i];
        u8* dst = botw::guest_to_host<u8>(entry.dstAddr);

        if (entry.inlineStr != 0u) {
            writeU32(dst, entry.dstAddr + 12u);
            writeU32(offsetPtr(dst, 4), kVtableBufferedSafeString);
            writeU32(offsetPtr(dst, 8), 64u);
            botw::abi::call<void>(kFnBufferedAssureTerm, dst);
            writeU32(offsetPtr(dst, 4), kVtableFixedSafeString64Init);

            (*srcStr)[0] = entry.srcStrAddr;
            (*srcStr)[1] = kVtableSafeString;
            u8* dstBuf = readGuestPtr(dst);
            botw::abi::call<void>(readGlobalU32(static_cast<u32>((*srcStr)[1]) + 0x1cu),
                                  srcStr.ptr());

            u8* srcBuf = botw::guest_to_host<u8>(static_cast<u32>((*srcStr)[0]));
            if (dstBuf != srcBuf) {
                botw::abi::call<void>(readGlobalU32(static_cast<u32>((*srcStr)[1]) + 0x1cu),
                                      srcStr.ptr());
                const u8 nul = readGlobalU8(kNullCharAddr);
                const u8* cur = botw::guest_to_host<const u8>(static_cast<u32>((*srcStr)[0]));
                s32 len = 0;
                while (*cur != nul) {
                    ++len;
                    ++cur;
                    if (len > 0x80000) {
                        len = 0;
                        break;
                    }
                }
                const s32 cap = static_cast<s32>(readU32(offsetPtr(dst, 8)));
                if (len >= cap)
                    len = cap - 1;
                botw::abi::call<void>(kFnOSBlockMove, dstBuf, srcBuf, static_cast<u32>(len), 0u);
                dstBuf[len] = nul;
            }
        } else {
            (*srcStr)[0] = entry.srcStrAddr;
            (*srcStr)[1] = kVtableSafeString;
            botw::abi::call<void>(kFnInitFixedString64, dst, srcStr.ptr());
        }

        writeU32(offsetPtr(dst, 4), kVtableFixedSafeString64Final);

        if (entry.initMode == 2u) {
            botw::abi::call<void>(kFnInitFloatTriple, offsetPtr(dst, 0x4c),
                                  readGlobalF32(entry.f1Addr), readGlobalF32(entry.f2Addr),
                                  readGlobalF32(entry.f3Addr));
        } else if (entry.initMode == 3u) {
            *flagLocal = static_cast<u32>(entry.flagVal);
            botw::abi::call<void>(kFnInitFloatTripleFlag, offsetPtr(dst, 0x4c), flagLocal.ptr(),
                                  readGlobalF32(entry.f1Addr), readGlobalF32(entry.f2Addr),
                                  readGlobalF32(entry.f3Addr));
        } else {
            writeU32(offsetPtr(dst, 0x4c), readGlobalU32(entry.f1Addr));
            writeU32(offsetPtr(dst, 0x50), readGlobalU32(entry.f2Addr));
            writeU32(offsetPtr(dst, 0x54), readGlobalU32(entry.f3Addr));
            if (entry.initMode == 1u)
                writeU32(offsetPtr(dst, 0x58), static_cast<u32>(entry.flagVal));
        }

        botw::abi::call<void>(kFnRegisterAtexit,
                              botw::guest_to_host<u8>(kAtexitBaseAddr + i * 12u));
    }

    initExtraParamRecord(0x10557a54u, 1u, 1u, 0u, 0x102e4858u, 0x102e483cu);
#endif
}

BOTW_EXPORT(0x03578180, &initReactionTable);
BOTW_EXPORT(0x0357ada4, &initReactionParamStatics);

} // namespace ksys
