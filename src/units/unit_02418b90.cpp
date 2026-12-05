#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0241772c(void*, const void*);

extern "C" unsigned char data_100ae92c[];

extern "C" void* fn_0241896c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(136);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0241772c(storage, a);
    *(const void**)((char*)storage + 12) = data_100ae92c;
    *(unsigned char*)((char*)storage + 132) = 0;
    return storage;
}

extern "C" bool fn_02418bd0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02418bdc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02418be8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02418bf4(void* p) { return false; }

extern "C" bool fn_02418bfc(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048ab24, data_1048ab28, data_100ae908, Pointer,
                            data_1048ab1c, data_1048ab20, data_100ae8f8, Pointer, data_10485ed4,
                            data_10486d3c, data_100ae8e8, Pointer, data_10485ed0, data_10486d38,
                            data_100ae8d8);

extern "C" bool fn_02418c70(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
