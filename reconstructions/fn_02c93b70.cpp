#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff28, data_10490fc8, data_101cfbe0,
                            Pointer, data_1048999c, data_104899a0, data_101cfbd0,
                            Pointer, data_10487130, data_10487158, data_101cfbc0,
                            Token, data_10485ed4, data_10486d3c, data_101cfbb0,
                            Token, data_10485ed0, data_10486d38, data_101cfba0);

extern "C" bool fn_02c93b70(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
