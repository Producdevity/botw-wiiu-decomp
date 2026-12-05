#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048abd8, data_1048abd4, data_100b0b10,
                            Pointer, data_10487038, data_10487034, data_100b0b00,
                            Pointer, data_10485ed4, data_10486d3c, data_100b0af0,
                            Pointer, data_10485ed0, data_10486d38, data_100b0ae0);

extern "C" bool fn_02422d20(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
