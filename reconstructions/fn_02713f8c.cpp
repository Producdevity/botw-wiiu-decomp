#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048c86c, data_1048c870, data_1011b360,
                            Pointer, data_1048b498, data_1048b49c, data_1011b300,
                            Pointer, data_1048b490, data_1048b494, data_1011b2e0,
                            Token, data_10485ed8, data_10486e88, data_1011b2d0,
                            Token, data_10485ed0, data_10486d38, data_1011b2c0);

extern "C" bool fn_02713f8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
