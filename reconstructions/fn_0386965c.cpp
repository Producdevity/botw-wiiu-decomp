#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487418, data_10496680, data_10328fb0,
                            Pointer, data_10487404, data_1049667c, data_10328fa0,
                            Pointer, data_104873f8, data_10495dd4, data_10328f90,
                            Pointer, data_10486300, data_10495dac, data_10328f80);

extern "C" bool fn_0386965c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
