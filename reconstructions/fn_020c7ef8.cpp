#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104874c0, data_104874c4, data_10017fd8,
                            Pointer, data_104874b0, data_104874bc, data_10017fc8,
                            Pointer, data_10485ed4, data_10486d3c, data_10017fb8,
                            Pointer, data_10485ed0, data_10486d38, data_10017fa8);

extern "C" bool fn_020c7ef8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
