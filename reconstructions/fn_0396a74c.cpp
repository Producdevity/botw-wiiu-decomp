#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487430, data_10497394, data_10345dac,
                            Pointer, data_10487410, data_10497360, data_10345d9c,
                            Pointer, data_10487404, data_1049667c, data_10345d8c,
                            Token, data_104873f8, data_10495dd4, data_10345d7c,
                            Token, data_10486300, data_10495dac, data_10345d6c);

extern "C" bool fn_0396a74c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
