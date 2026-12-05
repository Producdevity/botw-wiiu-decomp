#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ffd0, data_10491070, data_101d59d4,
                            Pointer, data_1048999c, data_104899a0, data_101d59c4,
                            Pointer, data_10487130, data_10487158, data_101d5984,
                            Token, data_10485ed4, data_10486d3c, data_101d5974,
                            Token, data_10485ed0, data_10486d38, data_101d5964);

extern "C" bool fn_02cbfcb0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
