#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_03951f74(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03951f88(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0395205c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03952130(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned fn_03952144(void* p) { return *(unsigned*)((char*)p + 0); }

extern "C" int fn_0395214c(void* p) { return 26; }

extern "C" unsigned data_105956fc;

extern "C" float data_10595700;

extern "C" float data_10595704;

extern "C" unsigned data_10595708;

extern "C" const float data_103412bc;

extern "C" const float data_103412c0;

extern "C" void fn_03952fa4() {
    data_105956fc = 0;
    data_10595700 = data_103412bc;
    data_10595704 = data_103412c0;
    data_10595708 = 0x8004efu;
}
