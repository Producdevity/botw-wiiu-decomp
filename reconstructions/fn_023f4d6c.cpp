#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048a920, data_1048a924, data_100a88c8,
                            Pointer, data_10487388, data_10487384, data_100a88b8,
                            Pointer, data_10487130, data_10487158, data_100a88a8,
                            Token, data_10485ed4, data_10486d3c, data_100a8898,
                            Token, data_10485ed0, data_10486d38, data_100a8888);

extern "C" bool fn_023f4d6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
