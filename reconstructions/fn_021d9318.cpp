#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104886cc, data_104886d0, data_100484b0,
                            Pointer, data_104886bc, data_104886c0, data_100484a0,
                            Pointer, data_10488680, data_1048867c, data_10048490,
                            Token, data_10485ed4, data_10486d3c, data_10048480,
                            Token, data_10485ed0, data_10486d38, data_10048470);

extern "C" bool fn_021d9318(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
