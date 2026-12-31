#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_ksysUnit036fab40 {

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kEmptyCStrAddr = 0x10263a00u;

constexpr u32 kFnOSBlockMove = 0x04004fd0u;
constexpr u32 kFnZeroMemory = 0x04211384u;
constexpr u32 kFnConstructArray = 0x0420cbd8u;

inline u8* offsetPtr(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline const u8* offsetPtr(const u8* base, s32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

inline void writeF32(u8* ptr, f32 value) { writeU32(ptr, std::bit_cast<u32>(value)); }

inline u8 readGlobalU8(u32 addr) { return readU8(botw::guest_to_host<const u8>(addr)); }

inline u32 readGlobalU32(u32 addr) { return readU32(botw::guest_to_host<const u8>(addr)); }

inline f32 readGlobalF32(u32 addr) { return readF32(botw::guest_to_host<const u8>(addr)); }

inline u8* readGuestPtr(const u8* ptr) { return botw::guest_to_host<u8>(readU32(ptr)); }

inline u8* readGlobalPtr(u32 addr) { return botw::guest_to_host<u8>(readGlobalU32(addr)); }

template <typename R, typename... Args>
inline R vcallAt(const u8* obj, s32 vptrOff, s32 slotOff, Args&&... args) {
    const u32 vtbl = readU32(offsetPtr(obj, vptrOff));
    const u32 fnAddr = readGlobalU32(vtbl + static_cast<u32>(slotOff));
    return botw::abi::call<R>(fnAddr, const_cast<u8*>(obj), std::forward<Args>(args)...);
}

inline s32 calcSafeStrLen(const u8* str, u8 nul) {
    if (readU8(str) == nul)
        return 0;
    s32 len = 0;
    while (true) {
        ++len;
        if (len > 0x80000)
            return 0;
        str = offsetPtr(str, 1);
        if (readU8(str) == nul)
            return len;
    }
}

inline void initEmptyFixedSafeString256(u8* dst, u8 nul) {
    writeU32(offsetPtr(dst, 4), kSafeStringVtblAddr);
    writeU32(dst, botw::host_to_guest(offsetPtr(dst, 12)));
    writeU32(offsetPtr(dst, 4), kBufferedSafeStringVtblAddr);
    writeU32(offsetPtr(dst, 8), 0x100u);
    botw::abi::call<void>(0x030b0fbcu, dst);
    writeU32(offsetPtr(dst, 4), 0x10309bdcu);
    writeU8(readGuestPtr(dst), nul);
    writeU32(offsetPtr(dst, 4), 0x10309c0cu);
}

inline f32 invSqrtTerrain(f32 x, f32 halfConst, f32 threeConst) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estF = static_cast<f32>(est);
    const f32 estSq = estF * estF;
    const f32 halfEst = estF * halfConst;
    const f32 refined = std::fmaf(-estSq, x, threeConst);
    return refined * halfEst;
}

} // namespace detail_ksysUnit036fab40
#endif

u8* constructTerrainMgr_036f23e0(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit036fab40;

    if (self == nullptr) {
        self = botw::abi::call<u8*>(0x0308e578u, 0x948u);
        if (self == nullptr)
            return nullptr;
    }

    botw::abi::call<void>(0x030a594cu, self);
    botw::abi::call<void>(0x035c9344u, offsetPtr(self, 0x10));

    writeU32(offsetPtr(self, 0x2c0), 0u);
    writeU32(offsetPtr(self, 0x294), 0u);
    writeU32(offsetPtr(self, 0x2a4), readGlobalU32(0x10309f88u));
    writeU32(offsetPtr(self, 0x2a8), readGlobalU32(0x10309f8cu));
    writeU32(offsetPtr(self, 0x29c), 0u);
    writeU32(offsetPtr(self, 0x2c4), 0u);
    writeU32(offsetPtr(self, 0x290), 0u);
    writeU32(offsetPtr(self, 0x2bc), 0u);
    writeU32(offsetPtr(self, 0x0c), 0x1030a130u);
    writeU32(offsetPtr(self, 0x2a0), 0u);
    writeU32(offsetPtr(self, 0x2b0), 0u);
    writeU32(offsetPtr(self, 0x28), 0x1030a190u);
    writeU32(offsetPtr(self, 0x2c), 0x1030a120u);
    writeU32(offsetPtr(self, 0x2b8), 0u);
    writeU32(offsetPtr(self, 0x2c8), 0u);
    writeU32(offsetPtr(self, 0x298), 0u);
    writeU32(offsetPtr(self, 0x2ac), 0u);
    writeU32(offsetPtr(self, 0x2b4), 0u);

    botw::abi::call<void>(kFnZeroMemory, offsetPtr(self, 0x2cc), 0x40u);

    const f32 oneConst = readGlobalF32(0x10309f94u);
    writeU32(offsetPtr(self, 0x31c), 0u);
    writeU8(offsetPtr(self, 0x320), 3u);
    writeU8(offsetPtr(self, 0x321), 0u);
    writeU8(offsetPtr(self, 0x327), 5u);
    writeU8(offsetPtr(self, 0x325), 6u);
    writeU32(offsetPtr(self, 0x314), 0x100u);
    writeU32(offsetPtr(self, 0x30c), readGlobalU32(0x10309f90u));
    writeU8(offsetPtr(self, 0x328), 0xffu);
    writeU8(offsetPtr(self, 0x323), 8u);
    writeF32(offsetPtr(self, 0x310), oneConst);
    writeU8(offsetPtr(self, 0x329), 2u);
    writeU8(offsetPtr(self, 0x326), 3u);
    writeU32(offsetPtr(self, 0x318), 0u);
    writeU8(offsetPtr(self, 0x324), 5u);
    writeU8(offsetPtr(self, 0x322), 0u);

    botw::abi::call<void>(kFnZeroMemory, offsetPtr(self, 0x32a), 2u);

    const u32 c9f9c = readGlobalU32(0x10309f9cu);
    writeU32(offsetPtr(self, 0x330), c9f9c);
    writeU32(offsetPtr(self, 0x344), readGlobalU32(0x10309fa8u));
    writeU32(offsetPtr(self, 0x338), c9f9c);
    writeU32(offsetPtr(self, 0x348), readGlobalU32(0x10309facu));
    writeU32(offsetPtr(self, 0x340), readGlobalU32(0x10309fa4u));
    writeU32(offsetPtr(self, 0x334), readGlobalU32(0x10309fa0u));
    writeF32(offsetPtr(self, 0x33c), oneConst);
    writeU32(offsetPtr(self, 0x32c), readGlobalU32(0x10309f98u));

    botw::abi::call<void>(kFnZeroMemory, offsetPtr(self, 0x34c), 0x10u);

    writeU32(offsetPtr(self, 0x360), 0u);
    writeU32(offsetPtr(self, 0x35c), 0u);
    writeU32(offsetPtr(self, 0x364), 0u);

    u8* const subObj = offsetPtr(self, 0x368);
    writeU32(subObj, 0x10309bb8u);
    writeU32(offsetPtr(subObj, 4), kSafeStringVtblAddr);
    writeU8(offsetPtr(subObj, 0x11), 0u);
    writeU8(offsetPtr(subObj, 0x10), 0u);
    writeU32(offsetPtr(subObj, 0x08), 0u);
    writeU8(offsetPtr(subObj, 0x0c), 0u);
    writeU32(offsetPtr(subObj, 0x14), 0u);
    writeU32(offsetPtr(subObj, 0x18), 0u);
    writeU8(offsetPtr(subObj, 0x0f), 0u);
    writeU8(offsetPtr(subObj, 0x0e), 0u);
    writeU8(offsetPtr(subObj, 0x0d), 0u);
    writeU32(offsetPtr(subObj, 0x1c), 0u);

    botw::GuestLocal<std::array<u8, 8>> defaultStrLocal;
    u8* const defaultStr = defaultStrLocal.ptr()->data();
    writeU32(defaultStr, 0x10309bb8u);
    writeU32(offsetPtr(defaultStr, 4), kSafeStringVtblAddr);

    u8* const fixed512 = offsetPtr(subObj, 0x20);
    writeU32(offsetPtr(fixed512, 4), kSafeStringVtblAddr);
    writeU32(fixed512, botw::host_to_guest(offsetPtr(fixed512, 12)));
    writeU32(offsetPtr(fixed512, 4), kBufferedSafeStringVtblAddr);
    writeU32(offsetPtr(fixed512, 8), 0x200u);
    botw::abi::call<void>(0x030b0fbcu, fixed512);
    writeU32(offsetPtr(fixed512, 4), 0x10309dc4u);

    u8* const dstTop = readGuestPtr(fixed512);
    vcallAt<void>(defaultStr, 4, 28);
    u8* const srcTop = readGuestPtr(defaultStr);
    if (dstTop != srcTop) {
        vcallAt<void>(defaultStr, 4, 28);
        const u8 nul = readGlobalU8(kEmptyCStrAddr);
        s32 copyLen = calcSafeStrLen(readGuestPtr(defaultStr), nul);
        const s32 cap = readS32(offsetPtr(fixed512, 8));
        if (copyLen >= cap)
            copyLen = cap - 1;
        botw::abi::call<void>(kFnOSBlockMove, dstTop, srcTop, static_cast<u32>(copyLen), 0u);
        writeU8(offsetPtr(dstTop, copyLen), nul);
    }
    writeU32(offsetPtr(fixed512, 4), 0x10309df4u);

    const u8 nul = readGlobalU8(kEmptyCStrAddr);
    initEmptyFixedSafeString256(offsetPtr(self, 0x604), nul);
    initEmptyFixedSafeString256(offsetPtr(self, 0x710), nul);
    initEmptyFixedSafeString256(offsetPtr(self, 0x81c), nul);

    writeU32(offsetPtr(self, 0x940), 0u);
    writeU32(offsetPtr(self, 0x930), 0u);
    writeU32(offsetPtr(self, 0x928), readGlobalU32(0x10309fb0u));
    writeU32(offsetPtr(self, 0x938), readGlobalU32(0x10309fb8u));
    writeU32(offsetPtr(self, 0x93c), readGlobalU32(0x10309fbcu));
    writeU32(offsetPtr(self, 0x92c), readGlobalU32(0x10309fb4u));
    writeU32(offsetPtr(self, 0x944), 0u);

    botw::abi::call<void>(0x036f22c4u, self);

    const u32 zeroBits = readGlobalU32(0x10309fc4u);
    const f32 zeroConst = std::bit_cast<f32>(zeroBits);
    const f32 halfConst = readGlobalF32(0x10309fc8u);
    writeU8(offsetPtr(self, 0x32b), 3u);
    writeU8(offsetPtr(self, 0x32a), 0xffu);
    writeU32(offsetPtr(self, 0x34c), zeroBits);
    writeU32(offsetPtr(self, 0x350), readGlobalU32(0x10309fc0u));
    writeU32(offsetPtr(self, 0x354), zeroBits);
    writeF32(offsetPtr(self, 0x358), halfConst);

    botw::GuestLocal<std::array<u8, 188>> projLocal;
    u8* const proj = projLocal.ptr()->data();
    botw::abi::call<void>(0x030c174cu, proj);

    botw::GuestLocal<std::array<u8, 88>> camLocal;
    u8* const cam = camLocal.ptr()->data();
    for (s32 w = 0; w < 12; ++w)
        writeU32(offsetPtr(cam, w * 4), readGlobalU32(0x10549864u + static_cast<u32>(w * 4)));

    writeU32(offsetPtr(cam, 48), 0x1027b294u);
    writeU32(offsetPtr(cam, 52), zeroBits);
    writeU32(offsetPtr(cam, 56), zeroBits);
    writeU32(offsetPtr(cam, 60), readGlobalU32(0x10309fccu));
    writeU32(offsetPtr(cam, 64), zeroBits);
    writeU32(offsetPtr(cam, 68), zeroBits);
    writeU32(offsetPtr(cam, 72), zeroBits);
    writeU32(offsetPtr(cam, 76), zeroBits);
    writeF32(offsetPtr(cam, 80), oneConst);
    writeU32(offsetPtr(cam, 84), zeroBits);

    const f32 aspect = readF32(offsetPtr(self, 0x2a8)) / readF32(offsetPtr(self, 0x2a4));
    botw::abi::call<void>(0x030c18f0u, proj, oneConst, readGlobalF32(0x10309fd0u),
                          readGlobalF32(0x10309fd4u), aspect);

    writeU32(offsetPtr(cam, 52), zeroBits);
    writeU32(offsetPtr(cam, 56), zeroBits);
    writeU32(offsetPtr(cam, 60), zeroBits);
    writeU32(offsetPtr(cam, 64), zeroBits);
    writeU32(offsetPtr(cam, 68), zeroBits);
    writeF32(offsetPtr(cam, 72), oneConst);

    const f32 invLen = invSqrtTerrain(oneConst, halfConst, readGlobalF32(0x10309fd8u));
    writeF32(offsetPtr(cam, 76), zeroConst * invLen);
    writeF32(offsetPtr(cam, 80), oneConst * invLen);
    writeF32(offsetPtr(cam, 84), zeroConst * invLen);

    vcallAt<void>(cam, 48, 36, cam);

    u8* const projMtx = botw::abi::call<u8*>(0x030c1008u, proj);
    botw::abi::call<void>(0x03c6fa4cu, projMtx, offsetPtr(self, 0x594));
    botw::abi::call<void>(0x03c6fe5cu, cam, offsetPtr(self, 0x5d4));
    botw::abi::call<void>(0x030bf26cu, cam, 2u);
    botw::abi::call<void>(0x030c18dcu, proj, 2u);

    const u32 arrCount = readU32(offsetPtr(self, 0x35c));
    for (u32 idx = 0; idx < arrCount; ++idx) {
        u8* const base = readGuestPtr(offsetPtr(self, 0x360));
        u8* const elem = (idx < readU32(offsetPtr(self, 0x35c)))
                             ? offsetPtr(base, static_cast<s32>(idx * 0x103cu))
                             : base;
        writeU32(offsetPtr(elem, 0x1038), 0u);
    }

    const u32 curFlags = readU32(offsetPtr(self, 0x944));
    writeU32(offsetPtr(self, 0x944), (curFlags | 4u) & ~0x400u);
    botw::abi::call<void>(0x036f22e4u, self, 1u);
    writeU32(offsetPtr(self, 0x944), readU32(offsetPtr(self, 0x944)) | 0x4000u);
    return self;
#else
    (void)self;
    return nullptr;
#endif
}

void initTerrainMgr_036f2cb4(u8* self, const u8* arg) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit036fab40;

    writeU32(offsetPtr(self, 0x294), readU32(offsetPtr(arg, 8)));
    u32 heapB = readU32(offsetPtr(arg, 12));
    writeU32(offsetPtr(self, 0x298), heapB);
    if (heapB == 0u)
        heapB = readU32(offsetPtr(self, 0x294));
    writeU32(offsetPtr(self, 0x29c), heapB);

    writeU32(offsetPtr(self, 0x2ac), readU32(offsetPtr(arg, 36)));
    writeU32(offsetPtr(self, 0x2b0), readU32(offsetPtr(arg, 40)));
    writeU32(offsetPtr(self, 0x2b4), readU32(offsetPtr(arg, 56)));

    for (s32 row = 0; row < 4; ++row) {
        for (s32 col = 0; col < 16; ++col)
            writeU8(offsetPtr(self, 0x2cc + row * 16 + col), 0u);
    }

    u32 val16 = readU32(offsetPtr(arg, 64));
    if (val16 == 0u)
        val16 = readU32(offsetPtr(readGuestPtr(offsetPtr(arg, 60)), 0x98));
    u32 val17 = readU32(offsetPtr(arg, 68));
    if (val17 == 0u)
        val17 = val16;

    vcallAt<void>(readGuestPtr(arg), 12, 0x84, 4u);

    u8* const rendRaw =
        botw::abi::call<u8*>(0x0308e5a0u, 0x168u, readGuestPtr(offsetPtr(self, 0x29c)), 4u);
    u8* rendObj = nullptr;
    if (rendRaw != nullptr)
        rendObj =
            botw::abi::call<u8*>(0x03929ca8u, rendRaw, readGuestPtr(offsetPtr(self, 0x29c)), val16);
    writeU32(offsetPtr(self, 0x940), botw::host_to_guest(rendObj));

    const u32 sysFlags = readU32(offsetPtr(readGlobalPtr(0x1047bf14u), 0x24));
    if (((sysFlags >> 3u) & 1u) == 1u)
        writeU32(offsetPtr(rendObj, 12), readU32(offsetPtr(rendObj, 12)) & ~0x100u);
    else
        writeU32(offsetPtr(rendObj, 12), readU32(offsetPtr(rendObj, 12)) | 0x100u);

    botw::GuestLocal<std::array<u8, 8>> heapNameLocal;
    u8* const heapName = heapNameLocal.ptr()->data();
    writeU32(heapName, 0x10309fdcu);
    writeU32(offsetPtr(heapName, 4), kSafeStringVtblAddr);

    u8* const terrainHeap =
        botw::abi::call<u8*>(0x036bb06cu, 0x2000000u, heapName, readGuestPtr(arg), 1u);
    writeU32(offsetPtr(self, 0x290), botw::host_to_guest(terrainHeap));

    u8* allocHeap = terrainHeap;
    if (allocHeap == nullptr)
        allocHeap = botw::abi::call<u8*>(0x030aa1acu, readGlobalU32(0x1046c8b0u));
    u8* const texArr = vcallAt<u8*>(allocHeap, 12, 52, 0x30b4u, 4u);
    if (texArr != nullptr) {
        for (s32 i = 0; i < 3; ++i) {
            u8* const elem = offsetPtr(texArr, i * 0x103c);
            if (elem != nullptr) {
                botw::abi::call<void>(0x03a75964u, elem);
                botw::abi::call<void>(kFnConstructArray, offsetPtr(elem, 0x40), 2u, 0x158u,
                                      0x03a7732cu);
                botw::abi::call<void>(0x03a777d8u, offsetPtr(elem, 0x2f0));
                botw::abi::call<void>(kFnConstructArray, offsetPtr(elem, 0x458), 8u, 0x17cu,
                                      0x03a82f34u);
                writeU32(offsetPtr(elem, 0x1038), 0u);
            }
        }
        writeU32(offsetPtr(self, 0x360), botw::host_to_guest(texArr));
        writeU32(offsetPtr(self, 0x35c), 3u);
    }

    botw::GuestLocal<std::array<u8, 160>> texDataLocal;
    u8* const texData = texDataLocal.ptr()->data();
    botw::abi::call<void>(0x03a7e38cu, texData);
    const u32 texSize0 = readU32(offsetPtr(self, 0x314));
    botw::abi::call<void>(0x03a7e618u, texData, 1u, 5u, texSize0, texSize0, 1u, 0xeu, 0u, 0u, 1u);
    writeU32(offsetPtr(self, 0x318), readU32(offsetPtr(texData, 40)));

    botw::abi::call<void>(0x03a7e38cu, texData);
    writeU32(offsetPtr(self, 0x31c), 0u);

    constexpr std::array<u32, 5> kTexFormats = {5u, 0x1du, 1u, 0x1du, 0x27u};
    for (u32 fmt : kTexFormats) {
        const u32 sz = readU32(offsetPtr(self, 0x314));
        botw::abi::call<void>(0x03a7e618u, texData, 1u, fmt, sz, sz, 1u, 1u, 0u, 0u, 1u);
        const u32 curMax = readU32(offsetPtr(self, 0x31c));
        const u32 cand = readU32(offsetPtr(texData, 56));
        writeU32(offsetPtr(self, 0x31c), (cand < curMax) ? curMax : cand);
    }

    botw::GuestLocal<std::array<u8, 28>> initArg1Local;
    u8* const initArg1 = initArg1Local.ptr()->data();
    writeU32(initArg1, readU32(offsetPtr(self, 0x290)));
    writeU32(offsetPtr(initArg1, 4), readU32(offsetPtr(arg, 16)));
    writeU32(offsetPtr(initArg1, 8), readU32(offsetPtr(arg, 20)));
    writeU32(offsetPtr(initArg1, 12), readU32(offsetPtr(arg, 28)));
    writeU32(offsetPtr(initArg1, 16), readU32(offsetPtr(arg, 32)));
    writeU32(offsetPtr(initArg1, 20), readU32(offsetPtr(arg, 24)));
    writeU8(offsetPtr(initArg1, 24), 1u);

    vcallAt<void>(readGuestPtr(offsetPtr(self, 0x290)), 12, 0x7c);
    u8* const sub1Raw =
        botw::abi::call<u8*>(0x0308e5a0u, 0x4b1cu, readGuestPtr(offsetPtr(self, 0x290)), 4u);
    u8* const sub1 = (sub1Raw != nullptr) ? botw::abi::call<u8*>(0x036de8c0u, sub1Raw) : nullptr;
    writeU32(offsetPtr(self, 0x2c0), botw::host_to_guest(sub1));
    botw::abi::call<void>(0x036e7bb4u, sub1, initArg1);
    vcallAt<void>(readGuestPtr(offsetPtr(self, 0x290)), 12, 0x7c);

    botw::GuestLocal<std::array<u8, 20>> initArg2Local;
    u8* const initArg2 = initArg2Local.ptr()->data();
    writeU32(initArg2, readU32(offsetPtr(self, 0x290)));
    writeU32(offsetPtr(initArg2, 4), readU32(offsetPtr(arg, 4)));
    writeU32(offsetPtr(initArg2, 8), readU32(offsetPtr(arg, 44)));
    writeU32(offsetPtr(initArg2, 12), readU32(offsetPtr(arg, 48)));
    writeU32(offsetPtr(initArg2, 16), readU32(offsetPtr(arg, 52)));

    vcallAt<void>(readGuestPtr(offsetPtr(self, 0x290)), 12, 0x7c);
    u8* const sub2Raw =
        botw::abi::call<u8*>(0x0308e5a0u, 0x4290u, readGuestPtr(offsetPtr(self, 0x290)), 4u);
    u8* const sub2 = (sub2Raw != nullptr) ? botw::abi::call<u8*>(0x036d3cecu, sub2Raw) : nullptr;
    writeU32(offsetPtr(self, 0x2c4), botw::host_to_guest(sub2));
    botw::abi::call<void>(0x036d4540u, sub2, initArg2);
    vcallAt<void>(readGuestPtr(offsetPtr(self, 0x290)), 12, 0x7c);

    botw::GuestLocal<std::array<u8, 4>> initArg3Local;
    u8* const initArg3 = initArg3Local.ptr()->data();
    writeU32(initArg3, readU32(offsetPtr(self, 0x290)));

    vcallAt<void>(readGuestPtr(offsetPtr(self, 0x290)), 12, 0x7c);
    u8* const sub3Raw =
        botw::abi::call<u8*>(0x0308e5a0u, 0x28u, readGuestPtr(offsetPtr(self, 0x290)), 4u);
    u8* const sub3 = (sub3Raw != nullptr) ? botw::abi::call<u8*>(0x036de424u, sub3Raw) : nullptr;
    writeU32(offsetPtr(self, 0x2c8), botw::host_to_guest(sub3));
    botw::abi::call<void>(0x036de4e8u, sub3, initArg3);
    vcallAt<void>(readGuestPtr(offsetPtr(self, 0x290)), 12, 0x7c);

    botw::GuestLocal<std::array<u8, 20>> initArg4Local;
    u8* const initArg4 = initArg4Local.ptr()->data();
    writeU32(initArg4, readU32(offsetPtr(self, 0x290)));
    writeU32(offsetPtr(initArg4, 4), readU32(offsetPtr(arg, 60)));
    writeU32(offsetPtr(initArg4, 8), val16);
    writeU32(offsetPtr(initArg4, 12), val17);
    writeU32(offsetPtr(initArg4, 16), readU32(offsetPtr(arg, 76)));

    vcallAt<void>(readGuestPtr(offsetPtr(self, 0x290)), 12, 0x7c);
    u8* const sub4Raw =
        botw::abi::call<u8*>(0x0308e5a0u, 0x1a8u, readGuestPtr(offsetPtr(self, 0x290)), 4u);
    u8* const sub4 = (sub4Raw != nullptr) ? botw::abi::call<u8*>(0x03941884u, sub4Raw) : nullptr;
    writeU32(offsetPtr(self, 0x2b8), botw::host_to_guest(sub4));
    botw::abi::call<void>(0x03941a98u, sub4, initArg4);
    vcallAt<void>(readGuestPtr(offsetPtr(self, 0x290)), 12, 0x7c);

    botw::GuestLocal<std::array<u8, 16>> tmp16Local;
    u8* const tmp16 = tmp16Local.ptr()->data();
    botw::abi::call<void>(0x03987f08u, tmp16);
    u8* const sub3Obj = readGuestPtr(offsetPtr(self, 0x2c8));
    writeU32(offsetPtr(tmp16, 4), val16);
    writeU32(offsetPtr(sub3Obj, 0x18), readU32(tmp16));
    writeU32(offsetPtr(sub3Obj, 0x1c), readU32(offsetPtr(tmp16, 4)));
    writeU32(offsetPtr(sub3Obj, 0x20), readU32(offsetPtr(tmp16, 8)));
    writeU32(offsetPtr(sub3Obj, 0x24), readU32(offsetPtr(tmp16, 12)));

    u8* const auxObj =
        botw::abi::call<u8*>(0x0308e5a0u, 200u, readGuestPtr(offsetPtr(self, 0x290)), 4u);
    if (auxObj != nullptr) {
        botw::abi::call<void>(kFnZeroMemory, auxObj, 0x98u);
        botw::abi::call<void>(kFnConstructArray, auxObj, 2u, 0x4cu, 0x036fb75cu);
        u8* tail = offsetPtr(auxObj, 0x98);
        if (tail == nullptr)
            tail = botw::abi::call<u8*>(0x0308e578u, 0x28u);
        if (tail != nullptr) {
            writeU32(tail, 0u);
            writeU32(offsetPtr(tail, 12), 0u);
            writeU32(offsetPtr(tail, 8), 0u);
            writeU32(offsetPtr(tail, 36),
                     (readU32(offsetPtr(tail, 36)) & 0x3fffffffu) | 0x40000000u);
            writeU32(offsetPtr(tail, 4), 0u);
        }
        writeU32(offsetPtr(auxObj, 0xc0), 0u);
        writeU8(offsetPtr(auxObj, 0xc4), 0u);
        writeU8(offsetPtr(auxObj, 0xc5), 0u);
        writeU32(offsetPtr(self, 0x930), botw::host_to_guest(auxObj));
        writeU8(offsetPtr(auxObj, 0xc5), 0u);
    } else {
        writeU32(offsetPtr(self, 0x930), 0u);
        writeU8(offsetPtr(auxObj, 0xc5), 0u);
    }

    u8* const parentHeap = readGuestPtr(offsetPtr(readGuestPtr(offsetPtr(self, 0x290)), 0x24));
    if (vcallAt<s32>(parentHeap, 12, 0xac) != 0)
        vcallAt<void>(readGuestPtr(offsetPtr(self, 0x290)), 12, 0x2c);

    vcallAt<void>(readGuestPtr(arg), 12, 0x84, 4u);
    writeU32(offsetPtr(self, 0x944), readU32(offsetPtr(self, 0x944)) | 0x182u);
    vcallAt<void>(offsetPtr(self, 0x10), 0x18, 0x8c);
    writeU32(offsetPtr(self, 0x938), readGlobalU32(0x10309fb8u));
    writeU32(offsetPtr(self, 0x93c), readGlobalU32(0x10309fbcu));
#else
    (void)self;
    (void)arg;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x036f23e0, &ksys::constructTerrainMgr_036f23e0);
BOTW_EXPORT(0x036f2cb4, &ksys::initTerrainMgr_036f2cb4);
