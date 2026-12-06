#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"

namespace {
struct InferredObject {
    unsigned char unknown_0[4];
    unsigned int value;
};
} // namespace

extern "C" bool fn_02f0cb58(const InferredObject* object) { return object->value == 0; }

extern "C" short fn_02f0cecc(void* p) { return *(short*)((char*)p + 14); }

extern "C" void fn_02f0cf14(void* p) { *((unsigned char*)p + 12) = 1; }

extern "C" void fn_02f0cf20(void* p) { *((unsigned char*)p + 12) = 0; }

extern "C" unsigned char fn_02f0cf2c(void* p) { return *((unsigned char*)p + 12); }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_02f0cf34(const unsigned* value) { return *value; }

extern "C" void fn_02e73dd8(void* object, unsigned flags);

extern "C" void fn_02f0cf3c(void* object, unsigned flags) {
    teardown::destroy<fn_02e73dd8, 0, 0>(object, flags);
}

extern "C" bool fn_02f0d6f0(int value, int index) { return index == 3; }

typedef unsigned int u32;

extern "C" void fn_02f0dbac(void*, void*, void*);

extern "C" unsigned* fn_03a38bf4(unsigned*);

extern "C" void fn_02f0dbc8(void* object, void* context) {
    struct {
        u32 f8;
    } sp;

    fn_02f0dbac(object, context, fn_03a38bf4(&sp.f8));
}

extern "C" void fn_02f118b4(void* context);

extern "C" void fn_02f11ab8(void* context);

extern "C" void fn_02f11e10(void* context) {
    __schedule_barrier();
    fn_02f118b4(context);
    fn_02f11ab8(context);
}

extern "C" int fn_02f0ed40(void*, int);

extern "C" void fn_02f11e10(void*);

extern "C" void fn_02f12114(void*);

extern "C" void fn_02f121a8(void* object) {
    fn_02f11e10(object);
    fn_02f12114(object);
    fn_02f0ed40(object, 0);
    fn_02f0ed40(object, 1);
    fn_02f0ed40(object, 2);
    fn_02f0ed40(object, 3);
    fn_02f0ed40(object, 4);
    fn_02f0ed40(object, 5);
    fn_02f0ed40(object, 6);
}

extern "C" void fn_02f122c0(void* p, unsigned v) { *(unsigned*)((char*)p + 248) = v; }

extern "C" void fn_02f143b8(void* p) {
    char* q = *(char**)((char*)p + 660);
    if (q)
        *(unsigned*)((char*)p + 664) = *(unsigned*)((char*)q + 624);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02f15384(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02f15458(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f155dc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f155f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f15604(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f15618(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02f1562c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02f15700(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02f15958(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f1596c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f15980(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02f15994(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02f15a68(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02f15c24(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02f15cf8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02f15e48(void* p) { return false; }

extern "C" BufferedSafeString* fn_02f15e80(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02f15f54(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02f16028(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_02f16354(void* p) { return (char*)p + 76; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02f1635c(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void fn_02f165ec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f10b04(void* context);

extern "C" void fn_02f10b60(void* context);

extern "C" void fn_02f16600(void* context) {
    __schedule_barrier();
    fn_02f10b04(context);
    fn_02f10b60(context);
}
