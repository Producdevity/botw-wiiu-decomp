#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" bool fn_02a26080(void* p) { return true; }

extern "C" const float data_10187be8;

extern "C" bool fn_02a264dc(char* self) {
    int offset = 160;
    char* field = self + offset;
    float value = *(float*)field;
    return !(value > data_10187be8);
}

extern "C" void fn_02a26d84(void* object) {
    *(int*)((char*)object + 12) = 0;
    *(int*)((char*)object + 8) = 0;
}

extern "C" bool fn_0378da88(void* context);

extern "C" unsigned char fn_02a281e4(void* context) {
    return static_cast<unsigned char>(fn_0378da88(context) ^ 1u);
}

extern "C" int fn_0378dce8(int, void*, void*);

extern "C" int fn_02a28210(int value, void* index) { return fn_0378dce8(value, index, 0); }

extern "C" void fn_02a28d04(void* object) {
    *(int*)((char*)object + 132) = 0;
    *(int*)((char*)object + 128) = 0;
}

extern "C" void fn_02a2b3a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02a2b3b8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02a2b3cc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02a2b4a0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02a2b574(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02a2b588(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02a2b65c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02a2b730(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" {
extern unsigned char data_10463794;
}

extern "C" unsigned char fn_02a2bb80(void) { return data_10463794; }

extern "C" int fn_02a2bb8c() { return 0; }

extern "C" int fn_02a2bb94() { return 0; }

extern "C" int fn_02a2bb9c() { return 7; }

extern "C" {
extern unsigned char data_10463795;
}

extern "C" unsigned char fn_02a2bba4(void) { return data_10463795; }

extern "C" {
extern float data_10187f5c;
}

extern "C" float fn_02a2bbb0(void) { return data_10187f5c; }
