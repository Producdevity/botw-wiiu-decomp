// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <utility>

namespace detail_02f6b654 {

#if BOTW_GUEST_LAYOUT
constexpr u32 kSafeStringVtableAddr = 0x10263910u;
constexpr u32 kBufSafeStringVtableAddr = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kFnInitFixedSafeStr64 = 0x02f6d9d8u;
constexpr u32 kFnAssureTermination = 0x030b0fbcu;
constexpr u32 kFnMemCopy = 0x04004fd0u;
constexpr u32 kFnRegisterAtExit = 0x0420ce6cu;

struct GuestSafeString02f6b654 {
    botw::be<u32> str;
    botw::be<u32> vtable;
};
BOTW_CHECK_SIZE(GuestSafeString02f6b654, 0x08);

inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const botw::gptr<u8>*>(ptr));
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<botw::be<u32>*>(ptr) = val; }

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline void writeGuestU8(u32 addr, u8 val) { *botw::guest_to_host<u8>(addr) = val; }

inline void writeGuestU32(u32 addr, u32 val) { *botw::guest_to_host<botw::be<u32>>(addr) = val; }

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

struct StaticCopy02f6b654 {
    u32 dst;
    u32 src;
};

struct StaticWord02f6b654 {
    u32 dst;
    u32 value;
};

struct StaticByte02f6b654 {
    u32 dst;
    u32 value;
};

struct StaticFixedStr02f6b654 {
    u32 dst;
    u32 cap;
    u32 midVtable;
    u32 outerVtable;
    u32 literalAddr;
    u32 atexitNode;
    bool useCtorHelper;
};

constexpr std::array<StaticCopy02f6b654, 81> kBlock1Copies = {
    {{0x10533300u, 0x1022f880u}, {0x105332a4u, 0x1022fd88u}, {0x105332c0u, 0x1022f880u},
     {0x105332b8u, 0x1022f87cu}, {0x105332e0u, 0x1022f880u}, {0x105332bcu, 0x1022f87cu},
     {0x105332f4u, 0x1022f880u}, {0x105332c4u, 0x1022f87cu}, {0x105332f8u, 0x1022f880u},
     {0x105332c8u, 0x1022f87cu}, {0x10533304u, 0x1022f880u}, {0x105332ccu, 0x1022f87cu},
     {0x105332fcu, 0x1022f880u}, {0x105332d8u, 0x1022f9c0u}, {0x105332e8u, 0x1022f9c0u},
     {0x105332a0u, 0x1022fd84u}, {0x105332ecu, 0x1022f9c0u}, {0x105332d4u, 0x1022f9c0u},
     {0x105332e4u, 0x1022f9c0u}, {0x105332b4u, 0x1022f87cu}, {0x10533308u, 0x1022f880u},
     {0x1053330cu, 0x1022f880u}, {0x10533310u, 0x1022f9c0u}, {0x10533314u, 0x1022f880u},
     {0x10533318u, 0x1022f87cu}, {0x1053331cu, 0x1022f87cu}, {0x10533320u, 0x1022f880u},
     {0x10533324u, 0x1022f880u}, {0x10533328u, 0x1022f87cu}, {0x1053332cu, 0x1022f87cu},
     {0x10533330u, 0x1022f9c0u}, {0x10533334u, 0x1022f87cu}, {0x10533338u, 0x1022f880u},
     {0x1053333cu, 0x1022f87cu}, {0x10533340u, 0x1022f880u}, {0x10533344u, 0x1022f87cu},
     {0x105332f0u, 0x1022f9c0u}, {0x1053334cu, 0x1022f87cu}, {0x105332d0u, 0x1022f9c0u},
     {0x10533348u, 0x1022f880u}, {0x10533350u, 0x1022f9c0u}, {0x105332dcu, 0x1022f9c0u},
     {0x10533354u, 0x1022f87cu}, {0x10533358u, 0x1022f87cu}, {0x1053335cu, 0x1022f880u},
     {0x10533360u, 0x1022f880u}, {0x10533364u, 0x1022f87cu}, {0x10533368u, 0x1022f87cu},
     {0x1053336cu, 0x1022f880u}, {0x10533370u, 0x1022f9c0u}, {0x10533374u, 0x1022f880u},
     {0x10533378u, 0x1022f880u}, {0x1053337cu, 0x1022f87cu}, {0x105333a8u, 0x1022f87cu},
     {0x105333c4u, 0x1022f87cu}, {0x105333d4u, 0x1022f87cu}, {0x105333c8u, 0x1022f880u},
     {0x105333dcu, 0x1022f87cu}, {0x105333d8u, 0x1022f87cu}, {0x105333ccu, 0x1022f880u},
     {0x105333a4u, 0x1022f880u}, {0x10533494u, 0x1022fd88u}, {0x105333acu, 0x1022f880u},
     {0x10533498u, 0x1022fd88u}, {0x105333a0u, 0x1022f880u}, {0x1053349cu, 0x1022fd88u},
     {0x105333b0u, 0x1022f9c0u}, {0x105333c0u, 0x1022f880u}, {0x1053339cu, 0x1022f880u},
     {0x10533380u, 0x1022f880u}, {0x105333b4u, 0x1022f87cu}, {0x10533384u, 0x1022f880u},
     {0x10533398u, 0x1022f87cu}, {0x10533388u, 0x1022f880u}, {0x105333b8u, 0x1022f880u},
     {0x1053338cu, 0x1022f87cu}, {0x10533394u, 0x1022f880u}, {0x10533390u, 0x1022f9c0u},
     {0x105333e0u, 0x1022f87cu}, {0x105333bcu, 0x1022f880u}, {0x105333d0u, 0x1022f9c0u}}};

constexpr std::array<StaticWord02f6b654, 12> kBlock1Words = {{{0x1053329cu, 0x00000000u},
                                                              {0x105332a8u, 0x008004efu},
                                                              {0x10533fc0u, 0x10263910u},
                                                              {0x10533fd0u, 0x10263910u},
                                                              {0x10533fb8u, 0x10263910u},
                                                              {0x10533fccu, 0x1022fdfcu},
                                                              {0x10533fb4u, 0x1022feb4u},
                                                              {0x10533fc8u, 0x10263910u},
                                                              {0x10533fbcu, 0x1022fdfcu},
                                                              {0x10533facu, 0x1022ff8cu},
                                                              {0x10533fc4u, 0x1022fdfcu},
                                                              {0x10533fb0u, 0x10263910u}}};

constexpr std::array<StaticByte02f6b654, 2> kBlock1Bytes = {
    {{0x105332b0u, 0x00u}, {0x105332b1u, 0xfeu}}};

constexpr std::array<StaticCopy02f6b654, 2> kBlock2Copies = {
    {{0x1053327cu, 0x1022f87cu}, {0x10533280u, 0x1022f87cu}}};

constexpr std::array<StaticWord02f6b654, 150> kBlock2Words = {
    {{0x105331e8u, 0x10533facu}, {0x10533ff0u, 0x10263910u}, {0x10533fdcu, 0x10230060u},
     {0x105331e4u, 0x00000001u}, {0x10533fe0u, 0x10263910u}, {0x10533fd4u, 0x1022fd8cu},
     {0x10533fe4u, 0x1022fd94u}, {0x10533fd8u, 0x10263910u}, {0x10534008u, 0x10263910u},
     {0x105331ecu, 0x0000000bu}, {0x10534028u, 0x10263910u}, {0x10534024u, 0x1023006cu},
     {0x10533ffcu, 0x1022fda4u}, {0x10534004u, 0x1022fdacu}, {0x10534060u, 0x10263910u},
     {0x1053401cu, 0x1022ff14u}, {0x10534040u, 0x10263910u}, {0x10533ff4u, 0x1022fd9cu},
     {0x10534010u, 0x10263910u}, {0x10534048u, 0x10263910u}, {0x10534050u, 0x10263910u},
     {0x10534044u, 0x1023007cu}, {0x1053404cu, 0x1022ff20u}, {0x10534054u, 0x10230088u},
     {0x10534034u, 0x1022ff98u}, {0x10533ff8u, 0x10263910u}, {0x10534000u, 0x10263910u},
     {0x10534038u, 0x10263910u}, {0x1053403cu, 0x1022ffa8u}, {0x10534030u, 0x10263910u},
     {0x1053402cu, 0x1022ff8cu}, {0x105331f0u, 0x10533fd4u}, {0x10534058u, 0x10263910u},
     {0x1053405cu, 0x10230094u}, {0x10534018u, 0x10263910u}, {0x10533fecu, 0x1022fe00u},
     {0x1053400cu, 0x1022fdb4u}, {0x10534020u, 0x10263910u}, {0x10534014u, 0x1022fdbcu},
     {0x10533fe8u, 0x10263910u}, {0x10534068u, 0x10263910u}, {0x10534064u, 0x102300a0u},
     {0x10534070u, 0x10263910u}, {0x1053406cu, 0x102300b4u}, {0x10534078u, 0x10263910u},
     {0x105331fcu, 0x00000005u}, {0x10534074u, 0x102300c4u}, {0x10534088u, 0x10263910u},
     {0x10534098u, 0x10263910u}, {0x1053407cu, 0x1022fe08u}, {0x10534094u, 0x1022fe14u},
     {0x105331f4u, 0x0000000au}, {0x105331f8u, 0x1053402cu}, {0x10534090u, 0x10263910u},
     {0x105340c8u, 0x10263910u}, {0x105340c4u, 0x1022fe08u}, {0x10533204u, 0x00000004u},
     {0x10533200u, 0x1053407cu}, {0x10533208u, 0x105340a4u}, {0x105340a0u, 0x10263910u},
     {0x1053408cu, 0x1022fe0cu}, {0x10534080u, 0x10263910u}, {0x105340b0u, 0x10263910u},
     {0x105340a4u, 0x1022fe08u}, {0x105340c0u, 0x10263910u}, {0x105340bcu, 0x1022fe0cu},
     {0x105340b4u, 0x102300ecu}, {0x105340d8u, 0x10263910u}, {0x105340a8u, 0x10263910u},
     {0x105340acu, 0x102300e0u}, {0x105340b8u, 0x10263910u}, {0x105340d0u, 0x10263910u},
     {0x1053409cu, 0x1022ffb8u}, {0x105340ccu, 0x1022fe0cu}, {0x105340d4u, 0x1022fddcu},
     {0x105340e0u, 0x10263910u}, {0x1053320cu, 0x00000004u}, {0x10534084u, 0x102300d4u},
     {0x10533210u, 0x105340c4u}, {0x1053321cu, 0x00000004u}, {0x10533220u, 0x1046a318u},
     {0x105340e8u, 0x10263910u}, {0x105340dcu, 0x1022fdc4u}, {0x10533214u, 0x00000001u},
     {0x105340e4u, 0x1022fe08u}, {0x10533218u, 0x105340e4u}, {0x10533230u, 0x10263910u},
     {0x1053323cu, 0x00000006u}, {0x105340ecu, 0x102300f8u}, {0x10533224u, 0x00000004u},
     {0x105340f4u, 0x1022fe1cu}, {0x10534104u, 0x10230110u}, {0x10534110u, 0x10263910u},
     {0x10534128u, 0x10263910u}, {0x10534108u, 0x10263910u}, {0x105340f0u, 0x10263910u},
     {0x10534120u, 0x10263910u}, {0x105340fcu, 0x10230104u}, {0x10533228u, 0x105340ecu},
     {0x10534138u, 0x10263910u}, {0x1053412cu, 0x1022ff2cu}, {0x10534118u, 0x10263910u},
     {0x10533238u, 0x10263910u}, {0x1053411cu, 0x1022fdccu}, {0x10533234u, 0x10230128u},
     {0x10534100u, 0x10263910u}, {0x105340f8u, 0x10263910u}, {0x1053410cu, 0x10230134u},
     {0x10534134u, 0x1022fdc4u}, {0x1053322cu, 0x1023011cu}, {0x1053414cu, 0x1022fe44u},
     {0x10534150u, 0x10263910u}, {0x10534148u, 0x10263910u}, {0x10533260u, 0x10263910u},
     {0x10533250u, 0x10263910u}, {0x10533244u, 0x00000006u}, {0x10533258u, 0x10263910u},
     {0x10533254u, 0x1022fe34u}, {0x10534170u, 0x10263910u}, {0x10534130u, 0x10263910u},
     {0x1053325cu, 0x1022fe3cu}, {0x10534140u, 0x10263910u}, {0x10534124u, 0x1022fe2cu},
     {0x10534174u, 0x1022fdfcu}, {0x1053416cu, 0x1022fe5cu}, {0x10533264u, 0x00000008u},
     {0x10533268u, 0x1053413cu}, {0x1053413cu, 0x1022fe44u}, {0x1053415cu, 0x1022fe54u},
     {0x10534178u, 0x10263910u}, {0x10534114u, 0x1022fe24u}, {0x10533248u, 0x1053410cu},
     {0x10533240u, 0x1046a328u}, {0x1053324cu, 0x1022fe34u}, {0x10534160u, 0x10263910u},
     {0x10534164u, 0x1022fe54u}, {0x10534168u, 0x10263910u}, {0x10534144u, 0x1022fe4cu},
     {0x10534158u, 0x10263910u}, {0x10534154u, 0x1022fe44u}, {0x10534180u, 0x10263910u},
     {0x1053417cu, 0x1022fde4u}, {0x1053326cu, 0x00000001u}, {0x10533270u, 0x1053417cu},
     {0x10534190u, 0x10263910u}, {0x10533274u, 0x00000001u}, {0x1053418cu, 0x1022ffc4u},
     {0x10533278u, 0x10534184u}, {0x10534184u, 0x1022fe64u}, {0x10534188u, 0x10263910u}}};

constexpr std::array<StaticWord02f6b654, 70> kBlock3Words = {
    {{0x105341c8u, 0x10263910u}, {0x105341b8u, 0x10263910u}, {0x1053419cu, 0x1022fe94u},
     {0x105341d0u, 0x10263910u}, {0x10533284u, 0x00000008u}, {0x105341a0u, 0x10263910u},
     {0x105341ccu, 0x1022fdd4u}, {0x10533288u, 0x10534194u}, {0x105341e8u, 0x10263910u},
     {0x105341dcu, 0x10230150u}, {0x105341f4u, 0x1023001cu}, {0x10534194u, 0x10230140u},
     {0x105341acu, 0x1022fdecu}, {0x105341bcu, 0x1022fea4u}, {0x105341a4u, 0x1022fe9cu},
     {0x105341b4u, 0x1022fdf4u}, {0x105341ecu, 0x1022fec4u}, {0x105341d4u, 0x1023000cu},
     {0x105341e0u, 0x10263910u}, {0x105341e4u, 0x1023015cu}, {0x105341f8u, 0x10263910u},
     {0x105341d8u, 0x10263910u}, {0x10534218u, 0x10263910u}, {0x10534228u, 0x10263910u},
     {0x10534238u, 0x10263910u}, {0x1053421cu, 0x10230034u}, {0x1053422cu, 0x10230194u},
     {0x1053423cu, 0x102301b0u}, {0x105341b0u, 0x10263910u}, {0x105341c0u, 0x10263910u},
     {0x10534220u, 0x10263910u}, {0x105341fcu, 0x10230028u}, {0x10534250u, 0x10263910u},
     {0x10534258u, 0x10263910u}, {0x10534260u, 0x10263910u}, {0x1053425cu, 0x1022fee4u},
     {0x10534254u, 0x1022fed4u}, {0x10534264u, 0x1022fef4u}, {0x10534248u, 0x10263910u},
     {0x10534200u, 0x10263910u}, {0x105341a8u, 0x10263910u}, {0x10534240u, 0x10263910u},
     {0x10534198u, 0x10263910u}, {0x105341c4u, 0x1022feacu}, {0x1053424cu, 0x10230040u},
     {0x10534224u, 0x10230184u}, {0x1053420cu, 0x10230178u}, {0x10534270u, 0x10263910u},
     {0x10534244u, 0x1022ff6cu}, {0x10534230u, 0x10263910u}, {0x10534204u, 0x1023016cu},
     {0x10534208u, 0x10263910u}, {0x10534234u, 0x102301a4u}, {0x10534268u, 0x10263910u},
     {0x10534214u, 0x1022ff60u}, {0x1053426cu, 0x102301c0u}, {0x10534278u, 0x10263910u},
     {0x10534274u, 0x1022ff04u}, {0x105341f0u, 0x10263910u}, {0x10534280u, 0x10263910u},
     {0x10534210u, 0x10263910u}, {0x10534288u, 0x10263910u}, {0x10534290u, 0x10263910u},
     {0x1053428cu, 0x102301dcu}, {0x1053427cu, 0x1022ff78u}, {0x10533294u, 0x00000018u},
     {0x10533298u, 0x1046a4c0u}, {0x1053328cu, 0x00000018u}, {0x10533290u, 0x105341d4u},
     {0x10534284u, 0x102301d0u}}};

constexpr std::array<StaticFixedStr02f6b654, 12> kGroupAStrings = {{
    {0x10533584u, 0x100u, 0x1022f3f8u, 0x1022f428u, 0x1022ffd4u, 0x1046a250u, false},
    {0x10533690u, 0x100u, 0x1022f3f8u, 0x1022f428u, 0x1022ff38u, 0x1046a25cu, false},
    {0x1053379cu, 0x100u, 0x1022f3f8u, 0x1022f428u, 0x1022ff4cu, 0x1046a268u, false},
    {0x105338a8u, 0x100u, 0x1022f3f8u, 0x1022f428u, 0x1022fe6cu, 0x1046a274u, false},
    {0x105339b4u, 0x100u, 0x1022f3f8u, 0x1022f428u, 0x1022fe74u, 0x1046a280u, false},
    {0x10533ac0u, 0x100u, 0x1022f3f8u, 0x1022f428u, 0x1022fe7cu, 0x1046a28cu, false},
    {0x10533bccu, 0x100u, 0x1022f3f8u, 0x1022f428u, 0x1022fe84u, 0x1046a298u, false},
    {0x10533cd8u, 0x100u, 0x1022f3f8u, 0x1022f428u, 0x1022fe8cu, 0x1046a2a4u, false},
    {0x10533de4u, 0x40u, 0x1022f390u, 0x1022f3c0u, 0x1022ffe8u, 0x1046a2b0u, false},
    {0x10533e30u, 0x40u, 0x1022f390u, 0x1022f3c0u, 0x1022ffe8u, 0x1046a2bcu, true},
    {0x10533e7cu, 0x40u, 0x1022f390u, 0x1022f3c0u, 0x1022fff4u, 0x1046a2c8u, true},
    {0x10533ec8u, 0x40u, 0x1022f390u, 0x1022f3c0u, 0x10230000u, 0x1046a2d4u, false},
}};

constexpr std::array<StaticFixedStr02f6b654, 4> kGroupBStrings = {{
    {0x105333e4u, 0x20u, 0x1022f328u, 0x1022f358u, 0x102301ecu, 0x1046a2e0u, false},
    {0x10533410u, 0x20u, 0x1022f328u, 0x1022f358u, 0x10230200u, 0x1046a2ecu, false},
    {0x1053343cu, 0x20u, 0x1022f328u, 0x1022f358u, 0x10230214u, 0x1046a2f8u, false},
    {0x10533468u, 0x20u, 0x1022f328u, 0x1022f358u, 0x10230228u, 0x1046a304u, false},
}};

inline void initStaticFixedString(const StaticFixedStr02f6b654& spec) {
    botw::GuestLocal<GuestSafeString02f6b654> srcStr;
    srcStr->str = spec.literalAddr;
    srcStr->vtable = kSafeStringVtableAddr;

    u8* dst = guestPtr(spec.dst);
    if (spec.useCtorHelper) {
        callVoid(kFnInitFixedSafeStr64, dst, srcStr.ptr());
        writeU32(dst + 0x04u, spec.outerVtable);
        callVoid(kFnRegisterAtExit, guestPtr(spec.atexitNode));
        return;
    }

    writeU32(dst + 0x00u, spec.dst + 0x0cu);
    writeU32(dst + 0x04u, kBufSafeStringVtableAddr);
    writeU32(dst + 0x08u, spec.cap);
    callVoid(kFnAssureTermination, dst);
    u8* dstBuf = readPtr(dst + 0x00u);
    writeU32(dst + 0x04u, spec.midVtable);

    u8* srcObj = reinterpret_cast<u8*>(srcStr.ptr());
    callVoid(readU32(readPtr(srcObj + 0x04u) + 0x1cu), srcObj);
    u8* srcBuf = readPtr(srcObj + 0x00u);
    if (dstBuf != srcBuf) {
        callVoid(readU32(readPtr(srcObj + 0x04u) + 0x1cu), srcObj);
        const u8 nullChar = readGuestU8(kNullCharAddr);
        const u8* scan = readPtr(srcObj + 0x00u);
        s32 len = 0;
        while (*scan != nullChar) {
            len += 1;
            scan += 1;
            if (len > 0x80000) {
                len = 0;
                break;
            }
        }
        const s32 cap = readS32(dst + 0x08u);
        if (len >= cap) {
            len = cap - 1;
        }
        callVoid(kFnMemCopy, dstBuf, srcBuf, static_cast<u32>(len), 0u);
        writeU8(dstBuf + len, nullChar);
    }
    writeU32(dst + 0x04u, spec.outerVtable);
    callVoid(kFnRegisterAtExit, guestPtr(spec.atexitNode));
}
#endif

} // namespace detail_02f6b654

namespace uking {

void initAppAlbumStatics02f6b654() {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02f6b654;

    for (const StaticCopy02f6b654& copy : kBlock1Copies) {
        *botw::guest_to_host<be<u32>>(copy.dst) = *botw::guest_to_host<be<u32>>(copy.src);
    }
    for (const StaticWord02f6b654& word : kBlock1Words) {
        *botw::guest_to_host<be<u32>>(word.dst) = word.value;
    }
    for (const StaticByte02f6b654& byte : kBlock1Bytes) {
        *botw::guest_to_host<u8>(byte.dst) = static_cast<u8>(byte.value);
    }
    callVoid(kFnRegisterAtExit, guestPtr(0x1046a244u));

    for (const StaticCopy02f6b654& copy : kBlock2Copies) {
        *botw::guest_to_host<be<u32>>(copy.dst) = *botw::guest_to_host<be<u32>>(copy.src);
    }
    for (const StaticWord02f6b654& word : kBlock2Words) {
        *botw::guest_to_host<be<u32>>(word.dst) = word.value;
    }
    for (const StaticFixedStr02f6b654& spec : kGroupAStrings) {
        initStaticFixedString(spec);
    }

    for (const StaticWord02f6b654& word : kBlock3Words) {
        *botw::guest_to_host<be<u32>>(word.dst) = word.value;
    }
    for (const StaticFixedStr02f6b654& spec : kGroupBStrings) {
        initStaticFixedString(spec);
    }

    writeGuestU8(0x105332acu, 0x16u);
    writeGuestU8(0x105332adu, 0xffu);
    writeGuestU8(0x105332aeu, 0x6bu);
    writeGuestU8(0x105332afu, 0xc8u);

    u32 seq = 0u;
    if (readGuestU32(0x10486770u) == 0u) {
        writeGuestU32(0x10486770u, 1u);
    } else {
        seq = readGuestU32(0x10490b54u);
    }

    struct DescriptorSpec {
        u32 base;
        u32 nameAddr;
        u32 idBase;
    };
    constexpr std::array<DescriptorSpec, 3> kDescs = {{
        {0x10533f1cu, 0x1023023cu, 0x9au},
        {0x10533f4cu, 0x10230050u, 0x9eu},
        {0x10533f7cu, 0x1023024cu, 0xa2u},
    }};

    for (u32 i = 0u; i < 3u; ++i) {
        seq += 1u;
        auto* dst = botw::guest_to_host<be<u32>>(kDescs[i].base);
        dst[0] = seq;
        dst[1] = kDescs[i].nameAddr;
        dst[2] = 0x1022f82cu;
        dst[3] = kDescs[i].idBase + 0u;
        dst[4] = 0x0cu;
        dst[5] = kDescs[i].idBase + 1u;
        dst[6] = 0x0cu;
        dst[7] = kDescs[i].idBase + 2u;
        dst[8] = 0x0cu;
        dst[9] = kDescs[i].idBase + 3u;
        dst[10] = 0x0cu;
        dst[11] = 0x1055890cu;
    }
    writeGuestU32(0x10490b54u, seq);
#endif
}

} // namespace uking

BOTW_EXPORT(0x02f6b654, &uking::initAppAlbumStatics02f6b654);
