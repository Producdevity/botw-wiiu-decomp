#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048b038, data_1048b03c, data_100bda5c,
                            Pointer, data_10487928, data_10487924, data_100bda4c,
                            Pointer, data_10487920, data_1048791c, data_100bda3c,
                            Token, data_10485ed4, data_10486d3c, data_100bda2c,
                            Token, data_10485ed0, data_10486d38, data_100bda1c);

extern "C" bool fn_0246addc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
