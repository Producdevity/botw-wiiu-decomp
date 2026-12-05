#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_02ecf9c0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02ecf9d4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02ecf9e8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02ecfabc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* fn_0308e578(unsigned size);

extern "C" int data_1021cee4;

extern "C" void fn_02ecfb90(void* self) {
    void* object = self;
    if (object != 0 || (object = fn_0308e578(0xCU)) != 0) {
        *(int*)((char*)object + 0) = 0;
        *(int*)((char*)object + 4) = 0;
        *(int**)((char*)object + 8) = &data_1021cee4;
    }
}

extern "C" void fn_02ecfbdc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02ecfbdc(void* object, unsigned flags);

extern "C" void fn_02ed0de0(void* object, unsigned flags);

extern "C" void fn_02f09738(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_02ecfdcc(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02ed0de0((char*)object + 48, 2U);
        fn_02ecfbdc((char*)object + 36, 2U);
        fn_02f09738((char*)object + 20, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
