#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_03126648(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0312665c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03126670(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03126744(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_031268bc(void*, void*);

namespace {
struct ValueResetDestroyTarget {
    char unknown_0[0xC];
    s32 value;
};
} // namespace

extern "C" void fn_03126a1c(void* object, s32 flags) {
    if (object != 0) {
        static_cast<ValueResetDestroyTarget*>(object)->value = 0;
        fn_031268bc(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void* fn_03126a74(void* map, const void* key);

extern "C" void fn_0378da14(void* handle);

namespace {
struct Entry {
    char unknown_0[0x10];
    char handle_10[1];
};
} // namespace

extern "C" bool fn_031271a8(void* map, const void* key) {
    Entry* entry = (Entry*)fn_03126a74(map, key);
    if (entry) {
        fn_0378da14(entry->handle_10);
        return true;
    }
    return false;
}

extern "C" void* fn_03126a74(void* map, const void* key);

extern "C" void* fn_037b4dd0(void);

extern "C" void* fn_031271f0(void* map, const void* key) {
    unsigned char* node = static_cast<unsigned char*>(fn_03126a74(map, key));
    if (node) {
        return node + 0x10;
    }
    return fn_037b4dd0();
}

extern "C" unsigned data_1054b2bc;

extern "C" float data_1054b2c0;

extern "C" float data_1054b2c4;

extern "C" unsigned data_1054b2c8;

extern "C" const float data_1028416c;

extern "C" const float data_10284170;

extern "C" void fn_03127230() {
    data_1054b2bc = 0;
    data_1054b2c0 = data_1028416c;
    data_1054b2c4 = data_10284170;
    data_1054b2c8 = 0x8004efu;
}
