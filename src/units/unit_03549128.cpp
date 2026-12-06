#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_03548354(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03548368(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0354843c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03548510(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0354e69c(void*, unsigned);

extern "C" unsigned char data_102dfd84[];

extern "C" void fn_035486b0(void* self, unsigned flags) {
    unsigned char* vtable = data_102dfd84;
    if (self != 0) {
        *(unsigned char**)self = vtable;
        fn_0354e69c(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" int fn_03549050(char* self) {
    if (*(unsigned char*)(self + 288) != 0)
        return 999;
    return *(int*)(self + 220);
}

extern "C" void fn_0354ebac(void*);

extern "C" void fn_03bb6048(int);

namespace {
struct ValueGatedFlagTarget {
    char unknown_0[0x6C];
    int value_6c;
    char unknown_70[0xB2];
    unsigned char flag_122;
};
} // namespace

extern "C" void fn_0354906c(void* object) {
    fn_03bb6048((int)object + 0xEC);
    fn_0354ebac(object);
    if (static_cast<ValueGatedFlagTarget*>(object)->value_6c == 0) {
        static_cast<ValueGatedFlagTarget*>(object)->flag_122 = 0;
    }
}
