#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_0362907c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03629090(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_036290a4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03629178(BufferedSafeString* self, const SafeString* other) {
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

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_102fd3e4;

namespace {
struct VtableHolder {
    s32 value;
    s32* vtable;
};
} // namespace

extern "C" void fn_03629268(void* storage) {
    VtableHolder* object = (VtableHolder*)storage;
    if (object != 0 || (object = (VtableHolder*)fn_0308e578(8U), object != 0)) {
        object->value = 0;
        object->vtable = &data_102fd3e4;
    }
}

extern "C" s32 data_102fd404;

namespace {
struct ValueTablePair {
    s32 value;
    s32* table;
};
} // namespace

extern "C" void fn_0362937c(void* memory, s32 value) {
    ValueTablePair* object = static_cast<ValueTablePair*>(memory);

    if (object != 0 || (object = static_cast<ValueTablePair*>(fn_0308e578(8U)), object != 0)) {
        object->value = value;
        object->table = &data_102fd404;
    }
}

extern "C" int fn_036293ec() { return 0; }

extern "C" void fn_036293f4() {}

namespace {
struct InferredObject {
    unsigned char unknown_0[12];
    unsigned int value;
};
} // namespace

extern "C" bool fn_036295e4(const InferredObject* object) { return object->value != 0; }
