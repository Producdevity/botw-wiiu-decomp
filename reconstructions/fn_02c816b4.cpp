#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fe44, data_10490eb8, data_101ccd80,
                            Pointer, data_1048999c, data_104899a0, data_101ccd70,
                            Pointer, data_10487130, data_10487158, data_101ccd60,
                            Token, data_10485ed4, data_10486d3c, data_101ccd50,
                            Token, data_10485ed0, data_10486d38, data_101ccd40);

extern "C" bool fn_02c816b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
