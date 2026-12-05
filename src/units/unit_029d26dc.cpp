#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029d24ac(void* p) { return false; }

extern "C" bool fn_029d24b4(void* p) { return false; }

extern "C" bool fn_029d24c0(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10180018[];

extern "C" void* fn_029d24cc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_10180018;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_029d2538(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029d254c(void* p) { return true; }

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" unsigned char data_1017fff8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029d269c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017fff8;
    }
    fn_030ff774(self, (char*)self + 20, &key);
}
