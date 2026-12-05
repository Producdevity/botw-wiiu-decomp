#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fec4, data_10490f68, data_101cc9f8,
                            Pointer, data_1048999c, data_104899a0, data_101cc9e8,
                            Pointer, data_10487130, data_10487158, data_101cc9d8,
                            Token, data_10485ed4, data_10486d3c, data_101cc9c8,
                            Token, data_10485ed0, data_10486d38, data_101cc9b8);

extern "C" bool fn_02c7e6c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
