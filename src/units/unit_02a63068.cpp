#include "botw/teardown.h"

extern "C" bool fn_02a62ed4(void* p) { return false; }

extern "C" bool fn_02a62edc(void* p) { return false; }

extern "C" bool fn_02a62ee4(void* p) { return true; }

extern "C" bool fn_02a62ef4(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a62f00(void* storage) {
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

extern "C" bool fn_02a62f40(void* p) { return false; }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_101909dc[];

extern "C" void* fn_02a62f48(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_101909dc;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a62fac(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

typedef int s32;

extern "C" int fn_02e18d04(void*);

extern "C" int fn_02ebc4d0(void*, void*);

extern "C" void* data_10469978;

extern "C" s32 fn_02a63000(void) {
    void* next_index = (void*)(fn_02e18d04(0) + 1);
    if ((data_10469978 != 0) && (fn_02ebc4d0(data_10469978, next_index) != 0)) {
        return 1;
    }
    return 0;
}
