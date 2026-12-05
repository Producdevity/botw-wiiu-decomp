#include "botw/teardown.h"

extern "C" bool fn_02a8c314(void* p) { return false; }

extern "C" bool fn_02a8c31c(void* p) { return false; }

extern "C" bool fn_02a8c324(void* p) { return true; }

extern "C" bool fn_02a8c334(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_1019a348[];

extern "C" void* fn_02a8c340(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_1019a348;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a8c3a4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void* data_10469978;

extern "C" bool fn_02ebf0fc(void* object);

extern "C" bool fn_02a8c3f8() {
    void* object = data_10469978;
    if (object) {
        if (fn_02ebf0fc(object))
            return true;
    }
    return false;
}
