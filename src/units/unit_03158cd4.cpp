#include "botw/buffered_safe_string.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_031587bc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03158890(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* fn_03158978(void* storage) {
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

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_102879d4;

namespace {
struct VtableHolder {
    s32 value;
    s32* vtable;
};
} // namespace

extern "C" void fn_031589b8(void* storage) {
    VtableHolder* object = (VtableHolder*)storage;
    if (object != 0 || (object = (VtableHolder*)fn_0308e578(8U), object != 0)) {
        object->value = 0;
        object->vtable = &data_102879d4;
    }
}

extern "C" void fn_03158c74(void* p) { *(int*)((char*)p + 0) = 0; }
