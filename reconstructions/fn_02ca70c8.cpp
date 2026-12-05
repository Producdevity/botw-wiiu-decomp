#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff8c, data_1049102c, data_101d2a40,
                            Pointer, data_1048999c, data_104899a0, data_101d2a30,
                            Pointer, data_10487130, data_10487158, data_101d2a20,
                            Token, data_10485ed4, data_10486d3c, data_101d2a10,
                            Token, data_10485ed0, data_10486d38, data_101d2a00);

extern "C" bool fn_02ca70c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
