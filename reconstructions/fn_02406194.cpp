#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048aa2c, data_1048aa28, data_100ab5b0,
                            Pointer, data_1048aa24, data_1048aa20, data_100ab5a0,
                            Pointer, data_10485ed4, data_10486d3c, data_100ab590,
                            Pointer, data_10485ed0, data_10486d38, data_100ab580);

extern "C" bool fn_02406194(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
