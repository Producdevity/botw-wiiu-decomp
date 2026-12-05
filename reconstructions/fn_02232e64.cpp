#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488edc, data_10488ee0, data_1005d36c,
                            Pointer, data_10488ed4, data_10488ed8, data_1005d35c,
                            Pointer, data_10485ed4, data_10486d3c, data_1005d34c,
                            Pointer, data_10485ed0, data_10486d38, data_1005d33c);

extern "C" bool fn_02232e64(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
