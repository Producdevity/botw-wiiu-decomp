#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ada4, data_1048ada8, data_100b5e58,
                            Pointer, data_1048ada0, data_1048ad9c, data_100b5e48,
                            Pointer, data_10487130, data_10487158, data_100b5e10,
                            Token, data_10485ed4, data_10486d3c, data_100b5e00,
                            Token, data_10485ed0, data_10486d38, data_100b5df0);

extern "C" bool fn_02440d6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
