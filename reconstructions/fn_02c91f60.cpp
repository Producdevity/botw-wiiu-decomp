#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff18, data_10490fb8, data_101cf574,
                            Pointer, data_1048999c, data_104899a0, data_101cf564,
                            Pointer, data_10487130, data_10487158, data_101cf544,
                            Token, data_10485ed4, data_10486d3c, data_101cf534,
                            Token, data_10485ed0, data_10486d38, data_101cf524);

extern "C" bool fn_02c91f60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
