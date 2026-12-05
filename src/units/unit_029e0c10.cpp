#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029e08a0(void* p) { return false; }

extern "C" bool fn_029e08a8(void* p) { return false; }

extern "C" bool fn_029e08b4(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029c8948(void*, const void*);

extern "C" unsigned char data_10183a30[];

extern "C" void* fn_029e08c0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_029c8948(storage, a);
    *(const void**)((char*)storage + 16) = data_10183a30;
    *(unsigned*)((char*)storage + 40) = 0;
    *(unsigned*)((char*)storage + 44) = 0;
    return storage;
}

extern "C" void fn_029c89b4(void* object, unsigned flags);

extern "C" void fn_029e0930(void* object, unsigned flags) {
    teardown::destroy<fn_029c89b4, 0, 0>(object, flags);
}

extern "C" unsigned char data_10183a04[];

extern "C" unsigned char data_10183a0c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029c8a18(void* arg0);

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" void fn_029e0b88(void* self) {
    SafeString key;
    if (true) {
        fn_029c8a18(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10183a04;
        fn_030ff7a8(self, (char*)self + 40, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10183a0c;
    }
    fn_030ff7a8(self, (char*)self + 44, &key);
}
