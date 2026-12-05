#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487458, data_1049734c, data_10343e98,
                            Pointer, data_10487448, data_10496658, data_10343e88,
                            Pointer, data_104873f8, data_10495dd4, data_10343e78,
                            Pointer, data_10486300, data_10495dac, data_10343e68);

extern "C" bool fn_03964be4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
