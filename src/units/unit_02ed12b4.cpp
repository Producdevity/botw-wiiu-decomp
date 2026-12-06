#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02ed0ca4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02ed0d78(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02ed0de0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char data_1021d058[];

extern "C" unsigned char data_1021d060[];

extern "C" unsigned char data_1021d06c[];

extern "C" int fn_03a2fe80(int, void*, int);

namespace {
struct HandleValuesTarget {
    int handle;
    int value_4;
    int value_8;
    int value_c;
};
} // namespace

extern "C" void fn_02ed0df4(void* object, int handle) {
    if (handle != 0) {
        reinterpret_cast<HandleValuesTarget*>(object)->handle = handle;
        reinterpret_cast<HandleValuesTarget*>(object)->value_4 =
            fn_03a2fe80(handle, data_1021d060, 0);
        reinterpret_cast<HandleValuesTarget*>(object)->value_8 =
            fn_03a2fe80(reinterpret_cast<HandleValuesTarget*>(object)->handle, data_1021d06c, 1);
        reinterpret_cast<HandleValuesTarget*>(object)->value_c =
            fn_03a2fe80(reinterpret_cast<HandleValuesTarget*>(object)->handle, data_1021d058, 1);
    }
}
