#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ffd4, data_10491074, data_101d5e8c,
                            Pointer, data_1048999c, data_104899a0, data_101d5e7c,
                            Pointer, data_10487130, data_10487158, data_101d5e6c,
                            Token, data_10485ed4, data_10486d3c, data_101d5e5c,
                            Token, data_10485ed0, data_10486d38, data_101d5e4c);

extern "C" bool fn_02cc040c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
