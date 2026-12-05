#include "botw/teardown.h"

extern "C" bool fn_029c76dc(void* p) { return false; }

extern "C" bool fn_029c76e4(void* p) { return false; }

extern "C" bool fn_029c76f0(void* p) { return true; }

extern "C" bool fn_029c76fc(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029c7390(void*, const void*);

extern "C" unsigned char data_1017de80[];

extern "C" void* fn_029c7708(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    fn_029c7390(storage, arg);
    *(const void**)((char*)storage + 16) = data_1017de80;
    return storage;
}

extern "C" void fn_029c7400(void* object, unsigned flags);

extern "C" void fn_029c776c(void* object, unsigned flags) {
    teardown::destroy<fn_029c7400, 0, 0>(object, flags);
}
