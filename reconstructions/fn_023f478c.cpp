#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048a91c, data_1048a918, data_100a86e8,
                            Pointer, data_10487388, data_10487384, data_100a86d8,
                            Pointer, data_10487130, data_10487158, data_100a86c8,
                            Token, data_10485ed4, data_10486d3c, data_100a86b8,
                            Token, data_10485ed0, data_10486d38, data_100a86a8);

extern "C" bool fn_023f478c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
