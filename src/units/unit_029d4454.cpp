#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029d4258(void* p) { return false; }

extern "C" bool fn_029d4260(void* p) { return false; }

extern "C" bool fn_029d426c(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10180858[];

extern "C" void* fn_029d4278(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_10180858;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_029d42e4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029d42f8(void* p) { return true; }

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" unsigned char data_10180834[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029d4414(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10180834;
    }
    fn_030ff774(self, (char*)self + 20, &key);
}
