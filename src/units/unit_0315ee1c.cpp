#include "botw/teardown.h"

extern "C" bool fn_0315ec24(void* p) { return false; }

extern "C" bool fn_0315ec2c(void* p) { return false; }

extern "C" bool fn_0315ec34(void* p) { return true; }

extern "C" bool fn_0315ec40(void* p) { return true; }

extern "C" void fn_0315ec54(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_102886e0[];

extern "C" void* fn_0315ec68(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_102886e0;
    return storage;
}

extern "C" bool fn_0315eccc(void* p) { return false; }

extern "C" bool fn_0315ecd4(void* p) { return false; }

extern "C" bool fn_0315ecdc(void* p) { return false; }

extern "C" bool fn_0315ece8(void* p) { return true; }

extern "C" bool fn_0315ecf4(void* p) { return true; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0315ed00(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_1028894c[];

extern "C" void* fn_0315ed54(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_1028894c;
    return storage;
}

extern "C" void fn_0315edb8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}
