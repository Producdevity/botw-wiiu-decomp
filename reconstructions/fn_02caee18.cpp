#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ffa8, data_10491048, data_101d3ac8,
                            Pointer, data_1048999c, data_104899a0, data_101d3ab8,
                            Pointer, data_10487130, data_10487158, data_101d3aa8,
                            Token, data_10485ed4, data_10486d3c, data_101d3a98,
                            Token, data_10485ed0, data_10486d38, data_101d3a88);

extern "C" bool fn_02caee18(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
