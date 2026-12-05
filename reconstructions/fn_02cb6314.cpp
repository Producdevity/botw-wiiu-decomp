#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ffbc, data_1049105c, data_101d49e8,
                            Pointer, data_1048999c, data_104899a0, data_101d49d8,
                            Pointer, data_10487130, data_10487158, data_101d49b8,
                            Token, data_10485ed4, data_10486d3c, data_101d49a8,
                            Token, data_10485ed0, data_10486d38, data_101d4998);

extern "C" bool fn_02cb6314(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
