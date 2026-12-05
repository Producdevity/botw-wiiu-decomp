#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fee8, data_10490f8c, data_101cdb88,
                            Pointer, data_1048999c, data_104899a0, data_101cdb78,
                            Pointer, data_10487130, data_10487158, data_101cdb68,
                            Token, data_10485ed4, data_10486d3c, data_101cdb58,
                            Token, data_10485ed0, data_10486d38, data_101cdb48);

extern "C" bool fn_02c88a6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
