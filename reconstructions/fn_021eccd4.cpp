#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104888bc, data_104888c0, data_1004d5f8,
                            Pointer, data_104888b4, data_104888b8, data_1004d5e8,
                            Pointer, data_10485ed4, data_10486d3c, data_1004d5d8,
                            Pointer, data_10485ed0, data_10486d38, data_1004d5c8);

extern "C" bool fn_021eccd4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
