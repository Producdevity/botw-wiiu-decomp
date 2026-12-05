#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104887ac, data_104887b0, data_1004a9e8,
                            Pointer, data_10487c80, data_10487c84, data_1004a9d8,
                            Pointer, data_10485ed4, data_10486d3c, data_1004a9c8,
                            Pointer, data_10485ed0, data_10486d38, data_1004a9b8);

extern "C" bool fn_021e272c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
