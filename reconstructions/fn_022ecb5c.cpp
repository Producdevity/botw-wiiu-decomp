#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104899ec, data_104899f0, data_1007ad10,
                            Pointer, data_10488c10, data_10488c14, data_1007ad00,
                            Pointer, data_10488c08, data_10488c0c, data_1007acf0,
                            Token, data_10485ed4, data_10486d3c, data_1007ace0,
                            Token, data_10485ed0, data_10486d38, data_1007acd0);

extern "C" bool fn_022ecb5c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
