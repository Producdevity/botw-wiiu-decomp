#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff10, data_10490fb0, data_101cf260,
                            Pointer, data_1048999c, data_104899a0, data_101cf250,
                            Pointer, data_10487130, data_10487158, data_101cf240,
                            Token, data_10485ed4, data_10486d3c, data_101cf230,
                            Token, data_10485ed0, data_10486d38, data_101cf220);

extern "C" bool fn_02c90f34(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
