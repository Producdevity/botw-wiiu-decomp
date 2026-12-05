#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048a7d8, data_1048a7dc, data_100a4d24,
                            Pointer, data_10487388, data_10487384, data_100a4d14,
                            Pointer, data_10487130, data_10487158, data_100a4d04,
                            Token, data_10485ed4, data_10486d3c, data_100a4cf4,
                            Token, data_10485ed0, data_10486d38, data_100a4ce4);

extern "C" bool fn_023dcab8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
