#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104880e8, data_104880ec, data_10036ee4,
                            Pointer, data_104880e0, data_104880e4, data_10036ed4,
                            Pointer, data_104880d8, data_104880dc, data_10036ec4,
                            Token, data_10485ed4, data_10486d3c, data_10036eb4,
                            Token, data_10485ed0, data_10486d38, data_10036ea4);

extern "C" bool fn_0217bddc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
