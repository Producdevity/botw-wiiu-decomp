#include "botw/teardown.h"

extern "C" bool fn_02a7526c(void* p) { return false; }

extern "C" bool fn_02a75274(void* p) { return false; }

extern "C" bool fn_02a7527c(void* p) { return true; }

extern "C" bool fn_02a75284(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a75290(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_10194868[];

extern "C" void* fn_02a752d0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_10194868;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a75334(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned data_10506768;

extern "C" float data_1050676c;

extern "C" float data_10506770;

extern "C" unsigned data_10506774;

extern "C" const float data_10194860;

extern "C" const float data_10194864;

extern "C" void fn_02a7543c() {
    data_10506768 = 0;
    data_1050676c = data_10194860;
    data_10506770 = data_10194864;
    data_10506774 = 0x8004efu;
}
