#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104900d0, data_10491174, data_101dd820,
                            Pointer, data_1048999c, data_104899a0, data_101dd810,
                            Pointer, data_10487130, data_10487158, data_101dd800,
                            Token, data_10485ed4, data_10486d3c, data_101dd7f0,
                            Token, data_10485ed0, data_10486d38, data_101dd7e0);

extern "C" bool fn_02cfa324(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
