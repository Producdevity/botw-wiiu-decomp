#include "botw/teardown.h"

extern "C" bool fn_02a7cb0c(void* p) { return false; }

extern "C" bool fn_02a7cb14(void* p) { return false; }

extern "C" bool fn_02a7cb1c(void* p) { return true; }

extern "C" bool fn_02a7cb24(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a7cb30(void* storage) {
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

extern "C" unsigned char data_10196618[];

extern "C" void* fn_02a7cb70(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_10196618;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a7cbd4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02a7cc84(void* p) { return false; }

extern "C" bool fn_02a7cc8c(void* p) { return false; }

extern "C" bool fn_02a7cc94(void* p) { return true; }

extern "C" bool fn_02a7cca4(void* p) { return true; }
