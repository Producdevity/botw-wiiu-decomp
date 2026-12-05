#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488298, data_10488294, data_1003b8f0,
                            Pointer, data_10487130, data_10487158, data_1003b8e0,
                            Pointer, data_10485ed4, data_10486d3c, data_1003b8d0,
                            Pointer, data_10485ed0, data_10486d38, data_1003b8c0);

extern "C" bool fn_02197098(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
