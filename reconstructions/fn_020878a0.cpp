#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104870b4, data_104870b0, data_10010158,
                            Pointer, data_104870a8, data_104870a4, data_10010148,
                            Pointer, data_10485ed4, data_10486d3c, data_10010138,
                            Pointer, data_10485ed0, data_10486d38, data_10010128);

extern "C" bool fn_020878a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
