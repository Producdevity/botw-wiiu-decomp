#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_02a5edd0(void* p) { return false; }

extern "C" bool fn_02a5edd8(void* p) { return false; }

extern "C" bool fn_02a5ede0(void* p) { return true; }

extern "C" bool fn_02a5ede8(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a5edf4(void* storage) {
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

extern "C" void fn_02a5ef18(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_1018fc7c[];

extern "C" unsigned char data_1018fc84[];

extern "C" unsigned char data_1018fc98[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0314b2c0(void*, void*, void*);

extern "C" void fn_0314b1c8(void*, void*, void*);

extern "C" void fn_02a5f56c(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1018fc84;
            key.string = (const char*)data_1018fc7c;
            key_ref = &key;
            fn_0314b2c0(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_0314b1c8(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1018fc98;
    }
    last_ref = key_ref;
    fn_0314b1c8(self, (char*)self + 28, last_ref);
}
