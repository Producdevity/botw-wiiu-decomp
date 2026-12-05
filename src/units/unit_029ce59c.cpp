#include "botw/safe_string.h"

extern "C" bool fn_029ce3e0(void* p) { return false; }

extern "C" bool fn_029ce3e8(void* p) { return false; }

extern "C" bool fn_029ce3f4(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017f3c8[];

extern "C" void* fn_029ce400(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_1017f3c8;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" unsigned char data_1017f3a8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029ce46c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017f3a8;
    }
    fn_030ff7a8(self, (char*)self + 20, &key);
}
