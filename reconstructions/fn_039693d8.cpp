#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10496c14, data_10497388, data_103455b8,
                            Pointer, data_10487408, data_10497368, data_103455a8,
                            Pointer, data_10487404, data_1049667c, data_10345598,
                            Token, data_104873f8, data_10495dd4, data_10345588,
                            Token, data_10486300, data_10495dac, data_10345578);

extern "C" bool fn_039693d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
