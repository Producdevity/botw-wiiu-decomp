#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048745c, data_1049666c, data_10328948,
                            Pointer, data_10487448, data_10496658, data_10328938,
                            Pointer, data_104873f8, data_10495dd4, data_10328928,
                            Pointer, data_10486300, data_10495dac, data_10328918);

extern "C" bool fn_038660b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
