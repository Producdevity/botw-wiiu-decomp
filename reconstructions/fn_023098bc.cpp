#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489c2c, data_10489c28, data_10080a68,
                            Pointer, data_10487040, data_1048703c, data_10080a58,
                            Pointer, data_10487038, data_10487034, data_10080a48,
                            Token, data_10485ed4, data_10486d3c, data_10080a38,
                            Token, data_10485ed0, data_10486d38, data_10080a28);

extern "C" bool fn_023098bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
