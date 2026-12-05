#include "botw/descriptor_predicate.h"
#include "botw/teardown.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a90b28(void* p) { return false; }

extern "C" bool fn_02a90b30(void* p) { return false; }

extern "C" bool fn_02a90b38(void* p) { return true; }

extern "C" bool fn_02a90b40(void* p) { return true; }

extern "C" void* fn_02a90b4c(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_1019b5dc[];

extern "C" void* fn_02a90b8c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0314b124(storage, a);
    *(const void**)((char*)storage + 12) = data_1019b5dc;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a90bf8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" const unsigned char data_1019b5c4;

extern "C" const unsigned char data_10263910;

extern "C" void fn_0314b498(void* receiver, void* object, const void* descriptor);

extern "C" void fn_02a910f8(void* receiver, char* base) {
    descriptor_predicate::call_with_descriptor<fn_0314b498, 20, &data_10263910, &data_1019b5c4>(
        receiver, base);
}
