#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104872d8, data_104872d4, data_1001565c,
                            Pointer, data_104872d0, data_104872cc, data_1001564c,
                            Pointer, data_10485ed4, data_10486d3c, data_1001563c,
                            Pointer, data_10485ed0, data_10486d38, data_1001562c);

extern "C" bool fn_020b7498(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
