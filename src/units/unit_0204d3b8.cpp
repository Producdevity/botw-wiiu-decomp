#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/ghs_intrinsics.h"

extern "C" void* fn_02040758(void* p) { return static_cast<char*>(p) + 40; }

extern "C" void* fn_02040760(void* p) { return static_cast<char*>(p) + 88; }

extern "C" void fn_02041364(unsigned char* object, unsigned int value) {
    *reinterpret_cast<unsigned int*>(object + 3736) = value;
}

// Observed behavior: call bound function and test whether its signed result is nonnegative.
// Original types and names are unknown.
extern "C" int fn_02041390(void* context);

extern "C" bool fn_020414f4(void* context) { return fn_02041390(context) >= 0; }

namespace {
struct Table {
    unsigned char unknown_0[576];
    unsigned count;
    char** entries;
};
struct Owner {
    unsigned char unknown_0[120];
    Table* table;
};
struct OwnerContext {
    unsigned char unknown_0[924];
    Owner* owner;
};
} // namespace

extern "C" char* fn_0204151c(void* context) {
    const OwnerContext* object = static_cast<const OwnerContext*>(context);
    Table* table = object->owner->table;
    char** entry = table->entries;
    if (table->count > 58)
        entry += 58;
    return *entry;
}

extern "C" char* fn_0204151c(void* context);

extern "C" float fn_02041540(void* context) {
    return *reinterpret_cast<volatile float*>(static_cast<char*>(fn_0204151c(context)) + 140);
}

extern "C" char* fn_020415a4(void* context) { return fn_0204151c(context) + 156; }

extern "C" int data_1049a38c;

extern "C" int fn_02041b14() { return data_1049a38c & 1; }

typedef int s32;

typedef unsigned int u32;

extern "C" char* fn_0204151c(void*);

namespace {
struct Data {
    char unknown_0[0x3C];
    u32 mode;
};
} // namespace

extern "C" s32 fn_02041b24(void* object) {
    u32 mode;

    mode = ((Data*)fn_0204151c(object))->mode;
    switch (mode) {
    case 1:
        return 6;
    case 2:
        return 3;
    default:
        return 0;
    }
}

extern "C" void fn_02046870(int a, void* b, void* c, const char* d) {}

typedef void (*Fn)(void*);

extern "C" unsigned fn_0204dec0(void* p) {
    void* const* vt = *(void* const**)((char*)p + 4);
    ((Fn)vt[7])(p);
    return *(unsigned*)((char*)p + 0);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0204defc(void* context) {
    if (!context)
        context = fn_0308e578(12);
    return context;
}

extern "C" void fn_0204df4c(unsigned short* flags, int bit) {
    unsigned short mask = 1;
    unsigned short value = *flags;
    mask <<= bit;
    value |= mask;
    *flags = value;
}

extern "C" bool fn_0204df64(void* object, int value) {
    int* field = (int*)((char*)object + 0);
    int bits = *field & value;
    return bits != 0;
}

extern "C" void* fn_0204dfa4(void* context) {
    if (!context)
        context = fn_0308e578(48);
    return context;
}

// Observed behavior: copy three floats into a strided column. Original types and names are unknown.
extern "C" void fn_0204dfd0(float* matrix, const float* vector) {
    matrix[3] = vector[0];
    matrix[7] = vector[1];
    matrix[11] = vector[2];
}

extern "C" void fn_0204e15c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0204e170(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_0204e26c(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_0204e340(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char* fn_0204e37c(unsigned char* object) { return object + 12; }

extern "C" BufferedSafeString* fn_0204e564(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_0204e638(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_0204e70c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0204e7a8(void*) { return false; }

extern "C" bool fn_0204e7b0(void*) { return false; }

extern "C" bool fn_0204e7c0(void*) { return false; }

extern "C" void* fn_0204e90c(void* p) { return static_cast<char*>(p) + 16; }

extern "C" void* fn_0204e914(void* p) { return static_cast<char*>(p) + 16; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x10);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0204e91c(void* object, unsigned flags) { destroy(object, flags); }

extern "C" const float data_10008a00;

extern "C" float fn_0204e9b8(void* p) { return data_10008a00; }

extern "C" int fn_0378dce8(int, void*, void*);

extern "C" int fn_0204edd0(int value, void* index) { return fn_0378dce8(value, index, 0); }

extern "C" void* fn_0204edd8(void* p, unsigned i) {
    char* base = *(char**)((char*)p + 4);
    if (i < *(unsigned*)((char*)p + 0))
        base += i * 12;
    return base;
}
