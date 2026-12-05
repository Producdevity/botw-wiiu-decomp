#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff08, data_10490fa8, data_101ceee8,
                            Pointer, data_1048999c, data_104899a0, data_101ceed8,
                            Pointer, data_10487130, data_10487158, data_101ceec8,
                            Token, data_10485ed4, data_10486d3c, data_101ceeb8,
                            Token, data_10485ed0, data_10486d38, data_101ceea8);

extern "C" bool fn_02c8fc68(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
