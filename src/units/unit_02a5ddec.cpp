#include "botw/descriptor_predicate.h"
#include "botw/teardown.h"
#include "botw/zeroed_pair.h"

extern "C" bool fn_02a5db98(void* p) { return false; }

extern "C" bool fn_02a5dba0(void* p) { return false; }

extern "C" bool fn_02a5dba8(void* p) { return true; }

extern "C" bool fn_02a5dbb0(void* p) { return true; }

extern "C" void* fn_02a5dbbc(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_1018f6b0[];

extern "C" void* fn_02a5dbfc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0314b124(storage, a);
    *(const void**)((char*)storage + 12) = data_1018f6b0;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a5dc68(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" const unsigned char data_1018f6a0;

extern "C" const unsigned char data_10263910;

extern "C" void fn_0314b498(void* receiver, void* object, const void* descriptor);

extern "C" void fn_02a5dd68(void* receiver, char* base) {
    descriptor_predicate::call_with_descriptor<fn_0314b498, 20, &data_10263910, &data_1018f6a0>(
        receiver, base);
}
