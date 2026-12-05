#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff40, data_10490fe0, data_101d0744,
                            Pointer, data_1048999c, data_104899a0, data_101d0734,
                            Pointer, data_10487130, data_10487158, data_101d0724,
                            Token, data_10485ed4, data_10486d3c, data_101d0714,
                            Token, data_10485ed0, data_10486d38, data_101d0704);

extern "C" bool fn_02c983e0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
