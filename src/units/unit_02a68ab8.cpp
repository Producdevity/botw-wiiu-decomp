#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_02a684c8(void* p) { return false; }

extern "C" bool fn_02a684d0(void* p) { return false; }

extern "C" bool fn_02a684d8(void* p) { return true; }

extern "C" bool fn_02a684e0(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a684ec(void* storage) {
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

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_10191b98[];

extern "C" void* fn_02a6852c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_10191b98;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a68590(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02a68670(void* p) { return false; }

extern "C" bool fn_02a68678(void* p) { return false; }

extern "C" bool fn_02a68680(void* p) { return true; }

extern "C" bool fn_02a68690(void* p) { return true; }

extern "C" void fn_02a68728(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned char data_10191e84[];

extern "C" unsigned char data_10191e8c[];

extern "C" unsigned char data_10191e94[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0314b24c(void*, void*, void*);

extern "C" void fn_02a68a24(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10191e8c;
            key.string = (const char*)data_10191e84;
            key_ref = &key;
            fn_0314b24c(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_0314b24c(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10191e94;
    }
    last_ref = key_ref;
    fn_0314b24c(self, (char*)self + 24, last_ref);
}
