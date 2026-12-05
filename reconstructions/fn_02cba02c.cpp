#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ffc8, data_10491068, data_101d52c8,
                            Pointer, data_1048999c, data_104899a0, data_101d52b8,
                            Pointer, data_10487130, data_10487158, data_101d5278,
                            Token, data_10485ed4, data_10486d3c, data_101d5268,
                            Token, data_10485ed0, data_10486d38, data_101d5258);

extern "C" bool fn_02cba02c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
