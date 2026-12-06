#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_038cc4cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_038cc4e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_038cc5dc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_038cc6b0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_038cc6c4(void* p) { return (char*)p + 4; }

extern "C" void* fn_038cc6cc(void* p) { return (char*)p + 80; }

extern "C" BufferedSafeString* fn_038cc6d4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_038cc7a8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_038cc87c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e5a0(unsigned size, void* heap, int alignment);

extern "C" void* fn_038ccb44();

extern "C" void fn_038ccc88(void*, void*);

extern "C" void* fn_038ccd88(void* heap) {
    void* memory;
    void* object;

    memory = fn_0308e5a0(0xA8U, heap, 4);
    object = memory;
    if (memory != 0) {
        object = fn_038ccb44();
    }
    fn_038ccc88(object, heap);
    return object;
}

typedef int s32;

extern "C" void fn_038ccdec(void*);

namespace {
struct VtableSlotCallTarget {
    char unknown_0[0xA4];
    void* const* vtable;
};
} // namespace

extern "C" void fn_038cce54(void* object) {
    fn_038ccdec(object);
    if (object != 0) {
        reinterpret_cast<s32 (*)(void*, s32)>(
            static_cast<VtableSlotCallTarget*>(object)->vtable[7])(object, 3);
    }
}

extern "C" unsigned fn_038cd144(void*, unsigned char* object) {
    for (;;) {
        volatile unsigned* value = reinterpret_cast<volatile unsigned*>(object + 8);
        unsigned old = __LWARX(value, 0);
        __DCBST(value, 0);
        if (__STWCX(value, 0, old + 1))
            return old;
    }
}

extern "C" void fn_038ce22c(void* p, unsigned v) { *(unsigned*)((char*)p + 32) = v; }

inline bool store_conditional(volatile void* value, unsigned desired) {
    return __STWCX(value, 0, desired) != 0;
}

extern "C" void fn_038ce22c(void* p, unsigned v);

extern "C" void fn_038ce684(unsigned char* object, unsigned a, unsigned b, unsigned c, unsigned d,
                            unsigned e) {
    fn_038ce22c(object, a);
    *(unsigned*)(object + 0x0) = b;
    *(unsigned*)(object + 0x10) = c;
    *(unsigned*)(object + 0x1c) = d;
    *(unsigned*)(object + 0xc) = e;
    for (;;) {
        volatile unsigned* value = reinterpret_cast<volatile unsigned*>(object + 0x2c);
        unsigned old = __LWARX(value, 0);
        __DCBST(value, 0);
        if (store_conditional(value, old | 0x200))
            return;
    }
}
