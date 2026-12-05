#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048880c, data_10488810, data_1004b758,
                            Pointer, data_10488804, data_10488808, data_1004b748,
                            Pointer, data_10487e58, data_10487e5c, data_1004b738,
                            Token, data_10485ed4, data_10486d3c, data_1004b728,
                            Token, data_10485ed0, data_10486d38, data_1004b718);

extern "C" bool fn_021e5528(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
