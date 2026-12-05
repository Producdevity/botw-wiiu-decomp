#include "botw/buffered_safe_string.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_029f4bdc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* fn_029f4fe0(void* storage) {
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

extern "C" void fn_029f5020(void* object, void* other) {
    int value = *(int*)object;
    *(unsigned char*)((char*)other + 40) = 1;
    *(int*)((char*)other + 32) = value;
}

extern "C" int fn_029f9b24(int table, int index) {
    if (index < 10) {
        int entries = table + 0x14;
        if ((unsigned int)index < 10U) {
            return entries + index * 0x230;
        }
        return entries;
    }
    return 0;
}

extern "C" int fn_029f9b4c(int table, int index) {
    if (index < 7) {
        int entries = table + 0x15F4;
        if ((unsigned int)index < 7U) {
            return entries + index * 0x230;
        }
        return entries;
    }
    return 0;
}
