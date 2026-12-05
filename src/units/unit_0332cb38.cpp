#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/safe_string.h"

extern "C" void fn_0332c7a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0332c88c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_0332c960(void* p) { return false; }

extern "C" bool fn_0332c968(void* p) { return false; }

extern "C" bool fn_0332c970(void* p) { return true; }

extern "C" bool fn_0332c97c(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0332c994(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void fn_0332ca48(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0332ca5c(void* p) { return true; }

extern "C" unsigned char data_102b1acc[];

extern "C" unsigned char data_102b1ad4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" void fn_0332cac4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_102b1acc;
        fn_030ff810(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_102b1ad4;
    }
    fn_030ff810(self, (char*)self + 24, &key);
}

extern "C" unsigned data_1054dfd8;

extern "C" float data_1054dfdc;

extern "C" float data_1054dfe0;

extern "C" unsigned data_1054dfe4;

extern "C" const float data_102b1ae8;

extern "C" const float data_102b1aec;

extern "C" void fn_0332cb38() {
    data_1054dfd8 = 0;
    data_1054dfdc = data_102b1ae8;
    data_1054dfe0 = data_102b1aec;
    data_1054dfe4 = 0x8004efu;
}
