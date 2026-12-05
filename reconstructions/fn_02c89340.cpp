#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048feec, data_10490f90, data_101cddc8,
                            Pointer, data_1048999c, data_104899a0, data_101cddb8,
                            Pointer, data_10487130, data_10487158, data_101cdd78,
                            Token, data_10485ed4, data_10486d3c, data_101cdd68,
                            Token, data_10485ed0, data_10486d38, data_101cdd58);

extern "C" bool fn_02c89340(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
