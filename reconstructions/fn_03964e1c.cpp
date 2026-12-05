#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487464, data_10497350, data_10344024,
                            Pointer, data_10487448, data_10496658, data_10344014,
                            Pointer, data_104873f8, data_10495dd4, data_10344004,
                            Pointer, data_10486300, data_10495dac, data_10343ff4);

extern "C" bool fn_03964e1c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
