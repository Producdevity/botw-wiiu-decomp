#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_029b6a88(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_029b6a9c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_029b6b70(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_029b6c44(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029b6c58(void* p) { return false; }

extern "C" bool fn_029b6c60(void* p) { return false; }

extern "C" bool fn_029b6c6c(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017af84[];

extern "C" void* fn_029b6c78(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_1017af84;
    return storage;
}

extern "C" void fn_029b6cdc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029b6cf0(void* p) { return true; }

extern "C" unsigned data_104f6be4;

extern "C" float data_104f6be8;

extern "C" float data_104f6bec;

extern "C" unsigned data_104f6bf0;

extern "C" const float data_1017af7c;

extern "C" const float data_1017af80;

extern "C" void fn_029b6d20() {
    data_104f6be4 = 0;
    data_104f6be8 = data_1017af7c;
    data_104f6bec = data_1017af80;
    data_104f6bf0 = 0x8004efu;
}
