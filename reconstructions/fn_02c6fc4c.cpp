#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fe98, data_10490f0c, data_101ca7fc,
                            Pointer, data_1048999c, data_104899a0, data_101ca7ec,
                            Pointer, data_10487130, data_10487158, data_101ca7dc,
                            Token, data_10485ed4, data_10486d3c, data_101ca7cc,
                            Token, data_10485ed0, data_10486d38, data_101ca7bc);

extern "C" bool fn_02c6fc4c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
