#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10488e64, data_10488e68, data_1005b0e8,
                            Pointer, data_10488804, data_10488808, data_1005b0d8,
                            Pointer, data_10487e58, data_10487e5c, data_1005b0c8,
                            Token, data_10485ed4, data_10486d3c, data_1005b0b8,
                            Token, data_10485ed0, data_10486d38, data_1005b0a8);

extern "C" bool fn_02226c64(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
