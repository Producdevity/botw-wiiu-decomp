#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstdint>
#include <cstring>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_0380107c {

constexpr u32 kFnAlloc = 0x0308e578u;
constexpr u32 kFnAllocHeap = 0x0308e5a0u;
constexpr u32 kFnPtrArraySetBuffer = 0x0308ea24u;
constexpr u32 kFnDisposerCtor = 0x030a594cu;
constexpr u32 kFnAssureFixedStringTerm = 0x030b0fbcu;
constexpr u32 kFnMutexCtor = 0x030bb49cu;
constexpr u32 kFnCriticalSectionCtor = 0x030bb6a4u;
constexpr u32 kFnSubSysACtor = 0x034b5b28u;
constexpr u32 kFnSubSysAInit = 0x034b5eccu;
constexpr u32 kFnCreateGroupHandler0 = 0x034b9f20u;
constexpr u32 kFnSubSysBCtor = 0x034c6cd0u;
constexpr u32 kFnCreateGroupHandler1 = 0x034cfda0u;
constexpr u32 kFnFactory5SubCtor = 0x034d2124u;
constexpr u32 kFnFactory6SubBaseCtor = 0x037e591cu;
constexpr u32 kFnRegisterFactory = 0x037fbbf4u;
constexpr u32 kFnFactory4SubCtor = 0x0380b104u;
constexpr u32 kFnFactory3SubCtor = 0x0381bbf4u;
constexpr u32 kFnFactory7SubCtor = 0x038d3e30u;
constexpr u32 kFnFactory2SubCtor = 0x038d4df4u;
constexpr u32 kFnFactory1SubCtor = 0x038d97c8u;
constexpr u32 kFnSubSysCInit = 0x038dd474u;
constexpr u32 kFnSubSysCCtor = 0x038dd500u;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;
constexpr u32 kFnZeroMem = 0x04211384u;

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kFixedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kEmptyCharAddr = 0x10263a00u;

constexpr u32 kFactoryBase1Vtbl4c = 0x1027a5dcu;
constexpr u32 kFactoryBase1Vtbl1c = 0x1027a614u;
constexpr u32 kFactoryBase2Vtbl4c = 0x1027a624u;
constexpr u32 kFactoryBase2Vtbl1c = 0x1027a664u;

constexpr u32 kSubObjVtblAddr = 0x103208e8u;
constexpr u32 kFixedStr64MidVtblAddr = 0x103208f8u;
constexpr u32 kFixedStr64FinalVtblAddr = 0x10320928u;
constexpr u32 kFixedStr32MidVtblAddr = 0x10320960u;
constexpr u32 kFixedStr32FinalVtblAddr = 0x10320990u;
constexpr u32 kFactoryBase3Vtbl1c = 0x103209d8u;
constexpr u32 kFactoryBase3Vtbl4c = 0x10320bb8u;
constexpr u32 kPhysicsSystemVtblAddr = 0x10321028u;

constexpr u32 kFactory6SubVtbl00 = 0x10333730u;
constexpr u32 kFactory6SubVtbl18 = 0x103337a0u;

constexpr u32 kConstFloat0F30Addr = 0x10320f30u;
constexpr u32 kConstFloatVecAYAddr = 0x10320f34u;
constexpr u32 kConstFloatVecBYAddr = 0x10320f38u;
constexpr u32 kConstFloatParamAAddr = 0x10320f3cu;
constexpr u32 kConstFloatOneAddr = 0x10320f40u;
constexpr u32 kConstFloatColor0Addr = 0x10320f44u;
constexpr u32 kConstFloatColor3Addr = 0x10320f48u;
constexpr u32 kStrDefaultSubNameAddr = 0x10320f4cu;
constexpr u32 kConstFloatFactory4Addr = 0x10320f98u;
constexpr u32 kConstFloatFactory5Addr = 0x10320f9cu;

constexpr u32 kZeroVec3GlobalAddr = 0x10549dd0u;
constexpr u32 kDefaultSubVec4Addr = 0x1054a51cu;

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8* offsetGuestPtr(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* offsetGuestPtr(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline u8* readPtr(const u8* ptr) {
    botw::gptr<u8> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u8*>(val);
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU32(u8* ptr, u32 val) {
    const botw::be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writePtr(u8* ptr, const u8* val) { writeU32(ptr, botw::host_to_guest(val)); }

inline u8 readGuestU8(u32 addr) { return readU8(guestPtr(addr)); }
inline u32 readGuestU32(u32 addr) { return readU32(guestPtr(addr)); }

inline void assureSafeStringTerm(u8* safeStr) {
    const u32 vtbl = readU32(offsetGuestPtr(safeStr, 4u));
    botw::abi::call<void>(readU32(guestPtr(vtbl + 0x1cu)), safeStr);
}

inline s32 boundedStrlen(const u8* cstr, u8 nulChar) {
    s32 len = 0;
    const u8* cursor = cstr;
    while (readU8(cursor) != nulChar) {
        ++len;
        cursor = offsetGuestPtr(cursor, 1u);
        if (len > 0x80000) {
            return 0;
        }
    }
    return len;
}

inline void initFixedPtrArray2(u8* arr) {
    writeU32(offsetGuestPtr(arr, 4u), 0u);
    writeU32(arr, 0u);
    writeU32(offsetGuestPtr(arr, 8u), 0u);
    botw::abi::call<void>(kFnPtrArraySetBuffer, arr, 2u, offsetGuestPtr(arr, 0x0cu));
}

inline void pushPtrArray(u8* arr, u8* elem) {
    const s32 count = readS32(arr);
    const s32 cap = readS32(offsetGuestPtr(arr, 4u));
    if (count < cap) {
        u8* buf = readPtr(offsetGuestPtr(arr, 8u));
        writePtr(offsetGuestPtr(buf, static_cast<u32>(count) * 4u), elem);
        writeU32(arr, static_cast<u32>(readS32(arr) + 1));
    }
}

inline void initFactoryBase(u8* factory, u32 floatBits, u32 sizeParam, u32 vtbl4c, u32 vtbl1c) {
    writeU32(offsetGuestPtr(factory, 4u), 0u);
    writePtr(offsetGuestPtr(factory, 8u), factory);
    writeU32(factory, 0u);
    writeU32(offsetGuestPtr(factory, 0x0cu), 0u);
    botw::abi::call<void>(kFnDisposerCtor, offsetGuestPtr(factory, 0x10u));

    writeU32(offsetGuestPtr(factory, 0x4cu), kFactoryBase1Vtbl4c);
    writeU32(offsetGuestPtr(factory, 0x1cu), kFactoryBase1Vtbl1c);

    u8* nameStr = offsetGuestPtr(factory, 0x20u);
    writeU32(offsetGuestPtr(nameStr, 4u), kSafeStringVtblAddr);
    writePtr(nameStr, offsetGuestPtr(nameStr, 0x0cu));
    writeU32(offsetGuestPtr(nameStr, 8u), 0x20u);
    writeU32(offsetGuestPtr(nameStr, 4u), kFixedSafeStringVtblAddr);
    botw::abi::call<void>(kFnAssureFixedStringTerm, nameStr);
    writeU32(offsetGuestPtr(nameStr, 4u), kFixedStr32MidVtblAddr);
    writeU8(readPtr(nameStr), readGuestU8(kEmptyCharAddr));
    writeU32(offsetGuestPtr(nameStr, 4u), kFixedStr32FinalVtblAddr);

    writeU32(offsetGuestPtr(factory, 0x4cu), kFactoryBase2Vtbl4c);
    writeU32(offsetGuestPtr(factory, 0x1cu), kFactoryBase2Vtbl1c);

    writeU32(offsetGuestPtr(factory, 0x4cu), kFactoryBase3Vtbl4c);
    writeU32(offsetGuestPtr(factory, 0x50u), floatBits);
    writeU32(offsetGuestPtr(factory, 0x54u), sizeParam);
    writeU32(offsetGuestPtr(factory, 0x1cu), kFactoryBase3Vtbl1c);

    writeU32(offsetGuestPtr(factory, 0x4cu), vtbl4c);
    writeU32(offsetGuestPtr(factory, 0x1cu), vtbl1c);
}

inline void registerFactory(u8* factory, u32 extStrAddr) {
    botw::GuestLocal<std::array<botw::be<u32>, 2>> extStr{};
    (*extStr)[0] = extStrAddr;
    (*extStr)[1] = kSafeStringVtblAddr;
    botw::abi::call<void>(kFnRegisterFactory, factory, extStr.ptr());
}

inline void createAndRegisterFactory(u8* heap, u32 allocSize, u32 floatBits, u32 sizeParam,
                                     u32 vtbl4c, u32 vtbl1c, u32 subCtorAddr, u32 extStrAddr) {
    u8* factory = botw::abi::call<u8*>(kFnAllocHeap, allocSize, heap, 4u);
    if (factory != nullptr) {
        initFactoryBase(factory, floatBits, sizeParam, vtbl4c, vtbl1c);
        botw::abi::call<void>(subCtorAddr, offsetGuestPtr(factory, 0x58u));
    }
    registerFactory(factory, extStrAddr);
}

} // namespace detail_0380107c
#endif

u8* physicsSystemCtor_037fca68(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0380107c;

    if (self == nullptr) {
        self = botw::abi::call<u8*>(kFnAlloc, 0x2e0u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    writeU32(self, kPhysicsSystemVtblAddr);

    initFixedPtrArray2(offsetGuestPtr(self, 0x14u));

    const u32 f31Bits = readGuestU32(kConstFloat0F30Addr);
    writeU32(offsetGuestPtr(self, 0x30u), f31Bits);
    writeU32(offsetGuestPtr(self, 0x2cu), readGuestU32(kConstFloatVecAYAddr));
    writeU32(offsetGuestPtr(self, 0x28u), f31Bits);

    writeU32(offsetGuestPtr(self, 0x3cu), f31Bits);
    writeU32(offsetGuestPtr(self, 0x38u), readGuestU32(kConstFloatVecBYAddr));
    writeU32(offsetGuestPtr(self, 0x34u), f31Bits);

    const u32 f13Bits = readGuestU32(kConstFloatParamAAddr);
    const u32 f12Bits = readGuestU32(kConstFloatOneAddr);
    writeU8(offsetGuestPtr(self, 0x40u), 0u);
    writeU8(offsetGuestPtr(self, 0x41u), 0u);
    writeU8(offsetGuestPtr(self, 0x42u), 0u);
    writeU32(offsetGuestPtr(self, 0x44u), f13Bits);
    writeU32(offsetGuestPtr(self, 0x48u), f13Bits);
    writeU32(offsetGuestPtr(self, 0x4cu), f12Bits);
    writeU32(offsetGuestPtr(self, 0x50u), f13Bits);
    writeU32(offsetGuestPtr(self, 0x54u), f12Bits);
    writeU32(offsetGuestPtr(self, 0x58u), 0u);
    writeU32(offsetGuestPtr(self, 0x5cu), 0u);
    writeU32(offsetGuestPtr(self, 0x60u), 0u);
    writeU32(offsetGuestPtr(self, 0x64u), 0u);

    writeU32(offsetGuestPtr(self, 0x68u), 0u);
    writeU32(offsetGuestPtr(self, 0x6cu), 0u);
    writeU32(offsetGuestPtr(self, 0x70u), 0u);

    botw::abi::call<void>(kFnMutexCtor, offsetGuestPtr(self, 0x74u));

    writeU32(offsetGuestPtr(self, 0xb0u), 0u);
    writeU32(offsetGuestPtr(self, 0xb4u), 0u);
    writeU32(offsetGuestPtr(self, 0xb8u), 0u);
    writeU32(offsetGuestPtr(self, 0xbcu), 0u);

    initFixedPtrArray2(offsetGuestPtr(self, 0xc0u));
    initFixedPtrArray2(offsetGuestPtr(self, 0xd4u));

    for (u32 off = 0xe8u; off <= 0x124u; off += 4u) {
        writeU32(offsetGuestPtr(self, off), 0u);
    }

    botw::GuestLocal<std::array<botw::be<u32>, 2>> srcStrStorage{};
    (*srcStrStorage)[0] = kStrDefaultSubNameAddr;
    (*srcStrStorage)[1] = kSafeStringVtblAddr;
    u8* srcStr = reinterpret_cast<u8*>(srcStrStorage.ptr());

    u8* sub = offsetGuestPtr(self, 0x128u);
    writeU32(sub, 0u);
    writeU32(offsetGuestPtr(sub, 0x7cu), kSubObjVtblAddr);

    u8* fixedStr = offsetGuestPtr(sub, 4u);
    writeU32(offsetGuestPtr(fixedStr, 4u), kSafeStringVtblAddr);
    writePtr(fixedStr, offsetGuestPtr(fixedStr, 0x0cu));
    writeU32(offsetGuestPtr(fixedStr, 8u), 0x40u);
    writeU32(offsetGuestPtr(fixedStr, 4u), kFixedSafeStringVtblAddr);
    botw::abi::call<void>(kFnAssureFixedStringTerm, fixedStr);
    writeU32(offsetGuestPtr(fixedStr, 4u), kFixedStr64MidVtblAddr);

    u8* dstBuf = readPtr(fixedStr);
    assureSafeStringTerm(srcStr);
    u8* srcBuf = readPtr(srcStr);
    if (dstBuf != srcBuf) {
        assureSafeStringTerm(srcStr);
        const u8* scan = readPtr(srcStr);
        const u8 nulChar = readGuestU8(kEmptyCharAddr);
        s32 len = boundedStrlen(scan, nulChar);
        const s32 bufSize = readS32(offsetGuestPtr(fixedStr, 8u));
        if (len >= bufSize) {
            len = bufSize - 1;
        }
        botw::abi::call<void>(kFnOSBlockMove, dstBuf, srcBuf, static_cast<u32>(len), 0u);
        writeU8(offsetGuestPtr(dstBuf, static_cast<u32>(len)), nulChar);
    }
    writeU32(offsetGuestPtr(fixedStr, 4u), kFixedStr64FinalVtblAddr);

    writeU32(offsetGuestPtr(sub, 0x50u), readGuestU32(kDefaultSubVec4Addr));
    writeU32(offsetGuestPtr(sub, 0x54u), readGuestU32(kDefaultSubVec4Addr + 4u));
    writeU32(offsetGuestPtr(sub, 0x58u), readGuestU32(kDefaultSubVec4Addr + 8u));
    writeU32(offsetGuestPtr(sub, 0x5cu), readGuestU32(kDefaultSubVec4Addr + 12u));

    const u32 c0Bits = readGuestU32(kConstFloatColor0Addr);
    const u32 c3Bits = readGuestU32(kConstFloatColor3Addr);
    writeU32(offsetGuestPtr(sub, 0x60u), c0Bits);
    writeU32(offsetGuestPtr(sub, 0x64u), c0Bits);
    writeU32(offsetGuestPtr(sub, 0x68u), c0Bits);
    writeU32(offsetGuestPtr(sub, 0x6cu), c3Bits);
    writeU8(offsetGuestPtr(sub, 0x70u), 1u);
    writeU8(offsetGuestPtr(sub, 0x71u), 1u);
    writeU32(offsetGuestPtr(sub, 0x74u), 0u);
    writeU32(offsetGuestPtr(sub, 0x78u), 0u);

    writeU32(offsetGuestPtr(self, 0x1a8u), 0u);
    botw::abi::call<void>(kFnCriticalSectionCtor, offsetGuestPtr(self, 0x1acu));

    writeU32(offsetGuestPtr(self, 0x1e8u), 0u);
    writeU32(offsetGuestPtr(self, 0x1ecu), 0u);
    writeU32(offsetGuestPtr(self, 0x1f0u), 0u);

    botw::abi::call<void>(kFnZeroMem, offsetGuestPtr(self, 0x1f4u), 0x20u);
    botw::abi::call<void>(kFnZeroMem, offsetGuestPtr(self, 0x214u), 0x10u);

    writeU32(offsetGuestPtr(self, 0x224u), 0u);
    writeU32(offsetGuestPtr(self, 0x228u), 0u);
    writeU32(offsetGuestPtr(self, 0x22cu), 1u);

    u8* pool = offsetGuestPtr(self, 0x230u);
    writeU32(pool, 0u);
    writeU32(offsetGuestPtr(pool, 4u), 0u);
    writeU32(offsetGuestPtr(pool, 8u), 0u);
    writeU32(offsetGuestPtr(pool, 0x0cu), 0u);
    writeU32(offsetGuestPtr(pool, 0x10u), 0u);

    u8* nodes = offsetGuestPtr(pool, 0x14u);
    writePtr(offsetGuestPtr(pool, 0x0cu), nodes);
    for (u32 i = 0u; i < 9u; ++i) {
        writePtr(offsetGuestPtr(nodes, i * 8u), offsetGuestPtr(nodes, (i + 1u) * 8u));
    }
    writeU32(offsetGuestPtr(nodes, 72u), 0u);
    writePtr(offsetGuestPtr(pool, 0x10u), nodes);
    botw::abi::call<void>(kFnPtrArraySetBuffer, pool, 10u, offsetGuestPtr(nodes, 80u));

    writeU32(offsetGuestPtr(self, 0x2d4u), readGuestU32(kZeroVec3GlobalAddr));
    writeU32(offsetGuestPtr(self, 0x2d8u), readGuestU32(kZeroVec3GlobalAddr + 4u));
    writeU32(offsetGuestPtr(self, 0x2dcu), readGuestU32(kZeroVec3GlobalAddr + 8u));

    for (u32 off = 0x2bcu; off <= 0x2d0u; off += 4u) {
        writeU32(offsetGuestPtr(self, off), 0u);
    }

    return self;
#else
    return self;
#endif
}

void physicsSystemInitFactories_037fdcd8(u8* self, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0380107c;

    const u32 f31Bits = readGuestU32(kConstFloatOneAddr);

    createAndRegisterFactory(heap, 0x6cu, f31Bits, 0x400u, 0x10320c08u, 0x10320a38u,
                             kFnFactory1SubCtor, 0x10320fa8u);
    createAndRegisterFactory(heap, 0x6cu, f31Bits, 0x400u, 0x10320c58u, 0x10320a48u,
                             kFnFactory2SubCtor, 0x10320fb0u);
    createAndRegisterFactory(heap, 0x3dcu, f31Bits, 0x100000u, 0x10320ca8u, 0x10320a58u,
                             kFnFactory3SubCtor, 0x10320fa0u);
    createAndRegisterFactory(heap, 0x110u, readGuestU32(kConstFloatFactory4Addr), 0x2800u,
                             0x10320cf8u, 0x10320a68u, kFnFactory4SubCtor, 0x10320fb8u);
    createAndRegisterFactory(heap, 0x140u, readGuestU32(kConstFloatFactory5Addr), 0x40000u,
                             0x10320d48u, 0x10320a78u, kFnFactory5SubCtor, 0x10320fc0u);

    {
        u8* factory = botw::abi::call<u8*>(kFnAllocHeap, 0x80u, heap, 4u);
        if (factory != nullptr) {
            initFactoryBase(factory, f31Bits, 0x800u, 0x10320d98u, 0x10320a88u);
            u8* sub = offsetGuestPtr(factory, 0x58u);
            botw::abi::call<void>(kFnFactory6SubBaseCtor, sub);
            writeU32(offsetGuestPtr(sub, 0x20u), 0u);
            writeU32(offsetGuestPtr(sub, 0x24u), 0u);
            writeU32(offsetGuestPtr(sub, 0x18u), kFactory6SubVtbl18);
            writeU32(sub, kFactory6SubVtbl00);
        }
        registerFactory(factory, 0x10320fc8u);
    }

    createAndRegisterFactory(heap, 0x80u, f31Bits, 0x4000u, 0x10320de8u, 0x10320a98u,
                             kFnFactory7SubCtor, 0x10320fd0u);

    u8* group0 = botw::abi::call<u8*>(kFnCreateGroupHandler0, 0u, 0x14u, heap);
    writePtr(offsetGuestPtr(self, 0xb8u), group0);

    u8* group1 = botw::abi::call<u8*>(kFnCreateGroupHandler1, 0x37u, heap);
    writePtr(offsetGuestPtr(self, 0xbcu), group1);

    u8* groupArray = offsetGuestPtr(self, 0xc0u);
    pushPtrArray(groupArray, readPtr(offsetGuestPtr(self, 0xb8u)));
    pushPtrArray(groupArray, readPtr(offsetGuestPtr(self, 0xbcu)));

    u8* sysA = botw::abi::call<u8*>(kFnAllocHeap, 0x510u, heap, 4u);
    if (sysA != nullptr) {
        sysA = botw::abi::call<u8*>(kFnSubSysACtor, sysA);
    }
    writePtr(offsetGuestPtr(self, 0xe8u), sysA);
    if (sysA != nullptr) {
        botw::abi::call<void>(kFnSubSysAInit, sysA, heap);
    }

    u8* sysB = botw::abi::call<u8*>(kFnAllocHeap, 0x195dcu, heap, 4u);
    if (sysB != nullptr) {
        sysB = botw::abi::call<u8*>(kFnSubSysBCtor, sysB);
    }
    writePtr(offsetGuestPtr(self, 0x104u), sysB);

    u8* sysC = botw::abi::call<u8*>(kFnAllocHeap, 0x9194u, heap, 4u);
    if (sysC != nullptr) {
        sysC = botw::abi::call<u8*>(kFnSubSysCCtor, sysC);
    }
    writePtr(offsetGuestPtr(self, 0x100u), sysC);

    botw::abi::call<void>(
        kFnSubSysCInit, sysC, readPtr(offsetGuestPtr(self, 0x118u)),
        readPtr(offsetGuestPtr(self, 0xb8u)), readPtr(offsetGuestPtr(self, 0xbcu)),
        readPtr(offsetGuestPtr(self, 0x104u)), readPtr(offsetGuestPtr(self, 0xe8u)));
#else
    static_cast<void>(self);
    static_cast<void>(heap);
#endif
}

} // namespace ksys

BOTW_EXPORT(0x037fca68, &ksys::physicsSystemCtor_037fca68);
BOTW_EXPORT(0x037fdcd8, &ksys::physicsSystemInitFactories_037fdcd8);
