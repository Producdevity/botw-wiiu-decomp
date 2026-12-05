#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487460, data_10497354, data_103441b0,
                            Pointer, data_10487448, data_10496658, data_103441a0,
                            Pointer, data_104873f8, data_10495dd4, data_10344190,
                            Pointer, data_10486300, data_10495dac, data_10344180);

extern "C" bool fn_03965054(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
