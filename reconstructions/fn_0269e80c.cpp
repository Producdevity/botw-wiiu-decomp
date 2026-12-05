#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104892cc, data_1048c4e8, data_1010bce0,
                            Pointer, data_104892c8, data_1048b1fc, data_1010bc30,
                            Pointer, data_10485ed8, data_10486e88, data_1010bc20,
                            Pointer, data_10485ed0, data_10486d38, data_1010bba8);

extern "C" bool fn_0269e80c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
