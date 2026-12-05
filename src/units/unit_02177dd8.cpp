#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02175ddc(void*, const void*);

extern "C" unsigned char data_100364c0[];

extern "C" const float data_10036478;

extern "C" void* fn_02177974(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(144);
        if (!storage)
            return storage;
    }
    fn_02175ddc(storage, arg);
    *(const void**)((char*)storage + 12) = data_100364c0;
    *(unsigned*)((char*)storage + 128) = 0;
    *(unsigned*)((char*)storage + 132) = 0;
    *(unsigned*)((char*)storage + 136) = 0;
    *(float*)((char*)storage + 140) = data_10036478;
    return storage;
}

extern "C" void fn_02175efc(void* object, unsigned flags);

extern "C" void fn_021779f4(void* object, unsigned flags) {
    teardown::destroy<fn_02175efc, 0, 0>(object, flags);
}

extern "C" bool fn_02177e38(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02177e44(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02177e50(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02177e5c(void* p) { return false; }

extern "C" bool fn_02177e64(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488090, data_10488094, data_10036468, Pointer,
                            data_10487eb8, data_10487ebc, data_10036458, Pointer, data_10485ed4,
                            data_10486d3c, data_10036448, Pointer, data_10485ed0, data_10486d38,
                            data_10036438);

extern "C" bool fn_02177ed8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
