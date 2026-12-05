#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fecc, data_10490f70, data_101ccfa0,
                            Pointer, data_1048999c, data_104899a0, data_101ccf90,
                            Pointer, data_10487130, data_10487158, data_101ccf80,
                            Token, data_10485ed4, data_10486d3c, data_101ccf70,
                            Token, data_10485ed0, data_10486d38, data_101ccf60);

extern "C" bool fn_02c826c0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
