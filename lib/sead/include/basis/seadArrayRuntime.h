#pragma once

#include "botw/mem.h"

/// Array construction and destruction helpers that the Green Hills compiler emits calls to for
/// new[], delete[] and array members.
namespace sead::array_runtime {

/// Function in guest code.
using FunctionPtr = const void*;

/// Precedes the elements of arrays that are allocated with new[].
struct ArrayCookie {
    be<u32> mByteSize;
    be<u32> mInvertedCount;
};
BOTW_CHECK_SIZE(ArrayCookie, 8);

/// Allocates the array if it is null, and passes each element to the constructor. If copySource is
/// not null, its elements are passed as the second argument.
u8* constructArrayImpl(u8* array, s32 count, u32 elementSize, u32 cookieSize, const u8* copySource,
                       FunctionPtr constructor, FunctionPtr destructor, FunctionPtr allocator,
                       u32 unused0, u32 unused1, u32 zeroFill);

/// Destroys the elements from last to first. A count of -1 is replaced by the one in the cookie.
void destroyArrayImpl(u8* array, s32 count, u32 elementSize, u32 cookieSize, FunctionPtr destructor,
                      u32 freeMemory, FunctionPtr deallocator, u32 passSize);

/// Constructs an array that always has a cookie.
u8* constructArrayWithCookie(u8* array, s32 count, u32 elementSize, FunctionPtr constructor,
                             FunctionPtr destructor);

/// Constructs an array member, or allocates an array with a cookie if array is null.
u8* constructArray(u8* array, s32 count, u32 elementSize, FunctionPtr constructor);

/// Like constructArray, but the elements are filled with zeros first.
u8* constructZeroedArray(u8* array, s32 count, u32 elementSize, FunctionPtr constructor,
                         FunctionPtr destructor);

/// Destroys an array member, or an array with a cookie if count is -1.
void destroyArray(u8* array, s32 count, u32 elementSize, FunctionPtr destructor, u32 freeMemory);

void reportArraySizeMismatch();

} // namespace sead::array_runtime
