#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_0312f9bc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0312facc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0312fba0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0312fd24(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0312fdf8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_031329d8(void* object, void* other) {
    return (*(int*)((char*)object + 660)) - (*(int*)((char*)other + 660));
}

extern "C" unsigned data_1054b30c;

extern "C" float data_1054b310;

extern "C" float data_1054b314;

extern "C" unsigned data_1054b318;

extern "C" const float data_10284cd0;

extern "C" const float data_10284cd4;

extern "C" void fn_03133de8() {
    data_1054b30c = 0;
    data_1054b310 = data_10284cd0;
    data_1054b314 = data_10284cd4;
    data_1054b318 = 0x8004efu;
}
