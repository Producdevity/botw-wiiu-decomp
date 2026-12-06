#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"

extern "C" int fn_037dda04() { return 0; }

extern "C" void fn_030bb79c(void* object, unsigned flags);

extern "C" void fn_037dda1c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030bb79c, 4, 2>(object, release_flags);
}

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" int fn_037e5ec0(void*);

extern "C" s32 data_1031e554;

namespace {
struct VtableAssignTarget {
    unsigned char unknown_0[0x2C];
    s32* vtable;
};
} // namespace

extern "C" void* fn_037dda70(void* object) {
    void* result;

    result = object;
    if ((result != 0) || (result = fn_0308e578(0x30U), ((result == 0) == 0))) {
        fn_037e5ec0(result);
        static_cast<VtableAssignTarget*>(result)->vtable = &data_1031e554;
    }
    return result;
}

extern "C" void fn_037e6024(void* object, unsigned flags);

extern "C" void fn_037ddac4(void* object, unsigned flags) {
    teardown::destroy<fn_037e6024, 0, 0>(object, flags);
}

extern "C" unsigned fn_037dddc4(void* p) { return *(unsigned*)((char*)p + 48); }

struct Opaque_037dddcc {
    unsigned char unknown_0[12];
    unsigned int value;
};

extern "C" bool fn_037dddcc(const Opaque_037dddcc* object) { return object->value != 0; }

extern "C" void fn_037ddddc(void*) {}

extern "C" unsigned char data_1031e740[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bb614(void* object, unsigned flags);

extern "C" void fn_037ddf00(void*);

extern "C" void fn_037de010(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        {
            const void* const table = data_1031e740;
            (*(const void**)((char*)object + 172)) = table;
        }
        fn_037ddf00(object);
        fn_030bb614((char*)object + 56, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

namespace {
struct InferredObject {
    unsigned char unknown_0[8];
    unsigned char value;
};
} // namespace

extern "C" unsigned int fn_037de398(const InferredObject* object) {
    return (static_cast<unsigned int>(object->value) & 0x1u);
}

extern "C" unsigned fn_037de3b4(void* p) { return *(unsigned*)((char*)p + 32); }

extern "C" unsigned int fn_037de3bc(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 4) & 0x1u);
}

extern "C" unsigned int fn_037de3c8(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 3) & 0x1u);
}

extern "C" void fn_037dfb98(void* object, int value) {
    *(int*)((char*)object + 124) = (*(int*)((char*)object + 124)) + value;
}

extern "C" void fn_037dfba8(void* object, int value) {
    *(int*)((char*)object + 128) = (*(int*)((char*)object + 128)) + value;
}

extern "C" void fn_037e00f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037e0104(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_037e0118(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_037e01ec(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}
