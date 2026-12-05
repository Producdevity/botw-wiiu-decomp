#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104900a8, data_1049114c, data_101dc560,
                            Pointer, data_1048999c, data_104899a0, data_101dc550,
                            Pointer, data_10487130, data_10487158, data_101dc530,
                            Token, data_10485ed4, data_10486d3c, data_101dc520,
                            Token, data_10485ed0, data_10486d38, data_101dc510);

extern "C" bool fn_02cf3888(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
