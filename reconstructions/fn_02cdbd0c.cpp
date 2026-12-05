#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490040, data_104910dc, data_101d9408,
                            Pointer, data_1048999c, data_104899a0, data_101d93f8,
                            Pointer, data_10487130, data_10487158, data_101d93d8,
                            Token, data_10485ed4, data_10486d3c, data_101d93c8,
                            Token, data_10485ed0, data_10486d38, data_101d93b8);

extern "C" bool fn_02cdbd0c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
