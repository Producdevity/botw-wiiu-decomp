#include "botw/teardown.h"

extern "C" bool fn_02a91b90(void* p) { return false; }

extern "C" bool fn_02a91b98(void* p) { return false; }

extern "C" bool fn_02a91ba0(void* p) { return true; }

extern "C" bool fn_02a91bb0(void* p) { return true; }

extern "C" bool fn_02a91bbc(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_1019b790[];

extern "C" void* fn_02a91bc4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_1019b790;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a91c28(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned data_10507a80;

extern "C" float data_10507a84;

extern "C" float data_10507a88;

extern "C" unsigned data_10507a8c;

extern "C" const float data_1019b788;

extern "C" const float data_1019b78c;

extern "C" void fn_02a92010() {
    data_10507a80 = 0;
    data_10507a84 = data_1019b788;
    data_10507a88 = data_1019b78c;
    data_10507a8c = 0x8004efu;
}
