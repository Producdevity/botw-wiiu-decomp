#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10496c1c, data_1049736c, data_10344a2c,
                            Pointer, data_10487408, data_10497368, data_10344a1c,
                            Pointer, data_10487404, data_1049667c, data_10344a0c,
                            Token, data_104873f8, data_10495dd4, data_103449fc,
                            Token, data_10486300, data_10495dac, data_103449ec);

extern "C" bool fn_03966f24(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
