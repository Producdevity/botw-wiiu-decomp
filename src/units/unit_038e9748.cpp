#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_038e059c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_038e05b0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_038e0684(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_038e0758(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_038e0fe4(int value, void* object) {
    *(int*)((char*)object + 20) = 0;
    *(int*)((char*)object + 24) = 0;
}

extern "C" void fn_038e0ff4(int value, void* object) {
    *(int*)((char*)object + 12) = 0;
    *(int*)((char*)object + 16) = 0;
}

extern "C" void fn_038e1df0(unsigned char* object) {
    for (;;) {
        unsigned old;
        volatile unsigned* value = reinterpret_cast<volatile unsigned*>(object + 12032);
        old = __LWARX(value, 0);
        __DCBST(value, 0);
        if (__STWCX(value, 0, old + 1))
            return;
    }
}

extern "C" void* fn_038e36e8(void* object) {
    return (char*)object - *(unsigned short*)((char*)object - 2);
}

namespace {
struct InferredObject {
    unsigned char unknown_0[8];
    unsigned int value;
};
} // namespace

extern "C" bool fn_038e4ff0(const InferredObject* object) { return object->value != 0; }

extern "C" void fn_038e6800(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_038e6814(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_038e69f8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_038e6cb0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_038e6d84(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

typedef int s32;

extern "C" void fn_0308e6d0(void*);

struct Object;

extern "C" void fn_037e58bc(Object*, unsigned);

extern "C" s32 data_1033463c;

namespace {
struct Layout {
    char unknown_0[0x18];
    s32* vtable;
};
} // namespace

extern "C" void fn_038e6d98(struct Object* object, s32 flags) {
    if (object != 0) {
        ((Layout*)object)->vtable = &data_1033463c;
        fn_037e58bc(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" int fn_038e6e98(void* p) { return 4; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10493fac, data_10496848, data_103345bc, Pointer,
                            data_10485f08, data_1048b0d8, data_103345ac, Pointer, data_10485eec,
                            data_104868ec, data_1033459c, Pointer, data_10485ee8, data_10486a8c,
                            data_1033458c);

extern "C" bool fn_038e6ea0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_038e6f9c(void* p) { return true; }

struct Opaque_037fbcf8;

extern "C" int fn_037fbcf8();

extern "C" int fn_037fbff0();

extern "C" void fn_038e7330(int handle) {
    if (fn_037fbcf8() != 0) {
        fn_037fbff0();
    }
}

extern "C" void fn_037d790c(void* object, unsigned flags);

extern "C" void fn_038e74bc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037d790c, 0, 0>(object, release_flags);
}

extern "C" void fn_038e75fc(int handle) {
    if (fn_037fbcf8() != 0) {
        fn_037fbff0();
    }
}

extern "C" void fn_038e7628(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_038e763c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_038e7710(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_038e77e4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03c07520();

extern "C" void fn_038e7a68() { fn_03c07520(); }

extern "C" unsigned short fn_038e7a6c(void* p) { return *(unsigned short*)((char*)p + 92); }

extern "C" unsigned fn_038e7bd8(void* p) { return *(unsigned*)((char*)p + 44); }

extern "C" unsigned fn_038e7be0(void* p) { return *(unsigned*)((char*)p + 36); }

extern "C" unsigned fn_038e7be8(void* p) { return *(unsigned*)((char*)p + 8); }

extern "C" unsigned fn_038e7bf0(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" unsigned fn_038e7bf8(void* p) { return *(unsigned*)((char*)p + 60); }

extern "C" unsigned short fn_038e7c00(void* p) { return *(unsigned short*)((char*)p + 188); }

extern "C" void fn_038e7c08() {}

extern "C" void fn_038e7c0c(int, int) {}

extern "C" void* fn_038e7c8c(void* p) { return (char*)p + 24; }

extern "C" void fn_038e7c94() {}

extern "C" void fn_038e8718(unsigned int* output, const unsigned int* input) {
    output[6] = input[0];
    output[7] = input[1];
}

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_038e87c8(const unsigned* value) { return *value; }

extern "C" void fn_038e8960(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
