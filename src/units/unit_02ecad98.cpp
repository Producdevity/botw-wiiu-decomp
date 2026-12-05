#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_02eca294(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02eca37c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02f07670(void*, const void*);

extern "C" unsigned char data_1021c404[];

extern "C" void* fn_02eca460(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(188);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02f07670(storage, a);
    *(const void**)((char*)storage + 16) = data_1021c404;
    *(unsigned*)((char*)storage + 164) = 0;
    *(unsigned*)((char*)storage + 168) = 0;
    *(unsigned*)((char*)storage + 172) = 0;
    *(unsigned*)((char*)storage + 176) = 0;
    *(unsigned*)((char*)storage + 180) = 0;
    *(unsigned*)((char*)storage + 184) = 0;
    return storage;
}
