#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490068, data_10491104, data_101da470,
                            Pointer, data_1048999c, data_104899a0, data_101da460,
                            Pointer, data_10487130, data_10487158, data_101da450,
                            Token, data_10485ed4, data_10486d3c, data_101da440,
                            Token, data_10485ed0, data_10486d38, data_101da430);

extern "C" bool fn_02ce228c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
