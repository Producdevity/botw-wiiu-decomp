#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490020, data_104910c0, data_101d8690,
                            Pointer, data_1048999c, data_104899a0, data_101d8680,
                            Pointer, data_10487130, data_10487158, data_101d8670,
                            Token, data_10485ed4, data_10486d3c, data_101d8660,
                            Token, data_10485ed0, data_10486d38, data_101d8650);

extern "C" bool fn_02cd5bc4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
