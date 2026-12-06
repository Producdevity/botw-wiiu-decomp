#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_03b9abb8(char* self, unsigned expected) {
    if (*(unsigned*)(self + 1716) == expected)
        *(unsigned*)(self + 1716) = 0;
}

extern "C" void fn_03b9a020(void*, void*);

extern "C" void fn_03ba745c(void*);

namespace {
struct OwnerResourceInitTarget {
    unsigned char unknown_0[4];
    void* owner;
    unsigned char unknown_8[0x38];
    signed char initialized;
    unsigned char unknown_41[0x47];
    void* resource;
};
} // namespace

extern "C" void fn_03b9aefc(void* self) {
    void* resource;
    OwnerResourceInitTarget* object = static_cast<OwnerResourceInitTarget*>(self);

    fn_03b9a020(object->owner, object);
    resource = object->resource;
    if (resource != 0) {
        fn_03ba745c(resource);
    }
    object->initialized = 1;
}

extern "C" void fn_03b9b334(void* object, int value) {
    char* second = *(char**)((char*)object + 68);
    if (second) {
        *(int*)(second + 19588) = value;
    }
}

struct Opaque_03b9b7b4 {
    unsigned char unknown_0[4];
    unsigned int value;
};

extern "C" unsigned int fn_03b9b7b4(const Opaque_03b9b7b4* object) { return object->value + 100u; }

extern "C" void fn_03b9bfe8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03b9bffc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03b9c0d0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03b9c1a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
