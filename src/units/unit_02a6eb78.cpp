#include "botw/teardown.h"

extern "C" bool fn_02a6e9d4(void* p) { return false; }

extern "C" bool fn_02a6e9dc(void* p) { return false; }

extern "C" bool fn_02a6e9e4(void* p) { return true; }

extern "C" bool fn_02a6e9ec(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a6e9f8(void* storage) {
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

extern "C" unsigned char data_101934bc[];

extern "C" void* fn_02a6ea38(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_101934bc;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a6ea9c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}
