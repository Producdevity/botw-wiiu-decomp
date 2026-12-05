#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490060, data_104910fc, data_101da138,
                            Pointer, data_1048999c, data_104899a0, data_101da128,
                            Pointer, data_10487130, data_10487158, data_101da108,
                            Token, data_10485ed4, data_10486d3c, data_101da0f8,
                            Token, data_10485ed0, data_10486d38, data_101da0e8);

extern "C" bool fn_02ce1484(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
