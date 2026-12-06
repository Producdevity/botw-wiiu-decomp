#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03148b5c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03148c30(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03148d68(int a0) {}

extern "C" int fn_03148d6c() { return 10; }

extern "C" BufferedSafeString* fn_03148e68(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03148f3c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0378f91c(void*, void*);

extern "C" void* data_1047c244;

namespace {
struct Owner {
    unsigned char unknown_0[0x6A8];
    void* child;
};
} // namespace

extern "C" void fn_03149288(void* object) {
    Owner* self = (Owner*)object;
    void* child = self->child;
    if (child != 0) {
        fn_0378f91c(data_1047c244, child);
        self->child = 0;
    }
}

extern "C" int fn_03149588(void*, void*);

extern "C" int fn_03149858(void*);

extern "C" int fn_031499b8(void*, void*);

extern "C" void fn_03149adc(void*, void*);

extern "C" void fn_03149b5c(void* self, int key) {
    int entry = fn_03149588(self, (void*)key);
    if (entry != 0) {
        *(unsigned short*)(entry + 0x686) = *(unsigned short*)(entry + 0x686) + 1;
        return;
    }
    entry = fn_03149858(self);
    if (entry != 0 && fn_031499b8((void*)entry, (void*)key) != 0) {
        fn_03149adc(self, (void*)entry);
    }
}

extern "C" unsigned char fn_0314aa88(void* object) {
    unsigned char value = *(unsigned char*)((char*)object + 1675);
    *(unsigned char*)((char*)object + 1675) = 0;
    return value;
}

extern "C" void fn_0314ae04(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0314ae18(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0314ae2c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0314af00(BufferedSafeString* self, const SafeString* other) {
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
