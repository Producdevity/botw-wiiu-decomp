#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_037179ac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03717a4c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03717a60(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03717b34(BufferedSafeString* self, const SafeString* other) {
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

namespace {
struct TargetShortClearTarget {
    char unknown_0[0x20];
    short* target;
};
} // namespace

extern "C" void fn_03717e34(void* object) {
    short* target = static_cast<TargetShortClearTarget*>(object)->target;
    if (target != 0) {
        *target = 0;
    }
}

namespace {
struct InferredObject {
    unsigned char unknown_0[50];
    unsigned char value;
};
} // namespace

extern "C" bool fn_03718c48(const InferredObject* object) { return object->value == 2u; }

extern "C" bool fn_03718c5c(const InferredObject* object) { return object->value == 1u; }

extern "C" bool fn_03718c70(void* object) { return (*(unsigned char*)((char*)object + 50)) == 0; }
