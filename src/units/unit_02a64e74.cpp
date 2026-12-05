#include "botw/teardown.h"

extern "C" bool fn_02a64b14(void* p) { return false; }

extern "C" bool fn_02a64b1c(void* p) { return false; }

extern "C" bool fn_02a64b24(void* p) { return true; }

extern "C" bool fn_02a64b2c(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a64b38(void* storage) {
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

extern "C" unsigned char data_10190f30[];

extern "C" void* fn_02a64b78(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_10190f30;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a64bdc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02a64ce0(void* p) { return false; }

extern "C" bool fn_02a64ce8(void* p) { return false; }

extern "C" bool fn_02a64cf0(void* p) { return true; }

extern "C" bool fn_02a64d00(void* p) { return true; }

extern "C" unsigned char data_10190fd4[];

extern "C" void* fn_02a64d0c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_10190fd4;
    return storage;
}

extern "C" void fn_02a64d70(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}
