#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1049000c, data_104910ac, data_101d7f08,
                            Pointer, data_1048999c, data_104899a0, data_101d7ef8,
                            Pointer, data_10487130, data_10487158, data_101d7ee8,
                            Token, data_10485ed4, data_10486d3c, data_101d7ed8,
                            Token, data_10485ed0, data_10486d38, data_101d7ec8);

extern "C" bool fn_02cd2b4c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
