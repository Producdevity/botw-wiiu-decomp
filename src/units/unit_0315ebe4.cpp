#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" int fn_0315e19c() { return 0; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0315e278(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10288524[];

extern "C" void* fn_0315e508(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_10288524;
    return storage;
}

extern "C" bool fn_0315e56c(void* p) { return false; }

extern "C" bool fn_0315e574(void* p) { return false; }

extern "C" bool fn_0315e57c(void* p) { return true; }

extern "C" bool fn_0315e598(void* p) { return true; }

extern "C" void fn_0315e5a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_1054b5f0;

extern "C" float data_1054b5f4;

extern "C" float data_1054b5f8;

extern "C" unsigned data_1054b5fc;

extern "C" const float data_10288658;

extern "C" const float data_1028865c;

extern "C" void fn_0315ebe4() {
    data_1054b5f0 = 0;
    data_1054b5f4 = data_10288658;
    data_1054b5f8 = data_1028865c;
    data_1054b5fc = 0x8004efu;
}
