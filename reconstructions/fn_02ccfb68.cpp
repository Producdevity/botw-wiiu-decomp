#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fffc, data_1049109c, data_101d7670,
                            Pointer, data_1048999c, data_104899a0, data_101d7660,
                            Pointer, data_10487130, data_10487158, data_101d7620,
                            Token, data_10485ed4, data_10486d3c, data_101d7610,
                            Token, data_10485ed0, data_10486d38, data_101d7600);

extern "C" bool fn_02ccfb68(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
