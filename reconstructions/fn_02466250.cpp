#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b014, data_1048b010, data_100bcd2c,
                            Pointer, data_1048b000, data_1048b004, data_100bcd1c,
                            Pointer, data_10485ed4, data_10486d3c, data_100bcd0c,
                            Pointer, data_10485ed0, data_10486d38, data_100bccfc);

extern "C" bool fn_02466250(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
