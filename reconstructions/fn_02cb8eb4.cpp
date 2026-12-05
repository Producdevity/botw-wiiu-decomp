#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ff70, data_10491010, data_101d5038,
                            Pointer, data_1048999c, data_104899a0, data_101d5028,
                            Pointer, data_10487130, data_10487158, data_101d5018,
                            Token, data_10485ed4, data_10486d3c, data_101d5008,
                            Token, data_10485ed0, data_10486d38, data_101d4ff8);

extern "C" bool fn_02cb8eb4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
