#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff80, data_10491020, data_101d24ec,
                            Pointer, data_1048999c, data_104899a0, data_101d24dc,
                            Pointer, data_10487130, data_10487158, data_101d24cc,
                            Token, data_10485ed4, data_10486d3c, data_101d24bc,
                            Token, data_10485ed0, data_10486d38, data_101d24ac);

extern "C" bool fn_02ca4ba0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
