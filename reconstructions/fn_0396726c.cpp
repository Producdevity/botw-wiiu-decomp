#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487424, data_10497370, data_10344bd8,
                            Pointer, data_10487408, data_10497368, data_10344bc8,
                            Pointer, data_10487404, data_1049667c, data_10344bb8,
                            Token, data_104873f8, data_10495dd4, data_10344ba8,
                            Token, data_10486300, data_10495dac, data_10344b98);

extern "C" bool fn_0396726c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
