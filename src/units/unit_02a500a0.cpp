#include "botw/teardown.h"

extern "C" bool fn_02a4fa24(void* p) { return false; }

extern "C" bool fn_02a4fa2c(void* p) { return false; }

extern "C" bool fn_02a4fa34(void* p) { return true; }

extern "C" bool fn_02a4fa3c(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a4fa48(void* storage) {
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

extern "C" unsigned char data_1018c2e4[];

extern "C" void* fn_02a4fa88(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_1018c2e4;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a4faec(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

typedef int s32;

typedef unsigned int u32;

extern "C" int fn_0330e9c0(void*);

extern "C" void* data_1046d780;

extern "C" s32 fn_02a4fb40(void) {
    if (data_1046d780 != 0) {
        s32 count = fn_0330e9c0(data_1046d780);
        if (((u32)(count | (count - 1)) >> 31U) == 0) {
            return 1;
        }
    }
    return 0;
}

extern "C" bool fn_02a4fb98(void* p) { return false; }

extern "C" bool fn_02a4fba0(void* p) { return false; }

extern "C" bool fn_02a4fba8(void* p) { return true; }

extern "C" bool fn_02a4fbb8(void* p) { return true; }

extern "C" unsigned char data_1018c578[];

extern "C" void* fn_02a4fbc4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_1018c578;
    return storage;
}

extern "C" void fn_02a4fc28(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}
