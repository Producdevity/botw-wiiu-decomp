#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <utility>

namespace {

[[maybe_unused]] constexpr u32 kMemAllocFromAllocatorAddr = 0x04004f60u;
[[maybe_unused]] constexpr u32 kMemFreeToAllocatorAddr = 0x04004f98u;
[[maybe_unused]] constexpr u32 kTlsGetAddr = 0x04005288u;
[[maybe_unused]] constexpr u32 kMemcpyAddr = 0x04005298u;
[[maybe_unused]] constexpr u32 kHkMemoryRouterVecPtrAddr = 0x105baf50u;
[[maybe_unused]] constexpr u32 kHkMemoryRouterPtrAddr = 0x105baf54u;
[[maybe_unused]] constexpr u32 kHkTlsKeyAddr = 0x1045cc14u;

[[maybe_unused]] inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

[[maybe_unused]] inline u32 guestAddr(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    return ptr != nullptr ? botw::host_to_guest(ptr) : 0u;
#else
    return static_cast<u32>(reinterpret_cast<std::uintptr_t>(ptr));
#endif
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

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline u16 readU16(const u8* ptr) {
    be<u16> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u16>(val);
}

[[maybe_unused]] inline s16 readS16(const u8* ptr) { return static_cast<s16>(readU16(ptr)); }

[[maybe_unused]] inline void writeU16(u8* ptr, u16 val) {
    const be<u16> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

[[maybe_unused]] inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
    const be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

[[maybe_unused]] inline u64 readU64(const u8* ptr) {
    const u64 hi = readU32(ptr);
    const u64 lo = readU32(ptr + 4u);
    return (hi << 32u) | lo;
}

[[maybe_unused]] inline void writeU64(u8* ptr, u64 val) {
    writeU32(ptr, static_cast<u32>(val >> 32u));
    writeU32(ptr + 4u, static_cast<u32>(val));
}

[[maybe_unused]] inline u8* readPtr(const u8* ptr) {
#if BOTW_GUEST_LAYOUT
    const u32 addr = readU32(ptr);
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
#else
    u8* val = nullptr;
    std::memcpy(&val, ptr, sizeof(val));
    return val;
#endif
}

[[maybe_unused]] inline void writePtr(u8* ptr, const u8* val) {
#if BOTW_GUEST_LAYOUT
    writeU32(ptr, val != nullptr ? botw::host_to_guest(val) : 0u);
#else
    std::memcpy(ptr, &val, sizeof(val));
#endif
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0ull;
#endif
}

template <typename... Args> inline f64 callF64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0;
#endif
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

[[maybe_unused]] inline s32 ppcFctiwz(f64 val) {
    if (std::isnan(val)) {
        return static_cast<s32>(0x80000000u);
    }
    if (val >= 2147483647.0) {
        return 0x7fffffff;
    }
    if (val <= -2147483648.0) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(val);
}

[[maybe_unused]] inline u32 ppcSlw(u32 val, u32 shift) {
    const u32 sh = shift & 0x3fu;
    return (sh >= 32u) ? 0u : (val << sh);
}

[[maybe_unused]] inline u32 getHkTls() { return callU32(kTlsGetAddr, kHkTlsKeyAddr); }

[[maybe_unused]] inline u8* allocFromHkTlsHeap(u32 tls, u32 size) {
    const u32 heap = readGuestU32(readGuestU32(tls) + 0x2cu);
    const u32 allocFn = readGuestU32(readGuestU32(heap) + 0x14u);
    return callPtr(allocFn, guestPtr(heap), size);
}

[[maybe_unused]] inline u8* allocFromHkTlsHeap(u32 size) {
    return allocFromHkTlsHeap(getHkTls(), size);
}

template <u32 BaseBytes, u32 StepCount>
[[maybe_unused]] inline s32 allocAndGrowMediaBuffer(u8* ctx, u8* outBufPtr, u8* inOutCount) {
    if (inOutCount == nullptr || outBufPtr == nullptr) {
        return static_cast<s32>(0xff676984u);
    }

    const u32 count = readU32(inOutCount);
    const u32 allocBytes = count * 0x0cu + BaseBytes;
    u8* allocator = readPtr(ctx + 0x04u);
    u8* newBuf = callPtr(kMemAllocFromAllocatorAddr, allocator, allocBytes);
    if (newBuf == nullptr) {
        return static_cast<s32>(0xff676981u);
    }

    callVoid(0x04211a94u, newBuf, (readU32(inOutCount) * 0x0cu + BaseBytes) >> 2u);
    const u32 curCount = readU32(inOutCount);
    if (curCount == 0u) {
        writePtr(outBufPtr, newBuf);
        callVoid(readGuestU32(readU32(ctx + 0x28u) + 0x64u), ctx);
        writeU32(inOutCount, readU32(inOutCount) + StepCount);
    } else {
        u8* oldBuf = readPtr(outBufPtr);
        callVoid(kMemcpyAddr, newBuf, oldBuf, curCount * 0x0cu);
        if (readPtr(outBufPtr) != nullptr) {
            callVoid(kMemFreeToAllocatorAddr, readPtr(ctx + 0x04u), readPtr(outBufPtr));
        }
        writePtr(outBufPtr, newBuf);
        writeU32(inOutCount, readU32(inOutCount) + StepCount);
    }
    return 0;
}

template <u32 Vtbl0, u32 Vtbl7, u32 Vtbl8, u32 Vtbl10, u32 Vtbl11>
[[maybe_unused]] inline u8* createReflectedAccessor3c(u8* paramObj) {
    u8* pool = allocFromHkTlsHeap(0x3cu);
    if (pool == nullptr) {
        return nullptr;
    }

    callVoid(0x0419d40cu, pool, paramObj);
    writeU32(pool + 0x00u, Vtbl0);
    writeU32(pool + 0x20u, Vtbl8);
    writeU32(pool + 0x2cu, Vtbl11);
    writeU32(pool + 0x28u, Vtbl10);
    writeU32(pool + 0x1cu, Vtbl7);

    u8* arr = pool + 0x30u;
    writeU32(arr + 0x04u, 0u);
    writeU32(arr + 0x08u, 0x80000000u);
    writeU32(arr + 0x00u, 0u);
    return pool + 0x08u;
}

[[maybe_unused]] inline u8* createAlignedVec4Array(u8* arr, s32 count) {
    if (arr == nullptr) {
        arr = allocFromHkTlsHeap(0x0cu);
        if (arr == nullptr) {
            return nullptr;
        }
    }

    writeU32(arr + 0x04u, 0u);
    writeU32(arr + 0x08u, 0x80000000u);
    writeU32(arr + 0x00u, 0u);

    u32 dataPtr = 0u;
    s32 cap = static_cast<s32>(0x80000000u);
    if (count != 0) {
        botw::GuestLocal<be<u32>> byteSize(static_cast<u32>(count) << 4u);
        const u32 router = readGuestU32(kHkMemoryRouterVecPtrAddr);
        const u32 allocFn = readGuestU32(router + 0x24u);
        dataPtr = callU32(allocFn, kHkMemoryRouterVecPtrAddr, byteSize.ptr());

        const s32 actualBytes = static_cast<s32>(static_cast<u32>(*byteSize.ptr()));
        const s32 roundedUp =
            (actualBytes >> 4) + ((actualBytes < 0 && (actualBytes & 0xf) != 0) ? 1 : 0);
        cap = (roundedUp == 0) ? static_cast<s32>(0x80000000u) : roundedUp;
    }

    writeU32(arr + 0x04u, static_cast<u32>(count));
    writeU32(arr + 0x00u, dataPtr);
    writeU32(arr + 0x08u, static_cast<u32>(cap));
    return arr;
}

template <u32 V0, u32 V2, u32 V3, u32 V4, u32 V5>
[[maybe_unused]] inline void initReflectedBaseVtables(u8* obj) {
    writeU32(obj + 0x00u, 0x103fe8a4u);
    writeU32(obj + 0x00u, 0x10402238u);
    writeU32(obj + 0x0cu, 0x104022b0u);
    writeU32(obj + 0x14u, 0x104022f0u);
    writeU32(obj + 0x10u, 0x104022d8u);
    writeU32(obj + 0x08u, 0x10402298u);

    writeU32(obj + 0x00u, V0);
    writeU32(obj + 0x08u, V2);
    writeU32(obj + 0x0cu, V3);
    writeU32(obj + 0x10u, V4);
    writeU32(obj + 0x14u, V5);
}

} // namespace

namespace hk {

s32 allocAndGrowMediaBuffer32(u8* ctx, u8* outBufPtr, u8* inOutCount) {
    return allocAndGrowMediaBuffer<0x180u, 0x20u>(ctx, outBufPtr, inOutCount);
}

s32 allocAndGrowMediaBuffer8(u8* ctx, u8* outBufPtr, u8* inOutCount) {
    return allocAndGrowMediaBuffer<0x60u, 8u>(ctx, outBufPtr, inOutCount);
}

u8* createReflectedPropertyAccessor(u8* paramObj) {
    u8* pool = allocFromHkTlsHeap(0x40u);
    if (pool == nullptr) {
        return nullptr;
    }

    callVoid(0x0419d40cu, pool, paramObj);
    writeU32(pool + 0x00u, 0x1040f648u);
    writeU32(pool + 0x20u, 0x1040f710u);
    writeU32(pool + 0x2cu, 0x1040f768u);
    writeU32(pool + 0x28u, 0x1040f730u);
    writeU32(pool + 0x1cu, 0x1040f6c8u);

    u8* arr = pool + 0x30u;
    writeU32(arr + 0x04u, 0u);
    writeU32(arr + 0x08u, 0x80000000u);
    writeU32(arr + 0x00u, 0u);

    botw::GuestLocal<std::array<u8, 4>> localBuf;
    const u32 tmp = callU32(0x0417246cu, localBuf.ptr()->data());
    const u32 val = callU32(0x04164910u, 0u, tmp);
    writeU32(pool + 0x3cu, val);
    return pool + 0x08u;
}

f64 approxTanScalar(f64 angle) {
    f64 val = angle;
    const f32 valF32 = static_cast<f32>(val);
    u32 bits = 0u;
    std::memcpy(&bits, &valF32, sizeof(bits));
    if (((bits >> 23u) & 0xffu) >= 0xffu) {
        return static_cast<f64>(readGuestF32(0x10417d08u));
    }

    const f32 minThresh = readGuestF32(0x10417d0cu);
    bool isNeg = false;
    if (val < static_cast<f64>(minThresh)) {
        val = -val;
        isNeg = true;
    }

    const f32 maxThresh = readGuestF32(0x10417d10u);
    if (val > static_cast<f64>(maxThresh)) {
        return static_cast<f64>(minThresh);
    }

    const f32 invPiOver2 = readGuestF32(0x10417d14u);
    const f32 half = readGuestF32(0x10417d18u);
    const f32 scaled =
        static_cast<f32>(std::fma(val, static_cast<f64>(invPiOver2), static_cast<f64>(half)));
    const s32 quadrant = ppcFctiwz(static_cast<f64>(scaled));
    const f64 remOffset = callF64(0x042120d4u, static_cast<u32>(quadrant));

    const f32 c0 = readGuestF32(0x10417d1cu);
    const f32 c1 = readGuestF32(0x10417d20u);
    const f32 step1 = static_cast<f32>(std::fma(remOffset, static_cast<f64>(c0), val));
    const f32 reduced =
        static_cast<f32>(std::fma(remOffset, static_cast<f64>(c1), static_cast<f64>(step1)));
    const f32 x2 = static_cast<f32>(reduced * reduced);
    const f32 one = readGuestF32(0x10417d24u);
    const f32 polyThresh = readGuestF32(0x10417d28u);

    f32 num = reduced;
    f32 den = one;
    if (x2 > polyThresh) {
        const f32 n0 = readGuestF32(0x10417d2cu);
        const f32 n1 = readGuestF32(0x10417d30u);
        const f32 n2 = readGuestF32(0x10417d34u);
        const f32 np1 = static_cast<f32>(std::fma(n0, x2, n1));
        const f32 np2 = static_cast<f32>(std::fma(np1, x2, n2));
        const f32 np3 = static_cast<f32>(np2 * x2);
        num = static_cast<f32>(std::fma(np3, reduced, reduced));

        const f32 d0 = readGuestF32(0x10417d38u);
        const f32 d1 = readGuestF32(0x10417d3cu);
        const f32 d2 = readGuestF32(0x10417d40u);
        const f32 d3 = readGuestF32(0x10417d44u);
        const f32 dp1 = static_cast<f32>(std::fma(d0, x2, d1));
        const f32 dp2 = static_cast<f32>(std::fma(dp1, x2, d2));
        const f32 dp3 = static_cast<f32>(std::fma(dp2, x2, d3));
        den = static_cast<f32>(std::fma(dp3, x2, one));
    }

    if (isNeg) {
        den = -den;
    }

    if ((static_cast<u32>(quadrant) & 1u) != 0u) {
        return -static_cast<f64>(static_cast<f32>(den / num));
    }
    return static_cast<f64>(static_cast<f32>(num / den));
}

f64 approxCosScalar(f64 angle) {
    const f64 absVal = std::fabs(angle);
    if (!(absVal > static_cast<f64>(readGuestF32(0x10417e5cu)))) {
        return static_cast<f64>(readGuestF32(0x10417e80u));
    }

    const f32 one = readGuestF32(0x10417e60u);
    if (absVal < static_cast<f64>(readGuestF32(0x10417e64u))) {
        const f32 x2 = static_cast<f32>(absVal * absVal);
        const f32 c0 = readGuestF32(0x10417e68u);
        const f32 c1 = readGuestF32(0x10417e6cu);
        const f32 c2 = readGuestF32(0x10417e70u);
        const f32 c3 = readGuestF32(0x10417e74u);
        const f32 p1 = static_cast<f32>(std::fma(c0, x2, c1));
        const f32 p2 = static_cast<f32>(std::fma(p1, x2, c2));
        const f32 p3 = static_cast<f32>(std::fma(p2, x2, c3));
        return static_cast<f64>(static_cast<f32>(std::fma(x2, p3, one)));
    }

    const f32 scaled = static_cast<f32>(absVal * static_cast<f64>(readGuestF32(0x10417e78u)));
    if (scaled > readGuestF32(0x10417e7cu)) {
        return static_cast<f64>(readGuestF32(0x10417e80u));
    }

    const f32 rounded = static_cast<f32>(scaled + readGuestF32(0x10417e84u));
    const s32 quadrant = ppcFctiwz(static_cast<f64>(rounded));
    const f64 remOffset = callF64(0x042120d4u, static_cast<u32>(quadrant));
    const f32 reduced = static_cast<f32>(static_cast<f64>(scaled) - remOffset);

    f32 result = 0.0f;
    if ((static_cast<u32>(quadrant) & 1u) != 0u) {
        const f32 t2 = static_cast<f32>(reduced * reduced);
        const f32 c0 = readGuestF32(0x10417e88u);
        const f32 c1 = readGuestF32(0x10417e8cu);
        const f32 c2 = readGuestF32(0x10417e90u);
        const f32 c3 = readGuestF32(0x10417e94u);
        const f32 p1 = static_cast<f32>(std::fma(c0, t2, c1));
        const f32 p2 = static_cast<f32>(std::fma(p1, t2, c2));
        const f32 p3 = static_cast<f32>(std::fma(t2, p2, c3));
        result = static_cast<f32>(p3 * reduced);
    } else {
        const f32 t2 = static_cast<f32>(reduced * reduced);
        const f32 c0 = readGuestF32(0x10417e98u);
        const f32 c1 = readGuestF32(0x10417e9cu);
        const f32 c2 = readGuestF32(0x10417ea0u);
        const f32 p1 = static_cast<f32>(std::fma(c0, t2, c1));
        const f32 p2 = static_cast<f32>(std::fma(p1, t2, c2));
        result = static_cast<f32>(std::fma(t2, p2, one));
    }

    if ((static_cast<u32>(quadrant) & 2u) != 0u) {
        return -static_cast<f64>(result);
    }
    return static_cast<f64>(result);
}

void writeFormattedBlockData(u8* writer, u32 format, u32 elemSize, u32 count, u8* data) {
    if (format == 0u || (format > 0x0bu && format >= 0x13u && format != 0x20u)) {
        botw::GuestLocal<std::array<u8, 24>> streamHdr;
        botw::GuestLocal<std::array<u8, 512>> streamBuf;
        callVoid(0x03f7bae0u, streamHdr.ptr()->data(), streamBuf.ptr()->data(), 0x200u);
        callVoid(0x03f94c18u, streamHdr.ptr()->data(), guestPtr(0x10416938u));
        const s32 reportRes = static_cast<s32>(callU32(
            0x03f7bebcu, 0x747e1e03u, streamBuf.ptr()->data(), guestPtr(0x10416978u), 0x103u));
        if (reportRes != 0) {
#if BOTW_GUEST_LAYOUT
            *botw::guest_to_host<volatile u8>(0u) = 0u;
#endif
        }
        callVoid(0x03f7bc1cu, streamHdr.ptr()->data(), 2u);
        return;
    }

    if (format > 0x0bu && format < 0x13u) {
        count *= (elemSize >> 2u);
        elemSize = 4u;
    }
    callVoid(0x03f938c0u, writer, data, elemSize, count);
}

void readMediaStreamBytes(u8* stream, u8* dstBuf, u32 reqBytes) {
    if (readU32(stream + 0x14u) != 0x65u) {
        u8* errState = readPtr(stream + 0x00u);
        writeU32(errState + 0x18u, readU32(stream + 0x14u));
        writeU32(errState + 0x14u, 0x15u);
        callVoid(readU32(errState + 0x00u), stream);
    }

    if (readU32(stream + 0x24u) <= readU32(stream + 0x104u)) {
        u8* errState = readPtr(stream + 0x00u);
        writeU32(errState + 0x14u, 0x7eu);
        callVoid(readU32(errState + 0x04u), stream, 0xffffffffu);
    }

    u8* cb = readPtr(stream + 0x08u);
    if (cb != nullptr) {
        writeU32(cb + 0x08u, readU32(stream + 0x24u));
        writeU32(cb + 0x04u, readU32(stream + 0x104u));
        callVoid(readU32(cb + 0x00u), stream);
    }

    u8* postCb = readPtr(stream + 0x184u);
    if (readU32(postCb + 0x0cu) != 0u) {
        callVoid(readU32(postCb + 0x04u), stream);
    }

    const u32 avail = readU32(stream + 0x24u) - readU32(stream + 0x104u);
    const u32 toRead = (avail < reqBytes) ? avail : reqBytes;
    botw::GuestLocal<be<u32>> bytesRead(0u);
    callVoid(readU32(readPtr(stream + 0x188u) + 0x04u), stream, dstBuf, bytesRead.ptr(), toRead);
    writeU32(stream + 0x104u, readU32(stream + 0x104u) + static_cast<u32>(*bytesRead.ptr()));
}

s32 readMediaFileChunk5(u8* reader, u8* header, u8* outVersion, u8* outOffset64) {
    botw::GuestLocal<be<u32>> chunkIndex(0u);
    if (header == nullptr || outVersion == nullptr || outOffset64 == nullptr) {
        return static_cast<s32>(0xff676984u);
    }

    const s32 findRes = static_cast<s32>(
        callU32(0x03cb616cu, reader, readU32(reader + 0x84u), 5u, chunkIndex.ptr()));
    if (findRes < 0) {
        return static_cast<s32>(0xff676981u);
    }

    u8* chunkEntry = readPtr(reader + 0x30u) + static_cast<u32>(*chunkIndex.ptr()) * 0x0cu;
    writeU32(chunkEntry + 0x04u, 5u);
    const u32 parseRes = callU32(0x03ca8ee8u, reader, readPtr(chunkEntry + 0x08u), header);
    if (parseRes == 0x001e8486u) {
        const u64 delta = static_cast<u64>(readU32(reader + 0x80u));
        writeU64(outOffset64, readU64(outOffset64) + delta);
        writeU32(outVersion, 8u);
        return 0x001e8486;
    }
    return static_cast<s32>(parseRes);
}

f64 calcLogDouble(f64 value) {
    u64 bits = 0ull;
    std::memcpy(&bits, &value, sizeof(bits));
    const u32 hi = static_cast<u32>(bits >> 32u);
    const u32 lo = static_cast<u32>(bits);

    if ((hi & 0x7fffffffu) == 0u) {
        callVoid(0x04005238u, 0x22u);
        return readGuestF64(0x10417b00u);
    }
    if ((hi & 0x80000000u) != 0u) {
        callVoid(0x04005238u, 0x21u);
        return readGuestF64(0x10417b08u);
    }
    if (hi >= 0x7ff00000u) {
        return value;
    }

    s32 exp = static_cast<s32>(hi >> 20u) - 0x3fe;
    u32 mantHi = (hi & 0x000fffffu) | 0x3fe00000u;
    if (mantHi < 0x3fe6a09eu || (mantHi == 0x3fe6a09eu && lo < 0x667f3bcdu)) {
        exp -= 1;
        mantHi += 0x00100000u;
    }

    const u64 mantBits = (static_cast<u64>(mantHi) << 32u) | lo;
    f64 mant = 0.0;
    std::memcpy(&mant, &mantBits, sizeof(mant));

    const f64 sqrtHalf = readGuestF64(0x10417b10u);
    const f64 u = (mant - sqrtHalf) / (mant + sqrtHalf);
    const f64 u2 = u * u;

    const f64 p0 = readGuestF64(0x10417b18u);
    const f64 q0 = readGuestF64(0x10417b20u);
    const f64 p1 = readGuestF64(0x10417b28u);
    const f64 q1 = readGuestF64(0x10417b30u);
    const f64 p2 = readGuestF64(0x10417b38u);
    const f64 q2 = readGuestF64(0x10417b40u);
    const f64 p3 = readGuestF64(0x10417b48u);

    f64 den = u2 + q0;
    f64 num = std::fma(p0, u2, p1);
    den = std::fma(den, u2, q1);
    num = std::fma(num, u2, p2);
    den = std::fma(den, u2, q2);
    num = std::fma(num, u2, p3);
    const f64 poly = (num / den) * u;

    const f64 expD = callF64(0x04212090u, static_cast<u32>(exp));
    return std::fma(expD, readGuestF64(0x10417b50u), poly);
}

void initStackChunkAndNotify(u8* chunk, u32 align, u32 reserveFirst, u8* listener) {
    u8* lockObj = nullptr;
    if ((readU16(chunk + 0x90u) & 1u) != 0u) {
        lockObj = chunk + 0x54u;
        callVoid(0x030bb668u, lockObj);
    }

    const u32 baseAddr = guestAddr(chunk);
    const u32 startAddr = baseAddr + 0xacu;
    const u32 alignedAddr = (startAddr + align - 1u) & ~(align - 1u);
    u32 dataAddr = alignedAddr;
    if (reserveFirst != 0u && alignedAddr == startAddr) {
        dataAddr = alignedAddr + align;
    }

    const u32 availSize = readU32(chunk + 0x20u) - (dataAddr - baseAddr);
    const u32 elemStride = (readU32(chunk + 0x94u) + align - 1u) & ~(align - 1u);
    writeU32(chunk + 0x94u, elemStride);
    writeU32(chunk + 0x98u, dataAddr);
    writeU32(chunk + 0x9cu, availSize);
    writeU32(chunk + 0xa0u, elemStride * (availSize / elemStride));

    callVoid(0x04213014u, chunk);
    callVoid(readGuestU32(readU32(listener + 0x0cu) + 0xd4u), listener, chunk);
    if (lockObj != nullptr) {
        callVoid(0x030bb69cu, lockObj);
    }
}

u8* createReflectedAccessor041621c4(u8* paramObj) {
    return createReflectedAccessor3c<0x1040e640u, 0x1040e6b8u, 0x1040e700u, 0x1040e720u,
                                     0x1040e758u>(paramObj);
}

u8* createReflectedAccessor0419bf64(u8* paramObj) {
    return createReflectedAccessor3c<0x1040fc9cu, 0x1040fd14u, 0x1040fd5cu, 0x1040fd7cu,
                                     0x1040fd9cu>(paramObj);
}

u8* createReflectedAccessor041a7e88(u8* paramObj) {
    return createReflectedAccessor3c<0x10411420u, 0x10411498u, 0x104114e0u, 0x10411500u,
                                     0x10411530u>(paramObj);
}

u8* initWorkerThreadObj(u8* threadObj, u8* heap, u32 priority) {
    if (threadObj == nullptr) {
        threadObj = callPtr(0x0308e578u, 0xf0u);
        if (threadObj == nullptr) {
            return nullptr;
        }
    }

    botw::GuestLocal<std::array<u8, 8>> namePair;
    writeU32(namePair.ptr()->data() + 0x00u, 0x104180a0u);
    writeU32(namePair.ptr()->data() + 0x04u, 0x10263910u);
    callVoid(0x030bbb3cu, threadObj, namePair.ptr()->data(), heap, priority, 0u, 0x7fffffffu,
             0x2000u, 1u);

    writeU32(threadObj + 0x0cu, 0x104180bcu);
    u8* node = threadObj + 0x98u;
    writePtr(node + 0x04u, node);
    writeU32(node + 0x08u, 0u);
    writePtr(node + 0x00u, node);
    writeU32(node + 0x0cu, 0xffffffffu);

    callVoid(0x030bb49cu, threadObj + 0xa8u);
    writeU32(threadObj + 0xecu, 0u);
    writeU32(threadObj + 0xa4u, 0u);
    writeU32(threadObj + 0xe8u, 0u);

    const f64 freq = callF64(0x04211484u, readGuestU32(0x1054ab18u), readGuestU32(0x1054ab1cu));
    const u64 ticks = callU64(0x04211720u, readGuestF64(0x10418098u) * freq);
    writeU64(threadObj + 0xe8u, ticks);
    return threadObj;
}

void initBitStreamState(u8* ctx, u8* bufPtrPtr, u8* sizePtr) {
    if (bufPtrPtr == nullptr || sizePtr == nullptr) {
        u8* errState = readPtr(ctx + 0x00u);
        writeU32(errState + 0x14u, 0x18u);
        callVoid(readU32(errState + 0x00u), ctx);
    }

    u8* state = readPtr(ctx + 0x1cu);
    if (state == nullptr) {
        state = callPtr(readU32(readPtr(ctx + 0x04u) + 0x00u), ctx, 0u, 0x28u);
        writePtr(ctx + 0x1cu, state);
    }

    writeU32(state + 0x1cu, 0u);
    const u32 bufVal = readU32(bufPtrPtr);
    writePtr(state + 0x14u, bufPtrPtr);
    writePtr(state + 0x18u, sizePtr);
    writeU32(state + 0x08u, 0x03c77dc0u);
    writeU32(state + 0x0cu, 0x03c77dc4u);
    writeU32(state + 0x10u, 0x03c77e04u);

    if (bufVal == 0u || readU32(sizePtr) == 0u) {
        u8* errState = readPtr(ctx + 0x00u);
        writeU32(errState + 0x14u, 0x38u);
        writeU32(errState + 0x18u, 0x84u);
        callVoid(readU32(errState + 0x00u), ctx);
    }

    const u32 buf = readU32(bufPtrPtr);
    const u32 sz = readU32(sizePtr);
    writeU32(state + 0x20u, buf);
    writeU32(state + 0x04u, sz);
    writeU32(state + 0x00u, buf);
    writeU32(state + 0x24u, sz);
}

s32 ensureMediaChunkCapacity(u8* ctx, u32 requiredIndex, u8* inOutBufPtr, u8* inOutCap) {
    if (inOutCap == nullptr || inOutBufPtr == nullptr) {
        return static_cast<s32>(0xff676984u);
    }

    const u32 curCap = readU32(inOutCap);
    if (curCap <= requiredIndex) {
        u8* allocator = readPtr(ctx + 0x04u);
        u8* newBuf = callPtr(kMemAllocFromAllocatorAddr, allocator, curCap * 8u + 0x40u);
        if (newBuf == nullptr) {
            return static_cast<s32>(0xff676981u);
        }

        callVoid(0x04211a94u, newBuf, (readU32(inOutCap) * 8u + 0x40u) >> 2u);
        const u32 oldCap = readU32(inOutCap);
        if (oldCap != 0u) {
            callVoid(kMemcpyAddr, newBuf, readPtr(inOutBufPtr), oldCap << 3u);
        }

        u8* oldBuf = readPtr(inOutBufPtr);
        if (oldBuf != nullptr) {
            callVoid(kMemFreeToAllocatorAddr, readPtr(ctx + 0x04u), oldBuf);
        }

        writePtr(inOutBufPtr, newBuf);
        writeU32(inOutCap, readU32(inOutCap) + 8u);
    }
    return 0;
}

void getReflectedFieldAccessor(u8* owner, u8* outPtr) {
    const u32 tls = getHkTls();
    u8* accessor = allocFromHkTlsHeap(tls, 0x1cu);
    if (accessor != nullptr) {
        writeU32(accessor + 0x08u, 0u);
        writeU32(accessor + 0x04u, 0xffff0000u);
        writeU32(accessor + 0x00u, 0x104159c4u);
        writeU32(accessor + 0x00u, 0x10415b8cu);
        callVoid(0x0428b8a0u, accessor + 0x0cu, owner + 0x24u);
        writePtr(accessor + 0x14u, owner);
        accessor[0x18] = 0u;
    }

    if (outPtr == nullptr) {
        outPtr = allocFromHkTlsHeap(tls, 4u);
    }
    if (outPtr != nullptr) {
        writePtr(outPtr, accessor);
        if (accessor != nullptr) {
            const u32 flags = readU32(accessor + 0x04u);
            writeU32(accessor + 0x08u, readU32(accessor + 0x08u) + 1u);
            writeU32(accessor + 0x04u, ((flags + 1u) & 0xffffu) | (flags & 0xffff0000u));
        }
    }
}

void initTwoVertexMeshEdges(u8* mesh, u16 vertA, u16 vertB) {
    writeU32(mesh + 0x08u, 0u);
    if ((readU32(mesh + 0x0cu) & 0x3fffffffu) == 0u) {
        callVoid(0x03f76650u, kHkMemoryRouterPtrAddr, mesh + 0x04u, 8u);
    }

    u32 idx = readU32(mesh + 0x08u);
    u8* edge0 = readPtr(mesh + 0x04u) + idx * 8u;
    if (edge0 != nullptr) {
        writeU16(edge0 + 0x00u, vertA);
        writeU16(edge0 + 0x02u, 1u);
        writeU16(edge0 + 0x04u, 1u);
        writeU16(edge0 + 0x06u, 0u);
        idx = readU32(mesh + 0x08u);
    }

    ++idx;
    writeU32(mesh + 0x08u, idx);
    if (idx == (readU32(mesh + 0x0cu) & 0x3fffffffu)) {
        callVoid(0x03f76650u, kHkMemoryRouterPtrAddr, mesh + 0x04u, 8u);
        idx = readU32(mesh + 0x08u);
    }

    u8* edge1 = readPtr(mesh + 0x04u) + idx * 8u;
    if (edge1 != nullptr) {
        writeU16(edge1 + 0x00u, vertB);
        writeU16(edge1 + 0x02u, 0u);
        writeU16(edge1 + 0x04u, 0u);
        writeU16(edge1 + 0x06u, 0u);
        idx = readU32(mesh + 0x08u);
    }
    writeU32(mesh + 0x08u, idx + 1u);
}

void initReflectedObj04327a78(u8* obj) {
    if (obj == nullptr) {
        return;
    }
    initReflectedBaseVtables<0x10454f10u, 0x10454f80u, 0x10454f98u, 0x10454fc0u, 0x10454fd8u>(obj);
    writeU32(obj + 0x30u, 0x10454ff0u);
}

s32 initMediaSubDecoder(u8* ctx, u8* config, u8* allocator) {
    if (readU32(ctx + 0x04u) == 0u) {
        u8* mem = callPtr(kMemAllocFromAllocatorAddr, allocator, 0x58u);
        if (mem == nullptr) {
            return static_cast<s32>(0xff676981u);
        }

        u8* baseObj = callPtr(0x03c98cecu, 0x58u, mem);
        u8* subDec = nullptr;
        if (baseObj != nullptr) {
            subDec = callPtr(0x03c96648u, baseObj, readU32(ctx + 0x00u));
        }
        writePtr(ctx + 0x04u, subDec);
        if (subDec == nullptr) {
            callVoid(kMemFreeToAllocatorAddr, allocator, mem);
            return static_cast<s32>(0xff676981u);
        }

        const s32 initRes = static_cast<s32>(callU32(0x03c9666cu, subDec, config));
        if (initRes != 0) {
            return initRes;
        }
    }
    return 0;
}

u32 addMeshEdgeToFace(u8* mesh, u8* inOutEdgeIdx, u8* vertexValPtr, u8* edgeTagPtr,
                      u8* outNewEdgeIdx) {
    const u32 edgeTag = readU32(edgeTagPtr);
    const u32 vertexCount = readU32(mesh + 0xe4u);
    const s16 curEdgeIdx = readS16(inOutEdgeIdx);

    s32 vertIdx = 0;
    if (vertexCount == 0u ||
        readU32(readPtr(mesh + 0xe0u) + vertexCount * 4u - 4u) != readU32(vertexValPtr)) {
        botw::GuestLocal<be<u32>> localVert(readU32(vertexValPtr));
        vertIdx = static_cast<s32>(callU32(0x0426cd80u, mesh, localVert.ptr()));
    } else {
        vertIdx = static_cast<s32>(static_cast<s16>(static_cast<s16>(vertexCount) - 1));
    }

    const s16 curEdgeVert = readS16(readPtr(mesh + 0xd4u) + curEdgeIdx * 8);
    if (static_cast<u32>(static_cast<s32>(curEdgeVert)) == static_cast<u32>(vertIdx)) {
        writeU16(outNewEdgeIdx, 0xffffu);
        return 1u;
    }

    const s16 newEdgeIdx = static_cast<s16>(readU32(mesh + 0xd8u));
    if (readU32(mesh + 0xd8u) == (readU32(mesh + 0xdcu) & 0x3fffffffu)) {
        callVoid(0x03f76650u, kHkMemoryRouterPtrAddr, mesh + 0xd4u, 8u);
    }
    writeU32(mesh + 0xd8u, readU32(mesh + 0xd8u) + 1u);

    u8* edgePtr = readPtr(mesh + 0xd4u) + newEdgeIdx * 8;
    writeU16(edgePtr + 0x00u, static_cast<u16>(vertIdx));
    writeU16(edgePtr + 0x02u, static_cast<u16>(curEdgeIdx));
    writeU32(edgePtr + 0x04u, edgeTag);
    writeU16(inOutEdgeIdx, static_cast<u16>(newEdgeIdx));
    writeU16(outNewEdgeIdx, static_cast<u16>(newEdgeIdx));
    return 1u;
}

u8* createCollisionDispatcherWrapper(u8* wrapper, u8* body) {
    if (wrapper == nullptr) {
        wrapper = allocFromHkTlsHeap(0x30u);
        if (wrapper == nullptr) {
            return nullptr;
        }
    }

    callVoid(0x04063becu, wrapper, body);
    writeU32(wrapper + 0x00u, 0x10407b4cu);
    writeU16(wrapper + 0x10u, 1u);
    writeU32(wrapper + 0x18u, 0u);
    wrapper[0x29] = 0u;
    wrapper[0x28] = 0u;
    writeU32(wrapper + 0x24u, readGuestU32(0x10407b38u));

    botw::GuestLocal<std::array<u8, 4>> flagBuf{};
    botw::GuestLocal<std::array<u8, 8>> resultBuf{};
    flagBuf.ptr()->data()[0] = 1u;
    u8* target = readPtr(wrapper + 0x0cu);
    callVoid(readGuestU32(readU32(target) + 0xa4u), target, flagBuf.ptr()->data(),
             resultBuf.ptr()->data());
    writeU16(wrapper + 0x20u, readU16(resultBuf.ptr()->data() + 0x02u));
    writeU16(wrapper + 0x22u, readU16(resultBuf.ptr()->data() + 0x06u));
    callVoid(0x040651fcu, wrapper + 0x10u, wrapper);
    return wrapper;
}

u8* createCollisionAgent040c9c70(u8* agentMgr, u8* bodyA, u8* bodyB) {
    u8* adjA = bodyA + static_cast<s8>(bodyA[0x10]);
    u8* adjB = bodyB + static_cast<s8>(bodyB[0x10]);
    u8* agent = allocFromHkTlsHeap(0x1cu);
    if (agent == nullptr) {
        return nullptr;
    }

    writeU32(agent + 0x00u, 0x103fe8a4u);
    writeU32(agent + 0x04u, 0xffff0001u);
    writeU32(agent + 0x08u, 1u);
    writeU32(agent + 0x00u, 0x1040c2fcu);
    writeU32(agent + 0x00u, 0x1040c35cu);

    const u16 valA = readU16(adjA + 0xa6u);
    const u16 valB = readU16(adjB + 0xa6u);
    writePtr(agent + 0x14u, adjB);
    writePtr(agent + 0x10u, adjA);
    writeU16(agent + 0x18u, (valB < valA) ? valB : valA);
    writeU32(agent + 0x0cu, readU32(agentMgr + 0x08u));
    return agent;
}

u8* createSingletonReflectedObj() {
    u8* obj = allocFromHkTlsHeap(0x24u);
    if (obj == nullptr) {
        return nullptr;
    }

    writeU32(obj + 0x00u, 0x103fe8a4u);
    writeU32(obj + 0x04u, 0xffff0001u);
    obj[0x08] = 1u;
    writeU32(obj + 0x00u, 0x10416c90u);
    writeU32(obj + 0x1cu, 0x10416d90u);
    writeU32(obj + 0x20u, 0x10416dd8u);

    if (readGuestU32(0x104809a8u) == 0u) {
        writeGuestU32(0x104809a8u, callU32(0x0420c3a4u, readGuestU32(0x104809acu),
                                           guestPtr(0x10416c64u), 0x04209ad4u));
    }
    callVoid(0x04207960u, readGuestU32(0x104809a4u), obj + 0x20u);
    return obj + 0x08u;
}

void initReflectedObj04329548(u8* obj) {
    if (obj == nullptr) {
        return;
    }
    initReflectedBaseVtables<0x10455304u, 0x10455364u, 0x1045537cu, 0x104553a4u, 0x104553bcu>(obj);
}

u32 parseMediaMarkerSegment(u8* ctx) {
    u8* stream = readPtr(ctx + 0x1cu);
    u32 avail = readU32(stream + 0x04u);
    u8* dataPtr = readPtr(stream + 0x00u);
    if (avail == 0u) {
        if (callU32(readU32(stream + 0x0cu), ctx) == 0u) {
            return 0u;
        }
        avail = readU32(stream + 0x04u);
        dataPtr = readPtr(stream + 0x00u);
    }

    const u8 byte0 = dataPtr[0];
    --avail;
    ++dataPtr;
    if (avail == 0u) {
        if (callU32(readU32(stream + 0x0cu), ctx) == 0u) {
            return 0u;
        }
        avail = readU32(stream + 0x04u);
        dataPtr = readPtr(stream + 0x00u);
    }

    const u8 byte1 = dataPtr[0];
    const s32 payloadLen =
        static_cast<s32>((static_cast<u32>(byte0) << 8u) | static_cast<u32>(byte1)) - 2;
    u8* errState = readPtr(ctx + 0x00u);
    writeU32(errState + 0x14u, 0x5du);
    writeU32(errState + 0x18u, readU32(ctx + 0x1bcu));
    writeU32(errState + 0x1cu, static_cast<u32>(payloadLen));
    callVoid(readU32(errState + 0x04u), ctx, 1u);

    writePtr(stream + 0x00u, dataPtr + 1);
    writeU32(stream + 0x04u, avail - 1u);
    if (payloadLen > 0) {
        callVoid(readU32(readPtr(ctx + 0x1cu) + 0x10u), ctx, static_cast<u32>(payloadLen));
    }
    return 1u;
}

s32 seekAndInitMediaStream(u8* ctx, u8* streamHandle, u8* outInfo) {
    if (streamHandle == nullptr || outInfo == nullptr) {
        return static_cast<s32>(0xff676984u);
    }

    if (ctx[0x10] != 0u) {
        const u32 targetOff = readU32(ctx + 0x14u) + readU32(ctx + 0x08u);
        const u64 res = callU64(0x03cbf160u, streamHandle, targetOff, 1u);
        if (static_cast<s32>(res) == -1) {
            callVoid(0x03cbf160u, streamHandle, 0u, 3u);
            return -0x80;
        }
        return 0;
    }

    const s32 initRes = static_cast<s32>(callU32(0x03cbf5ccu, ctx, streamHandle, outInfo));
    if (initRes == 0) {
        const u32 targetOff = readU32(ctx + 0x14u) + readU32(ctx + 0x08u);
        const u64 res = callU64(0x03cbf160u, streamHandle, targetOff, 1u);
        if (static_cast<s32>(res) == -1) {
            callVoid(0x03cbf160u, streamHandle, 0u, 3u);
            return -0x80;
        }
        ctx[0x10] = 1u;
        return 0;
    }
    return initRes;
}

void scaleQuantizedFixedPoint(s32 scale, s32 shiftBias, u32 encodedVal, s32 subBias, u8* outScaled,
                              s32 postBias) {
    botw::GuestLocal<be<u32>> decodedShift(0u);
    s32 val = static_cast<s32>(callU32(0x03ccc2b0u, encodedVal, decodedShift.ptr()));
    const s32 baseShift =
        (static_cast<s32>(readU32(reinterpret_cast<u8*>(decodedShift.ptr()))) - subBias) + 0x1f;

    bool neg = val < 0;
    u32 absVal = neg ? static_cast<u32>(-val) : static_cast<u32>(val);
    u32 absScale = static_cast<u32>(scale);
    if (scale < 0) {
        neg = !neg;
        absScale = static_cast<u32>(-scale);
    }

    const u32 loProd = (absVal & 0xffffu) * (absScale & 0xffffu);
    const u32 midProd =
        (absVal >> 16u) * (absScale & 0xffffu) + (absVal & 0xffffu) * (absScale >> 16u);
    u32 hiProd = (absVal >> 16u) * (absScale >> 16u) + ((midProd + (loProd >> 16u)) >> 16u);

    if (neg) {
        const u32 low32 = (midProd << 16u) + loProd;
        hiProd = (low32 == 0u) ? static_cast<u32>(-static_cast<s32>(hiProd)) : ~hiProd;
    }

    const s32 totalShift = (baseShift + shiftBias) - postBias;
    const u32 mag = hiProd << 1u;
    const u32 shiftHi = static_cast<u32>(totalShift) << 26u;
    const s32 shiftLo = static_cast<s32>(static_cast<u32>(totalShift) << 25u);
    u32 finalShift = shiftHi;
    if (static_cast<s32>(shiftHi ^ static_cast<u32>(shiftLo)) < 0) {
        finalShift = ~(0x80000000u ^ static_cast<u32>(shiftLo >> 31));
    }
    writeU32(outScaled, ppcSlw(mag, static_cast<u32>(static_cast<s32>(finalShift) >> 26)));
}

BOTW_EXPORT(0x03c9bb0c, &allocAndGrowMediaBuffer32);
BOTW_EXPORT(0x03cb77fc, &allocAndGrowMediaBuffer8);
BOTW_EXPORT(0x04198764, &createReflectedPropertyAccessor);
BOTW_EXPORT(0x04210340, &approxTanScalar);
BOTW_EXPORT(0x04210d48, &approxCosScalar);
BOTW_EXPORT(0x042018c4, &writeFormattedBlockData);
BOTW_EXPORT(0x03c735ac, &readMediaStreamBytes);
BOTW_EXPORT(0x03caa528, &readMediaFileChunk5);
BOTW_EXPORT(0x0420f5a4, &calcLogDouble);
BOTW_EXPORT(0x04213070, &initStackChunkAndNotify);
BOTW_EXPORT(0x041621c4, &createReflectedAccessor041621c4);
BOTW_EXPORT(0x0419bf64, &createReflectedAccessor0419bf64);
BOTW_EXPORT(0x041a7e88, &createReflectedAccessor041a7e88);
BOTW_EXPORT(0x042126c4, &initWorkerThreadObj);
BOTW_EXPORT(0x03c77e2c, &initBitStreamState);
BOTW_EXPORT(0x03cb5f30, &ensureMediaChunkCapacity);
BOTW_EXPORT(0x041f7ca0, &getReflectedFieldAccessor);
BOTW_EXPORT(0x042c6c7c, &initTwoVertexMeshEdges);
BOTW_EXPORT(0x04327a78, &initReflectedObj04327a78);
BOTW_EXPORT(0x03c98e28, &initMediaSubDecoder);
BOTW_EXPORT(0x04271a28, &addMeshEdgeToFace);
BOTW_EXPORT(0x04067e28, &createCollisionDispatcherWrapper);
BOTW_EXPORT(0x040c9c70, &createCollisionAgent040c9c70);
BOTW_EXPORT(0x04209ad4, &createSingletonReflectedObj);
BOTW_EXPORT(0x04329548, &initReflectedObj04329548);
BOTW_EXPORT(0x03c7a948, &parseMediaMarkerSegment);
BOTW_EXPORT(0x03cbf7f0, &seekAndInitMediaStream);
BOTW_EXPORT(0x03cdf740, &scaleQuantizedFixedPoint);

} // namespace hk
