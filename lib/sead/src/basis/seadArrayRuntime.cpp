#include "basis/seadArrayRuntime.h"

#include "botw/abi.h"

namespace sead::array_runtime {

namespace {

constexpr u32 cOperatorNewArrayAddr = 0x0308e58cu;
constexpr u32 cOperatorDeleteArrayAddr = 0x0308e6d4u;
constexpr u32 cClearMemoryAddr = 0x04211384u;
constexpr u32 cReportRuntimeErrorAddr = 0x0420cf00u;

constexpr u32 cArraySizeMismatchError = 9;
constexpr u32 cDestroyOnly = 2;

u32 getArrayCookieSize() {
#if BOTW_GUEST_LAYOUT
    constexpr u32 cArrayCookieSizeAddr = 0x104809b8u;
    return *botw::guest_to_host<be<u32>>(cArrayCookieSizeAddr);
#else
    return sizeof(ArrayCookie);
#endif
}

u32 getFunctionAddr(FunctionPtr function, u32 defaultAddr = 0) {
    if (!function)
        return defaultAddr;
#if BOTW_GUEST_LAYOUT
    return botw::host_to_guest(function);
#else
    return static_cast<u32>(reinterpret_cast<uintptr_t>(function));
#endif
}

// Sizes and offsets wrap around like 32-bit addresses.
u8* offsetElement(u8* array, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(botw::host_to_guest(array) + offset);
#else
    return array + static_cast<s32>(offset);
#endif
}

ArrayCookie* getArrayCookie(u8* array) {
    return reinterpret_cast<ArrayCookie*>(offsetElement(array, 0u - getArrayCookieSize()));
}

u32 getArrayByteSize(s32 count, u32 elementSize) {
    const u32 size = static_cast<u32>(count) * elementSize;
    return size != 0 ? size : 1;
}

} // namespace

u8* constructArrayImpl(u8* array, s32 count, u32 elementSize, u32 cookieSize, const u8* copySource,
                       FunctionPtr constructor, FunctionPtr destructor, FunctionPtr allocator,
                       u32 unused0, u32 unused1, u32 zeroFill) {
    u32 clearSize = static_cast<u32>(count) * elementSize;
    if (!array || cookieSize != 0) {
        clearSize = getArrayByteSize(count, elementSize);
        if (!array) {
            const u32 allocationSize = clearSize + cookieSize;
            array = botw::abi::call<u8*>(getFunctionAddr(allocator, cOperatorNewArrayAddr),
                                         allocationSize);
            if (!array)
                return nullptr;
            array = offsetElement(array, cookieSize);
            if (!array)
                return nullptr;
        }
        if (cookieSize != 0) {
            ArrayCookie* cookie = getArrayCookie(array);
            cookie->mByteSize = clearSize;
            cookie->mInvertedCount = ~static_cast<u32>(count);
        }
    }
    if (zeroFill != 0)
        botw::abi::call<void>(cClearMemoryAddr, array, clearSize);

    if (!constructor)
        return array;
    u8* element = array;
    u8* source = const_cast<u8*>(copySource);
    for (s32 i = 0; i < count; ++i) {
        if (source) {
            botw::abi::call<void>(getFunctionAddr(constructor), element, source);
            source = offsetElement(source, elementSize);
        } else {
            // Zeros are passed for the default arguments that the constructor may have.
            botw::abi::call<void>(getFunctionAddr(constructor), element, 0u, 0u, 0u, 0u, 0u, 0u, 0u,
                                  0u);
        }
        element = offsetElement(element, elementSize);
    }
    return array;
}

void destroyArrayImpl(u8* array, s32 count, u32 elementSize, u32 cookieSize, FunctionPtr destructor,
                      u32 freeMemory, FunctionPtr deallocator, u32 passSize) {
    if (!array)
        return;
    u32 byteSize = 0;
    if (count == -1 && cookieSize != 0) {
        const ArrayCookie* cookie = getArrayCookie(array);
        byteSize = cookie->mByteSize;
        count = static_cast<s32>(~static_cast<u32>(cookie->mInvertedCount));
        if (byteSize != getArrayByteSize(count, elementSize))
            reportArraySizeMismatch();
    }
    if (destructor) {
        const u32 elementCount = static_cast<u32>(count);
        u8* element = offsetElement(array, (elementCount - 1u) * elementSize);
        for (u32 i = 0; i < elementCount; ++i) {
            botw::abi::call<void>(getFunctionAddr(destructor), element, cDestroyOnly);
            element = offsetElement(element, 0u - elementSize);
        }
    }
    if (freeMemory != 0) {
        botw::abi::call<void>(getFunctionAddr(deallocator, cOperatorDeleteArrayAddr),
                              offsetElement(array, 0u - cookieSize), byteSize + cookieSize);
    }
}

u8* constructArrayWithCookie(u8* array, s32 count, u32 elementSize, FunctionPtr constructor,
                             FunctionPtr destructor) {
    return constructArrayImpl(array, count, elementSize, getArrayCookieSize(), nullptr, constructor,
                              destructor, nullptr, 0, 0, 0);
}

u8* constructArray(u8* array, s32 count, u32 elementSize, FunctionPtr constructor) {
    return constructArrayImpl(array, count, elementSize, array ? 0 : getArrayCookieSize(), nullptr,
                              constructor, nullptr, nullptr, 0, 0, 0);
}

u8* constructZeroedArray(u8* array, s32 count, u32 elementSize, FunctionPtr constructor,
                         FunctionPtr destructor) {
    return constructArrayImpl(array, count, elementSize, array ? 0 : getArrayCookieSize(), nullptr,
                              constructor, destructor, nullptr, 0, 0, 1);
}

void destroyArray(u8* array, s32 count, u32 elementSize, FunctionPtr destructor, u32 freeMemory) {
    destroyArrayImpl(array, count, elementSize, count == -1 ? getArrayCookieSize() : 0, destructor,
                     freeMemory, nullptr, 0);
}

void reportArraySizeMismatch() {
    botw::abi::tail_call<void>(cReportRuntimeErrorAddr, cArraySizeMismatchError);
}

BOTW_EXPORT(0x0420ca5c, &reportArraySizeMismatch);
BOTW_EXPORT(0x0420ca64, &constructArrayImpl);
BOTW_EXPORT(0x0420cb94, &constructArrayWithCookie);
BOTW_EXPORT(0x0420cbd8, &constructArray);
BOTW_EXPORT(0x0420cc28, &constructZeroedArray);
BOTW_EXPORT(0x0420cc7c, &destroyArrayImpl);
BOTW_EXPORT(0x0420cd64, &destroyArray);

} // namespace sead::array_runtime
