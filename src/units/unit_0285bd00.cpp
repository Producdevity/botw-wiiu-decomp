#include "botw/runtime_type_chain.h"

extern "C" bool fn_0285bfcc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0285bfd8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0285bfe4(void* p) { return false; }

extern "C" bool fn_0285bfec(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048d710, data_1048d714, data_10147b9c, Pointer,
                            data_1048d610, data_1048d614, data_10147b7c, Pointer, data_1048a240,
                            data_1048b98c, data_10147b6c, Token, data_10485ed8, data_10486e88,
                            data_10147b5c, Token, data_10485ed0, data_10486d38, data_10147b4c);

extern "C" bool fn_0285c088(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
