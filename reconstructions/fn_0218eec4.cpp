#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488224, data_10488228, data_1003a9f8,
                            Pointer, data_10486efc, data_10486f00, data_1003a9e8,
                            Pointer, data_10485ed4, data_10486d3c, data_1003a9c8,
                            Pointer, data_10485ed0, data_10486d38, data_1003a9b8);

extern "C" bool fn_0218eec4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
