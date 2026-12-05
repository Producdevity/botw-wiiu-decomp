#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_02a428a4(void* p) { return false; }

extern "C" bool fn_02a428ac(void* p) { return false; }

extern "C" bool fn_02a428b4(void* p) { return true; }

extern "C" bool fn_02a428bc(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a428c8(void* storage) {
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

extern "C" void fn_02a42994(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned char data_10189d90[];

extern "C" unsigned char data_10189d7c[];

extern "C" unsigned char data_10189d9c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0314b24c(void*, void*, void*);

extern "C" void fn_0314b334(void*, void*, void*);

extern "C" void fn_02a42af8(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10189d7c;
            key.string = (const char*)data_10189d90;
            key_ref = &key;
            fn_0314b24c(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_0314b334(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10189d9c;
    }
    last_ref = key_ref;
    fn_0314b334(self, (char*)self + 24, last_ref);
}
