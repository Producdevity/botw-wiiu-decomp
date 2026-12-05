#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_03617ffc(void* storage) {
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

extern "C" int fn_0361803c() { return 0; }

typedef signed char s8;

extern "C" void* fn_0308e578(unsigned);

struct FastMutexSection;

extern "C" FastMutexSection* fn_030bb49c(FastMutexSection*);

namespace {
struct Object {
    char padding_0[0x10];
    s8 enabled;
    char padding_11[3];
    char mutex[0x3C];
};
} // namespace

extern "C" void* fn_03618044(void* memory) {
    Object* object = (Object*)memory;

    if ((object != 0) || (object = (Object*)fn_0308e578(0x50U), ((object == 0) == 0))) {
        object->enabled = 1;
        fn_030bb49c((FastMutexSection*)object->mutex);
    }
    return object;
}

extern "C" unsigned char fn_036181ec(void* p) { return *((unsigned char*)p + 16); }

extern "C" void fn_03618f58(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03618f6c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03619040(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03619114(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0361953c(void* context) {
    if (!context)
        context = fn_0308e578(16);
    return context;
}

extern "C" void fn_036196c8(void*, void*) {}
