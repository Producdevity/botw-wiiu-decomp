#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104895e8, data_104895ec, data_100704dc,
                            Pointer, data_104895e0, data_104895e4, data_100704cc,
                            Pointer, data_10485ed4, data_10486d3c, data_100704bc,
                            Pointer, data_10485ed0, data_10486d38, data_100704ac);

extern "C" bool fn_022a0be8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
