#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0367bee0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0367bfb4(BufferedSafeString* self, const SafeString* other) {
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

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0367c09c(void* storage) {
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

extern "C" void fn_03a4d6dc(void*);

extern "C" void fn_0367d128(unsigned char* flags, int notify) {
    if (notify != 0) {
        fn_03a4d6dc(flags + 0x14);
    }
    unsigned int value = *flags;
    value &= ~2;
    *flags = value;
}

extern "C" void fn_036882b8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0368a1c0(int, int, int);

extern "C" void fn_0368b1ac(int, int, int, int, int);

extern "C" void fn_0368e700(int first, int second, int third, int enabled) {
    if (enabled != 0) {
        fn_0368a1c0(first, second, 0xFF0000);
    }
    fn_0368b1ac(first, second, third, 1, 1);
}

extern "C" void fn_0368e700(int, int, int, int);

extern "C" void fn_0368e930(int value, int index) { fn_0368e700(value, index, value + 10200, 1); }
