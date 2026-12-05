#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104890a0, data_104890a4, data_100630d0,
                            Pointer, data_10489094, data_10489090, data_100630c0,
                            Pointer, data_1048908c, data_10489088, data_100630b0,
                            Token, data_10485ed4, data_10486d3c, data_100630a0,
                            Token, data_10485ed0, data_10486d38, data_10063090);

extern "C" bool fn_022573f0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
