#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtable = 0x10263910u;
[[maybe_unused]] constexpr u32 kOSGetTimeAddr = 0x040050a8u;

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(ptr));
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(ptr));
}

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const be<u16>*>(ptr));
}

[[maybe_unused]] inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(ptr));
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const gptr<u8>*>(ptr));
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
    const u32 target = static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<be<u32>*>(ptr) = val; }

[[maybe_unused]] inline void writeF32(u8* ptr, f32 val) { *reinterpret_cast<be<f32>*>(ptr) = val; }

[[maybe_unused]] inline void writePtr(u8* ptr, u8* val) { *reinterpret_cast<gptr<u8>*>(ptr) = val; }

[[maybe_unused]] inline void writeSafeString(u8* ptr, u32 cstrAddr) {
    writeU32(ptr + 0x00u, cstrAddr);
    writeU32(ptr + 0x04u, kSafeStringVtable);
}

[[maybe_unused]] inline s32 ppcFloatToS32(f32 val) {
    if (std::isnan(val) || val <= -2147483648.0f) {
        return std::numeric_limits<s32>::min();
    }
    if (val >= 2147483648.0f) {
        return std::numeric_limits<s32>::max();
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] inline f32 ppcS32BiasToF32(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | (rawVal ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
}

[[maybe_unused]] inline f32 ppcU32BiasToF32(u32 rawVal, u32 biasDoubleAddr) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | rawVal;
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64(biasDoubleAddr));
}

[[maybe_unused]] inline f32 rsqrtFast(f32 x, u32 threeAddr, u32 halfAddr) {
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(x)));
    const f32 halfEst = est * readGuestF32(halfAddr);
    const f32 sq = est * est;
    const f32 nr = std::fmaf(-sq, x, readGuestF32(threeAddr));
    return nr * halfEst;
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

[[maybe_unused]] inline void resolveTypedDefault(u8* actor, u8* outVal, u8* outType,
                                                 u32 fallbackFnAddr, u32 defaultValAddr,
                                                 u32 defaultType) {
    if (callU32(0x03394870u, actor, 0xa4c7ba34u) == 0u) {
        callVoid(fallbackFnAddr, actor, outVal, outType);
        return;
    }
    writeU32(outVal, readGuestU32(defaultValAddr));
    writeU32(outType, defaultType);
}

[[maybe_unused]] inline void initStaticTimerEntry(u32 baseAddr, u32 valAAddr, u32 valBAddr,
                                                  u32 timerFnAddr) {
    writeGuestU32(baseAddr + 0x10u, 0u);
    writeGuestU32(baseAddr + 0x14u, readGuestU32(valAAddr));
    writeGuestU8(baseAddr + 0x21u, 0xfeu);
    writeGuestU32(baseAddr + 0x1cu, 0x008004efu);
    writeGuestU8(baseAddr + 0x20u, 0u);
    writeGuestU32(baseAddr + 0x18u, readGuestU32(valBAddr));
    const u64 pairVal = callU64(timerFnAddr);
    writeGuestU32(baseAddr + 0x00u, static_cast<u32>(pairVal >> 32));
    writeGuestU32(baseAddr + 0x04u, static_cast<u32>(pairVal & 0xffffffffu));
    writeGuestU32(baseAddr + 0x08u, 0u);
    writeGuestU32(baseAddr + 0x0cu, 0u);
}

[[maybe_unused]] inline void loadTypedParam(u8* self, u32 fieldOffset, u32 keyAddr,
                                            u32 loaderAddr) {
    botw::GuestLocal<std::array<u8, 8>> strBuf;
    writeSafeString(strBuf.ptr()->data(), keyAddr);
    callVoid(loaderAddr, self, self + fieldOffset, strBuf.ptr()->data());
}

[[maybe_unused]] inline u8 checkFlagOrCalcThreshold(u8* self, bool calcWhenFlagTrue) {
    const bool flagSet = callU32(0x0291aa18u, self) != 0u;
    if (flagSet == calcWhenFlagTrue) {
        callVoid(0x037924b4u, self + 0x20u);
    } else {
        const u32 defaultXY = readGuestU32(0x10164d64u);
        const u32 defaultZ = readGuestU32(0x10164d60u);
        writeU32(self + 0x24u, defaultXY);
        writeU32(self + 0x28u, defaultZ);
        writeU32(self + 0x20u, defaultXY);
    }
    return static_cast<u8>(!(readF32(self + 0x20u) > readGuestF32(0x10164d74u)));
}

[[maybe_unused]] inline bool isSubFieldAtThreshold(u32 fieldOffset) {
    const u8* mgr = readGuestPtr(0x1046d6d8u);
    if (mgr == nullptr) {
        return false;
    }
    const u8* sub = readPtr(mgr + 0x14u);
    if (sub == nullptr) {
        return false;
    }
    const f32 cur = callF32(0x02959b8cu);
    const f32 limit = ppcS32BiasToF32(readU32(sub + fieldOffset), 0x1016d7d0u);
    return !(cur < limit);
}

[[maybe_unused]] inline u32 callLockedSubGetter(u8* self, u32 getterAddr) {
    u8* lock = self + 0x1cu;
    callVoid(0x030bb668u, lock);
    u8* sub = readPtr(self + 0x290u);
    if (callU32(0x0378da88u, self + 0x284u) == 0u || sub == nullptr) {
        callVoid(0x030bb69cu, lock);
        return 0u;
    }
    const u32 res = callU32(getterAddr, sub);
    callVoid(0x030bb69cu, lock);
    return res;
}

} // namespace

namespace uking {

u8* constructController02002068(u8* self, u8* param) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x88cu);
    }
    if (self != nullptr) {
        callVoid(0x020027a4u, self, param);
        writeU32(self + 0x0e8u, 0x10000c34u);
        writeU32(self + 0x0f0u, 0x1000117cu);
        writeU32(self + 0x000u, 0x1000116cu);
        writeU32(self + 0x0ecu, 0x10001194u);
        writeU32(self + 0x888u, 0u);
        writeU32(self + 0x884u, 0u);
    }
    return self;
}

void resolveDefaultA02013040(u8* actor, u8* outVal, u8* outType) {
    resolveTypedDefault(actor, outVal, outType, 0x037a7e54u, 0x10003628u, 0u);
}

void resolveDefaultB020130d4(u8* actor, u8* outVal, u8* outType) {
    resolveTypedDefault(actor, outVal, outType, 0x037a7e6cu, 0x10003628u, 2u);
}

void resolveDefaultC02013168(u8* actor, u8* outVal, u8* outType) {
    resolveTypedDefault(actor, outVal, outType, 0x037a7e84u, 0x10003628u, 0u);
}

void resolveDefaultD020131fc(u8* actor, u8* outVal, u8* outType) {
    resolveTypedDefault(actor, outVal, outType, 0x037a7e9cu, 0x10003628u, 2u);
}

void resolveDefaultE020381b4(u8* actor, u8* outVal, u8* outType) {
    resolveTypedDefault(actor, outVal, outType, 0x037a7e54u, 0x100072d8u, 0u);
}

void resolveDefaultF02038248(u8* actor, u8* outVal, u8* outType) {
    resolveTypedDefault(actor, outVal, outType, 0x037a7e6cu, 0x100072d8u, 2u);
}

void resolveDefaultG020382dc(u8* actor, u8* outVal, u8* outType) {
    resolveTypedDefault(actor, outVal, outType, 0x037a7e84u, 0x100072d8u, 0u);
}

void resolveDefaultH02038370(u8* actor, u8* outVal, u8* outType) {
    resolveTypedDefault(actor, outVal, outType, 0x037a7e9cu, 0x100072d8u, 2u);
}

f32 calcProgressRatio02041bb0(u8* self) {
    const u32 total = callU32(0x02041b24u, self);
    if (total == 0u) {
        return readGuestF32(0x100085c0u);
    }
    const u32 cur = callU32(0x030ac2ecu, static_cast<u32>(readU16(self + 0xe90u)));
    const f32 num = ppcS32BiasToF32(cur, 0x100085d0u);
    const f32 den = ppcS32BiasToF32(total, 0x100085d0u);
    return num / den;
}

u8* constructHelper0205014c(u8* self, u8* param) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x2cu);
    }
    if (self != nullptr) {
        callVoid(0x0204ff44u, self, param);
        callVoid(0x03125a58u, self + 0x08u);
        writeU32(self + 0x20u, 0xffffffffu);
        writeU32(self + 0x04u, 0x100099d0u);
        writeU32(self + 0x1cu, 0x10009a48u);
        writeU32(self + 0x24u, 0u);
        writeU32(self + 0x28u, 0x10009368u);
    }
    return self;
}

u32 trySetReadyFlag020512f0(u8* unusedObj, u8* outFlag, const u8* statePtr) {
    (void)unusedObj;
    if (readS32(statePtr) != 0) {
        botw::GuestLocal<std::array<u8, 0x0cu>> strBuf;
        u8* str = strBuf.ptr()->data();
        *(str + 0x00u) = 0u;
        *(str + 0x08u) = 0u;
        writeU32(str + 0x04u, 0u);
        callVoid(0x0339e4d4u, str);
        if (callU32(0x0247a920u, str) != 0u) {
            *outFlag = 1u;
            callVoid(0x031f9d70u, str, 2u);
            return 0u;
        }
        callVoid(0x031f9d70u, str, 2u);
    }
    return 1u;
}

void drawDebugSphere0213eedc(u8* self) {
    callVoid(0x02181e94u, self);
    u8* mgr = readGuestPtr(0x1047bf14u);
    if (mgr != nullptr && ((readU32(mgr + 0x944u) >> 1u) & 1u) != 0u) {
        const u8* actor = readPtr(self);
        botw::GuestLocal<std::array<u8, 0x0cu>> posBuf;
        u8* pos = posBuf.ptr()->data();
        writeU32(pos + 0x00u, readU32(actor + 0x204u));
        writeU32(pos + 0x04u, readU32(actor + 0x214u));
        writeU32(pos + 0x08u, readU32(actor + 0x224u));
        u8* drawer = callPtr(0x036f3c04u, mgr);
        callVoid(0x036ff498u, readF32(self + 0x4cu), readGuestF32(0x1002b3dcu), drawer, pos);
    }
}

void initStaticEntry02173344() {
    initStaticTimerEntry(0x104a51b8u, 0x100358f0u, 0x100358f4u, 0x0201762cu);
}

void initStaticEntry02177784() {
    initStaticTimerEntry(0x104a55e0u, 0x10036310u, 0x10036314u, 0x0201762cu);
}

void initStaticEntry0217b434() {
    initStaticTimerEntry(0x104a5788u, 0x10036be8u, 0x10036becu, 0x0201762cu);
}

void initStaticEntry0235188c() {
    initStaticTimerEntry(0x104bad20u, 0x1008ca58u, 0x1008ca5cu, kOSGetTimeAddr);
}

void initStaticEntry02352f78() {
    initStaticTimerEntry(0x104bad48u, 0x1008cc64u, 0x1008cc68u, kOSGetTimeAddr);
}

void initStaticEntry025874e4() {
    initStaticTimerEntry(0x104d24c0u, 0x100e59b0u, 0x100e59b4u, kOSGetTimeAddr);
}

void initStaticEntry02671340() {
    initStaticTimerEntry(0x104dab68u, 0x10105918u, 0x1010591cu, kOSGetTimeAddr);
}

u32 handleActorMessage02712e54(u8* self, u8* sender, u8* msg) {
    if (readS32(msg) == 0xb && callU32(0x02712cbcu, self, sender, msg) != 0u) {
        return 1u;
    }
    return callU32(0x026fb404u, self, sender, msg);
}

void chooseActionByChance0273e8f0(u8* self, u32 mode) {
    const u32 randVal = callU32(0x030c499cu, readGuestU32(0x1046c948u));
    const f32 unitRand =
        std::bit_cast<f32>((randVal >> 9u) | 0x3f800000u) - readGuestF32(0x10121634u);
    const f32 thresh = callF32(0x0273e86cu, self);
    if (unitRand < thresh) {
        callVoid(0x0273e540u, self, mode);
        return;
    }
    callVoid(0x0273e3e4u, self, mode);
}

bool hasTargetStepChanged027d3efc(const u8* self) {
    u8* sub = readPtr(self + 0x84u);
    const s32 targetStep = ppcFloatToS32(readF32(sub + 0x38u));
    s32 curStep = ppcFloatToS32(readF32(sub + 0x18u));
    if (callS32(0x033a63d0u, sub) == 0) {
        const s32 count = callS32(0x0314dae8u, readU32(sub + 0x1cu));
        if (static_cast<u32>(curStep) == static_cast<u32>(count - 1)) {
            curStep -= 1;
        }
    }
    return curStep != targetStep;
}

void loadParams028e85b4(u8* self) {
    loadTypedParam(self, 0x20u, 0x1015bdf8u, 0x030e9be0u);
    loadTypedParam(self, 0x24u, 0x1015bdd0u, 0x030e9d18u);
    loadTypedParam(self, 0x28u, 0x1015bde4u, 0x030e9d18u);
}

u8 checkFlagFalseOrCalc0291ac38(u8* self) { return checkFlagOrCalcThreshold(self, true); }

u8 checkFlagTrueOrCalc0291accc(u8* self) { return checkFlagOrCalcThreshold(self, false); }

bool isGaugeFullA02959c2c() { return isSubFieldAtThreshold(0x8cu); }

bool isGaugeFullB02959cc0() { return isSubFieldAtThreshold(0x9cu); }

bool isGaugeFullC02959d54() { return isSubFieldAtThreshold(0xacu); }

void loadParams029b512c(u8* self) {
    loadTypedParam(self, 0x14u, 0x1017a4d8u, 0x030ff810u);
    loadTypedParam(self, 0x18u, 0x1017a4ccu, 0x030ff740u);
    loadTypedParam(self, 0x20u, 0x1017a4c4u, 0x030ff7dcu);
}

u8* constructBuffer029f96d8(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x2544u);
    }
    if (self != nullptr) {
        writeU32(self + 0x10u, 0u);
        callVoid(0x04211384u, self + 0x14u, 0x15e0u);
        callVoid(0x0420cbd8u, self + 0x14u, 10u, 0x230u, 0x029f5034u);
        callVoid(0x04211384u, self + 0x15f4u, 0xf50u);
        callVoid(0x0420cbd8u, self + 0x15f4u, 7u, 0x230u, 0x029f5034u);
    }
    return self;
}

u32 getSlotView02aea9cc(u8* unusedObj, u8* outView, u8* srcObj, u32 index) {
    (void)unusedObj;
    if (index == 0u) {
        writePtr(outView + 0x00u, srcObj + 0x4a4u);
        writeU32(outView + 0x04u, readU32(srcObj + 0x4b8u));
        writePtr(outView + 0x08u, srcObj + 0x4c8u);
        writeU32(outView + 0x0cu, readU32(srcObj + 0x4e0u));
        writePtr(outView + 0x10u, srcObj + 0x4f0u);
        writeU32(outView + 0x14u, readU32(srcObj + 0x508u));
        *(outView + 0x18u) = *(srcObj + 0x518u);
        return 1u;
    }
    if (index == 1u) {
        writePtr(outView + 0x00u, srcObj + 0x528u);
        writeU32(outView + 0x04u, readU32(srcObj + 0x53cu));
        writePtr(outView + 0x08u, srcObj + 0x54cu);
        writeU32(outView + 0x0cu, readU32(srcObj + 0x564u));
        writePtr(outView + 0x10u, srcObj + 0x574u);
        writeU32(outView + 0x14u, readU32(srcObj + 0x58cu));
        *(outView + 0x18u) = *(srcObj + 0x59cu);
        return 1u;
    }
    return 0u;
}

u32 getActorFloatParam02006ed8(u8* self, u8* outVal, u8* keyStr, u8* actorArg) {
    const u8* found = callPtr(0x020067a0u, self, actorArg);
    if (found != nullptr) {
        botw::GuestLocal<gptr<u8>> ptrOut;
        *ptrOut.ptr() = nullptr;
        if (callU32(0x0315b964u, readPtr(found + 0x390u), ptrOut.ptr(), keyStr) != 0u) {
            const u8* valPtr = static_cast<u8*>(*ptrOut.ptr());
            writeU32(outVal, readU32(valPtr));
            return 1u;
        }
    }
    return 0u;
}

void buildTargetData02057cbc(const u8* self, u8* outData) {
    writeU32(outData + 0x18u, readGuestU32(0x10462d58u));
    writeU32(outData + 0x1cu, readGuestU32(0x10462d5cu));
    writeU32(outData + 0x20u, readGuestU32(0x10462d60u));
    writeF32(outData + 0x28u, callF32(0x02041540u, readPtr(self)));
    writeF32(outData + 0x24u, callF32(0x02041540u, readPtr(self)));
    writeU32(outData + 0x2cu, readGuestU32(0x10462d64u));
    writeU32(outData + 0x50u, 3u);
    writeU32(outData + 0x34u, readGuestU32(0x10462d68u));
}

u8* constructController020aee1c(u8* self, u8* param) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x53cu);
    }
    if (self != nullptr) {
        callVoid(0x03795650u, self, param);
        writeU32(self + 0x0e8u, 0x10013f0cu);
        writeU32(self + 0x0f0u, 0x100143bcu);
        writeU32(self + 0x000u, 0x100143acu);
        writeU32(self + 0x0ecu, 0x100143d4u);
        writeU32(self + 0x10cu, 3u);
    }
    return self;
}

u8* constructDungeonRotate0215f2dc(u8* self, u8* param) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x98u);
    }
    if (self != nullptr) {
        callVoid(0x02175ddcu, self, param);
        const u32 valA = readGuestU32(0x100317a4u);
        const u32 valB = readGuestU32(0x100317a0u);
        writeU32(self + 0x0cu, 0x10031850u);
        writeU32(self + 0x94u, valA);
        writeU32(self + 0x84u, 0u);
        writeU32(self + 0x80u, 0u);
        writeU32(self + 0x88u, 0u);
        writeU32(self + 0x8cu, valA);
        writeU32(self + 0x90u, valB);
    }
    return self;
}

void emitEffect02442228(u8* self) {
    botw::GuestLocal<std::array<u8, 0x2cu>> infoBuf;
    u8* info = infoBuf.ptr()->data();
    *(info + 0x28u) = 0u;
    *(info + 0x14u) = 0u;
    const u32 defaultFloat = readGuestU32(0x100b6194u);
    writeU32(info + 0x08u, defaultFloat);
    writeU32(info + 0x00u, 1u);
    writeU32(info + 0x10u, 0xffffffffu);
    writeU32(info + 0x0cu, defaultFloat);
    writeU32(info + 0x18u, 1u);
    writeU32(info + 0x24u, 1u);
    writeU32(info + 0x04u, 0u);
    writeU32(info + 0x20u, 0u);
    writeU32(info + 0x1cu, 1u);
    callVoid(0x0294cbccu, readPtr(readPtr(self)), readPtr(readPtr(self + 0x0cu)), info);
    callVoid(0x0294f828u, readPtr(readPtr(self)), self + 0x30u);
}

u8* constructHelper02483f08(u8* self, u8* param) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x60u);
    }
    if (self != nullptr) {
        callVoid(0x0202358cu, self, param);
        const u32 defaultVal = readGuestU32(0x100c1ae0u);
        writeU32(self + 0x1cu, 0x100c1b04u);
        writeU32(self + 0x50u, defaultVal);
        writeU32(self + 0x54u, defaultVal);
        writeU32(self + 0x20u, 0x100c1cb4u);
        writeU32(self + 0x58u, callU32(0x024b60f8u));
        *(self + 0x5cu) = 0u;
    }
    return self;
}

void triggerOptionalEvents02487634(u8* self) {
    botw::GuestLocal<std::array<u8, 8>> strBuf;
    u32 flags = readU32(self + 0xf00u);
    if (((flags >> 4u) & 1u) != 0u) {
        writeSafeString(strBuf.ptr()->data(), 0x100c20fcu);
        callVoid(0x02487494u, self, 0u, strBuf.ptr()->data());
        flags = readU32(self + 0xf00u);
    }
    if (((flags >> 5u) & 1u) != 0u) {
        writeSafeString(strBuf.ptr()->data(), 0x100c20f0u);
        callVoid(0x02487494u, self, 1u, strBuf.ptr()->data());
    }
}

u32 getActorParamMin0249370c(u8* outVal, u8* unusedObj, u8* paramMgr, const u8* keyCstr) {
    (void)unusedObj;
    botw::GuestLocal<gptr<u8>> ptrOut;
    *ptrOut.ptr() = nullptr;
    botw::GuestLocal<std::array<u8, 8>> strBuf;
    u8* str = strBuf.ptr()->data();
    writePtr(str + 0x00u, const_cast<u8*>(keyCstr));
    writeU32(str + 0x04u, kSafeStringVtable);
    if (callU32(0x0315b964u, paramMgr, ptrOut.ptr(), str) != 0u) {
        const u8* valPtr = static_cast<u8*>(*ptrOut.ptr());
        const f32 val = readF32(valPtr);
        if (!(val < readGuestF32(0x100c33f0u))) {
            writeF32(outVal, val);
            return 1u;
        }
    }
    return 0u;
}

u32 readEntryData0249dddc(u8* outData, const u8* srcObj) {
    const u8* ptrArr = readPtr(srcObj + 0x244u);
    if (readU32(srcObj + 0x240u) > 9u) {
        ptrArr += 0x24u;
    }
    const u8* entry = readPtr(ptrArr);
    *(outData + 0x31u) = 1u;
    writeU32(outData + 0x00u, readU32(entry + 0x254u));
    writeU32(outData + 0x04u, readU32(entry + 0x264u));
    writeU32(outData + 0x08u, readU32(entry + 0x274u));
    writeU32(outData + 0x0cu, readU32(entry + 0x284u));
    writeU32(outData + 0x14u, readU32(entry + 0x294u));
    writeU32(outData + 0x18u, readU32(entry + 0x2a4u));
    writeU32(outData + 0x1cu, readU32(entry + 0x2b4u));
    writeU32(outData + 0x20u, readU32(entry + 0x2c4u));
    *(outData + 0x24u) = *(entry + 0x2d4u);
    *(outData + 0x25u) = *(entry + 0x2e4u);
    writeU32(outData + 0x28u, readU32(entry + 0x2f4u));
    writeU32(outData + 0x2cu, readU32(entry + 0x304u));
    *(outData + 0x30u) = *(entry + 0x314u);
    return 1u;
}

f32 calcHorizDist0274a4f4(const u8* self, u8* target) {
    const u8* actor = readPtr(self);
    const f32 ax = readF32(actor + 0x204u);
    const f32 az = readF32(actor + 0x224u);
    const u8* targetPos = callPtr(0x030e3a9cu, target);
    const f32 dz = readF32(targetPos + 0x2cu) - az;
    const f32 dx = readF32(targetPos + 0x0cu) - ax;
    const f32 distSq = std::fmaf(dx, dx, dz * dz);
    f32 invLen = readGuestF32(0x10123610u);
    if (distSq > invLen) {
        invLen = rsqrtFast(distSq, 0x10123618u, 0x10123614u);
    }
    return invLen * distSq;
}

void sendFlagMessage02a244dc(u8* self, u8* msg) {
    if (callU32(0x030dff10u, msg, self + 0xecu) == 0u) {
        callVoid(0x02a240a0u, self);
        if (callU32(0x030e005cu, msg, self + 0xecu) != 0u) {
            botw::GuestLocal<be<u32>> flagBuf;
            *flagBuf.ptr() = 0x080000b6u;
            u8* target = callPtr(0x030e0414u, msg);
            callVoid(0x03626870u, self + 0x58u, target, flagBuf.ptr(), 0u, 1u);
        }
    }
}

void dispatchPairOrNull02003088(u8* self) {
    u8* target = readPtr(self + 0x3a0u);
    if (target != nullptr) {
        if (callU32(0x0378da88u, self + 0x844u) == 0u) {
            callVoid(0x034c44a4u, target, nullptr);
        } else {
            callVoid(0x034c44a4u, target, callPtr(0x02b74860u, self + 0x844u, 0u));
            callVoid(0x034c44a4u, target, callPtr(0x02b74860u, self + 0x844u, 1u));
        }
    }
}

void notifyStep02007134(u8* self, u32 stepVal, u8* actorArg) {
    u8* actor = callPtr(0x020067a0u, self, actorArg);
    if (actor != nullptr && readPtr(actor + 0x330u) != nullptr) {
        const f32 stepF = ppcU32BiasToF32(stepVal, 0x10001bf8u);
        callVoid(0x033ee2d0u, stepF, readGuestPtr(0x1046f37cu));
        callVoid(0x0383ec68u, actor, 0x19u, stepVal, 0u);
    }
}

u32 initDualEffect020351b4(u8* self, u8* actor, u8* param) {
    if (callU32(0x020346e4u, self + 0x24u, actor, param) == 0u ||
        callU32(0x020346e4u, self + 0x70u, actor, param + 0x6cu) == 0u) {
        return 0u;
    }
    return 1u;
}

void updateNormalizedAngle0209a948(f32 val, u8* self) {
    const f32 ratio = val / readF32(self);
    const f32 minRatio = readGuestF32(0x10013458u);
    f32 clamped = ratio;
    if (clamped < minRatio) {
        clamped = minRatio;
    } else {
        const f32 maxRatio = readGuestF32(0x1001344cu);
        if (clamped > maxRatio) {
            clamped = maxRatio;
        }
    }
    const f32 res = callF32(0x020aed88u, clamped);
    writeF32(self + 0x14u, (res + res) / readGuestF32(0x10013558u));
}

void updatePosition02140554(u8* self) {
    drawDebugSphere0213eedc(self);
    const u8* actor = readPtr(self);
    botw::GuestLocal<std::array<u8, 0x0cu>> posBuf;
    u8* pos = posBuf.ptr()->data();
    writeU32(pos + 0x00u, readU32(actor + 0x204u));
    writeU32(pos + 0x04u, readU32(actor + 0x214u));
    writeU32(pos + 0x08u, readU32(actor + 0x224u));
    const f32 delta = callF32(0x03c6fd44u, pos, self + 0x5cu);
    writeU32(self + 0x5cu, readU32(pos + 0x00u));
    writeF32(self + 0x68u, readF32(self + 0x68u) + delta);
    writeU32(self + 0x60u, readU32(pos + 0x04u));
    writeU32(self + 0x64u, readU32(pos + 0x08u));
    if (*(self + 0x78u) != 0u) {
        callVoid(0x037924b4u, self + 0x6cu);
    }
}

void dungeonRotateEnter0215f558(u8* self) {
    callVoid(0x02176838u, self);
    f32 rate = readGuestF32(0x100317a4u);
    f32 limit = readGuestF32(0x100317a0u);
    const f32 paramVal = readF32(readPtr(self + 0x80u));
    if (paramVal > rate) {
        rate = limit / paramVal;
    }
    writeF32(self + 0x8cu, rate);
    if (*readPtr(self + 0x84u) == 0u) {
        limit = readGuestF32(0x10031814u);
    }
    writeF32(self + 0x90u, limit);
    writeU32(self + 0x94u, readU32(self + 0x48u));
    callVoid(0x0215f3c4u, self);
    *(self + 0x0bu) = static_cast<u8>(*(self + 0x0bu) | 4u);
}

u8* constructAction022ff980(u8* self, u8* param) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x24u);
    }
    if (self != nullptr) {
        callVoid(0x0379468cu, self, param);
        writeU32(self + 0x10u, 0u);
        writeU32(self + 0x0cu, 0x1007de48u);
        writeU32(self + 0x14u, 0u);
        writeU32(self + 0x18u, readGuestU32(0x10549dd0u));
        writeU32(self + 0x1cu, readGuestU32(0x10549dd4u));
        writeU32(self + 0x20u, readGuestU32(0x10549dd8u));
    }
    return self;
}

void lookupPair0249cc88(u8* outPair, u8* paramObj) {
    botw::GuestLocal<std::array<u8, 8>> strBuf;
    u8* str = strBuf.ptr()->data();
    writeSafeString(str, 0x100c4fb8u);
    writeU32(outPair + 0x00u, callU32(0x0339f640u, paramObj, str, 0xffffffffu));
    writeSafeString(str, 0x100c4fc8u);
    writeU32(outPair + 0x04u, callU32(0x0339f640u, paramObj, str, 0xffffffffu));
}

} // namespace uking

BOTW_EXPORT(0x02002068, &uking::constructController02002068);
BOTW_EXPORT(0x02013040, &uking::resolveDefaultA02013040);
BOTW_EXPORT(0x020130d4, &uking::resolveDefaultB020130d4);
BOTW_EXPORT(0x02013168, &uking::resolveDefaultC02013168);
BOTW_EXPORT(0x020131fc, &uking::resolveDefaultD020131fc);
BOTW_EXPORT(0x020381b4, &uking::resolveDefaultE020381b4);
BOTW_EXPORT(0x02038248, &uking::resolveDefaultF02038248);
BOTW_EXPORT(0x020382dc, &uking::resolveDefaultG020382dc);
BOTW_EXPORT(0x02038370, &uking::resolveDefaultH02038370);
BOTW_EXPORT(0x02041bb0, &uking::calcProgressRatio02041bb0);
BOTW_EXPORT(0x0205014c, &uking::constructHelper0205014c);
BOTW_EXPORT(0x020512f0, &uking::trySetReadyFlag020512f0);
BOTW_EXPORT(0x0213eedc, &uking::drawDebugSphere0213eedc);
BOTW_EXPORT(0x02173344, &uking::initStaticEntry02173344);
BOTW_EXPORT(0x02177784, &uking::initStaticEntry02177784);
BOTW_EXPORT(0x0217b434, &uking::initStaticEntry0217b434);
BOTW_EXPORT(0x0235188c, &uking::initStaticEntry0235188c);
BOTW_EXPORT(0x02352f78, &uking::initStaticEntry02352f78);
BOTW_EXPORT(0x025874e4, &uking::initStaticEntry025874e4);
BOTW_EXPORT(0x02671340, &uking::initStaticEntry02671340);
BOTW_EXPORT(0x02712e54, &uking::handleActorMessage02712e54);
BOTW_EXPORT(0x0273e8f0, &uking::chooseActionByChance0273e8f0);
BOTW_EXPORT(0x027d3efc, &uking::hasTargetStepChanged027d3efc);
BOTW_EXPORT(0x028e85b4, &uking::loadParams028e85b4);
BOTW_EXPORT(0x0291ac38, &uking::checkFlagFalseOrCalc0291ac38);
BOTW_EXPORT(0x0291accc, &uking::checkFlagTrueOrCalc0291accc);
BOTW_EXPORT(0x02959c2c, &uking::isGaugeFullA02959c2c);
BOTW_EXPORT(0x02959cc0, &uking::isGaugeFullB02959cc0);
BOTW_EXPORT(0x02959d54, &uking::isGaugeFullC02959d54);
BOTW_EXPORT(0x029b512c, &uking::loadParams029b512c);
BOTW_EXPORT(0x029f96d8, &uking::constructBuffer029f96d8);
BOTW_EXPORT(0x02aea9cc, &uking::getSlotView02aea9cc);
BOTW_EXPORT(0x02006ed8, &uking::getActorFloatParam02006ed8);
BOTW_EXPORT(0x02057cbc, &uking::buildTargetData02057cbc);
BOTW_EXPORT(0x020aee1c, &uking::constructController020aee1c);
BOTW_EXPORT(0x0215f2dc, &uking::constructDungeonRotate0215f2dc);
BOTW_EXPORT(0x02442228, &uking::emitEffect02442228);
BOTW_EXPORT(0x02483f08, &uking::constructHelper02483f08);
BOTW_EXPORT(0x02487634, &uking::triggerOptionalEvents02487634);
BOTW_EXPORT(0x0249370c, &uking::getActorParamMin0249370c);
BOTW_EXPORT(0x0249dddc, &uking::readEntryData0249dddc);
BOTW_EXPORT(0x0274a4f4, &uking::calcHorizDist0274a4f4);
BOTW_EXPORT(0x02a244dc, &uking::sendFlagMessage02a244dc);
BOTW_EXPORT(0x02003088, &uking::dispatchPairOrNull02003088);
BOTW_EXPORT(0x02007134, &uking::notifyStep02007134);
BOTW_EXPORT(0x020351b4, &uking::initDualEffect020351b4);
BOTW_EXPORT(0x0209a948, &uking::updateNormalizedAngle0209a948);
BOTW_EXPORT(0x02140554, &uking::updatePosition02140554);
BOTW_EXPORT(0x0215f558, &uking::dungeonRotateEnter0215f558);
BOTW_EXPORT(0x022ff980, &uking::constructAction022ff980);
BOTW_EXPORT(0x0249cc88, &uking::lookupPair0249cc88);
