#include "botw/teardown.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02aa5338(void* p) { return false; }

extern "C" bool fn_02aa5340(void* p) { return false; }

extern "C" bool fn_02aa5348(void* p) { return true; }

extern "C" bool fn_02aa5350(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02aa535c(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_101a06a4[];

extern "C" void* fn_02aa539c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_101a06a4;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02aa5400(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02aa5480(void* p) { return false; }

extern "C" bool fn_02aa5488(void* p) { return false; }

extern "C" bool fn_02aa5490(void* p) { return true; }

extern "C" bool fn_02aa54a0(void* p) { return true; }

extern "C" unsigned char data_101a0908[];

extern "C" void* fn_02aa54ac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_101a0908;
    return storage;
}

extern "C" void fn_02aa5510(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}
