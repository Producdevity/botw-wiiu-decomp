#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489954, data_10489958, data_10078e64,
                            Pointer, data_1048994c, data_10489950, data_10078e54,
                            Pointer, data_10485ed4, data_10486d3c, data_10078e44,
                            Pointer, data_10485ed0, data_10486d38, data_10078e34);

extern "C" bool fn_022e0e6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
