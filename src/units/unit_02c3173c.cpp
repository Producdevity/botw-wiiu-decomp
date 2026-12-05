#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/ghs_intrinsics.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02c21e8c(void* storage) {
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

extern "C" unsigned char data_10463e69;

extern "C" void fn_02c2289c(int value) { data_10463e69 = value; }

extern "C" void fn_02c26104(void* p, const void* q) {
    *(unsigned*)((char*)p + 1868) = *(const unsigned*)((const char*)q + 0);
}

namespace {
struct InferredObject {
    unsigned char padding_0[516];
    unsigned int value;
};
} // namespace

extern "C" bool fn_02c268c0(const InferredObject* object) { return object->value != 0; }

typedef unsigned char u8;

typedef int s32;

extern "C" void fn_02eb6914(void*);

extern "C" void fn_02ec0238(void*);

extern "C" void* data_10469978;

extern "C" u8 data_10463e6a;

extern "C" void fn_02c29274(void) {
    void* manager;

    manager = data_10469978;
    if (manager != 0) {
        if ((s32)data_10463e6a != 0) {
            fn_02ec0238(manager);
        }
        fn_02eb6914(manager);
    }
}

extern "C" unsigned char data_10512abc[];

extern "C" void* fn_02c2d9ec() { return data_10512abc; }

extern "C" unsigned char data_10512bc8[];

extern "C" void* fn_02c2d9f8() { return data_10512bc8; }

extern "C" void fn_02c2f4b4(void*, void*, int);

extern "C" void fn_02c3630c(int, void*);

extern "C" int data_10463e54;

extern "C" void fn_02c2fd70(void* object) {
    if (data_10463e54 != 0 && data_10463e54 == 0xA) {
        fn_02c3630c(1, (void*)1);
    }
    fn_02c2f4b4(object, 0, 1);
}

extern "C" void fn_02c32938(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_02c3295c(void* p) { return (char*)p + 124; }

extern "C" int fn_02c32974(void* object) { return (*(unsigned char*)((char*)object + 110)) & 1; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02c32a8c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02c32b60(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02c32c34(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02c32c48(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02c32ce0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02c32cf4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02c32d08(void* p) { return true; }

extern "C" bool fn_02c32d10(void* p) { return true; }

extern "C" void* fn_02c32d50(void* p) { return (char*)p + 64; }

extern "C" BufferedSafeString* fn_02c32d70(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02c32e44(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02c32f18(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02c32f40(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02c33014(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_02c33280(void* p) { return false; }

extern "C" void fn_02c33288(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02c3329c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" {
extern unsigned char data_10463e6e;
}

extern "C" unsigned char fn_02c33370(void) { return data_10463e6e; }

extern "C" {
extern unsigned char data_10463e79;
}

extern "C" unsigned char fn_02c3337c(void) { return data_10463e79; }

extern "C" bool fn_02c33388(void* p) { return false; }

extern "C" bool fn_02c3339c(void* p) { return false; }

extern "C" bool fn_02c333a8(void* p) { return false; }

extern "C" bool fn_02c333bc(void* p) { return false; }

extern "C" bool fn_02c333c8(void* p) { return false; }

extern "C" bool fn_02c333d0(void* p) { return false; }

extern "C" bool fn_02c333dc(void* p) { return false; }

extern "C" void* fn_02c334fc(void* p) { return (char*)p + 76; }

extern "C" void* fn_02c33504(void* p, unsigned v) {
    *(unsigned*)((char*)p + 12) = v;
    return (char*)p + 4;
}

extern "C" void fn_02c33510(void*, void* q) { *(int*)((char*)q + 0) = 0; }

extern "C" unsigned fn_02c3351c(void* p) { return *(unsigned*)((char*)p + 8); }

typedef void (*Action)(void*, void*);

extern "C" void fn_02c33548(void* p) {
    char* self = (char*)p;
    void* target = *(void**)(self + 8);
    ((Action)(*(void* const* const*)((char*)target + 8))[11])(target, *(void**)(self + 4));
    *(int*)(self + 12) += 1;
}

extern "C" void fn_02c33594(void* p) {
    char* self = (char*)p;
    void* target = *(void**)(self + 8);
    ((Action)(*(void* const* const*)((char*)target + 8))[13])(target, *(void**)(self + 4));
    *(int*)(self + 12) = 0;
    __schedule_barrier();
    *(int*)(self + 8) = 0;
}

extern "C" BufferedSafeString* fn_02c33694(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02c33768(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02c3377c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02c33790(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02c337a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
