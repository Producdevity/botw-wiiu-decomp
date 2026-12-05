#include "botw/teardown.h"

extern "C" bool fn_02a88f30(void* p) { return false; }

extern "C" bool fn_02a88f38(void* p) { return false; }

extern "C" bool fn_02a88f40(void* p) { return true; }

extern "C" bool fn_02a88f48(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a88f54(void* storage) {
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

extern "C" unsigned char data_10199848[];

extern "C" void* fn_02a88f94(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_10199848;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a88ff8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned data_10506db0;

extern "C" float data_10506db4;

extern "C" float data_10506db8;

extern "C" unsigned data_10506dbc;

extern "C" const float data_10199840;

extern "C" const float data_10199844;

extern "C" void fn_02a89084() {
    data_10506db0 = 0;
    data_10506db4 = data_10199840;
    data_10506db8 = data_10199844;
    data_10506dbc = 0x8004efu;
}
