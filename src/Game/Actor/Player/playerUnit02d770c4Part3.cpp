#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cstdint>

namespace uking {

namespace detail_02d770c4_part3 {

#if BOTW_GUEST_LAYOUT

constexpr u32 kPlayerSize = 0x2528u;

constexpr u32 kVtblPlayer = 0x101e5facu;
constexpr u32 kVtblPlayerActor = 0x101e5ffcu;
constexpr u32 kVtblPlayerIface236 = 0x101e5fd4u;
constexpr u32 kVtblPlayerIface240 = 0x101e5fbcu;
constexpr u32 kVtblPlayerIface2104 = 0x101e6c1cu;
constexpr u32 kVtblActionSlot = 0x101e4f48u;
constexpr u32 kVtblActionSlotInner = 0x101e5210u;
constexpr u32 kVtblNameString = 0x101e4d90u;
constexpr u32 kVtblNameStringDerived = 0x101e4dc0u;
constexpr u32 kVtbl9020 = 0x101b2368u;
constexpr u32 kVtblSafeString = 0x10263910u;
constexpr u32 kVtblBufferedSafeString = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kEmptyLiteralAddr = 0x101e5380u;
constexpr u32 kZeroVec3Addr = 0x10549dd0u;

constexpr u32 kZeroF32Addr = 0x101e5360u;
constexpr u32 kOneF32Addr = 0x101e5364u;
constexpr u32 kCtorF32AAddr = 0x101e5368u;
constexpr u32 kCtorF32BAddr = 0x101e536cu;
constexpr u32 kCtorF32CAddr = 0x101e5370u;
constexpr u32 kCtorF32DAddr = 0x101e5374u;
constexpr u32 kNegOneF32Addr = 0x101e5378u;
constexpr u32 kCtorF32EAddr = 0x101e537cu;

constexpr u32 kFnReset5480 = 0x0205497cu;
constexpr u32 kFnReset5528 = 0x02650b90u;
constexpr u32 kFnInit9172 = 0x02b33fc4u;
constexpr u32 kFnPlayerBaseCtor = 0x02d31920u;
constexpr u32 kFnInit7804 = 0x02d436f8u;
constexpr u32 kFnInit8052 = 0x02d46cb8u;
constexpr u32 kFnArrayElemCtorA = 0x02d77f6cu;
constexpr u32 kFnVec3Set = 0x02d7803cu;
constexpr u32 kFnMakeHandle = 0x02d780ecu;
constexpr u32 kFnInitBlockA = 0x02d780fcu;
constexpr u32 kFnInitBlockB = 0x02d78144u;
constexpr u32 kFnInit8948 = 0x02d7818cu;
constexpr u32 kFnInit8984 = 0x02d78288u;
constexpr u32 kFnInit9004 = 0x02d78300u;
constexpr u32 kFnInit9132 = 0x02d78354u;
constexpr u32 kFnInit9224 = 0x02d7842cu;
constexpr u32 kFnSetBlockValue = 0x02d784a8u;
constexpr u32 kFnRangeSetA = 0x02d784bcu;
constexpr u32 kFnRangeSetB = 0x02d784c8u;
constexpr u32 kFnInit8576 = 0x02db05d0u;
constexpr u32 kFnInit8568 = 0x02db07c8u;
constexpr u32 kFnOperatorNew = 0x0308e578u;
constexpr u32 kFnBufferedStrInit = 0x030b0fbcu;
constexpr u32 kFnInitTimer = 0x0312496cu;
constexpr u32 kFnActionSlotInit = 0x031764d8u;
constexpr u32 kFnInit8584 = 0x031e004cu;
constexpr u32 kFnInit7572 = 0x0328d9ecu;
constexpr u32 kFnInitBlock6884 = 0x03793f2cu;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;
constexpr u32 kFnConstructArray = 0x0420cbd8u;
constexpr u32 kFnClearBlock = 0x04211384u;

inline u32 ld32(u32 addr) { return *botw::guest_to_host<botw::be<u32>>(addr); }
inline void st32(u32 addr, u32 value) { *botw::guest_to_host<botw::be<u32>>(addr) = value; }
inline u8 ld8(u32 addr) { return *botw::guest_to_host<u8>(addr); }
inline void st8(u32 addr, u8 value) { *botw::guest_to_host<u8>(addr) = value; }
inline f32 ldf(u32 addr) { return std::bit_cast<f32>(ld32(addr)); }

inline u32 ensureObject(u32 addr, u32 size) {
    if (addr == 0u)
        return botw::abi::call<u32>(kFnOperatorNew, size);
    return addr;
}

inline void initVec3Bits(u32 addr, u32 bits) {
    const u32 vec = ensureObject(addr, 12u);
    if (vec != 0u) {
        st32(vec + 4u, bits);
        st32(vec + 0u, bits);
        st32(vec + 8u, bits);
    }
}

inline void initNestedVec3Bits(u32 addr, u32 bits) {
    const u32 outer = ensureObject(addr, 12u);
    if (outer != 0u)
        initVec3Bits(outer, bits);
}

inline void copyZeroVec3(u32 dst) {
    st32(dst + 0u, ld32(kZeroVec3Addr + 0u));
    st32(dst + 4u, ld32(kZeroVec3Addr + 4u));
    st32(dst + 8u, ld32(kZeroVec3Addr + 8u));
}

inline void callTermination(u32 str) { botw::abi::call<void>(ld32(ld32(str + 4u) + 28u), str); }

inline void copySafeString(u32 dstStr, u32 srcStr) {
    const u32 dstBuf = ld32(dstStr);
    callTermination(srcStr);
    const u32 srcBuf = ld32(srcStr);
    if (dstBuf == srcBuf)
        return;
    callTermination(srcStr);
    u32 cursor = ld32(srcStr);
    const u8 nul = ld8(kNullCharAddr);
    s32 length = 0;
    if (ld8(cursor) != nul) {
        do {
            ++length;
            if (length > 0x80000) {
                length = 0;
                break;
            }
            ++cursor;
        } while (ld8(cursor) != nul);
    }
    const s32 capacity = static_cast<s32>(ld32(dstStr + 8u));
    if (length >= capacity)
        length = capacity - 1;
    botw::abi::call<void>(kFnOSBlockMove, dstBuf, srcBuf, static_cast<u32>(length), 0u);
    st8(dstBuf + static_cast<u32>(length), nul);
}

void constructActionSlot(u32 slot, u32 player) {
    st32(slot + 0u, 0u);
    st32(slot + 132u, kVtblActionSlot);
    const u32 inner = ensureObject(slot + 4u, 88u);
    if (inner != 0u) {
        st32(inner + 4u, player);
        st32(inner + 0u, kVtblActionSlotInner);
        const u32 flag = ensureObject(inner + 8u, 1u);
        if (flag != 0u)
            st8(flag, 0u);
        botw::abi::call<void>(kFnActionSlotInit, inner + 12u, player);
    }
    st32(slot + 92u, 0u);
    copyZeroVec3(slot + 96u);
    copyZeroVec3(slot + 108u);
    st32(slot + 124u, 0u);
    st32(slot + 120u, 0u);
    const u32 flag = ensureObject(slot + 128u, 1u);
    if (flag != 0u)
        st8(flag, 0u);
}

void constructNameString(u32 addr) {
    botw::GuestLocal<std::array<botw::be<u32>, 2>> literal;
    (*literal)[0] = kEmptyLiteralAddr;
    (*literal)[1] = kVtblSafeString;
    const u32 literalAddr = botw::host_to_guest(literal.ptr());

    const u32 obj = ensureObject(addr, 76u);
    if (obj == 0u)
        return;
    const u32 str = ensureObject(obj, 76u);
    if (str != 0u) {
        const u32 buffered = ensureObject(str, 12u);
        if (buffered != 0u) {
            const u32 safe = ensureObject(buffered, 8u);
            if (safe != 0u) {
                st32(safe + 4u, kVtblSafeString);
                st32(safe + 0u, str + 12u);
            }
            st32(buffered + 4u, kVtblBufferedSafeString);
            st32(buffered + 8u, 64u);
            botw::abi::call<void>(kFnBufferedStrInit, buffered, 64u);
        }
        st32(str + 4u, kVtblNameString);
        copySafeString(str, literalAddr);
    }
    st32(obj + 4u, kVtblNameStringDerived);
}

constexpr std::array<u32, 17> kStateZeroWords = {5788, 5792, 5796, 5800, 5804, 5808,
                                                 5812, 5816, 5820, 5824, 5828, 5832,
                                                 5840, 5844, 5848, 5888, 5892};
constexpr std::array<u32, 3> kStateThreeWords = {5876, 5880, 5884};
constexpr std::array<u32, 4> kStateInvalidWords = {5852, 5856, 5872, 5896};
constexpr std::array<u32, 7> kStateZeroBytes = {5836, 5864, 5865, 5866, 5867, 5868, 5869};

constexpr std::array<u32, 39> kParamZeroWords = {
    6576, 6580, 6584, 6588, 6592, 6596, 6680, 6684, 6688, 6692, 6700, 6704, 6708,
    6712, 6716, 6720, 6724, 6728, 6732, 6736, 6740, 6744, 6748, 6752, 6756, 6760,
    6764, 6768, 6772, 6776, 6780, 6784, 6788, 6792, 6796, 6800, 6804, 6808, 6816};
constexpr std::array<u32, 7> kParamOneFloats = {6608, 6656, 6812, 6836, 6840, 6844, 6848};
constexpr std::array<u32, 29> kParamZeroFloats = {
    6600, 6604, 6612, 6616, 6620, 6624, 6628, 6632, 6636, 6640, 6644, 6648, 6652, 6660, 6664,
    6668, 6672, 6676, 6696, 6828, 6832, 6852, 6856, 6860, 6864, 6868, 6872, 6876, 6880};
constexpr std::array<u32, 5> kParamZeroBytes = {6820, 6821, 6822, 6823, 6825};

constexpr std::array<u32, 21> kHandleZeroWords = {7488, 7492, 7496, 7500, 7504, 7508, 7512,
                                                  7516, 7520, 7524, 7528, 7532, 7536, 7540,
                                                  7544, 7548, 7552, 7556, 7560, 7564, 7568};

constexpr std::array<u32, 10> kLimitZeroFloats = {6512, 6516, 6524, 6528, 6536,
                                                  6540, 6548, 6552, 6560, 6564};
constexpr std::array<u32, 6> kLimitNegOneFloats = {6508, 6520, 6532, 6544, 6556, 6568};

constexpr std::array<u32, 5> kRangeOneMaxOffsets = {6104, 6176, 6188, 6200, 6212};

#endif

} // namespace detail_02d770c4_part3

using namespace detail_02d770c4_part3;

u8* constructPlayer_02d56290(u8* self, u32 params) {
#if BOTW_GUEST_LAYOUT
    u32 player = botw::host_to_guest(self);
    if (player == 0u) {
        player = botw::abi::call<u32>(kFnOperatorNew, kPlayerSize);
        if (player == 0u)
            return nullptr;
    }

    botw::abi::call<void>(kFnPlayerBaseCtor, player, params);
    st32(player + 232u, kVtblPlayerActor);
    st32(player + 0u, kVtblPlayer);
    st32(player + 2104u, kVtblPlayerIface2104);
    st32(player + 240u, kVtblPlayerIface240);
    st32(player + 236u, kVtblPlayerIface236);

    const u32 moveBlock = player + 4776u;
    botw::abi::call<void>(kFnClearBlock, moveBlock, 120u);
    const u32 zeroBits = ld32(kZeroF32Addr);
    const f32 zero = std::bit_cast<f32>(zeroBits);

    const u32 move = ensureObject(moveBlock, 120u);
    if (move != 0u) {
        ensureObject(move + 32u, 12u);
        ensureObject(move + 44u, 12u);
        ensureObject(move + 56u, 12u);
        st32(move + 80u, 0u);
        st32(move + 72u, 0u);
        st32(move + 76u, 0u);
        st32(move + 68u, 0u);
        initVec3Bits(move + 84u, zeroBits);
        initVec3Bits(move + 96u, zeroBits);
        initVec3Bits(move + 108u, zeroBits);
    }

    st32(player + 4900u, zeroBits);
    st32(player + 4904u, 0u);
    st32(player + 4896u, 0u);

    const u32 slotA = ensureObject(player + 4908u, 136u);
    if (slotA != 0u)
        constructActionSlot(slotA, player);
    const u32 slotB = ensureObject(player + 5044u, 136u);
    if (slotB != 0u)
        constructActionSlot(slotB, player);

    st32(player + 5180u, 0u);
    botw::abi::call<void>(kFnConstructArray, player + 5184u, 74u, 4u, kFnArrayElemCtorA);
    ensureObject(player + 5480u, 48u);
    ensureObject(player + 5528u, 36u);
    ensureObject(player + 5564u, 36u);
    st32(player + 5608u, 0u);
    st32(player + 5604u, 0u);
    st32(player + 5600u, 0u);

    constructNameString(player + 5612u);
    constructNameString(player + 5688u);

    initNestedVec3Bits(player + 5764u, zeroBits);
    const u32 counters = ensureObject(player + 5776u, 12u);
    if (counters != 0u) {
        st32(counters + 4u, 0u);
        st32(counters + 0u, 0u);
        st32(counters + 8u, 0u);
    }

    for (const u32 off : kStateZeroWords)
        st32(player + off, 0u);
    for (const u32 off : kStateThreeWords)
        st32(player + off, 3u);
    for (const u32 off : kStateInvalidWords)
        st32(player + off, 0xffffffffu);
    for (const u32 off : kStateZeroBytes)
        st8(player + off, 0u);

    for (u32 off = 5900u; off <= 6560u; off += 12u)
        initVec3Bits(player + off, zeroBits);

    const u32 oneBits = ld32(kOneF32Addr);
    const f32 one = std::bit_cast<f32>(oneBits);
    for (const u32 off : kParamZeroWords)
        st32(player + off, 0u);
    st32(player + 6572u, 0xffffffffu);
    for (const u32 off : kParamOneFloats)
        st32(player + off, oneBits);
    for (const u32 off : kParamZeroFloats)
        st32(player + off, zeroBits);
    for (const u32 off : kParamZeroBytes)
        st8(player + off, 0u);
    botw::abi::call<void>(kFnInitBlock6884, player + 6884u);

    const u32 negOneBits = ld32(kNegOneF32Addr);
    const f32 negOne = std::bit_cast<f32>(negOneBits);
    st32(player + 6944u, zeroBits);
    st32(player + 6948u, zeroBits);
    st32(player + 6952u, zeroBits);
    st32(player + 6900u, zeroBits);
    st32(player + 6912u, zeroBits);
    st32(player + 6916u, zeroBits);
    st32(player + 6920u, zeroBits);
    st32(player + 6924u, zeroBits);
    st32(player + 6956u, negOneBits);
    st32(player + 6960u, negOneBits);
    st32(player + 6896u, ld32(kCtorF32AAddr));
    st32(player + 6904u, ld32(kCtorF32BAddr));
    st32(player + 6908u, ld32(kCtorF32CAddr));
    st32(player + 6940u, ld32(kCtorF32DAddr));
    st32(player + 6928u, oneBits);
    st32(player + 6932u, oneBits);
    st32(player + 6936u, oneBits);

    for (u32 off = 6964u; off <= 7120u; off += 12u)
        initNestedVec3Bits(player + off, zeroBits);

    botw::abi::call<void>(kFnInitBlockA, player + 7132u);
    botw::abi::call<void>(kFnInitBlockA, player + 7204u);
    botw::abi::call<void>(kFnInitBlockA, player + 7276u);
    botw::abi::call<void>(kFnVec3Set, player + 7348u, zero, zero, zero);
    botw::abi::call<void>(kFnVec3Set, player + 7360u, zero, zero, zero);
    botw::abi::call<void>(kFnVec3Set, player + 7372u, zero, zero, zero);
    botw::abi::call<void>(kFnVec3Set, player + 7384u, zero, zero, zero);
    botw::abi::call<void>(kFnInitBlockB, player + 7396u);
    botw::abi::call<void>(kFnVec3Set, player + 7408u, zero, zero, zero);
    botw::abi::call<void>(kFnVec3Set, player + 7420u, zero, zero, zero);
    botw::abi::call<void>(kFnVec3Set, player + 7432u, zero, zero, zero);
    botw::abi::call<void>(kFnVec3Set, player + 7444u, zero, zero, zero);
    botw::abi::call<void>(kFnVec3Set, player + 7456u, zero, zero, zero);
    const u32 handle = botw::abi::call<u32>(kFnMakeHandle, 0u);
    st32(player + 7468u, handle);
    st32(player + 7472u, handle);
    botw::abi::call<void>(kFnVec3Set, player + 7476u, zero, zero, zero);
    for (const u32 off : kHandleZeroWords)
        st32(player + off, 0u);

    botw::abi::call<void>(kFnInit7572, player + 7572u, 0u);
    botw::abi::call<void>(kFnInit7804, player + 7804u, player);
    botw::abi::call<void>(kFnInitBlockB, player + 8040u);
    botw::abi::call<void>(kFnInit8052, player + 8052u, player);
    st32(player + 8560u, 0u);
    st8(player + 8564u, 0u);
    botw::abi::call<void>(kFnInit8568, player + 8568u);
    botw::abi::call<void>(kFnInit8576, player + 8576u);
    botw::abi::call<void>(kFnInit8584, player + 8584u);
    botw::abi::call<void>(kFnInit8948, player + 8948u, player);
    botw::abi::call<void>(kFnInit8984, player + 8984u);
    botw::abi::call<void>(kFnInit9004, player + 9004u);
    st32(player + 9020u, kVtbl9020);
    botw::abi::call<void>(kFnInitBlockB, player + 9024u);
    botw::abi::call<void>(kFnConstructArray, player + 9036u, 7u, 12u, kFnInitBlockB);
    botw::abi::call<void>(kFnInitBlockB, player + 9120u);
    botw::abi::call<void>(kFnInit9132, player + 9132u);
    botw::abi::call<void>(kFnInit9172, player + 9172u);
    botw::abi::call<void>(kFnClearBlock, player + 9224u, 48u);
    botw::abi::call<void>(kFnInit9224, player + 9224u);
    botw::abi::call<void>(kFnInitTimer, player + 9272u);
    botw::abi::call<void>(kFnInitTimer, player + 9388u);
    st32(player + 9508u, zeroBits);
    st32(player + 9504u, 0u);

    {
        botw::GuestLocal<botw::be<u32>> initial(zeroBits);
        botw::abi::call<void>(kFnSetBlockValue, player + 6884u, initial.ptr());
    }

    const f32 rangeAltMin = ldf(kCtorF32EAddr);
    for (u32 off = 5900u; off <= 6488u; off += 12u) {
        botw::abi::call<void>(kFnRangeSetA, player + off, off == 6392u ? rangeAltMin : zero);
        bool useOne = false;
        for (const u32 oneOff : kRangeOneMaxOffsets)
            useOne = useOne || oneOff == off;
        botw::abi::call<void>(kFnRangeSetB, player + off, useOne ? one : negOne);
    }
    botw::abi::call<void>(kFnRangeSetA, player + 6500u, zero);

    for (const u32 off : kLimitZeroFloats)
        st32(player + off, zeroBits);
    for (const u32 off : kLimitNegOneFloats)
        st32(player + off, negOneBits);
    for (u32 i = 0u; i < 3u; ++i) {
        st32(moveBlock + 84u + i * 12u, zeroBits);
        st32(moveBlock + 88u + i * 12u, zeroBits);
        st32(moveBlock + 92u + i * 12u, negOneBits);
    }

    st8(player + 9224u, 0u);
    st32(player + 9228u, 0u);
    copyZeroVec3(player + 9232u);
    copyZeroVec3(player + 9256u);
    st8(player + 9268u, 0u);
    botw::abi::call<void>(kFnReset5480, player + 5480u, 0u, 0u, 0u);
    botw::abi::call<void>(kFnReset5528, player + 5528u, 0u, 0u, 0u);
    botw::abi::call<void>(kFnReset5528, player + 5564u, 0u, 0u, 0u);
    st8(player + 3776u, 0u);
    st8(player + 6824u, 0u);
    return botw::guest_to_host<u8>(player);
#else
    (void)params;
    return self;
#endif
}

BOTW_EXPORT(0x02d56290, &constructPlayer_02d56290);

} // namespace uking
