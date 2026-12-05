#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fff0, data_10491090, data_101d6fa0,
                            Pointer, data_1048999c, data_104899a0, data_101d6f90,
                            Pointer, data_10487130, data_10487158, data_101d6f50,
                            Token, data_10485ed4, data_10486d3c, data_101d6f40,
                            Token, data_10485ed0, data_10486d38, data_101d6f30);

extern "C" bool fn_02ccaf00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
