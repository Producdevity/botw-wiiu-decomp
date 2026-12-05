#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_029bb298(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_029bb36c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029bb380(void* p) { return false; }

extern "C" bool fn_029bb388(void* p) { return false; }

extern "C" bool fn_029bb394(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017bf40[];

extern "C" void* fn_029bb3a0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_1017bf40;
    return storage;
}

extern "C" void fn_029bb404(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029bb418(void* p) { return true; }

extern "C" unsigned data_104f754c;

extern "C" float data_104f7550;

extern "C" float data_104f7554;

extern "C" unsigned data_104f7558;

extern "C" const float data_1017bf38;

extern "C" const float data_1017bf3c;

extern "C" void fn_029bb500() {
    data_104f754c = 0;
    data_104f7550 = data_1017bf38;
    data_104f7554 = data_1017bf3c;
    data_104f7558 = 0x8004efu;
}
