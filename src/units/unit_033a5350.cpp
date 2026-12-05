#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_033a42b4(void* storage) {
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

extern "C" unsigned char data_1054f744[];

extern "C" void* fn_033a42f4() { return data_1054f744; }

extern "C" unsigned char data_1054f6f4[];

extern "C" void* fn_033a4300() { return data_1054f6f4; }

extern "C" unsigned char data_1054f6fc[];

extern "C" void* fn_033a430c() { return data_1054f6fc; }

extern "C" unsigned char data_1054f704[];

extern "C" void* fn_033a4318() { return data_1054f704; }

extern "C" unsigned char data_1054f71c[];

extern "C" void* fn_033a4330() { return data_1054f71c; }

extern "C" unsigned char data_1054f734[];

extern "C" void* fn_033a4354() { return data_1054f734; }

extern "C" unsigned char data_1054f74c[];

extern "C" void* fn_033a436c() { return data_1054f74c; }

extern "C" unsigned data_1054f76c;

extern "C" float data_1054f770;

extern "C" float data_1054f774;

extern "C" unsigned data_1054f778;

extern "C" const float data_102b9cb8;

extern "C" const float data_102b9cbc;

extern "C" void fn_033a5350() {
    data_1054f76c = 0;
    data_1054f770 = data_102b9cb8;
    data_1054f774 = data_102b9cbc;
    data_1054f778 = 0x8004efu;
}

extern "C" void fn_033a5390(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_033a53a4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_033a5478(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_033a554c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char data_102b9bf8[];

extern "C" void* fn_033a5560() { return data_102b9bf8; }
