#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104873f0, data_10495dd0, data_103284f0,
                            Pointer, data_104873e8, data_10495dc8, data_103284e0,
                            Pointer, data_104873e4, data_10495dc4, data_103284d0,
                            Pointer, data_10486300, data_10495dac, data_103284c0);

extern "C" bool fn_03863904(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
