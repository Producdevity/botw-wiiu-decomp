#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/safe_string.h"

extern "C" void fn_02a59e20(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02a59e34(void* p) { return false; }

extern "C" bool fn_02a59e3c(void* p) { return false; }

extern "C" bool fn_02a59e44(void* p) { return true; }

extern "C" bool fn_02a59e4c(void* p) { return true; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02a59f2c(BufferedSafeString* self, const SafeString* other) {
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

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a5a000(void* storage) {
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

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a5a0f8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_1018e948[];

extern "C" unsigned char data_1018e93c[];

extern "C" unsigned char data_1018e95c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0314b334(void*, void*, void*);

extern "C" void fn_0314b1c8(void*, void*, void*);

extern "C" void fn_02a5a3a4(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1018e93c;
            key.string = (const char*)data_1018e948;
            key_ref = &key;
            fn_0314b334(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_0314b334(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1018e95c;
    }
    last_ref = key_ref;
    fn_0314b1c8(self, (char*)self + 24, last_ref);
}
