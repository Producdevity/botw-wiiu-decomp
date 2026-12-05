#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029d6c88(void* p) { return false; }

extern "C" bool fn_029d6c90(void* p) { return false; }

extern "C" bool fn_029d6c9c(void* p) { return true; }

extern "C" void* fn_029d6ca8(void* p) { return (char*)p + 24; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10181598[];

extern "C" void* fn_029d6cb0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_10181598;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_029d6d1c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029d6d30(void* p) { return true; }

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" unsigned char data_10181574[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029d6e08(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10181574;
    }
    fn_030ff7a8(self, (char*)self + 20, &key);
}
