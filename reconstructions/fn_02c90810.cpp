#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff0c, data_10490fac, data_101cf0b4,
                            Pointer, data_1048999c, data_104899a0, data_101cf0a4,
                            Pointer, data_10487130, data_10487158, data_101cf084,
                            Token, data_10485ed4, data_10486d3c, data_101cf074,
                            Token, data_10485ed0, data_10486d38, data_101cf064);

extern "C" bool fn_02c90810(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
