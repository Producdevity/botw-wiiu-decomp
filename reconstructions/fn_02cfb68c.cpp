#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104900d4, data_10491178, data_101dda2c,
                            Pointer, data_1048999c, data_104899a0, data_101dda1c,
                            Pointer, data_10487130, data_10487158, data_101dd9dc,
                            Token, data_10485ed4, data_10486d3c, data_101dd9cc,
                            Token, data_10485ed0, data_10486d38, data_101dd9bc);

extern "C" bool fn_02cfb68c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
