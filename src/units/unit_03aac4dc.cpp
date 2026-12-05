#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void* fn_03aa3074(void* p) { return (char*)p + 124; }

extern "C" int fn_03aa308c(void* object) { return (*(unsigned char*)((char*)object + 110)) & 1; }

extern "C" bool fn_03aa30cc(void* p) { return true; }

extern "C" bool fn_03aa30d4(void* p) { return true; }

extern "C" void* fn_03aa31a0(void* p) { return (char*)p + 64; }

extern "C" const float data_10366ee4;

extern "C" bool fn_03aa34ac(void* p) { return !(*(float*)((char*)p + 456) == data_10366ee4); }

extern "C" const float data_10366ee8;

extern "C" bool fn_03aa34cc(void* p) { return !(*(float*)((char*)p + 472) == data_10366ee8); }

extern "C" bool fn_03aa34ec(void* p) { return !(*(float*)((char*)p + 488) == data_10366ee8); }

extern "C" bool fn_03aa350c(void* p) { return !(*(float*)((char*)p + 504) == data_10366ee8); }

extern "C" void fn_03aa50f4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03aa5254(void* p) { return true; }

extern "C" bool fn_03aa5260(void* p) { return true; }

extern "C" void fn_03aa5288(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03aa56a4(void* object);

extern "C" void fn_03aa5e34(void* object);

extern "C" void fn_03abc33c(void* object, int flag);

extern "C" void fn_03aa5f18(void* p) {
    char* self = (char*)p;
    fn_03aa56a4(self + 32);
    fn_03aa5e34(self + 32);
    fn_03abc33c(p, 0);
}

extern "C" void fn_03aa73c8(void* object, float x, float y) {
    *(float*)((char*)object + 220) = x;
    *(float*)((char*)object + 236) = y;
}

extern "C" void fn_03aa7444(void* object, float x, float y) {
    *(float*)((char*)object + 252) = x;
    *(float*)((char*)object + 268) = y;
}

extern "C" void fn_03aab744(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03aab758(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03aab76c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03aaba70(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03aaba84(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03aabb78(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03aabbbc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03aabc00(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03aabcd4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_03aabdec(void* p) { return true; }

extern "C" bool fn_03aabdf4(void* p) { return true; }

extern "C" bool fn_03aabe1c(void* p) { return true; }
