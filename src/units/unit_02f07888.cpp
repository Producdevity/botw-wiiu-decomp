#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02f070c8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02f0719c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_02f074d4(void* p) { return (char*)p + 76; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_036026d0(void*, const void*);

extern "C" unsigned char data_1022212c[];

extern "C" void* fn_02f07670(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(164);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_036026d0(storage, a);
    *(const void**)((char*)storage + 16) = data_1022212c;
    *(unsigned*)((char*)storage + 160) = 0;
    return storage;
}

extern "C" void* fn_02f07d10(void* p) { return (char*)p + 76; }
