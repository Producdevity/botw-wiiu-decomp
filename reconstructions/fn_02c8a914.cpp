#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fef0, data_10490f94, data_101cdf94,
                            Pointer, data_1048999c, data_104899a0, data_101cdf84,
                            Pointer, data_10487130, data_10487158, data_101cdf44,
                            Token, data_10485ed4, data_10486d3c, data_101cdf34,
                            Token, data_10485ed0, data_10486d38, data_101cdf24);

extern "C" bool fn_02c8a914(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
