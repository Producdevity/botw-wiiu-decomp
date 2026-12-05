#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff14, data_10490fb4, data_101cf3e0,
                            Pointer, data_1048999c, data_104899a0, data_101cf3d0,
                            Pointer, data_10487130, data_10487158, data_101cf3c0,
                            Token, data_10485ed4, data_10486d3c, data_101cf3b0,
                            Token, data_10485ed0, data_10486d38, data_101cf3a0);

extern "C" bool fn_02c914b0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
