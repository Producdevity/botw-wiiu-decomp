#include "botw/teardown.h"

extern "C" bool fn_02a551a8(void* p) { return false; }

extern "C" bool fn_02a551b0(void* p) { return false; }

extern "C" bool fn_02a551b8(void* p) { return true; }

extern "C" bool fn_02a551c8(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a551d4(void* storage) {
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

extern "C" unsigned char data_1018d7dc[];

extern "C" void* fn_02a55214(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_1018d7dc;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a55278(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

typedef unsigned char u8;

typedef int s32;

extern "C" u8 fn_02dbef3c(void*);

extern "C" u8 fn_02dbef9c(void*);

extern "C" int fn_02dbeffc(int);

extern "C" int data_10464064;

extern "C" s32 fn_02a552cc(void) {
    s32 handle = data_10464064;
    if (handle != 0) {
        if (fn_02dbef3c((void*)handle) != 0) {
            return 1;
        }
        if (fn_02dbef9c((void*)handle) != 0) {
            return 2;
        }
        if (fn_02dbeffc(handle) != 0) {
            return 3;
        }
    }
    return 0;
}
