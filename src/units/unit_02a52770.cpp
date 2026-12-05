#include "botw/descriptor_predicate.h"
#include "botw/teardown.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a52420(void* p) { return false; }

extern "C" bool fn_02a52428(void* p) { return false; }

extern "C" bool fn_02a52430(void* p) { return true; }

extern "C" bool fn_02a52438(void* p) { return true; }

extern "C" void* fn_02a52444(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_1018cdcc[];

extern "C" void* fn_02a52484(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0314b124(storage, a);
    *(const void**)((char*)storage + 12) = data_1018cdcc;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a524f0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" const unsigned char data_1018cda8;

extern "C" const unsigned char data_10263910;

extern "C" void fn_0314b5a0(void* receiver, void* object, const void* descriptor);

extern "C" void fn_02a526ec(void* receiver, char* base) {
    descriptor_predicate::call_with_descriptor<fn_0314b5a0, 20, &data_10263910, &data_1018cda8>(
        receiver, base);
}
