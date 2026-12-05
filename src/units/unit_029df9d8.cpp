#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029df65c(void* p) { return false; }

extern "C" bool fn_029df664(void* p) { return false; }

extern "C" bool fn_029df670(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029c8948(void*, const void*);

extern "C" unsigned char data_10183708[];

extern "C" void* fn_029df67c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_029c8948(storage, a);
    *(const void**)((char*)storage + 16) = data_10183708;
    *(unsigned*)((char*)storage + 40) = 0;
    *(unsigned*)((char*)storage + 44) = 0;
    return storage;
}

extern "C" void fn_029c89b4(void* object, unsigned flags);

extern "C" void fn_029df6ec(void* object, unsigned flags) {
    teardown::destroy<fn_029c89b4, 0, 0>(object, flags);
}

extern "C" unsigned char data_101836e8[];

extern "C" unsigned char data_101836f0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029c8a18(void* arg0);

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" void fn_029df950(void* self) {
    SafeString key;
    if (true) {
        fn_029c8a18(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101836e8;
        fn_030ff7a8(self, (char*)self + 40, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101836f0;
    }
    fn_030ff7a8(self, (char*)self + 44, &key);
}
