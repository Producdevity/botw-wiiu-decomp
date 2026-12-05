#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104900c0, data_10491164, data_101dd1c0,
                            Pointer, data_1048999c, data_104899a0, data_101dd1b0,
                            Pointer, data_10487130, data_10487158, data_101dd1a0,
                            Token, data_10485ed4, data_10486d3c, data_101dd190,
                            Token, data_10485ed0, data_10486d38, data_101dd180);

extern "C" bool fn_02cf7c90(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
