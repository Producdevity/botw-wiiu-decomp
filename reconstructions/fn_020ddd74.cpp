#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487634, data_10487638, data_1001bc60,
                            Pointer, data_10486d78, data_10486e2c, data_1001bc50,
                            Pointer, data_10485ed4, data_10486d3c, data_1001bc40,
                            Pointer, data_10485ed0, data_10486d38, data_1001bc30);

extern "C" bool fn_020ddd74(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
