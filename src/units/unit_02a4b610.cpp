#include "botw/teardown.h"

extern "C" bool fn_02a4b2f8(void* p) { return false; }

extern "C" bool fn_02a4b300(void* p) { return false; }

extern "C" bool fn_02a4b308(void* p) { return true; }

extern "C" bool fn_02a4b310(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a4b31c(void* storage) {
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

extern "C" unsigned char data_1018b1ec[];

extern "C" void* fn_02a4b35c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_1018b1ec;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a4b3c0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02a4b498(void* p) { return false; }

extern "C" bool fn_02a4b4a0(void* p) { return false; }

extern "C" bool fn_02a4b4a8(void* p) { return true; }

extern "C" bool fn_02a4b4b8(void* p) { return true; }

extern "C" unsigned char data_1018b288[];

extern "C" void* fn_02a4b4c4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_1018b288;
    return storage;
}

extern "C" void fn_02a4b528(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}
