#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02359f24(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02357934(void*, const void*);

extern "C" unsigned char data_1008dd40[];

extern "C" void* fn_02359f2c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(120);
        if (!storage)
            return storage;
    }
    fn_02357934(storage, arg);
    *(const void**)((char*)storage + 12) = data_1008dd40;
    return storage;
}

extern "C" void fn_02357a28(void* object, unsigned flags);

extern "C" void fn_02359f90(void* object, unsigned flags) {
    teardown::destroy<fn_02357a28, 0, 0>(object, flags);
}

extern "C" bool fn_0235a270(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0235a27c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0235a288(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0235a294(void* p) { return false; }

extern "C" bool fn_0235a29c(void* p) { return false; }

extern "C" bool fn_0235a2a4(void* p) { return true; }

extern "C" bool fn_0235a2ac(void* p) { return false; }

extern "C" bool fn_0235a2b4(void* p) { return false; }

extern "C" bool fn_0235a2bc(void* p) { return true; }

extern "C" bool fn_0235a2c8(void* p) { return false; }

extern "C" bool fn_0235a2d0(void* p) { return false; }

extern "C" bool fn_0235a2d8(void* p) { return true; }

extern "C" bool fn_0235a2e0(void* p) { return false; }

extern "C" bool fn_0235a300(void* p) { return false; }

extern "C" bool fn_0235a308(void* p) { return true; }

extern "C" bool fn_0235a310(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a084, data_1048a088, data_1008dd24, Pointer,
                            data_10487fcc, data_10487fd0, data_1008dd14, Pointer, data_10485ed4,
                            data_10486d3c, data_1008dd04, Pointer, data_10485ed0, data_10486d38,
                            data_1008dcf4);

extern "C" bool fn_0235a318(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
