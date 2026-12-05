#include "botw/safe_string.h"

extern "C" bool fn_029cf6d0(void* p) { return false; }

extern "C" bool fn_029cf6d8(void* p) { return false; }

extern "C" bool fn_029cf6e4(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017f724[];

extern "C" void* fn_029cf6f0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_1017f724;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned char*)((char*)storage + 24) = 1;
    return storage;
}

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" unsigned char data_1017f704[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029cf764(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017f704;
    }
    fn_030ff7a8(self, (char*)self + 20, &key);
}
