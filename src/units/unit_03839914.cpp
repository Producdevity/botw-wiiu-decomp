#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" int fn_03839440(void* p) { return 61; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0383945c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03839530(BufferedSafeString* self, const SafeString* other) {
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

extern "C" int data_10325038;

namespace {
struct ValueTableInitTarget {
    int* table;
    int value;
    int value_8;
    int value_c;
};
} // namespace

extern "C" void fn_03839618(void* self, int value) {
    if (self != 0 || (self = fn_0308e578(0x10)) != 0) {
        ValueTableInitTarget* object = static_cast<ValueTableInitTarget*>(self);
        object->value = value;
        object->table = &data_10325038;
        object->value_8 = 0;
        object->value_c = 0;
    }
}

extern "C" void* fn_03839680(void* object) {
    char* value = *(char**)((char*)object + 4);
    return value ? (*(char**)(value)) : value;
}

extern "C" void* fn_03839680(void* context);

extern "C" int fn_03986a50(void* context);

extern "C" int fn_0383974c(void* context) {
    void* component = fn_03839680(context);
    if (component)
        return fn_03986a50(component);
    return 0;
}

extern "C" void fn_03839bd4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03839be8(void* p) { return false; }

extern "C" bool fn_03839bf0(void* p) { return false; }

extern "C" unsigned char data_10324f54[];

extern "C" void* fn_03839bf8() { return data_10324f54; }

extern "C" const float data_1032502c;

extern "C" float fn_03839c04(void* p) { return data_1032502c; }
