#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/mem.h"
#include "botw/types.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace {

struct [[maybe_unused]] GuestSafeString {
    botw::be<u32> cstr;
    botw::be<u32> vtbl;
};

struct [[maybe_unused]] GuestVaList {
    u8 gpr;
    u8 fpr;
    std::array<u8, 2> pad;
    botw::be<u32> overflowArgArea;
    botw::be<u32> regSaveArea;
};

struct [[maybe_unused]] GuestRegSaveArea {
    std::array<botw::be<u32>, 8> gprs;
    std::array<botw::be<f64>, 8> fprs;
};

[[maybe_unused]] constexpr u32 kOSGetCoreIdAddr = 0x04005070u;
[[maybe_unused]] constexpr u32 kOSGetSystemTimeAddr = 0x040050a8u;
[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;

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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestU64(u32 addr, u64 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<u64>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestF32(u32 addr, f32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<botw::be<f32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u8 readU8(const u8* p) { return *p; }

[[maybe_unused]] inline u16 readU16(const u8* p) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(p));
}

[[maybe_unused]] inline s16 readS16(const u8* p) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(p));
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(p));
}

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(p));
}

[[maybe_unused]] inline f64 readF64(const u8* p) {
    return static_cast<f64>(*reinterpret_cast<const botw::be<f64>*>(p));
}

[[maybe_unused]] inline u8* readPtr(const u8* p) {
    return *reinterpret_cast<const botw::gptr<u8>*>(p);
}

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<botw::be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<botw::be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<botw::be<f32>*>(p) = v; }

[[maybe_unused]] inline void writeF64(u8* p, f64 v) { *reinterpret_cast<botw::be<f64>*>(p) = v; }

[[maybe_unused]] inline void writePtr(u8* p, const u8* v) {
    *reinterpret_cast<botw::gptr<const u8>*>(p) = v;
}

[[maybe_unused]] inline u32 toGuestAddr(const void* ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(ptr);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(ptr));
#endif
}

[[maybe_unused]] inline f64 s32ToF64Sub(u32 val, f64 bias) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32u) | static_cast<u64>(val ^ 0x80000000u);
    return std::bit_cast<f64>(bits) - bias;
}

[[maybe_unused]] inline s32 fctiwz(f64 val) {
    if (std::isnan(val) || val <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    if (val >= 2147483647.0) {
        return 0x7fffffff;
    }
    return static_cast<s32>(val);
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

template <typename... Args> [[maybe_unused]] inline f64 callF64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0;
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

[[maybe_unused]] inline u32 readGlobalNodeVec3(u8* outVec, u32 fieldOffset) {
    u8* node = callPtr(0x03191b70u, readGuestPtr(0x1046cf88u));
    if (node == nullptr) {
        writeF32(outVec + 0x00u, readGuestF32(0x10549dd0u));
        writeF32(outVec + 0x04u, readGuestF32(0x10549dd4u));
        writeF32(outVec + 0x08u, readGuestF32(0x10549dd8u));
        return 0u;
    }
    writeF32(outVec + 0x00u, readF32(node + fieldOffset + 0x00u));
    writeF32(outVec + 0x04u, readF32(node + fieldOffset + 0x04u));
    writeF32(outVec + 0x08u, readF32(node + fieldOffset + 0x08u));
    return 1u;
}

[[maybe_unused]] inline void dispatchVariadicLog(u32 targetFn, u8* self, const u8* fmt, u32 a2,
                                                 u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, f64 f1,
                                                 f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7,
                                                 f64 f8) {
    botw::GuestLocal<GuestRegSaveArea> regSave{};
    (*regSave.ptr()).gprs[0] = toGuestAddr(self);
    (*regSave.ptr()).gprs[1] = toGuestAddr(fmt);
    (*regSave.ptr()).gprs[2] = a2;
    (*regSave.ptr()).gprs[3] = a3;
    (*regSave.ptr()).gprs[4] = a4;
    (*regSave.ptr()).gprs[5] = a5;
    (*regSave.ptr()).gprs[6] = a6;
    (*regSave.ptr()).gprs[7] = a7;
    (*regSave.ptr()).fprs[0] = f1;
    (*regSave.ptr()).fprs[1] = f2;
    (*regSave.ptr()).fprs[2] = f3;
    (*regSave.ptr()).fprs[3] = f4;
    (*regSave.ptr()).fprs[4] = f5;
    (*regSave.ptr()).fprs[5] = f6;
    (*regSave.ptr()).fprs[6] = f7;
    (*regSave.ptr()).fprs[7] = f8;

    botw::GuestLocal<std::array<botw::be<u32>, 8>> overflowArea{};
    botw::GuestLocal<GuestVaList> vaList{};
    vaList.ptr()->gpr = 2u;
    vaList.ptr()->fpr = 0u;
    vaList.ptr()->pad = {0u, 0u};
    vaList.ptr()->overflowArgArea = toGuestAddr(overflowArea.ptr());
    vaList.ptr()->regSaveArea = toGuestAddr(regSave.ptr());

    callVoid(targetFn, self + 0x08u, fmt, vaList.ptr());
}

[[maybe_unused]] inline void pushQueuedCmd(u8* self, u32 cmdValue) {
    u8* mgr = readPtr(self + 0x18u);
    writeU16(mgr + 0x120u, static_cast<u16>(readU16(mgr + 0x120u) | 0x800u));
    u8* lock = mgr + 0x98u;
    callVoid(0x030bb668u, lock);
    const u32 curIdx = readU32(mgr + 0x118u);
    const s32 nextRaw = static_cast<s32>(curIdx) + 1;
    writeU32(mgr + 0x118u, static_cast<u32>(nextRaw % 16));
    u8* slot = mgr + 0xd4u;
    if (curIdx < 16u) {
        slot += curIdx * 4u;
    }
    writeU32(slot, cmdValue);
    callVoid(0x030bb69cu, lock);
}

[[maybe_unused]] inline void writeTagAndField(u8* self, u32 value, u32 byteSize, u32 kind,
                                              const u8* fieldName) {
    botw::GuestLocal<u8> tagFlag{};
    *tagFlag.ptr() = 1u;
    botw::GuestLocal<GuestSafeString> tagStr{};
    tagStr.ptr()->cstr = readGuestU32(0x1047c2c8u);
    tagStr.ptr()->vtbl = kSafeStringVtblAddr;
    callVoid(0x031f9870u, self + 0x04u, tagFlag.ptr(), tagStr.ptr(), 1u, 3u);

    if (byteSize == 1u) {
        botw::GuestLocal<u8> byteVal{};
        *byteVal.ptr() = static_cast<u8>(value & 0xffu);
        callVoid(0x031f9870u, self + 0x04u, byteVal.ptr(), fieldName, 1u, kind);
    } else {
        botw::GuestLocal<botw::be<u32>> wordVal{};
        *wordVal.ptr() = value;
        callVoid(0x031f9870u, self + 0x04u, wordVal.ptr(), fieldName, byteSize, kind);
    }
}

[[maybe_unused]] inline void lookupMapVec3OrDefault(u32 applyFn, u8* outVec, u8* map,
                                                    const u8* keyPtr, const u8* defaultVec) {
    botw::GuestLocal<botw::be<u32>> keyLocal{};
    *keyLocal.ptr() = readU32(keyPtr);
    u8* found = callPtr(0x034d3a78u, map, keyLocal.ptr());
    if (found == nullptr) {
        writeU32(outVec + 0x00u, readU32(defaultVec + 0x00u));
        writeU32(outVec + 0x04u, readU32(defaultVec + 0x04u));
        writeU32(outVec + 0x08u, readU32(defaultVec + 0x08u));
        return;
    }
    callVoid(applyFn, outVec, found, defaultVec);
}

} // namespace

namespace ksys {

u32 ensureSubObjectInitialized_03992824(u8* self, u8* heap) {
    if (readU32(self + 0x08u) == 0u) {
        u8* mem = callPtr(0x0308e5a0u, 0x3c8u, heap, 4u);
        u8* obj = (mem != nullptr) ? callPtr(0x03a64fa8u, mem) : nullptr;
        botw::GuestLocal<std::array<u8, 12>> localObj{};
        callVoid(0x03a66920u, localObj.ptr()->data());
        callVoid(0x03a65814u, obj, localObj.ptr()->data(), heap);
        callVoid(0x03992818u, self, obj);
    }
    return 1u;
}

void registerNodeLocked_039a3de4(u8* self, u8* node) {
    u8* lock = self + 0x34u;
    callVoid(0x030bb668u, lock);
    const u32 seq = readU32(self + 0x20u);
    writeU32(self + 0x20u, seq + 1u);
    writeU32(node + 0x110u, seq);
    const u32 linkOffset = readU32(self + 0x30u);
    callVoid(0x0308e7e8u, self + 0x24u, node + linkOffset);
    writeU32(self + 0x2cu, readU32(self + 0x2cu) + 1u);
    callVoid(0x039a2fd4u, self, node);
    writeU16(self + 0x14u, static_cast<u16>(readU16(self + 0x14u) | 8u));
    callVoid(0x030bb69cu, lock);
}

u32 lookupEntryByName_0310e7b4(u8* self, const u8* entryKey, const u8* nameCstr) {
    botw::GuestLocal<std::array<u8, 8>> handle{};
    callVoid(0x0396bd98u, handle.ptr()->data());
    u32 result = 0u;
    if (callS32(0x0310e564u, self, handle.ptr()->data(), entryKey, 1u) != 0) {
        const u32 hash = callU32(0x030c5d30u, nameCstr);
        result = callU32(0x0310e678u, self, handle.ptr()->data(), hash);
    }
    return result;
}

u32 parseChannelConfig_0323f0b0(u8* outByte, u8* paramIter) {
    botw::GuestLocal<u8> flagA{};
    *flagA.ptr() = 0u;
    botw::GuestLocal<u8> flagB{};
    *flagB.ptr() = 0u;
    botw::GuestLocal<botw::be<u32>> wordVal{};
    *wordVal.ptr() = 0u;

    callVoid(0x0396c450u, paramIter, wordVal.ptr(), guestPtr(0x10298b10u));
    *outByte = static_cast<u8>(static_cast<u32>(*wordVal.ptr()) & 0xffu);
    const u32 okA = callU32(0x0396c6c8u, paramIter, flagA.ptr(), guestPtr(0x10298b1cu)) & 1u;
    const u32 okB = callU32(0x0396c6c8u, paramIter, flagB.ptr(), guestPtr(0x10298b28u));
    return okA & okB;
}

void syncSystemEntryIfPresent_03314c44() {
    u8* mgr = readGuestPtr(0x1046d5b0u);
    botw::GuestLocal<GuestSafeString> keyStr{};
    keyStr.ptr()->cstr = 0x102ae744u;
    keyStr.ptr()->vtbl = kSafeStringVtblAddr;

    botw::GuestLocal<std::array<u8, 16>> outEntry{};
    const u32 flag = readU8(mgr + 0x714u);
    if (callS32(0x0320fcd0u, readPtr(readPtr(mgr + 0x710u)), outEntry.ptr()->data(), keyStr.ptr(),
                flag, 1u) != 0) {
        botw::GuestLocal<GuestSafeString> valStr{};
        valStr.ptr()->cstr = 0x102ae750u;
        valStr.ptr()->vtbl = kSafeStringVtblAddr;
        callVoid(0x032043b4u, readGuestPtr(0x1046d5b0u), outEntry.ptr()->data(), valStr.ptr());
    }
}

u32 copyLookupEntryToOutput_033806a8(u8* self, const u8* lookupKey, u8* outDst) {
    botw::GuestLocal<std::array<u8, 12>> tmpBuf{};
    writeU8(tmpBuf.ptr()->data() + 0x00u, 0u);
    writeU32(tmpBuf.ptr()->data() + 0x04u, 0u);
    writeU8(tmpBuf.ptr()->data() + 0x08u, 0u);

    if (outDst == nullptr || callS32(0x0337b5a0u, self, tmpBuf.ptr()->data(), lookupKey) == 0) {
        callVoid(0x031f9d70u, tmpBuf.ptr()->data(), 2u);
        return 0u;
    }
    callVoid(0x030e30f8u, tmpBuf.ptr()->data(), outDst);
    callVoid(0x031f9d70u, tmpBuf.ptr()->data(), 2u);
    return 1u;
}

void buildTransformAndDispatch_0339fba8(u8* self, const u8* srcObj, u32 flags) {
    botw::GuestLocal<std::array<u8, 12>> vecA{};
    callVoid(0x031380f0u, vecA.ptr()->data());

    botw::GuestLocal<std::array<botw::be<u32>, 3>> vecB{};
    (*vecB.ptr())[0] = readU32(srcObj + 0x38u);
    (*vecB.ptr())[1] = readU32(srcObj + 0x3cu);
    (*vecB.ptr())[2] = readU32(srcObj + 0x40u);

    botw::GuestLocal<std::array<u8, 52>> matBuf{};
    callVoid(0x02000afcu, matBuf.ptr()->data(), vecA.ptr()->data(), vecB.ptr()->data());
    callVoid(0x0313813cu, vecB.ptr()->data(), srcObj);
    callVoid(0x0339fab4u, self, matBuf.ptr()->data(), vecB.ptr()->data(), flags);
}

u8* constructBufferedSlots_033a7b98(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x614u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x033a7030u, self);
    writeU8(self + 0x50u, 0xffu);
    writeU8(self + 0x51u, 0u);
    writeU32(self + 0x44u, 0x102ba240u);
    writeU8(self + 0x52u, 1u);
    callVoid(0x04211384u, self + 0x54u, 0x580u);
    callVoid(0x0420cbd8u, self + 0x54u, 0x20u, 0x2cu, 0x033abfe0u);
    return self;
}

void resetPreviewState_033d3df8(u8* self) {
    callVoid(0x03ae4938u, self, 0u, self + 0xb84u);
    callVoid(0x03ae4938u, self, 2u, self + 0xbc8u);

    botw::GuestLocal<std::array<u8, 64>> drawCtx{};
    callVoid(0x03c4770cu, drawCtx.ptr()->data());

    botw::GuestLocal<std::array<botw::be<f32>, 2>> vec2{};
    (*vec2.ptr())[0] = readGuestF32(0x102bcdecu);
    (*vec2.ptr())[1] = readGuestF32(0x102bcdf0u);
    callVoid(0x03a45874u, drawCtx.ptr()->data(), vec2.ptr()->data(), readGuestF32(0x102bcdf4u));

    botw::GuestLocal<std::array<u8, 140>> stateBuf{};
    callVoid(0x03c6ff74u, stateBuf.ptr()->data(), self + 0xc0cu);
    callVoid(0x03c4796cu, drawCtx.ptr()->data(), 2u);
}

void updateTagFlagBit_033ec450(u8* unusedObj, const u8* holder) {
    (void)unusedObj;
    botw::GuestLocal<GuestSafeString> tagStr{};
    tagStr.ptr()->cstr = 0x102be898u;
    tagStr.ptr()->vtbl = kSafeStringVtblAddr;

    const s32 match = callS32(0x03971934u, readPtr(holder), tagStr.ptr());
    u8* flags = readPtr(holder + 0x04u);
    if (match == 0) {
        writeU8(flags, static_cast<u8>(readU8(flags) & 0xbfu));
        return;
    }
    writeU8(flags, static_cast<u8>(readU8(flags) | 0x40u));
    u8* flagsMore = readPtr(holder + 0x04u);
    writeU8(flagsMore + 2u, static_cast<u8>(readU8(flagsMore + 2u) | 4u));
}

void clearKeyMaskBit_034c9be0(u8* self, const u8* keyPtr) {
    const u32 keyVal = readU32(keyPtr);
    botw::GuestLocal<botw::be<u32>> keyHashArg{};
    *keyHashArg.ptr() = keyVal;
    const u32 hash = callU32(0x0332ebe4u, keyHashArg.ptr());

    botw::GuestLocal<botw::be<u32>> keyFindArg{};
    *keyFindArg.ptr() = keyVal;
    const u64 foundPair = callU64(0x034c9b08u, self, hash, keyFindArg.ptr());
    const u32 found = static_cast<u32>(foundPair >> 32u);
    const u32 wordIdx = static_cast<u32>(foundPair);

    if (found != 0u) {
        u8* wordPtr = self + 0x48u;
        if (wordIdx < 2u) {
            wordPtr += wordIdx * 4u;
        }
        botw::GuestLocal<botw::be<u32>> keyBitArg{};
        *keyBitArg.ptr() = keyVal;
        const u32 bitIdx = callU32(0x0332ec60u, keyBitArg.ptr()) & 0x3fu;
        const u32 mask = bitIdx < 32u ? (1u << bitIdx) : 0u;
        writeU32(wordPtr, readU32(wordPtr) & ~mask);
    }
}

void initGlobalTimerConfig_035262ec() {
    writeGuestF32(0x10555dfcu, readGuestF32(0x102d7478u));
    writeGuestF32(0x10555e00u, readGuestF32(0x102d747cu));
    writeGuestU32(0x10555df8u, 0u);
    writeGuestU32(0x10555e04u, 0x008004efu);
    writeGuestU64(0x10555de8u, callU64(kOSGetSystemTimeAddr));
    writeGuestU64(0x10555df0u, 0ull);
    const f32 val = readGuestF32(0x102d7480u);
    writeGuestF32(0x10555de0u, val);
    writeGuestF32(0x10555de4u, val);
}

void bindChannelHandles_035861f8(u8* self) {
    writeU32(self + 0x104u, 0u);
    writeU32(self + 0x0b8u, 0u);

    botw::GuestLocal<GuestSafeString> keyStr{};
    keyStr.ptr()->cstr = 0x102e5938u;
    keyStr.ptr()->vtbl = kSafeStringVtblAddr;
    u8* found = callPtr(0x035860d4u, self, keyStr.ptr());
    if (found != nullptr) {
        callVoid(0x03586128u, self, found, self + 0x0b8u, 1u);
        callVoid(0x03586128u, self, found, self + 0x104u, 2u);
    }
}

u32 dispatchAndReleaseResource_03589028(u8* self, u8* holder, u32 flags) {
    u8* item = callPtr(0x03588f34u, self, holder, flags);
    if (item == nullptr) {
        return 0u;
    }
    callVoid(0x03bb4804u, holder + 0x08u, readU32(item + 0x04u), readU32(item + 0x08u), flags);
    callVoid(0x037f16dcu, readGuestPtr(0x1047c3c8u), item);
    return 1u;
}

void submitSceneRequest_035f5398(u8* self) {
    u8 activeFlag = readU8(self + 0x214u);
    if (activeFlag != 0u && readU8(self + 0x566u) == 0u) {
        callVoid(0x035f4878u, self);
        activeFlag = readU8(self + 0x214u);
        writeU32(self + 0x554u, 5u);
    }
    const u32 subFlagZero = (readU8(readPtr(self + 0x18u) + 0x55u) == 0u) ? 1u : 0u;
    const u32 handle =
        callU32(0x035f40d8u, static_cast<u32>(activeFlag), subFlagZero, readU32(self + 0x218u));

    botw::GuestLocal<std::array<botw::be<u32>, 3>> args{};
    (*args.ptr())[0] = handle;
    (*args.ptr())[1] = 0u;
    (*args.ptr())[2] = handle;
    callVoid(0x037dd250u, readGuestPtr(0x1047c390u), args.ptr()->data() + 0u,
             args.ptr()->data() + 1u);
}

u32 queryActiveSubNode_0369e974(u8* target, u32 param, const u8* node) {
    if (readU32(node + 0x04u) == 0u || (readU32(readGuestPtr(0x1047bf14u) + 0x944u) & 6u) != 6u) {
        return 0u;
    }
    u8* sub = callPtr(0x036b6824u, node);
    return callU32(0x0369e3d4u, target, param, sub + 0x18u);
}

void normalizeVec3D_036beb5c(u8* outVec, const u8* inVec) {
    const f64 x = readF64(inVec + 0x00u);
    const f64 y = readF64(inVec + 0x08u);
    const f64 z = readF64(inVec + 0x10u);
    const f64 lenSq = std::fma(z, z, std::fma(x, x, y * y));
    const f64 len = callF64(0x0420f038u, lenSq);
    if (len > readGuestF64(0x10305858u)) {
        const f64 invLen = readGuestF64(0x10305860u) / len;
        writeF64(outVec + 0x00u, readF64(inVec + 0x00u) * invLen);
        writeF64(outVec + 0x08u, readF64(inVec + 0x08u) * invLen);
        writeF64(outVec + 0x10u, readF64(inVec + 0x10u) * invLen);
    }
}

u32 initChildWorker_037142fc(u8* self, const u8* cfg, u8* heap) {
    writeU8(self + 0x2au, static_cast<u8>(readU32(cfg + 0x04u) & 0xffu));
    writeU32(self + 0x04u, readU32(cfg + 0x00u));
    u8* mem = callPtr(0x0308e5a0u, 0x83cu, heap, 4u);
    u8* worker = (mem != nullptr) ? callPtr(0x0385cf54u, mem) : nullptr;
    writePtr(self + 0x00u, worker);
    u32 result = 0u;
    if (worker != nullptr) {
        result = callU32(0x0385d308u, worker, readU32(cfg + 0x08u), heap);
    }
    return result;
}

f32 sampleLutLinear15_03786f34(f32 x, const u8* tableObj) {
    const s32 idx = fctiwz(static_cast<f64>(x));
    const f32 base =
        static_cast<f32>(s32ToF64Sub(static_cast<u32>(idx), readGuestF64(0x10318fe0u)));
    const f32 frac = x - base;
    if (idx < 0) {
        return readGuestF32(0x10318edcu);
    }
    if (idx >= 15) {
        return readF32(tableObj + 0x1fef8u);
    }
    const u8* entry = tableObj + 0x1febcu + static_cast<u32>(idx) * 4u;
    const f32 v0 = readF32(entry + 0x00u);
    const f32 v1 = readF32(entry + 0x04u);
    return std::fmaf(v1 - v0, frac, v0);
}

void writeTypedByteField3_037b5514(u8* self, u8 value, const u8* fieldName) {
    writeTagAndField(self, value, 1u, 3u, fieldName);
}

u8* createNodeFromDesc_038de418(const u8* desc, u8* heap) {
    u8* mem = callPtr(0x0308e5a0u, 0x60u, heap, 4u);
    u8* obj = (mem != nullptr) ? callPtr(0x038ddc90u, mem, readU32(desc + 0x08u)) : nullptr;
    writeU32(obj + 0x04u, readU32(desc + 0x00u));
    writeU32(obj + 0x08u, readU32(desc + 0x04u));
    callVoid(0x038ddd34u, obj, heap);
    callVoid(0x038de02cu, obj, desc, heap);
    return obj;
}

void releaseNodeLocked_038e439c(u8* self) {
    const u32 flags = readU32(self + 0x08u);
    if (readU32(self + 0x00u) == 0u) {
        writeU32(self + 0x08u, flags & 0xfffffffeu);
        return;
    }
    u8* lock = guestPtr((flags & 0xfffffffcu) + 0x2f38u);
    callVoid(0x030bb668u, lock);
    callVoid(0x038e418cu, self, 0u);
    writeU32(self + 0x08u, readU32(self + 0x08u) & 0xfffffffeu);
    callVoid(0x030bb69cu, lock);
}

void dispatchIndexedHandler_039469a4(u8* self, const u8* key, u32 argA, u32 argB, u32 mode) {
    botw::GuestLocal<botw::be<u32>> idxLocal{};
    if (callS32(0x039466a8u, self, idxLocal.ptr(), key, mode) != 0) {
        const u32 idx = static_cast<u32>(*idxLocal.ptr());
        u8* entryPtr = readPtr(self + 0x08u);
        if (idx < readU32(self + 0x04u)) {
            entryPtr += idx * 4u;
        }
        const u32 ctx = callU32(0x0394670cu, self, mode);
        callVoid(0x03718fb4u, readPtr(entryPtr), key, argA, argB, ctx);
    }
}

u8* constructSlotTracker_0310deb8(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x58u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU32(self + 0x1cu, 0u);
    writeU32(self + 0x2cu, 0xffffffffu);
    writeU32(self + 0x40u, 0xffffffffu);
    writeU32(self + 0x54u, 0x10281134u);
    writeU32(self + 0x28u, 0u);
    writeU32(self + 0x3cu, 0xffffffffu);
    writeU32(self + 0x10u, 0u);
    writeU32(self + 0x38u, 0xffffffffu);
    writeU32(self + 0x50u, 0u);
    writeU32(self + 0x34u, 0xffffffffu);
    writeU32(self + 0x4cu, 0u);
    writeU32(self + 0x30u, 0xffffffffu);
    writeU32(self + 0x48u, 0u);
    writeU32(self + 0x24u, 0u);
    writeU32(self + 0x18u, 0u);
    writeU32(self + 0x14u, 0u);
    writeU32(self + 0x20u, 0u);
    writeU32(self + 0x44u, 0u);
    return self;
}

void destroySlotTracker_0310dfd8(u8* self, u32 flags) {
    if (self != nullptr) {
        writeU32(self + 0x54u, 0x10281134u);
        callVoid(0x0308e6d0u, readPtr(self + 0x14u));
        callVoid(0x0308e6d0u, readPtr(self + 0x18u));
        callVoid(0x0308e6d0u, readPtr(self + 0x10u));
        writeU32(self + 0x18u, 0u);
        writeU32(self + 0x28u, 0u);
        writeU32(self + 0x14u, 0u);
        writeU32(self + 0x20u, 0u);
        writeU32(self + 0x10u, 0u);
        writeU32(self + 0x24u, 0u);
        writeU32(self + 0x1cu, 0u);
        if ((flags & 1u) != 0u) {
            callVoid(0x0308e6d0u, self);
        }
    }
}

u32 hasConfiguredEntry_0310ef6c(u8* src) {
    botw::GuestLocal<std::array<u8, 8>> handle{};
    callVoid(0x0396bd98u, handle.ptr()->data());
    if (callS32(0x0396c2bcu, src, handle.ptr()->data(), guestPtr(0x10280e40u)) != 0) {
        botw::GuestLocal<botw::be<u32>> outVal{};
        *outVal.ptr() = 0u;
        if (callS32(0x0396c450u, handle.ptr()->data(), outVal.ptr(), guestPtr(0x10280e4cu)) != 0) {
            return 1u;
        }
    }
    return 0u;
}

u32 activateEntryIfNonEmpty_0312cf64(u8* self, u32 argA, u32 argB) {
    if (readU8(readPtr(self + 0x04u)) == readGuestU8(0x10263a00u)) {
        writeU8(self + 0x02u, 1u);
        return 0u;
    }
    if (readU8(self + 0x01u) == 0u) {
        callVoid(0x0312b910u, self, argA, argB, 0u, readU32(self + 0x11cu));
    }
    writeU8(self + 0x02u, 1u);
    writeU8(self + 0x03u, 0u);
    return 1u;
}

bool isWithinRadiusXZ_031535d4(f32 radius, const u8* self, const u8* targetPos, s32 useGlobal) {
    const f32 adjRadius = radius - readGuestF32(0x1028732cu);
    f32 refX = readF32(self + 0x58u);
    f32 refZ = readF32(self + 0x60u);
    const f32 maxDistSq = adjRadius * adjRadius;
    if (useGlobal != 0) {
        const u8* globalRef = readGuestPtr(0x1047c318u);
        refX = readF32(globalRef + 0xc0u);
        refZ = readF32(globalRef + 0xc8u);
    }
    const f32 dz = readF32(targetPos + 0x08u) - refZ;
    const f32 dx = readF32(targetPos + 0x00u) - refX;
    const f32 distSq = std::fmaf(dx, dx, dz * dz);
    return !(distSq > maxDistSq);
}

void loadIndexedTransform_03161518(const u8* table, u8* outMat, const u8* indices) {
    const s32 i0 = readS16(indices + 0x00u);
    u8* group = readPtr(table + 0x04u);
    if (static_cast<u32>(i0) < readU32(table + 0x00u)) {
        group += i0 * 8;
    }
    const s32 i1 = readS16(indices + 0x02u);
    u8* elem = readPtr(group + 0x04u);
    if (static_cast<u32>(i1) < readU32(group + 0x00u)) {
        elem += i1 * 40;
    }
    callVoid(0x02017754u, outMat, elem + 0x0cu);
    writeF32(outMat + 0x0cu, readF32(elem + 0x00u));
    writeF32(outMat + 0x1cu, readF32(elem + 0x04u));
    writeF32(outMat + 0x2cu, readF32(elem + 0x08u));
}

void resetAudioRequest_03165904(u8* self) {
    callVoid(0x037e6ed4u, self + 0x7cu);
    callVoid(0x037e6bb0u, self + 0x7cu, 0u);
    if (callS32(0x037e6128u, self + 0x7cu) != 0) {
        writeU32(self + 0xb4u, callU32(0x037e61a8u, self + 0x7cu));
        botw::GuestLocal<GuestSafeString> emptyName{};
        emptyName.ptr()->cstr = 0x10289448u;
        emptyName.ptr()->vtbl = kSafeStringVtblAddr;
        callVoid(0x030b0cb8u, self + 0xb8u, emptyName.ptr());
        callVoid(0x037efe0cu, readGuestPtr(0x1047c3c8u), self + 0xacu);
    }
}

void refreshEntryMetric_03170630(u8* self, u8* param) {
    u8* mgr = readGuestPtr(0x1046ce48u);
    if (param != nullptr && mgr != nullptr) {
        botw::GuestLocal<std::array<u8, 12>> tmp{};
        writeU8(tmp.ptr()->data() + 0x00u, 0u);
        writeU32(tmp.ptr()->data() + 0x04u, 0u);
        writeU8(tmp.ptr()->data() + 0x08u, 0u);
        callVoid(0x0317291cu, mgr, tmp.ptr()->data());
        const f32 metric = callF32(0x03170428u, self, tmp.ptr()->data());
        writeF32(self + 0x0cu, metric);
        callVoid(0x03173114u, mgr, self);
        callVoid(0x031f9d70u, tmp.ptr()->data(), 2u);
    }
}

u32 readGlobalVec3A_03191eb0(u8* outVec) { return readGlobalNodeVec3(outVec, 0x34u); }

u32 readGlobalVec3C_03191fc8(u8* outVec) { return readGlobalNodeVec3(outVec, 0x4cu); }

void advancePerCoreTimer_031dbc70(u8* self) {
    writeU32(self + 0x54cu, readU32(self + 0x54cu) + 1u);
    u8* mgr = readGuestPtr(0x1047c258u);
    const u32 coreId = callU32(kOSGetCoreIdAddr);
    const u32 slotIdx = readGuestU32(0x1054aba0u + coreId * 4u);
    u8* slotPtr = mgr + 0xc0u;
    if (slotIdx < 3u) {
        slotPtr += slotIdx * 4u;
    }
    const f32 step = readF32(self + 0x190u);
    const f32 scale = readF32(readPtr(slotPtr));
    const f32 cur = readF32(self + 0x550u);
    writeF32(self + 0x550u, std::fmaf(step, scale, cur));
}

void logFormatA_032cbf28(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7,
                         f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7, f64 f8) {
    dispatchVariadicLog(0x032ffd58u, self, fmt, a2, a3, a4, a5, a6, a7, f1, f2, f3, f4, f5, f6, f7,
                        f8);
}

void logFormatB_032f4a74(u8* self, const u8* fmt, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7,
                         f64 f1, f64 f2, f64 f3, f64 f4, f64 f5, f64 f6, f64 f7, f64 f8) {
    dispatchVariadicLog(0x032fff84u, self, fmt, a2, a3, a4, a5, a6, a7, f1, f2, f3, f4, f5, f6, f7,
                        f8);
}

void destroyRingBufferHolder_03304168(u8* self, u32 flags) {
    if (self != nullptr) {
        writeU32(self + 0x14u, 0x102acc04u);
        writeU32(self + 0x1cu, 0u);
        callVoid(0x0420cd64u, self + 0x20u, 0x10u, 0x80u, 0x03304100u, 0u, 0u);
        callVoid(0x0385a654u, self, 0u);
        if ((flags & 1u) != 0u) {
            callVoid(0x0308e6d0u, self);
        }
    }
}

bool trySendCommand22_0330ca28(u8* self) {
    bool ok = false;
    if (callS32(0x0370e3bcu, self, 0u, 0u) == 0) {
        botw::GuestLocal<std::array<botw::be<f32>, 2>> pair{};
        (*pair.ptr())[0] = readGuestF32(0x102ade74u);
        (*pair.ptr())[1] = readGuestF32(0x102ade78u);
        if (callS32(0x0370f324u, self, 0x16u, 0u, 0u, 0u, pair.ptr()->data(), 1u) != 0) {
            ok = true;
        }
    }
    return ok;
}

u32 checkHeightDrop_0331b8cc(u8* self, const u8* posData) {
    const f32 origY = readF32(posData + 0x1cu);
    botw::GuestLocal<std::array<botw::be<f32>, 3>> pos{};
    (*pos.ptr())[0] = readF32(posData + 0x0cu);
    (*pos.ptr())[1] = origY;
    (*pos.ptr())[2] = readF32(posData + 0x2cu);

    const s32 hit = callS32(0x0331b750u, self, pos.ptr()->data(), readGuestF32(0x1054dea0u),
                            readGuestF32(0x102aed64u));
    if (hit != 0 && !((origY - static_cast<f32>((*pos.ptr())[1])) > readGuestF32(0x102aee2cu))) {
        return 0u;
    }
    return 1u;
}

u8* constructDefaultPose_03332994(u8* self) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x28u);
        if (self == nullptr) {
            return nullptr;
        }
    }
    writeU8(self + 0x00u, 0u);
    writeU32(self + 0x04u, readGuestU32(0x10549de8u));
    writeU32(self + 0x08u, readGuestU32(0x10549decu));
    writeU32(self + 0x0cu, readGuestU32(0x10549df0u));
    writeU32(self + 0x10u, readGuestU32(0x10549dd0u));
    writeU32(self + 0x14u, readGuestU32(0x10549dd4u));
    writeU32(self + 0x18u, readGuestU32(0x10549dd8u));
    writeU32(self + 0x1cu, readGuestU32(0x10549dd0u));
    writeU32(self + 0x20u, readGuestU32(0x10549dd4u));
    writeU32(self + 0x24u, readGuestU32(0x10549dd8u));
    return self;
}

void resolveStringOrDefaultA_033a4628(u8* strObj, u8* outDst) {
    botw::GuestLocal<GuestSafeString> emptyStr{};
    emptyStr.ptr()->cstr = 0x10263a00u;
    emptyStr.ptr()->vtbl = kSafeStringVtblAddr;
    if (callS32(0x0339c5c4u, emptyStr.ptr(), strObj) == 0) {
        callVoid(0x033a4378u, strObj, outDst);
        return;
    }
    callVoid(0x033a4378u, emptyStr.ptr(), outDst);
}

void resolveStringOrDefaultB_033a4a58(u8* holder, u8* outDst) {
    botw::GuestLocal<GuestSafeString> emptyStr{};
    emptyStr.ptr()->cstr = 0x10263a00u;
    emptyStr.ptr()->vtbl = kSafeStringVtblAddr;
    if (callS32(0x0339c4b4u, emptyStr.ptr(), holder) == 0) {
        callVoid(0x033a4378u, holder + 0x04u, outDst);
        return;
    }
    callVoid(0x033a4378u, emptyStr.ptr(), outDst);
}

void enqueueCmd2_03424d34(u8* self) { pushQueuedCmd(self, 2u); }

void enqueueCmd3_03425090(u8* self) { pushQueuedCmd(self, 3u); }

u8* constructDerivedObj_034930b4(u8* self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    if (self == nullptr) {
        self = callPtr(0x0308e578u, 0x8cu);
        if (self == nullptr) {
            return nullptr;
        }
    }
    callVoid(0x0348f18cu, self, 0u, a2, a1, a3, a5, a4);
    writeU32(self + 0x0cu, 0x102ca374u);
    writeU32(self + 0x10u, 0x102ca3fcu);
    return self;
}

void updateDualEntries_034a6f24(u32 argA, u32 argB) {
    callVoid(0x037fed84u, readGuestPtr(0x1047c3d8u));
    callVoid(0x034a6e04u, argA, argB, 0u);
    callVoid(0x034a6e04u, argA, argB, 1u);
    callVoid(0x037fef40u, readGuestPtr(0x1047c3d8u), argB, 0u, 0u, 0u);
}

void releaseDualHandles_034bf948(u8* self) {
    u8* handleA = readPtr(self + 0xd0u);
    if (handleA != nullptr) {
        callVoid(0x037fd130u, readGuestPtr(0x1047c3d8u), handleA);
        writeU32(self + 0xd0u, 0u);
        writeU32(self + 0xd8u, 0u);
    }
    u8* handleB = readPtr(self + 0xd4u);
    if (handleB != nullptr) {
        callVoid(0x037fd130u, readGuestPtr(0x1047c3d8u), handleB);
        writeU32(self + 0xd4u, 0u);
        writeU32(self + 0xdcu, 0u);
    }
}

void lookupMapVec3A_034d3c28(u8* outVec, u8* map, const u8* keyPtr, const u8* defaultVec) {
    lookupMapVec3OrDefault(0x034d47c4u, outVec, map, keyPtr, defaultVec);
}

void lookupMapVec3B_034d3cb4(u8* outVec, u8* map, const u8* keyPtr, const u8* defaultVec) {
    lookupMapVec3OrDefault(0x034d4824u, outVec, map, keyPtr, defaultVec);
}

void removeNodeFromTreeLocked_034f69b0(u8* self, u8* node) {
    u8* lock = self + 0x2cu;
    callVoid(0x030bb668u, lock);
    u8* root = callPtr(0x034fa268u, self + 0xc0u, readPtr(self + 0xc0u), node + 0xc4u);
    writePtr(self + 0xc0u, root);
    if (root != nullptr) {
        writeU32(root + 0x08u, 1u);
    }
    callVoid(0x0308e808u, node + readU32(self + 0xbcu));
    writeU32(self + 0xb8u, readU32(self + 0xb8u) - 1u);
    callVoid(0x030bb69cu, lock);
}

void assignEntryFromTable_03533e40(u8* self, const u8* holder) {
    botw::GuestLocal<GuestSafeString> keyStr{};
    keyStr.ptr()->cstr = readGuestU32(0x1047012cu);
    keyStr.ptr()->vtbl = kSafeStringVtblAddr;
    callVoid(0x03548710u, self + 0x0cu, readU32(holder + 0x08u), keyStr.ptr(), 0u);

    u8* table = callPtr(0x03519568u);
    writeU32(self + 0x134u, readU32(table + 0x60u));
}

void updateFadeTimer_03548ec4(u8* self, s32 triggerFade) {
    if (triggerFade != 0) {
        callVoid(0x03bb60c8u, self + 0xecu, readGuestF32(0x102dfd68u),
                 readF32(readPtr(self + 0xe4u) + 0x110u));
        writeU32(self + 0xe0u, 3u);
        return;
    }
    if (readF32(self + 0xecu) == readF32(self + 0xf0u)) {
        callVoid(0x0354ef2cu, self, readGuestF32(0x102dfd6cu));
        callVoid(0x03548c60u, self);
    }
}

} // namespace ksys

BOTW_EXPORT(0x03992824, &ksys::ensureSubObjectInitialized_03992824);
BOTW_EXPORT(0x039a3de4, &ksys::registerNodeLocked_039a3de4);
BOTW_EXPORT(0x0310e7b4, &ksys::lookupEntryByName_0310e7b4);
BOTW_EXPORT(0x0323f0b0, &ksys::parseChannelConfig_0323f0b0);
BOTW_EXPORT(0x03314c44, &ksys::syncSystemEntryIfPresent_03314c44);
BOTW_EXPORT(0x033806a8, &ksys::copyLookupEntryToOutput_033806a8);
BOTW_EXPORT(0x0339fba8, &ksys::buildTransformAndDispatch_0339fba8);
BOTW_EXPORT(0x033a7b98, &ksys::constructBufferedSlots_033a7b98);
BOTW_EXPORT(0x033d3df8, &ksys::resetPreviewState_033d3df8);
BOTW_EXPORT(0x033ec450, &ksys::updateTagFlagBit_033ec450);
BOTW_EXPORT(0x034c9be0, &ksys::clearKeyMaskBit_034c9be0);
BOTW_EXPORT(0x035262ec, &ksys::initGlobalTimerConfig_035262ec);
BOTW_EXPORT(0x035861f8, &ksys::bindChannelHandles_035861f8);
BOTW_EXPORT(0x03589028, &ksys::dispatchAndReleaseResource_03589028);
BOTW_EXPORT(0x035f5398, &ksys::submitSceneRequest_035f5398);
BOTW_EXPORT(0x0369e974, &ksys::queryActiveSubNode_0369e974);
BOTW_EXPORT(0x036beb5c, &ksys::normalizeVec3D_036beb5c);
BOTW_EXPORT(0x037142fc, &ksys::initChildWorker_037142fc);
BOTW_EXPORT(0x03786f34, &ksys::sampleLutLinear15_03786f34);
BOTW_EXPORT(0x037b5514, &ksys::writeTypedByteField3_037b5514);
BOTW_EXPORT(0x038de418, &ksys::createNodeFromDesc_038de418);
BOTW_EXPORT(0x038e439c, &ksys::releaseNodeLocked_038e439c);
BOTW_EXPORT(0x039469a4, &ksys::dispatchIndexedHandler_039469a4);
BOTW_EXPORT(0x0310deb8, &ksys::constructSlotTracker_0310deb8);
BOTW_EXPORT(0x0310dfd8, &ksys::destroySlotTracker_0310dfd8);
BOTW_EXPORT(0x0310ef6c, &ksys::hasConfiguredEntry_0310ef6c);
BOTW_EXPORT(0x0312cf64, &ksys::activateEntryIfNonEmpty_0312cf64);
BOTW_EXPORT(0x031535d4, &ksys::isWithinRadiusXZ_031535d4);
BOTW_EXPORT(0x03161518, &ksys::loadIndexedTransform_03161518);
BOTW_EXPORT(0x03165904, &ksys::resetAudioRequest_03165904);
BOTW_EXPORT(0x03170630, &ksys::refreshEntryMetric_03170630);
BOTW_EXPORT(0x03191eb0, &ksys::readGlobalVec3A_03191eb0);
BOTW_EXPORT(0x03191fc8, &ksys::readGlobalVec3C_03191fc8);
BOTW_EXPORT(0x031dbc70, &ksys::advancePerCoreTimer_031dbc70);
BOTW_EXPORT(0x032cbf28, &ksys::logFormatA_032cbf28);
BOTW_EXPORT(0x032f4a74, &ksys::logFormatB_032f4a74);
BOTW_EXPORT(0x03304168, &ksys::destroyRingBufferHolder_03304168);
BOTW_EXPORT(0x0330ca28, &ksys::trySendCommand22_0330ca28);
BOTW_EXPORT(0x0331b8cc, &ksys::checkHeightDrop_0331b8cc);
BOTW_EXPORT(0x03332994, &ksys::constructDefaultPose_03332994);
BOTW_EXPORT(0x033a4628, &ksys::resolveStringOrDefaultA_033a4628);
BOTW_EXPORT(0x033a4a58, &ksys::resolveStringOrDefaultB_033a4a58);
BOTW_EXPORT(0x03424d34, &ksys::enqueueCmd2_03424d34);
BOTW_EXPORT(0x03425090, &ksys::enqueueCmd3_03425090);
BOTW_EXPORT(0x034930b4, &ksys::constructDerivedObj_034930b4);
BOTW_EXPORT(0x034a6f24, &ksys::updateDualEntries_034a6f24);
BOTW_EXPORT(0x034bf948, &ksys::releaseDualHandles_034bf948);
BOTW_EXPORT(0x034d3c28, &ksys::lookupMapVec3A_034d3c28);
BOTW_EXPORT(0x034d3cb4, &ksys::lookupMapVec3B_034d3cb4);
BOTW_EXPORT(0x034f69b0, &ksys::removeNodeFromTreeLocked_034f69b0);
BOTW_EXPORT(0x03533e40, &ksys::assignEntryFromTable_03533e40);
BOTW_EXPORT(0x03548ec4, &ksys::updateFadeTimer_03548ec4);
