#include "botw/teardown.h"

extern "C" bool fn_02a89bb0(void* p) { return false; }

extern "C" bool fn_02a89bb8(void* p) { return false; }

extern "C" bool fn_02a89bc0(void* p) { return true; }

extern "C" bool fn_02a89bd0(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a89bdc(void* storage) {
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

extern "C" unsigned char data_10199e2c[];

extern "C" void* fn_02a89c1c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_10199e2c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a89c80(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

typedef int s32;

extern "C" int fn_02ebc418(void*);

extern "C" void* data_10469978;

extern "C" s32 fn_02a89cd4(void) {
    s32 count = 0;

    if (data_10469978 != 0) {
        count = fn_02ebc418(data_10469978);
    }
    return count > 0;
}
