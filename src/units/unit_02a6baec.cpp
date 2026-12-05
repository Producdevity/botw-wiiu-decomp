#include "botw/teardown.h"

extern "C" bool fn_02a6b958(void* p) { return false; }

extern "C" bool fn_02a6b960(void* p) { return false; }

extern "C" bool fn_02a6b968(void* p) { return true; }

extern "C" bool fn_02a6b970(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a6b97c(void* storage) {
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

extern "C" unsigned char data_10192818[];

extern "C" void* fn_02a6b9bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_10192818;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a6ba20(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned data_10505a10;

extern "C" float data_10505a14;

extern "C" float data_10505a18;

extern "C" unsigned data_10505a1c;

extern "C" const float data_10192810;

extern "C" const float data_10192814;

extern "C" void fn_02a6baec() {
    data_10505a10 = 0;
    data_10505a14 = data_10192810;
    data_10505a18 = data_10192814;
    data_10505a1c = 0x8004efu;
}
