#include "botw/buffered_safe_string.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03859b1c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* fn_03859c64(void* storage) {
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

extern "C" unsigned data_10580d3c;

extern "C" float data_10580d40;

extern "C" float data_10580d44;

extern "C" unsigned data_10580d48;

extern "C" const float data_10327f90;

extern "C" const float data_10327f94;

extern "C" void fn_03859d6c() {
    data_10580d3c = 0;
    data_10580d40 = data_10327f90;
    data_10580d44 = data_10327f94;
    data_10580d48 = 0x8004efu;
}
