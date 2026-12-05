#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048999c, data_104899a0, data_101c8c34,
                            Pointer, data_10487130, data_10487158, data_101c8c24,
                            Pointer, data_10485ed4, data_10486d3c, data_101c8c14,
                            Pointer, data_10485ed0, data_10486d38, data_101c8c04);

extern "C" bool fn_02c647f0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
