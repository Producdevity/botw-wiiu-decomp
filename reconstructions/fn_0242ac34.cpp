#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ac94, data_1048ac98, data_100b2778,
                            Pointer, data_10489560, data_10489564, data_100b2768,
                            Pointer, data_104894e0, data_104894e4, data_100b2758,
                            Token, data_10485ed4, data_10486d3c, data_100b2748,
                            Token, data_10485ed0, data_10486d38, data_100b2738);

extern "C" bool fn_0242ac34(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
