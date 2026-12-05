#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490058, data_104910f4, data_101d9da8,
                            Pointer, data_1048999c, data_104899a0, data_101d9d98,
                            Pointer, data_10487130, data_10487158, data_101d9d88,
                            Token, data_10485ed4, data_10486d3c, data_101d9d78,
                            Token, data_10485ed0, data_10486d38, data_101d9d68);

extern "C" bool fn_02cdff78(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
